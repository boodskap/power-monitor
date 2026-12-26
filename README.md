# Power Monitor

A small battery monitor that shows what drives your electricity bill. A light sensor on your electricity meter counts the flashes of its kWh light, so the total agrees with the meter that you are billed by. Three clamps around insulated wires show how much of it goes to, for example, the air conditioner, the geyser and the kitchen. It reports by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway.

![Power monitor with its snap-out battery pack, three clamps and the meter's light sensor](docs/images/power_monitor.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

*The housing is 84 × 90 × 24 mm.*

> [!CAUTION]
> **Mains voltage can kill.** The clamps go inside the distribution board, so have a licensed electrician fit them, with the main switch off and tested. Read [Mains safety](#mains-safety) first. The light sensor on the meter needs none of this and is useful by itself.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

## What it does

- **The whole house, as the meter counts it.** Every flash of the meter's light is a fixed amount of energy. There is no contact with the mains.
- **Three circuits.** Each clamp gives an estimate of the power and the energy of one circuit. See [How accurate it is](#how-accurate-it-is).
- **Long battery life, and easy to charge.** It should run for about a year. The battery pack snaps out and charges from any USB-C cable and charger, without touching the clamps or the meter board.
- **Two ways to report.** It uses the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass its reports on to [Boodskap](https://boodskap.io), an IoT platform, or a LoRaWAN gateway. You can switch later without opening it.

There is no solar panel. Meter boards are mostly indoors or shaded, and there a small panel cannot keep up.

```mermaid
flowchart LR
  E[Electricity meter's kWh light] -. light sensor .-> M[Power monitor]
  D[Distribution board, three wires] -. clamps .-> M
  M -- LoRa --> R[Home receiver]
  M -- or LoRaWAN --> G[Gateway and network server]
  R --> P[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[How it fits together](#how-it-fits-together) · [Mains safety](#mains-safety) · [Accuracy](#how-accurate-it-is) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly-and-mounting) · [Setting it up](#setting-it-up) · [Battery](#battery) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits](#limits-and-cautions) · [Packaging](#packaging)

## How it fits together

![Cutaway of the monitor on a wall, with its light sensor on the electricity meter and its three clamps in the distribution board beside it](docs/images/cutaway.png)

The distribution board is drawn open only to show the clamps. Opening it is an electrician's job, and its cover goes back on.

![Exploded view of the power monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards, the clamps, the meter and the distribution board are simplified, and wires inside the case are left out.

## Mains safety

Nothing in this design connects to the mains. A clamp only closes around the outside of an insulated wire. The danger is in opening the board to reach that wire.

- **Use a licensed electrician** for the clamps. The main switch goes off and is kept from being switched on again, and the wires are tested dead. The wires that come **into** the main switch stay live even then, so no clamp goes there.
- **Clamp insulated wires only.** Never strip, cut or join a mains wire for this, and never clamp bare metal or a busbar.
- **Keep the clamps' leads away from mains wires and terminals.** Their thin insulation is not made to touch them. Give them their own insulating sleeve and their own cable entry, and tie them down.
- **The cover of the board must close** without squeezing any wire. If the clamps do not fit inside with the cover on, do not use them there.
- **Buy the right clamp.** The SCT-013-**030** and SCT-013-**060** have their load resistor inside. The SCT-013-**000** has none, and its open lead can reach a dangerous voltage.
- **Keep the monitor itself outside the distribution board**, on the wall beside it.
- **Do not open the monitor or plug USB into its XIAO board** while the clamps are on live wires. If a clamp or its lead were ever damaged, the electronics could become live. Charging the pack is a different matter: it leaves the monitor completely.
- **The electricity meter belongs to your supplier.** Stick the light sensor only on the outside of its window. Never open the meter, break a seal, or cover its display or its reading port, and ask your supplier if you are not sure that it is allowed.
- **It is not a safety device.** It does not replace a breaker, an RCD or a fuse, and does not warn of an overload.

## How accurate it is

| | What it is | How far off |
|---|---|---|
| **Whole house** (light sensor) | The meter's own count | The same as the meter, as long as every flash is seen. Flashes while the battery pack is out are not counted. |
| **Each circuit** (clamp) | An estimate | Often 10 to 15%, and more for motors and electronics until you tune it. After [tuning](#tuning-a-clamp), perhaps 5 to 10%. |

These figures for the clamps are our estimate, not a measurement. This is what choosing clamps without a connection to the mains costs:

- **The voltage is assumed**, 230 V at first. If yours moves by 10%, the estimate is off by 10%.
- **So is the power factor.** A clamp feels all of the current, but motors and electronics draw some that does no work and is not billed. Each clamp has its own percentage for this.
- **The clamp itself** is good to about 3%, and only from a tenth of its rating up: 3 A for the 30 A clamp. Below that it gets worse. Less than about 10 W on a 30 A clamp, or 20 W on the 60 A one, counts as nothing.
- **It looks every 20 seconds** for a tenth of a second, and takes the power as steady in between. That evens out over hours, but a kettle that ran for a minute may be up to a third off.

So go by the whole-house number for the bill, and by the clamps for which circuit is the big one. Neither is made for billing anybody.

## Parts and cost

Prices were on the shops' pages in December 2026, with GST and without delivery. Those marked *est.* are our estimates, because we found no Indian price for them.

| Part | Number | About ₹ |
|---|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio, kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)). Check that its antenna is for 865 to 868 MHz | 1 | 1,519 |
| Clamp SCT-013-**060**, 60 A, 1 V output ([Evelta](https://evelta.com/non-invasive-ac-current-sensor-sct-013-060-60a-max/)) | 1 | 441 |
| Clamp SCT-013-**030**, 30 A, 1 V output ([Robocraze](https://www.robocraze.com/non-invasive-sct-013-30a-ac-sensor-split-core-current-transformer)) | 2 | 622 |
| ADS1115 converter board ([Robocraze](https://robocraze.com/products/16-bit-i2c-4-channel-ads1115-module)) | 1 | 149 |
| Vishay TEPT5700 light sensor, 5 mm ([Tanotis](https://www.tanotis.com/products/vishay-tept5700-phototransistor-570-nm-50-deg-100-mw-2-pins-t-1-3-4-5mm)) | 1 | 53 |
| LiPo cell 103450, 3.7 V 1800 mAh, **with protection board, at most 50.5 mm long over everything** ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 1 | 339 |
| TP4056 charger board with USB-C and protection ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 1 | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 1 pair | 149 |
| 3.5 mm screw terminals, 2-way | 4 | 60 est. |
| Resistors 2 × 470 kΩ, 1 × 220 kΩ, 3 × 1 kΩ. Capacitors 10 µF ceramic and 47 nF | 8 | 40 est. |
| Perforated board, 34 × 28 mm | 1 | 40 est. |
| Shielded two-core cable, 4 mm | 2 m | 60 est. |
| Screws M2.5 × 8: 4 countersunk in **nylon** for the lid, 5 pan head | 9 | 60 est. |
| Wall screws with plugs: 2 pan head of 4 mm, and 2 countersunk of 3.5 mm with a head of up to 7 mm | 4 | 20 est. |
| Foam tape, black double-sided tape, wire, heat-shrink, 2 cable ties | | 30 est. |
| PETG filament | 80 g | 80 est. |
| **Total** | | **about 3,700** |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

An electrician's visit is extra, and so is the optional [circuit board](#circuit-board), which replaces the perforated board and the loose parts. Without the three clamps, the converter and their small parts, a monitor for the whole house only costs about ₹2,400.

**Measure the contacts and the charger board before you print.** The shops do not state their sizes. If yours differ, change `contact_l` and `contact_w` in the case, or `board_l` in the pack shell in [`hardware/source`](hardware/source), or edit the [STEP files](hardware/step).

## Printing

Print one of each, in PETG or ASA, with 0.2 mm layers and 4 walls. The files lie the right way up and need no supports. PLA is a poor choice, because the charger gets warm and the latch bends. [`power_monitor_print.3mf`](hardware/power_monitor_print.3mf) has all seven laid out with their settings.

| File | What it is | Infill |
|---|---|---|
| [`case.stl`](hardware/stl/case.stl) | Goes on the wall and holds everything | 25% |
| [`lid.stl`](hardware/stl/lid.stl) | Covers the electronics, with the cables' names | 30% |
| [`pack_shell.stl`](hardware/stl/pack_shell.stl), [`pack_cover.stl`](hardware/stl/pack_cover.stl) | The battery pack. Print two pairs if you want a spare pack | 30%, 60% |
| [`cable_bar.stl`](hardware/stl/cable_bar.stl) | Clamps the four cables | 100% |
| [`meter_head.stl`](hardware/stl/meter_head.stl), [`meter_cap.stl`](hardware/stl/meter_cap.stl) | Holds the light sensor on the meter. Print these in **black** | 100% |

If you printed the pack or the case before 26 December 2026, print `pack_shell`, `pack_cover` and `case` again. The older pack had weak or missing holes for its cover's screws and a latch that might not let go, and the older case had only two wall screws and a thin floor under them.

In a simulation in PETG at 40 °C, the wall-mounted case took 8.8 times a pull of 20 N on its lid. That is an estimate for one good print, and not a test of a real one. Drops, wall plugs and wear were not covered.

STEP files for other CAD programs are in [`hardware/step`](hardware/step), and the design's source is in [`hardware/source`](hardware/source).

## Wiring

Also as [a PDF](docs/wiring_diagram.pdf) for printing.

![Power monitor wiring diagram with every part named](docs/images/power_monitor_wiring.png)

| From | To |
|---|---|
| Battery pack + and − | XIAO BAT+ and BAT− pads |
| XIAO 3V3, GND | ADS1115 VDD, GND |
| XIAO D7, D6 | ADS1115 SCL, SDA |
| XIAO 3V3 | Midpoint, through 470 kΩ |
| Midpoint | GND, through the other 470 kΩ, with the 10 µF ceramic capacitor beside it |
| Midpoint | ADS1115 A3, and one screw of each clamp terminal |
| Other screw of clamp 1, 2, 3 | ADS1115 A0, A1, A2, each through 1 kΩ |
| Light sensor, collector | XIAO D0, **with its pin cut**, see below |
| Light sensor, emitter | GND |
| XIAO D0 | 3V3, through 220 kΩ, and GND, through 47 nF |

### Cut the D0 pin before you join the boards

This is for hand wiring only. With the [circuit board](#circuit-board), leave the pin whole.

The Wio-SX1262 radio board has a 10 kΩ resistor from D0 to 3V3, and a small button from D0 to GND. If the XIAO's D0 pin plugs into it, the meter's flashes have to be about 20 times brighter to be seen, and most of them are missed.

1. **Before the two boards are joined,** cut the XIAO's D0 pin flush with its black strip, so that it cannot enter the radio board. D0 is the first pin on the left with the USB socket at the top. If the pin strip is not soldered yet, pull that one pin out of it instead.
2. Solder the wire for D0 to the XIAO itself.
3. Join the boards. With no battery, no USB and nothing else on D0 yet, measure between D0 and 3V3. **If the meter shows about 10 kΩ, the pin still touches the radio board.**

The button on the radio board then does nothing, which is fine.

### Clamps and cables

Cut the 3.5 mm plugs off the clamps' leads, so that no metal can be touched outside the case. Before you cut, find the two signal wires with a meter: they go to the plug's tip and sleeve, and measure tens of ohms between them.

Use shielded two-core cable for the light sensor, up to about 2 m, with the shield to GND at the monitor. The radio uses D1 to D5 and D8 to D10. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#power-monitor).

The board replaces the hand wiring above. The radio boards and the converter are the same bought ones, and the program does not change. The pictures of the radio boards are simplified, and the converter is left out: it goes on the row of ten pins.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/power_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**Differences from the hand wiring.** A transistor protects the XIAO against a reversed battery. The XIAO and the LoRa board lie side by side, and D0 is not joined to the LoRa board, so **the D0 pin stays whole**. No mains voltage comes onto the board.

**Ordering.** Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, and in [`fabrication`](hardware/pcb/fabrication) the Gerber files, parts list, placement file, schematic and assembly drawing. Order 2 layers, 1.6 mm, with a lead-free finish. The shop's part numbers are left empty, because we could not check them. Look at the maker's preview for each part's direction.

**Measure first.** The height of the radio kit's sockets, the thickness of its boards and the length of its pins are our estimates. The converter must be no larger than 28 × 18 mm, with ten pins in one row in this order: V, G, SCL, SDA, ADDR, ALRT, A0, A1, A2, A3.

| Socket | What goes in |
|---|---|
| J1, JST PH, 2 pins | The lead from the case's battery contacts. The board shows + and − |
| J2, screw terminals | CLAMP 1, 2 and 3: two screws each, either way round. LIGHT: C is the light sensor's collector, E its emitter and the cable's shield |
| U3, ten pins | The ADS1115 converter |

**Putting it together.** These steps replace step 3 [below](#assembly-and-mounting), and the lead with a plug for J1 replaces the wires to the XIAO in step 2.

1. Solder the small parts, or have the board maker do it. Then solder the terminals and the battery socket.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on with these wires through the two inner holes, plus to plus. Check that they touch nothing else, solder the 14 pins and the two wires, and cut them short.
3. Solder two 1 × 7 pin rows for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Solder the converter onto its ten pins with its parts up, lying toward the battery plug's side and over the small resistors. Its V pin goes to the end marked V, and A3 to the end marked A3.
5. Cut every pin under the board to 2 mm or less. Before any power, check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB only and load the program, with no clamp on a mains wire. Then take USB off.
7. Screw the board onto its three posts in the case with **M2 × 5 mm screws**. Longer ones can come through the floor. A fourth post without a hole holds the board up under the terminals.
8. Check plus and minus of the battery lead with a meter, and only then plug it into J1.

The next step toward a product is one board with its own certified radio module.

## Loading the firmware

The program loads from the Arduino IDE over USB-C, on the table, before any clamp is on a mains wire. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. If your clamps are not 60 A, 30 A and 30 A, change `CLAMP_AMPS` in [`config.h`](firmware/power_monitor/config.h). Put 0 for one that you leave out.
4. Open `firmware/power_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The receiver must run the program of 25 December 2026 or later, which knows this monitor's settings.

## Assembly and mounting

![Inside: battery pack bay in front, clamp board, radio and cable clamp behind](docs/images/inside.png)

**On the table**

1. **Pack.** Solder the cell to the charger board's B+ and B−, one wire at a time, and OUT+ and OUT− to the flat half of the contacts. Fix the cell in the shell with one strip of thin foam tape, so that it has room to swell a little with age. The charger board's socket goes in its opening.
2. **Contacts.** Solder the spring half to the XIAO's BAT+ and BAT− pads. Check with a meter that plus meets plus, and that the magnets attract. Only then glue the spring half into the case's tower, let the other half find its place on it, and glue that into the pack cover. Close the pack with three pan head screws.
3. **Clamp board**, if you wire by hand. First [cut the D0 pin](#cut-the-d0-pin-before-you-join-the-boards) and only then join the XIAO and the radio board. Solder the converter, the terminals and the small parts to the perforated board, following the [wiring](#wiring). Fix it to the floor with foam tape at least 3 mm thick, so that no solder joint touches the plastic, with the terminals toward the cable holes. Tape the radio stack beside it. Keep the two countersunk wall holes free. The antenna lies flat along the wall, away from the cables.
4. **Meter light sensor.** Put the TEPT5700 into the black head from behind until its collar stops. Solder the cable, cover each leg with heat-shrink, and put a tight cable tie on the cable inside the head. Close it with the cap and a drop of glue.
5. **Cables.** Lead clamps 1, 2 and 3 and the light sensor (M) through their holes, and screw the wires into the terminals. Lay the cables in the grooves and screw the bar down until they cannot be pulled. Cables much thinner than 4 mm need a turn of tape there.
6. **Try everything on the table,** with the light sensor in front of a small blinking LED and the clamps on nothing. A bright torch proves little, because it is seen even when a meter's weak light is not. Leave the lid off for step 8.

**At the meter board**

7. **The monitor goes on the wall beside the distribution board,** never inside it. Use all four screws: the two pan head ones behind the pack, and the two countersunk ones at the ends of the electronics bay, where the board leaves room for a screwdriver. In a simulation, a pull on the lid could crack the floor when only the two behind the pack held it. Wires often run in the wall just there, so let the electrician choose the place before anybody drills.
8. **Light sensor.** Stick the head on the meter's window with a ring of black tape, with its hole over the kWh light. For three minutes after you put the pack in, the green light on the XIAO copies the meter's light, so you can see that it is well placed. Do the first half of the [flash test](#does-it-count-every-flash) now. Then close the lid with the four **nylon** screws, so that no metal can be touched. It stays closed from here on.
9. **Clamps: the electrician's job.** Read [Mains safety](#mains-safety). Each clamp closes around **one** insulated wire, the live wire of its circuit. Around both live and neutral it reads nothing. Clamp 1 is the 60 A one. It must click shut fully.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there. Give it a name.
2. **Meter flashes per kWh.** Read the number on the front of your electricity meter, beside *imp/kWh* or *imp/unit*, and type it in. It starts at 3200, which may not be yours. If the meter has several lights, use the kWh one, not kVAh or kvarh. Without a light sensor, set it to 0: clamp 1 then stands in for the whole house, and belongs on the main wire.
3. **Mains voltage**, if you know that yours is not 230 V.
4. **Clamp power factors.** Start with 100 for geysers, heaters and kettles, 95 for an inverter air conditioner, 85 for a mixed circuit, and 70 for a fridge or an older motor. These are rough guesses to tune from.

| Name | Meaning |
|---|---|
| `power_w` | Whole house, mean since the last report |
| `power_2_w`, `power_3_w`, `power_4_w` | Clamp 1, clamp 2, clamp 3 |
| `energy_kwh` | Whole house, counted up since you started it |
| `energy_2_kwh`, `energy_3_kwh`, `energy_4_kwh` | Clamp 1, clamp 2, clamp 3 |
| `temperature_c` | Inside the housing |
| `battery_mv`, `battery_low` | Its battery |

The energy numbers only count up. What you used in a day or a month is the difference between two of them. They start at 0 and not at your meter's reading. A clamp that is missing reads 0. If the converter board fails, the clamps' numbers are left out.

### Does it count every flash?

Do this once after the build. Whenever the head has been moved later, do the second half again.

1. **Right away,** while the lid is off and before the clamps are on any wire. Take the pack out and put it back. For the next three minutes, the green light inside must blink with every flash of the meter. Compare 20 flashes in a row, in daylight and with the room's lights on. Switch something on if the meter flashes too slowly.
2. **After a day.** Write down the meter's kWh reading and the monitor's `energy_kwh` at the same moment, just after a report. Do it again a day later, or after 5 kWh or more. Both must have grown by the same amount, within about 2%. Leave the pack in meanwhile.

If the monitor counted **less**, flashes are missed: move the head until its hole sits right on the light, tape out the daylight, and with hand wiring, check that the [D0 pin is cut](#cut-the-d0-pin-before-you-join-the-boards). If it is out by the **same factor** every time, such as half or double, `pulses_per_kwh` is wrong. If it counted **more** by an uneven amount, other light gets in.

### Tuning a clamp

With the light sensor in place, the meter can teach the clamps. Switch off everything except one appliance on that clamp's circuit, and let it run for two reports, 30 minutes. Then set

> new percentage = old percentage × `power_w` ÷ the clamp's power

## Battery

![The battery pack tipped out of the case](docs/images/pack_out.png)

**To charge it,** press the button at the pack's end and lift that end out. Plug any USB-C cable and phone charger into the pack, on a desk. It should take two to three hours. The light behind its slots is usually red while it charges, and blue or green when it is full. To put it back, slide the two tabs into their slots and press the other end down until it clicks. The clamps and the meter board are never touched.

The pack **cannot be charged in the case**. The case covers its socket on purpose, so that a charger is never joined to electronics whose wires go into the distribution board. A second pack keeps the monitor running meanwhile.

The monitor should draw about 2.3 mAh a day with the home receiver. That is worked out from the parts' datasheets and typical figures, and not measured. With what the cell loses by itself, a 1800 mAh pack should last **about a year**. Over LoRaWAN, at a long distance, it is less.

| What | mAh a day, estimated |
|---|---|
| Reports, every 15 minutes | 0.8 |
| Clamps, every 20 seconds | 0.7 |
| Sleeping, and waiting for flashes | 0.7 |

This assumes that the D0 pin is cut, or that you use the circuit board. If it is not, a meter light that stays lit costs another 8 mAh a day, and the pack lasts only months.

Below 3.55 V it reports once an hour and says that the battery is low. While the pack is out, nothing is counted. The totals are kept in flash every 4 hours, and every hour when the battery is low, so taking the pack out also loses what came after the last time. Your meter still knows the true total.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. On the table, connect the XIAO by USB, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `show` to see the DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4.
2. Type `appkey`, a space and the 32 digits from the network server, then `link lorawan`. Close the Serial Monitor, and it restarts and joins. Type `help` for all the commands.
3. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as above.

A monitor that has its keys can be moved later from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself. To change a setting from the gateway, send a downlink on port 1:

| JSON, with the formatter | Bytes |
|---|---|
| `{"period_minutes": 30}` | `00 01 90 1C` |
| `{"pulses_per_kwh": 3200}` | `00 12 80 32` |
| `{"mains_volts": 235}` | `00 13 D6 03` |
| `{"clamp_2_percent": 98}` | `00 15 C4 01` |
| `{"link": "receiver"}` | `02` |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often, and leaves out the last numbers of the table if they do not fit.

## Limits and cautions

- **Single phase.** For a three-phase supply, the light sensor still gives the whole house. Each clamp then covers one circuit on one phase.
- **Rooftop solar.** A clamp cannot tell which way the power flows, and many meters flash for export too. The numbers are then wrong.
- **The meter's light must flash.** Some old meters with a turning disc have no light, and some keep it lit when nothing is used, which is fine.
- **Range** has not been measured. A metal distribution board or meter box blocks radio, so keep the monitor outside it.
- **Battery.** Do not use a swollen, dented or unprotected cell. Charge the pack where you can see it, on a hard surface, at room temperature, with its slots open. Its contacts are live, so do not carry it loose with keys or coins. If it bulges or its cover no longer sits flat, stop using it.
- **USB-C to USB-C cables** do not work with some of these charger boards. A USB-A to USB-C cable does. For both, choose a board with two 5.1 kΩ resistors at its socket.
- **Printed plastic burns.** PETG and ASA are not flame-retardant, which is one more reason to keep the monitor out of the distribution board. It is not for wet places either.
- **Privacy.** Your use of power shows when you are at home. Reports to the home receiver are signed, so they cannot be forged without your key, but anybody in range can read them. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules. Selling these units would need equipment type approval and electrical safety testing.

## Packaging

![The open box from above, with the home power monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 315 x 225 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/power_monitor`](firmware/power_monitor) | The program. `power_monitor.ino`, `clamps.h`, `meter_light.h` and `power_math.h` are about power. `sensor_node.h` and `sensor_link.h` are shared with our other sensors and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the circuit board in `pcb/`, the source of the 3D design, and in `source/in_use` the scene for the cutaway picture |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
