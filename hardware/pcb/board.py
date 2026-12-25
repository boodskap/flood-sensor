"""Flood sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The left edge leaves the tray's opening for the wires free. The two notches at x = 22 hold the long cable tie.
b = Board("flood_sensor", "Flood sensor board", version="0.2",
          outline=[(7.9, -20), (19.6, -20, .4), (19.6, -18.9, .4), (24.4, -18.9, .4), (24.4, -20, .4), (34, -20, 4.5),
                   (34, 20, 4.5), (24.4, 20, .4), (24.4, 18.9, .4), (19.6, 18.9, .4), (19.6, 20, .4), (-17.9, 20), (-17.9, -1.6), (7.9, -1.6, 0)],
          notes=["Pins as in flood_sensor.ino: D6 feeds the float's cable for a moment, D0 measures it.",
                 "In the float's cup, not on this board: 2.2 k in series with the switch and 10 k across it."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(19.3, 9.6), wio=(19.3, -9.0), rot=-90, d0="FLOAT_IN", d6="FLOAT_PWR", d7=None)
b.battery(plug=(-15.3, 14.0), fet=(12.9, 10.4), res=(13.1, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(15.7, -6.4), schottky=(19.3, -6.4), zener_rot=90, schottky_rot=90)
B = "Float's cable (up to 10 m)"
b.jst("J4", "XH", 4, "FLOAT", {1: "FLOAT", 2: None, 3: None, 4: "GND"}, (-13.0, 6.9), 0, {1: "F", 4: "G"}, B)
# Right at the plug, before any resistor: takes static and the spikes that lightning nearby puts on the cable
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "FLOAT", 2: "GND", 3: "FLOAT", 4: "FLOAT", 5: None, 6: "FLOAT"}, (-9.2, 0.8), 0, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", B)
b.res("R2", "10k", {1: "FLOAT_PWR", 2: "FLOAT"}, (-0.4, 3.0), 0, block=B)
b.res("R3", "1k", {1: "FLOAT_IN", 2: "FLOAT"}, (-0.4, 6.6), 0, block=B)
b.cap("C3", "100nF", {1: "FLOAT_IN", 2: "GND"}, (4.4, 6.6), 0, block=B)
b.radio_caps(c10u=(27.5, -5.0), c100n=(23.6, -9.2), rot10=90)
run(b)
