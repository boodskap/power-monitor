"""Home power monitor board for its indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("power_monitor", "Home power monitor board",
          outline=[(-32.4, 44.2), (-25.2, 44.2), (-25.2, 41.7), (32.5, 41.7), (32.5, 70.5), (32.0, 70.5), (32.0, 77.2), (-32.0, 77.2), (-32.0, 73.5), (-33.35, 73.5), (-33.35, 48.6), (-32.4, 48.6)],
          radius=0.2, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (9.0, 73.5, 2.2)],
          texts=[(t, x, 76.4, {"size": 0.8}) for t, x in (("CLAMP 1", -29.1), ("CLAMP 2", -22.1), ("CLAMP 3", -15.1), ("LIGHT", -8.1))]
          + [("C", -10.1, 75.1, {"size": 0.8}), ("E", -6.6, 75.1, {"size": 0.8}), ("+", -4.2, 44.6), ("-", 3.5, 44.6)],
          notes=["Pins as in power_monitor.ino: D0 light sensor, D6 SDA, D7 SCL. ADS1115 at 0x48: A0 to A2 clamps, A3 midpoint.",
                 "Clamps: only types with a built-in resistor (SCT-013-030 or -060), never the SCT-013-000."])
b.core(xiao=(4.8, 57.7), wio=(23.4, 57.7), rot=0, d0="LIGHT", d6="SDA", d7="SCL")
b.battery(plug=(-1.4, 44.75), fet=(8.4, 44.2), res=(13.6, 44.2))
b.radio_caps(c10u=(19.6, 60.4), c100n=(24.4, 60.4))
B = "Clamps and light sensor"
b.add("J2", "Connector_Generic:Conn_01x08", "TerminalBlock_Phoenix:TerminalBlock_Phoenix_PT-1,5-8-3.5-H_1x08_P3.50mm_Horizontal", "CLAMPS + LIGHT",
      {1: "GND", 2: "LIGHT", 3: "MID", 4: "CLAMP3", 5: "MID", 6: "CLAMP2", 7: "MID", 8: "CLAMP1"}, (-6.7, 68.5), 180,
      "8 x 3.5 mm screw terminal", "Screw terminals 3.5 mm, 8 ways (or four of 2 ways)", B)
b.res("R2", "220k", {1: "+3V3", 2: "LIGHT"}, (-7.4, 57.4), 90, block=B)
b.cap("C3", "47nF", {1: "LIGHT", 2: "GND"}, (-10.4, 57.4), 90, block=B)
B = "Half supply for the clamps"
b.res("R3", "470k", {1: "+3V3", 2: "MID"}, (-10.0, 50.0), 90, block=B)
b.res("R4", "470k", {1: "MID", 2: "GND"}, (-13.4, 50.0), 90, block=B)
b.cap("C4", "10uF", {1: "MID", 2: "GND"}, (-16.8, 50.0), 90, kind="X5R 10 V", block=B)
B = "Converter"
b.add("U3", "Connector_Generic:Conn_01x10", "Connector_PinHeader_2.54mm:PinHeader_1x10_P2.54mm_Vertical", "ADS1115 BOARD",
      {1: "+3V3", 2: "GND", 3: "SCL", 4: "SDA", 5: "GND", 6: None, 7: "A0", 8: "A1", 9: "A2", 10: "MID"}, (-7.2, 62.7), 270,
      "ADS1115 board, 28 x 18 mm, 1x10 pins", "Bought ADS1115 board on its own pins, parts up, lying toward the battery", B, {1: "V", 10: "A3"})
for n, x in ((1, -21.0), (2, -24.2), (3, -27.4)):
    b.res(f"R{n + 4}", "1k", {1: f"CLAMP{n}", 2: f"A{n - 1}"}, (x, 57.4), 90, block=B)
run(b)
