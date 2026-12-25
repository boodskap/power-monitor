// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <random>
#include "../firmware/power_monitor/power_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
static bool near(double a, double b, double by) { return std::fabs(a - b) <= by; }

constexpr double kPi = 3.14159265358979;
static std::mt19937 rng(1);

// The current of a load, in amperes: a plain wave, or the narrow pulses of a cheap power supply.
struct Load {
  double amps;
  bool pulses;
  double hz;
  double at(double t) const {
    const double wave = std::sin(2 * kPi * hz * t);
    if (!pulses) return amps * std::sqrt(2.0) * wave;
    const double size = std::fabs(wave) > 0.8 ? (std::fabs(wave) - 0.8) * 5 : 0;
    return amps * 3.05 * (wave < 0 ? -size : size);
  }
  double rms() const {
    double sum = 0;
    for (int i = 0; i < 20000; i++) sum += at(i / 20000.0 / hz) * at(i / 20000.0 / hz);
    return std::sqrt(sum / 20000);
  }
};

// What the firmware would read through a 30 A clamp and the ADS1115. A sample is started 512
// times a second, a little late at times, and is the mean over the 1/speed seconds that it takes.
static double readThrough(const Load& load, double speed, double stepVolts, double startAt) {
  power::Rms rms;
  std::normal_distribution<double> noise(0, 12e-6), late(0, 40e-6);
  for (int i = 0; i < 51; i++) {
    const double t = startAt + i / 512.0 + std::fabs(late(rng));
    double mean = 0;
    for (int k = 0; k < 16; k++) mean += load.at(t + (k + 0.5) / 16 / speed) / 16;
    const double volts = mean / 30 + 0.0003 + noise(rng);
    rms.add(static_cast<int32_t>(std::lround(volts / stepVolts)));
  }
  return power::clampMilliamps(rms.value(), stepVolts, 30, 0.0015f) / 1000;
}

int main() {
  const double fine = 0.256 / 32768, wide = 2.048 / 32768;

  // One look at a clamp may be a few percent off, but thousands of looks a day even that out.
  std::uniform_real_distribution<double> phase(0, 0.02), hz(49.5, 50.5), speed(774, 946);  // the converter's clock is only good to 10%
  for (const bool pulses : {false, true}) {
    double worst = 0, sum = 0;
    const int looks = 4000;
    for (int i = 0; i < looks; i++) {
      const bool big = i % 2;
      const Load load = {big ? 8.0 : 0.5, pulses, hz(rng)};
      const double off = readThrough(load, speed(rng), big ? wide : fine, phase(rng)) / load.rms() - 1;
      worst = std::fmax(worst, std::fabs(off));
      sum += off;
    }
    std::printf("%s: %.2f%% off on average, one look at most %.1f%%\n", pulses ? "Narrow pulses" : "Plain wave", sum / looks * 100, worst * 100);
    CHECK(std::fabs(sum / looks) < (pulses ? 0.05 : 0.005));
    CHECK(worst < (pulses ? 0.15 : 0.03));
  }
  CHECK(readThrough({0, false, 50}, 860, fine, 0) == 0);  // nothing on: exactly nothing

  power::Rms steady;
  for (int i = 0; i < 100; i++) steady.add(-1234);
  CHECK(steady.value() == 0);
  CHECK(steady.peak() == 1234);
  CHECK(power::Rms().value() == 0);

  CHECK(near(power::estimatedWatts(10000, 230, 100), 2300, 0.01));
  CHECK(near(power::estimatedWatts(10000, 230, 80), 1840, 0.01));

  // Energy: 2000 W for a day in 10 s steps is 48 kWh, to the last step.
  uint64_t day = 0;
  for (int i = 0; i < 8640; i++) day += power::microjoules(2000, 10000);
  CHECK(power::wattHours(day) == 48000);
  CHECK(power::deciwatts(day, 86400000) == 20000);
  CHECK(power::deciwatts(day, 0) == 0);
  CHECK(power::wattHours(power::pulsesToMicrojoules(3200, 3200)) == 1000);
  CHECK(power::wattHours(power::pulsesToMicrojoules(32000000, 3200)) == 10000000);  // 10000 kWh
  CHECK(power::pulsesToMicrojoules(5, 0) == 0);

  // Power from flashes: 1125 J each at 3200 per kWh, so one a second is 1125 W.
  power::PulsePower p;
  CHECK(p.update({0, 0, 0}, 1000, 1024, 3200) == 0);
  CHECK(near(p.update({61, 5000, 5000 + 60 * 1024}, 5000 + 60 * 1024 + 100, 1024, 3200), 11250, 1));
  CHECK(near(p.update({62, 5000, 5000 + 70 * 1024}, 5000 + 70 * 1024 + 100, 1024, 3200), 1125, 1));  // ten seconds for one
  CHECK(near(p.update({62, 5000, 5000 + 70 * 1024}, 5000 + 170 * 1024, 1024, 3200), 112, 1));        // and then quiet
  CHECK(near(p.update({62, 5000, 5000 + 70 * 1024}, 5000 + 71 * 1024, 1024, 3200), 112, 1));         // never rises without a flash
  power::PulsePower single;
  CHECK(single.update({1, 77, 77}, 1077, 1024, 3200) == 0);  // one flash tells nothing yet
  power::PulsePower wraps;
  wraps.update({1, 0xFFFFFC00u, 0xFFFFFC00u}, 0xFFFFFC10u, 1024, 3200);
  CHECK(near(wraps.update({2, 0xFFFFFC00u, 0}, 5, 1024, 3200), 11250, 1));  // the tick counter starts again

  std::printf(failures ? "%d checks failed\n" : "Power arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
