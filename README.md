# PaceBot

Robot pacer that replaced high-end expenseive LED track pacing systems for less money.

## Why I want to build PaceBot

I first ran with pacing lights at an indoor meet and thought they were awesome. I wondered if my school could get them, but they cost too much. Then I thought about the cars that drive ahead of marathon runners and cyclists. Could I do something similar with an RC car at practice?

On a 400 m repeat, I’d want it to tell me when to go and give me someone to race, even when I’m working out alone. I could keep my eyes on the lights and focus on running the 400 instead of looking down at my watch. On a tempo run, I’d want it to keep me on pace for miles.


[Assembly STEP](CAD/1.4-PaceBot.step) · [FreeCAD assembly](CAD/PaceBot-Assembly.FCStd) · [Original FreeCAD mounts](CAD/Original-Mounts.FCStd) · [Build journal](JOURNAL.md)

## Hardware Help
[Car schematic](Hardware/Schematic.pdf)

Doubt I will use the custom Boards, but I might.

## Wiring Mermaid chart
<img width="3868" height="555" alt="wiring" src="https://github.com/user-attachments/assets/52a83c81-eada-4e86-85dd-abb4d20e8e4b" />

## How it works

- Seven reflectance sensors locate one edge of the paint. The steering loop runs every 20 ms.
- Four magnets pass a Hall sensor once each per wheel revolution. The firmware uses the time between pulses to estimate speed and the pulse count to estimate distance.
- The controller interpolates between measured throttle settings and uses proportional and integral corrections. It budgets for acceleration once, with a maximum 2.5% increase in cruising speed. It doesn't chase every missed split.
- The ESP32 hosts an offline control page. The planned drive mode requires the radio trigger and a browser heartbeat. A neutral command doesn't guarantee an immediate physical stop.

## CAD

[View the 1.4 STEP assembly](CAD/1.4-PaceBot.step) or edit the [1.3 FreeCAD model](CAD/PaceBot-1.3.FCStd). The editable file is an earlier revision. The [electronics assembly](CAD/PaceBot-Assembly.FCStd) and [original mounts](CAD/Original-Mounts.FCStd) are also available.

| Prototype print | How it fits |
|---|---|
| [Wheel magnet carrier](CAD/WheelMagnetCarrier.stl) | Fits against the inside face of the right rear wheel. Four 5 × 2 mm discs sit 90° apart on a 12 mm radius. The ring has a 32 mm outside diameter and a 16 mm center opening. Bond the ring and magnets after checking hub and suspension clearance. |
| [Hall sensor mount](CAD/HallSensorMount.stl) | The two slotted M3 holes allow adjustment toward the magnet faces. Dry-fit the bracket, sensor and wiring before choosing a chassis attachment point. Secure the sensor in its open seat after checking all four pulses. |
| [Rear light bar](CAD/RearLightBar.stl) | Five top-loading channels on the angled bar fit the nominal 9.14 × 3.56 mm sequin outline. Wire exits sit above the channels. Two M3 clearance holes are spaced 90 mm apart. Check the board width, wire exit, and a removable top restraint before running. Check access behind the body for washers and nuts. |

*** The perfboard is modeled as a 50 × 70 mm envelope. The body is a transparent exterior reference. The battery, board and sensor positions show intended placement. The rear LED footprint comes from the [Adafruit PCB drawing](https://github.com/adafruit/Adafruit-LED-Sequin-PCB). Verify board supports, wheel clearance through suspension travel, and sensor alignment on the actual car before drilling or printing final parts.

## Bill of materials

| Part | Qty | Unit (USD) | Total (USD) |
|---|---:|---:|---:|
| [LaTrax Rally 1/18 4WD, model 75054-5](https://www.parkflyers.com/collections/rc-toys/products/rally-1-18-scale-4wd-car) | 1 | 119.95 | 119.95 |
| [Traxxas Connector, Power tap](https://www.amazon.com/gp/product/B09J85X51D) | 1 | 9.00 | 9.00 |
| [JST-RCY Connector](https://www.amazon.com/Silicone-Connector-SIM-NAT-Connectors/dp/B07R4YBXYX) | 1 | 6.00 | 6.00 |
| Heatshrink | 1 | 0.00 | 0.00 |
| Soldering iron + materials | 1 | 0.00 | 0.00 |
| [N35 neodymium disc magnets, 5 × 2 mm](https://www.amazon.com/dp/B0GXZ5HBDC) | 1 | 6.99 | 6.99 |
| [ESP32-WROOM-32U ESP32 DevKitC V4 Dev Board with Antenna](https://www.amazon.com/dp/B0FPF2SHBD) | 1 | 12.99 | 12.99 |
| [Pololu QTRX-HD-07RC line sensor](https://www.pololu.com/product/4307) | 1 | 14.05 | 14.05 |
| [10 Pcs 5x7CM FR4 Double Side Prototype PCB](https://www.amazon.com/dp/B0DQBXGP88) | 1 | 6.99 | 6.99 |
| [Pololu 5 V, 1 A step-up/step-down regulator](https://www.pololu.com/product/4083) | 1 | 9.95 | 9.95 |
| [TI DRV5033AJQLPG Hall-effect wheel sensor](https://www.digikey.com/en/products/detail/texas-instruments/DRV5033AJQLPG/5031905) | 1 | 1.01 | 1.01 |
| [3-pin JST-XH-compatible cable pair](https://www.digikey.com/en/products/detail/adafruit-industries-llc/4873/13922054) | 1 | 0.95 | 0.95 |
| [.1uf Ceramic capacitor](https://www.digikey.com/en/products/detail/vishay-beyschlag-draloric-bc-components/K104K15X7RH53H5G/13279841) | 1 | 0.93 | 0.93 |
| [MOSFET driver](https://www.digikey.com/en/products/detail/adafruit-industries-llc/5648/17282414) | 1 | 3.95 | 3.95 |
| [Green LED sequins](https://www.digikey.com/en/products/detail/adafruit-industries-llc/1756/5774406) | 1 | 3.95 | 3.95 |
| [Power Toggle Switch](https://www.digikey.com/en/products/detail/e-switch/100SP1T1B1M1QEH/378819) | 1 | 3.08 | 3.08 |
| [Momentary button switch](https://www.digikey.com/en/products/detail/aratas-formerly-omron-components/B3F-1000/33150) | 1 | 0.35 | 0.35 |
| Aluminum Capacitors+Resistors | 1 | 0.00 | 0.00 |
| Shipping | 1 | 25.43 | 25.43 |
| Taxes | 1 | 14.26 | 14.26 |
| **Total** | | | **$239.83** |

