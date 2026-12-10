# Wiring Guide

## HC-SR04 ultrasonic sensor

| HC-SR04 pin | Arduino |
|---|---|
| VCC | 5V (for a typical HC-SR04 module) |
| GND | GND |
| TRIG | D9 |
| ECHO | D10 |

## L298N motor driver

| L298N pin | Arduino |
|---|---|
| ENA | D6 (PWM) |
| ENB | D11 (PWM) |
| IN1 | D2 |
| IN2 | D3 |
| IN3 | D4 |
| IN4 | D5 |

Connect the left-side motors to one motor output channel and right-side motors to the other channel, following your chassis wiring. The exact motor terminal pairing depends on the motors' orientation.

## Power and setup notes

- Power the motors from a suitable external motor battery connected to the L298N motor supply input.
- Connect Arduino GND, L298N GND, and sensor GND together.
- Do not power the motors from Arduino GPIO pins.
- For PWM speed control through D6 and D11, check the L298N module's ENA/ENB jumpers; remove the relevant jumper caps if your module requires it.
- If using a 3.3V microcontroller instead of a 5V Arduino Uno, level-shift the HC-SR04 ECHO signal before connecting it to the GPIO.
