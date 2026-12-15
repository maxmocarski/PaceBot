# PaceBot firmware

## Local preview and build

From the repository root, run `python3 tools/prepare.py`. Open `build/PaceBot.html` directly from disk to try the pace calculator with sample readings. Serving the file over HTTP switches it to live mode. The demo does not simulate vehicle motion.

For Arduino IDE, open `build/Pacer/Pacer.ino`. The script puts the sketch in a matching folder and copies the headers. Edit the sources in `Firmware/` and rerun the script to refresh both outputs. Select the matching classic ESP32 board with Arduino-ESP32 3.x and install Pololu QTRSensors 4.x.

## Monitor mode

Keep `enableDrive=false` in Hardware.h. This disables ESC output. Steering can still move, and the stock radio can still drive a directly connected ESC. Keep propulsion disconnected during bench checks.

Open Serial Monitor at 115200 baud. Join the **PaceBot** network using the printed password, then open [the local dashboard](http://192.168.4.1/). One client can connect. No internet or second ESP32 is required.

| Signal | ESP32 GPIO |
|---|---|
| QTR array, left to right facing forward | 13, 14, 25, 26, 27, 32, 33 |
| Wheel Hall input | 21 |
| Stock receiver throttle input | 34 |
| Steering output | 18 |
| ESC output, disabled by default | 19 |
| Rear light driver | 23 |
| Onboard BOOT button | 0 |

These are firmware assignments. Verify signal levels and wiring on the actual board before connecting peripherals.

## Serial checks

1. Send `v` to show readings. Rotate the wheel by hand and check for four accepted pulses per turn.
2. Send `b`, roll the unpowered car forward exactly 10 m, stop for at least half a second and send `c`. Repeat the same roll. Estimates must agree within 1%. Use `r` to cancel or reset the trip. To change the distance, send e.g. `d20` followed by a newline before starting both rolls.
3. With all seven sensors over paint, send `p`. Move them all over bare track and send `t`. Check the contrast result and move the array across a single boundary to inspect the offset.
4. With propulsion disconnected and the wheels supported, `a` toggles steering and `x` centers it. Confirm steering direction before any powered testing.

The serial presets `1`, `2` and `3` select 60, 80 and 100 seconds for diagnostic feedback only. Toggle `m` for the motion watch while expecting wheel pulses. Turn it off before calibration.

## Desktop tests

Run from the repository root with a C++17 compiler.

```sh
mkdir -p build
g++ -std=c++17 -Wall -Wextra -IFirmware tests/pacing.cpp -o build/pacing
./build/pacing
```

These assertions exercise lap parsing, Hall timing across timer wraparound, roll calibration, throttle interpolation and stop conditions. They do not validate the ESP32 build, radio failsafe, physical braking or lap accuracy.
