# Flood Sensor

A small solar sensor that you can print and build yourself. It tells you when water has risen to a height that you choose: in a yard, at a gate or a parking space, beside a drain, in a stairwell or a basement.

![The solar case high on a wall, with a cable down to the float in its guard](docs/images/on_a_wall.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!IMPORTANT]
> This is a proof of concept, meant for a company to take and develop into a finished product. The program compiles and its logic is tested on a computer, but nothing has been printed, wired, run on real boards or put in water yet. Have someone qualified check the design and the wiring before you use it.

> [!CAUTION]
> **This is a convenience, not a safety device.** Do not rely on it to protect people, animals or valuables, or to decide whether it is safe to stay, sleep, walk or drive somewhere. A warning can be late or never come. Follow the official warnings. Never walk into flood water to look at the sensor: it hides holes and open drains, and it can be live where mains wiring is under water.

## What it does

- **Warns when the water reaches the float,** normally within about 15 seconds, and says it again every ten minutes while the water stays.
- **Tells you when the water has gone,** five minutes after the float has sunk.
- **Ignores splashes and passing waves.** The float has to be up for ten seconds.
- **Knows a broken cable from a flood.** A cut or shorted cable reads as "sensor needs checking", not as high water, and not as "all is well".
- **Keeps the electronics out of the water.** Only the float and its cable are down there.
- **Runs on sunlight.** By our calculation the battery alone lasts about [nine months](#battery), so weeks of monsoon clouds should not matter.
- **Uses the home receiver or LoRaWAN.** It reports to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform, or to a LoRaWAN gateway. You can switch later without opening it.

```mermaid
flowchart LR
  F[Float in its guard] -- cable --> S[Solar case]
  S -- LoRa --> R[Home receiver]
  S -- LoRaWAN --> G[Gateway and network server]
  R -- home Wi-Fi --> B[Boodskap]
  G --> B
```

For a leak on an indoor floor, the [leak sensor](https://github.com/boodskap/leak-sensor) fits better. It notices a few drops.

## Contents

[How it fits together](#how-it-fits-together) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Making the float](#making-the-float) · [Putting the case together](#putting-the-case-together) · [Fitting it](#fitting-it) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery) · [Limits](#limits) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway of the flood sensor on a wall: the solar case on its bracket, the cable, and the float in its guard, lifted by flood water](docs/images/cutaway.png)

![Exploded view of the flood sensor with its parts named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. The cable's wires, diode, zener and resistors are not shown; they are under [Wiring](#wiring).

## Parts and cost

About **₹3,200** for one sensor, before delivery. Prices were seen on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| Vertical float switch, all polypropylene, M10 thread, with its nut. For example SEN-PPI35 ([Matha Electronics](https://www.mathaelectronics.com/product-category/electronic-components-hardwares/electro-mechanical-devices/switches/water-level/)) | 175 |
| Clear epoxy, two parts, 165 g. One float needs about 35 g ([Flipkart](https://www.flipkart.com/high-tack-epoxy-ultra-clear-resin-hardener-potting-compound-adhesive/p/itm72376b4aad0c8)) | 297 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 15 |
| Resistors: two 10 kΩ, one 2.2 kΩ, one 1 kΩ. Capacitor 100 nF | 10 (est.) |
| 5 m of round two-core outdoor cable, up to 6 mm thick | 120 (est.) |
| About 395 g of ASA filament | 395 (est.) |
| Stainless screws, M2.5: four × 12 mm countersunk with nuts, six × 10 mm pan head, **seven × 14 mm pan head for the tray and the case**. Eight 5 × 50 mm screws with wall plugs | 130 (est.) |
| Neutral-cure silicone, cable ties, foam tape, thin wire, heat-shrink tube | 100 (est.) |

## Printing

> [!TIP]
> Measure the float switch, the solar panel and the battery cell before you print, because sellers do not state every size. The mount has a 10.5 mm hole for an M10 thread, and the guard is 35 mm wide inside for a float of about 23 mm. If yours differ, change `thread_d` in [`float_mount.part.txt`](hardware/source/float_mount.part.txt), and `inner` and `length` in [`float_guard.part.txt`](hardware/source/float_guard.part.txt). The thread has to be at least 10 mm long, for 4 mm of plastic and the nut.

Print in ASA, which stands the sun, with a 0.4 mm nozzle and 0.2 mm layers. By our check nothing needs supports, and the files already lie the right way up.

| File in [`hardware/stl`](hardware/stl) | Copies | Walls, infill |
|---|---|---|
| `case_base`, `sunshade` | 1 each | 4, 30% |
| `hood` | 1 | 4, 20% |
| `tray` | 1 | 3, 40% |
| `wire_sleeve` | 1 | 4, 100% |
| `spacer_print_4` | 4 | 4, 100% |
| `case_bracket` | 1 | 6, 60% |
| `float_mount` | 1 | 6, 60% |
| `float_guard` | 1 | 4, 60% |

[`all_printed_parts.3mf`](hardware/all_printed_parts.3mf) is a ready-arranged plate with a complete set and these settings. [`flood_sensor.step`](hardware/flood_sensor.step) is for changing the parts in a CAD program.

## Wiring

The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| D6 | Cable, first wire, through 10 kΩ |
| D0 | Cable, first wire, through 1 kΩ |
| D0 | GND, through 100 nF |
| Cable, second wire | GND |
| **In the cup:** cable, first wire | Float switch, one wire, through 2.2 kΩ |
| **In the cup:** 10 kΩ | Across the float switch's two wires |
| **In the cup:** cable, second wire | Float switch, other wire |

### First: cut the D0 pin

This is only for hand wiring. With the [circuit board](#circuit-board), the pin stays whole.

The radio board has a resistor of its own, 10 kΩ from D0 to 3.3 V. It would shift the float's readings, so that low water could look like a flood and a shorted cable like low water. It would also use about 6 mAh a day, four times what the sensor needs. So do this **before you join the two boards:**

1. Cut the XIAO's D0 pin flush with its black strip, so that it cannot enter the radio board. D0 is the first pin on the left with the USB socket at the top. If the pins are not soldered yet, pull that one out of the strip instead.
2. Solder the wire for D0 to the XIAO itself.
3. Join the boards. Before the float, the battery and USB are connected, measure between D0 and 3V3. **If the meter shows about 10 kΩ, the pin is still connected.**

The program looks for this mistake too: it then reports "needs checking" and not the water. That is no replacement for the meter, because it was only tested on a computer.

### The rest

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

**Why two resistors at the float?** They give each state its own voltage at D0, which the sensor reads for a moment every two seconds. These are right only with the D0 pin cut, or on the circuit board:

| State | Resistance of the cable's end | At D0, about |
|---|---|---|
| Float down, all is well | 2.2 kΩ | 0.6 V |
| Float up, high water | 12.2 kΩ | 1.8 V |
| Cable cut | none | 3.3 V |
| Cable shorted | 0 | 0 V |

## Circuit board

The pictures of the board are [at the top of this page](#flood-sensor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The hand wiring stays the other way to build it.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/flood_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

The files are in [`hardware/pcb`](hardware/pcb): a KiCad 9 project, the [schematic](hardware/pcb/fabrication/flood_sensor_schematic.pdf), the [assembly drawing](hardware/pcb/fabrication/flood_sensor_assembly_drawing.pdf), the [parts list](hardware/pcb/fabrication/flood_sensor_parts_list.csv) and the [files for the board maker](hardware/pcb/fabrication/flood_sensor_gerbers.zip). `board.py` is the short script that the project was made from.

**What is different from the hand wiring**

- **The XIAO's D0 pin stays whole.** The board does not connect it to the radio board, so the cut is only for hand wiring.
- A transistor (Q1) is meant to keep a battery with swapped wires away from the XIAO. Check the wires with a meter all the same.
- The zener and the diode are flat types with the same values, and the radio board has two capacitors at its supply.
- A surge protection chip (U3, USBLC6-2SC6) sits right at the float cable's plug. It is meant to take static and the spikes that distant lightning puts on the cable. It does not help against a direct or near strike. The hand wiring does not have it.
- **The 2.2 kΩ and one 10 kΩ resistor still belong in the float's cup,** as in the wiring diagram. They are not on the board.

**Ordering**

Two layers, 1.6 mm thick, lead-free finish. The parts list has no shop numbers, because we could not check them. Compare each part's direction in the maker's preview with the assembly drawing. The sockets and the two radio boards are soldered by hand. The other parts are 0805 or larger, so you can solder them yourself too.

Measure your radio kit first. The height of its sockets (8.5 mm) and the thickness of both boards (1.2 mm) are our estimates.

**Putting it together**

1. Solder the small parts, then the four plug sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Put the XIAO on the board with these wires through the two inner holes, plus to plus. See that they touch nothing else, solder the 14 pins and then the two wires, and cut them short.
3. Solder two rows of seven pins for the radio board. Plug it on **face down, with its button at the end marked BUTTON.** The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Cut all legs under the board to 2 mm or less. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. First power it from USB only, without the battery, and load the program.
6. Unplug USB. Check the battery plug's plus and minus with a meter, and then plug it in.

| Plug | For | Type |
|---|---|---|
| BATTERY | The cell | JST PH, 2 pins |
| SOLAR | The panel | JST XH, 2 pins |
| HEAT SW | The heat switch, on the two outer pins, either way round | JST XH, 3 pins |
| FLOAT | The float's cable: first wire on F, second wire on G. The two middle pins stay empty | JST XH, 4 pins |

**In the case**

**Cut the pins under the board short, and stick insulating (Kapton) tape over the heads of the tray's screws.** Two of these steel heads sit under the board, near the radio boards' pins, and could short them.

The board lies on the tray, on 2.5 mm foam tape that does not conduct electricity. A 2.5 mm wide cable tie, at least 150 mm long, goes round the tray, the board and both radio boards. It sits in the notches of the tray and the board. Bring the wires up through the tray's opening beside the plugs, with the cable's jacket ending below the tray. There are no screws over the battery.

The board needs the taller hood and the tray with the two notches, which are the ones in this repository. By our check on the computer, nothing touches. The pictures of the radio boards are simplified.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/flood_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The light on the XIAO blinks green once when the radio works, and red five times when it does not.

## Making the float

This joint will be under water, so it decides whether the sensor works on the day. Take your time.

![Section through the float mount: the float switch hangs in the guard, and its nut and all joints are in the cup above](docs/images/float_section.png)

1. **Check the switch with a meter.** It has to be closed (it beeps) while the float hangs down, and open while you lift it. If it is the other way round, take off the ring at the end of the stem, turn the float over, and put the ring back.
2. Put a little silicone under the switch's flange, push the thread up through the hole in the cup, and tighten the nut from above. Hand-tight and a quarter turn is enough for plastic.
3. Tie the cable to the plate with the lower pair of slots. Pull on it: nothing in the cup may move.
4. Solder the two resistors and the wires as in the diagram, and cover each joint with heat-shrink tube. Nothing may touch.
5. **Measure at the far end of the cable:** about 2.2 kΩ with the float down, and about 12.2 kΩ with it lifted.
6. Roughen the inside of the cup and the cable's jacket with sandpaper and wipe them clean, so that the epoxy sticks. Seal any gap round the nut with silicone.
7. Stand the mount upright, and fill the cup with epoxy until all joints and 15 mm of the cable's jacket are under it. A thick layer can get hot while it sets, so pour it in two or three rounds, and follow the epoxy's instructions on gloves and fresh air.
8. When it is hard, measure again. Screw on the guard with two M2.5 × 10 mm screws from below, and see that the float moves freely.
9. **Leave the float and cup in a bucket of water for a day,** and measure once more. The two values must not have changed.

Do step 9 before you trust it. Water that creeps into the joint lowers the resistance, and could then make high water look like low water. By our calculation this starts when the water conducts better than about 10 kΩ.

## Putting the case together

First load the firmware and try everything on the table.

![Inside of the case: the tray with the radio, over the battery, on the bracket](docs/images/inside.png)

1. Screw the case base to its bracket from below, with four M2.5 × 14 mm pan head screws. Their heads sink into the shelf. A long side of the case faces the wall. Bring the float's cable up through the bracket and the base.
2. Strap both boards to the tray, or put the [circuit board](#circuit-board) on it, and **finish all soldering before the battery goes into the case.** If you have to change the battery's plug, cut and solder one wire at a time, so that the two never touch.
3. Tape the battery to the base with the heat switch touching it, then screw the tray over them with three **M2.5 × 14 mm** screws. Shorter ones barely grip, and the boards could then shift onto the battery.
4. Put a cable tie round the float's cable inside the case, so that it cannot be pulled out.
5. Stick the antenna flat inside the hood, on the long wall that will be away from the wall of the house.
6. Screw the sunshade to the hood through the spacers with the four M2.5 × 12 mm screws and nuts, and lead the panel's wires down through the sleeve. Bond in the panel, and seal its edge, the sleeve and the screws with silicone.
7. **Check the battery's plus and minus with a meter before you plug it in.** JST plugs are sold with either wire order, so do not go by the colors or the plug's shape. Plus has to meet the wire to BAT+.
8. Plug in the battery and close the hood with four M2.5 × 10 mm screws. Seal the cable's hole from below.

## Fitting it

1. **Do it on a dry day,** and look for hidden cables and pipes before you drill.
2. **Find the height at which it warns.** Hold the float mount in a bucket, add water slowly, and mark on the guard where the water stands when the receiver's page says that the water is rising. Expect a line about 2 cm below the cup. This is your warning line, because floats differ.
3. **Choose the warning height.** Low enough to leave you time, and high enough that a normal heavy shower does not reach it. The guard has to end at least 1 cm above the ground, so the lowest height is about 4 cm. A place where water stands still is better than one where it rushes past.
4. **Fix the float mount** upright with the guard below, to a wall or a firm post. Use four 5 mm screws. **Do not hang it or the case on steel bands:** in our simulation both were too weak that way. Keep it out of the way of feet and wheels.
5. **Fix the case** with four 5 mm screws, well above the highest water that you can imagine, where the panel gets sun for some hours a day. The case sheds rain but is not made to go under water. For a basement, put the case outside or at a window and lead the cable down.
6. Tie the cable to the wall, and let it hang in a loop below the case, so that rain drips off the loop.
7. Lift the float with a finger from below for 15 seconds. The receiver's page should say that the water is rising. Let go, and it should say that it has gone after about five minutes. **Do this test on every unit.** If the page says that the sensor needs checking, look at the cable, the resistors and, in a hand-wired unit, the cut D0 pin.

**Every month, and before the monsoon:** lift the float as in step 7, and rinse out mud, leaves and insects. Two screws take the guard off. A float that is stuck in dirt cannot warn you, and the sensor cannot notice that by itself.

## Setting it up

Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there. Open the card's settings to give it a name.

It reports at once when something changes, every ten minutes while the water is high, and otherwise every hour to show that it still works:

| Name | Meaning |
|---|---|
| `water_high` | whether the water has reached the float. The receiver warns when this says yes |
| `sensor_fault` | whether the float's cable is cut or shorted. The receiver warns here too |
| `count` | how often the water rose since the sensor was started |
| `battery_mv`, `charging`, `battery_low` | its battery |

If the cable breaks while the water is high, `water_high` stays yes, because nothing says that the water has gone.

There is one setting, `period_s`: the time between reports while nothing happens, 3600 seconds at first. Change it on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the sensor again. A setting sent by radio arrives with the sensor's next report.

**For two heights,** such as "look out" and "move the car now", build two sensors.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"period_minutes": 30}`. `{"link": "receiver"}` goes back to the home receiver.

LoRaWAN allows only a little sending each hour. The first warning normally still goes out at once, but the repeats while the water stays come less often. For a place that floods often, the home receiver is the better choice.

## Battery

**Expected life without any sun: about nine months.** This is a calculation and not a measurement, from about 400 usable mAh:

| Use | mAh a day |
|---|---|
| The cell's own loss | 0.5 |
| Sleeping, and looking at the float every two seconds | 0.6 |
| 24 hourly reports | 0.25 |
| **Together** | **about 1.4** |

These figures are for a unit on the [circuit board](#circuit-board), or wired by hand with the [D0 pin cut](#first-cut-the-d0-pin). By hand without the cut, about 6 mAh a day more is used, and the battery would last less than two months.

Each day of high water adds about 1.5 mAh for the repeated reports. Sums like these tend to be hopeful, and heat and a weak radio link shorten the life. The panel gives up to 60 mA, so an hour of good sun should be far more than a day's use. Below 3.55 V the receiver says that the battery is low.

Solar charging stops while the battery is above 40 °C, which on a hot day can mean that it charges only in the morning and evening. To charge by hand, take the hood off and use the XIAO's USB-C socket, indoors. The heat switch does not act on USB charging.

> [!WARNING]
> - Do not use a swollen, dented, wet or unprotected cell.
> - In full summer sun, measure the temperature inside the case before you leave it there for good. Lithium cells usually must not get hotter than 60 °C.

## Limits

- **One height, one place.** It says that the water has reached the float. It does not know how deep the water is, how fast it rises, or what happens elsewhere.
- **A stuck float looks like dry ground.** Mud, plastic bags, insects or a jammed magnet can hold it down. Only the monthly test shows that.
- **No receiver, no message.** Storms bring power cuts. If the receiver, its power or your internet is off, no warning reaches you, though the sensor keeps trying. The receiver shows a warning on its display and web page. For a message on your phone, set one up in Boodskap or on your LoRaWAN network. Put the receiver and the Wi-Fi router on a small battery backup, and high up.
- **Silence is not good news.** If the hourly reports stop, look at the sensor.
- **Water blocks the radio.** If the case itself goes under, it falls silent.
- **Strength is only a calculation.** We simulated both wall parts in ASA at 60 °C, each on four screws in a flat wall, with short pushes of 100 N (about 10 kg). These are the estimated factors, and we aimed for at least 2:

  | Load | Case bracket | Float mount |
  |---|---|---|
  | Pushed down | 5.5 | 4.8 |
  | Pulled off the wall | 2.1 | 2.3 |
  | Pushed sideways | 3.0 | 5.4 |
  | The case's weight for ten years | 8.6 | not simulated |

  A poor print could break at about 60 N (6 kg). The guard, the screws, the wall plugs, fast water and floating timber were not checked. Do not put it where it could fall on somebody.
- **Do not use a case bracket, float mount or hood printed from files older than 25 December 2026, 23:00 India time.** The first brackets were too weak. The new hood is 3 mm taller, for the circuit board, and pulls harder on its bracket, so that has a thicker shelf now.
- **Lightning.** A long cable outdoors near a storm can destroy the electronics. The 1 kΩ resistor and the capacitor are no lightning protection. The circuit board's surge chip is only for static and distant storms, and does not change this.
- **Dirty water.** Oil, sewage, salt and cold were not tested. Wash your hands after you clean the guard. Do not use it in drinking water, or where fuel or gas can collect.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules. Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted.

## Packaging

![The open box from above, with the flood sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 320 x 300 x 140 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

**Untested so far:** the print, the wiring, the seal of the cup under water, the float in dirty water, the height at which it switches, the radio range, the battery life, rain, summer heat and storms.

**What to improve**

- One circuit board with its own certified radio module, in place of the two bought boards on a carrier.
- A sealed probe from the factory, moulded onto its cable, with a pressure or capacitive sensor that measures the depth and cannot get stuck.
- A way to test itself, such as a coil that lifts the float, so that nobody has to remember the monthly test.
- Two or three heights on one cable, and a faster report rate while the water rises.
- Tested protection against surges on the cable, and a case that survives being under water (IP67 or better).
- A receiver with its own battery and a mobile network link, and a warning when a sensor falls silent.
- A cell for high temperatures, or lithium iron phosphate, and a charger with a temperature sensor.
- A different key in each unit, set at the factory, and encryption on the home link too.
- Tests with a flood authority or a university before anybody uses it to warn the public.

**What to look at for approval** (a starting point, not legal advice, so ask a test laboratory)

| For | Look at |
|---|---|
| Radio in India | Equipment Type Approval (ETA) from the WPC wing |
| Battery in India | BIS registration, IS 16046, which follows IEC 62133 |
| Sending batteries | UN 38.3 |
| Water and dust | IEC 60529 for the IP rating |
| Surges on the cable | IEC 61000-4-5 |
| Europe | CE marking under the Radio Equipment Directive, with EN 300 220 for this kind of radio |
| Public flood warning | The national disaster and water authorities' own requirements. This design does not claim to meet any |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/flood_sensor`](firmware/flood_sensor) | The program. `float_watch.h` decides what is high water and what is a broken cable. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad project, and the files to order it in `fabrication` |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
