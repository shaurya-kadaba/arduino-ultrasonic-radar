# arduino-ultrasonic-radar
a quick beginner project i used to grasp the very basics of arduino essentials
# Arduino Ultrasonic Radar

Sweep-based distance scanner using an Arduino Uno, HC-SR04 ultrasonic sensor, SG90 servo, and parallel 16x2 LCD.

## Pinout
- **LCD:** RS=12, E=11, D4=5, D5=4, D6=3, D7=2, RW=GND, V0=10k pot wiper
- **HC-SR04:** VCC=5V, GND=GND, TRIG=9, ECHO=10
- **SG90 Servo:** GND=GND, 5V=5V, Signal=6

## Current Status
- Sweeps `15°` to `165°` using non-blocking `millis()` timing.
- Prints angle and distance to the LCD and streams CSV lines over Serial (`115200` baud).
- Prototype uses benchtop/lightweight mounting pending a dedicated bracket.

## note:
- i have not attached the ultrasonic sensor to the servo motor because of lack of materials and time investment
