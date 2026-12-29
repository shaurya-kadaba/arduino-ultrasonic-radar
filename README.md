# Arduino Ultrasonic Radar

Sweep-based distance scanner built with an Arduino Uno, HC-SR04 ultrasonic sensor, SG90 servo motor, and parallel 16x2 LCD. Streams live `(angle, distance)` telemetry over Serial while displaying real-time readings on the LCD.

## Hardware & Pinout
- **16x2 LCD (4-bit parallel):** `RS = 12`, `E = 11`, `D4 = 5`, `D5 = 4`, `D6 = 3`, `D7 = 2`, `RW = GND`, `V0 = 10k pot wiper`
- **HC-SR04 Ultrasonic Sensor:** `VCC = 5V`, `GND = GND`, `TRIG = 9`, `ECHO = 10`
- **SG90 Servo Motor:** `5V = 5V`, `GND = GND`, `Signal = 6`

## Features
- **Servo Sweep:** Scans `15°` to `165°` in `5°` steps using `millis()`-based scheduling (`150 ms` base interval).
- **Signal Filtering:** Uses a **3-sample median filter** (`medianOfThree`) with a `20 ms` pause between pings to reject single-frame ultrasonic spikes and echo crosstalk.
- **Dual Output:** Displays live angle and distance (or `OUT` on timeout) on the 16x2 LCD while streaming CSV lines (`angle,distance`) over Serial at `115200` baud.

## Known Limitations & Engineering Notes
- **Sampling Overhead:** The two `delay(20)` inter-ping pauses add `~40 ms` of blocking time per sweep step.
- **Timeout Handling:** If two out of three pings time out (`25 ms` limit), `-1` (`OUT`) will win the median.
- **Power & Mounting:** Powered directly over USB with a lightweight benchtop mount; high servo loads can cause brief voltage sag on the 5V rail.
