// Home power monitor: Seeed XIAO nRF52840 + Wio-SX1262, a light sensor on the electricity meter's
// LED, and three current clamps. Sleeping, radio, LoRaWAN and settings are in sensor_node.h,
// which every sensor product shares.
//
// A report always carries, in this order:
//   power_w,    power_2_w,    power_3_w,    power_4_w      whole house, clamp 1, clamp 2, clamp 3
//   energy_kwh, energy_2_kwh, energy_3_kwh, energy_4_kwh   the same, counted up since the start
#include "sensor_node.h"

#include "clamps.h"
#include "meter_light.h"
#include "power_math.h"

struct SavedTotals {
  uint32_t version;
  uint32_t check;
  power::Totals totals;
};
constexpr uint32_t TOTALS_VERSION = 1;
constexpr const char* TOTALS_FILE = "/totals";

power::Totals totals = {};           // clamp[] is written by the clamp task
volatile bool clampsWork = false;
volatile bool saveBattery = false;
power::PulsePower pulsePower;
uint32_t pulsesCounted = 0;          // flashes that are already in totals.meter
uint64_t clampAtReport[3] = {};
uint32_t reportedAt = 0, savedAt = 0;  // ticks

uint32_t checkOf(const power::Totals& t) {
  const uint8_t key[16] = {};  // only finds damage, so it needs no secret
  return static_cast<uint32_t>(sensorlink::siphash24(key, reinterpret_cast<const uint8_t*>(&t), sizeof(t)));
}

power::Totals readTotals() {
  taskENTER_CRITICAL();
  const power::Totals now = totals;
  taskEXIT_CRITICAL();
  return now;
}

void countPulses(const power::Pulses& pulses) {
  totals.meter += power::pulsesToMicrojoules(pulses.count - pulsesCounted, setting(sensorlink::kPulsesPerKwh));
  pulsesCounted = pulses.count;
}

void saveTotals() {
  SavedTotals saved = {};
  saved.version = TOTALS_VERSION;
  saved.totals = readTotals();
  saved.check = checkOf(saved.totals);
  writeFile(TOTALS_FILE, &saved, sizeof(saved));
  savedAt = xTaskGetTickCount();
}

void loadTotals() {
  SavedTotals saved;
  if (readFile(TOTALS_FILE, &saved, sizeof(saved)) && saved.version == TOTALS_VERSION && saved.check == checkOf(saved.totals)) totals = saved.totals;
}

// Runs beside the rest. Looks at the clamps every few seconds, and takes the power as steady
// from one look to the next.
void clampTask(void*) {
  uint32_t before = xTaskGetTickCount();
  while (true) {
    float milliamps[3];
    const bool good = clamps::read(milliamps);
    const uint32_t now = xTaskGetTickCount();
    const uint32_t ms = static_cast<uint32_t>(static_cast<uint64_t>(now - before) * 1000 / configTICK_RATE_HZ);
    before = now;
    if (good) {
      const uint8_t factors[3] = {sensorlink::kClamp1Percent, sensorlink::kClamp2Percent, sensorlink::kClamp3Percent};
      uint64_t more[3];
      for (int i = 0; i < 3; i++) more[i] = power::microjoules(power::estimatedWatts(milliamps[i], setting(sensorlink::kMainsVolts), setting(factors[i])), ms);
      taskENTER_CRITICAL();
      for (int i = 0; i < 3; i++) totals.clamp[i] += more[i];
      taskEXIT_CRITICAL();
    }
    clampsWork = good;
    vTaskDelay((saveBattery ? CLAMP_EVERY_LOW_S : CLAMP_EVERY_S) * configTICK_RATE_HZ);
  }
}

void prepareSensor() { pinMode(clamps::PIN_SDA_ADC, INPUT); }

void beforeRestart() {
  countPulses(meterlight::read());
  saveTotals();
}

void measure(sensorlink::Report& report, float chipC) {
  const power::Pulses pulses = meterlight::read();
  const uint32_t now = xTaskGetTickCount();
  const uint32_t ms = static_cast<uint32_t>(static_cast<uint64_t>(now - reportedAt) * 1000 / configTICK_RATE_HZ);
  reportedAt = now;
  countPulses(pulses);
  const power::Totals sums = readTotals();

  int32_t clampPower[3];
  for (int i = 0; i < 3; i++) {
    clampPower[i] = power::deciwatts(sums.clamp[i] - clampAtReport[i], ms);
    clampAtReport[i] = sums.clamp[i];
  }
  const bool onMeter = setting(sensorlink::kPulsesPerKwh) > 0;
  const int32_t metered = pulsePower.update(pulses, now, configTICK_RATE_HZ, setting(sensorlink::kPulsesPerKwh));

  // Readings of one kind are told apart by their order, so this order must stay.
  const bool withClamps = clampsWork;
  if (onMeter || withClamps) report.values.add(sensorlink::kPower, onMeter ? metered : clampPower[0]);
  for (int i = 0; i < 3 && withClamps; i++) report.values.add(sensorlink::kPower, clampPower[i]);
  if (onMeter || withClamps) report.values.add(sensorlink::kEnergy, power::wattHours(onMeter ? sums.meter : sums.clamp[0]));
  for (int i = 0; i < 3 && withClamps; i++) report.values.add(sensorlink::kEnergy, power::wattHours(sums.clamp[i]));
  report.values.add(sensorlink::kTemperature, lroundf(chipC * 10));

  // The battery pack comes out without a warning, most likely when it is low.
  const bool low = report.batteryMv < BATTERY_SAVE_MV;
  if ((low && !saveBattery) || now - savedAt >= (low ? SAVE_EVERY_LOW_S : SAVE_EVERY_S) * configTICK_RATE_HZ) saveTotals();
  saveBattery = low;
}

void setup() {
  beginNode();
  loadTotals();
  for (int i = 0; i < 3; i++) clampAtReport[i] = totals.clamp[i];
  reportedAt = savedAt = xTaskGetTickCount();
  meterlight::begin();
  // Ahead of the main program, so that the radio cannot upset the timing of the samples
  xTaskCreate(clampTask, "clamps", 512, nullptr, TASK_PRIO_NORMAL, nullptr);
  delay(5000);  // let the clamps be read once, so that the first report has them
}
void loop() { runNode(); }
