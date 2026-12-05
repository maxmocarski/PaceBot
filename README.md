# PaceBot
Robot pacer that mimics LED track pacing systems for less money
# PaceBot

Robot pacer that mimics LED track pacing systems for less money.

## Why I want to build PaceBot

I first ran with pacing lights at an indoor meet and thought they were awesome. I wondered if my school could get them, but they cost too much. Then I thought about the cars that drive ahead of marathon runners and cyclists. Could I do something similar with an RC car at practice?

On a 400 m repeat, I’d want it to tell me when to go and give me someone to race, even when I’m working out alone. I could keep my eyes on the lights and focus on running the 400 instead of looking down at my watch. On a tempo run, I’d want it to keep me on pace for miles.

![PaceBot assembly with the electronics cover fitted and removed. The chassis and electronics are approximate placement models.](docs/images/assembly.png)

[Assembly STEP](CAD/PaceBot-Assembly.step) · [FreeCAD assembly](CAD/PaceBot-Assembly.FCStd) · [Original FreeCAD mounts](CAD/Original-Mounts.FCStd) · [Build journal](JOURNAL.md)

## Wiring

![Stock radio throttle, ESP32 steering, line sensor, voltage regulator, and rear LED connections](docs/images/wiring.png)

## Bill of materials

| Part | Qty | Unit price (USD) | Total (USD) |
|---|---:|---:|---:|
| [LaTrax Rally 1/18 4WD, model 75054-5](https://www.parkflyers.com/collections/rc-toys/products/rally-1-18-scale-4wd-car) | 1 | 119.95 | 119.95 |
| [Traxxas power tap](https://www.powerhobby.com/products/traxxas-6541x-connector-power-tap-with-cable-use-6549-for-telemetry-voltage) | 1 | 9.00 | 9.00 |
| [JST-RCY connector](https://www.amazon.com/dp/B07R4YBXYX) | 1 | 6.00 | 6.00 |
| [Pololu 5 V, 1 A step-up/step-down voltage regulator](https://www.pololu.com/product/4083) | 1 | 9.95 | 9.95 |
| [Green LED sequins, pack of five](https://www.jameco.com/z/1756-Adafruit-Industries-Adafruit-LED-Sequins-Emerald-Green-Pack-of-5_2506607.html) | 1 | 5.15 | 5.15 |
| [MOSFET driver](https://www.adafruit.com/product/5648) | 1 | 3.95 | 3.95 |
| [Half-size Perma-Proto board](https://www.adafruit.com/product/1609) | 1 | 4.50 | 4.50 |
| [Pololu QTRX-HD-07RC line sensor](https://www.pololu.com/product/4307) | 1 | 14.05 | 14.05 |
| [ESP32 ESP-WROOM-32 development board](https://www.amazon.com/dp/B0DF2YJSHN) | 1 | 8.99 | 8.99 |
| M3 screws | 1 | 0.00 | 0.00 |
| M3 nut | 1 | 0.00 | 0.00 |
| M3 standoffs | 1 | 0.00 | 0.00 |
| Heat-shrink tubing | 1 | 0.00 | 0.00 |
| Soldering iron and materials | 1 | 0.00 | 0.00 |
| Tax | 1 | 11.30 | 11.30 |
| Shipping | 1 | 30.98 | 30.98 |
| **Total** | | | **223.82** |


## Mermaid chart
<img width="3868" height="555" alt="wiring" src="https://github.com/user-attachments/assets/52a83c81-eada-4e86-85dd-abb4d20e8e4b" />
