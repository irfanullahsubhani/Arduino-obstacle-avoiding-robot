# Arduino Obstacle Avoiding Robot Car

An Arduino-based obstacle-avoiding robot car. The HC-SR04 ultrasonic sensor measures the distance in front of the car. When an object is detected at **15 cm or less**, the car stops, reverses, and turns right. If the path is clear, it moves forward.

## Features

- Obstacle detection using an HC-SR04 ultrasonic sensor
- Two-channel L298N motor driver control
- Four-motor robot chassis (left and right motor sides)
- Automatic forward, reverse, right-turn, and stop actions
- Adjustable motor speed values in the Arduino sketch
- Serial Monitor distance and movement messages at 9600 baud

## Components

- Arduino Uno (or a compatible board with the same pin mapping)
- L298N dual H-bridge motor driver
- HC-SR04 ultrasonic distance sensor
- Four DC geared motors and robot chassis
- Motor battery / suitable motor power supply
- Jumper wires
- Common ground between Arduino and motor driver

## Pin connections

| Module / signal | Arduino pin |
|---|---:|
| HC-SR04 TRIG | 9 |
| HC-SR04 ECHO | 10 |
| L298N ENA | 6 |
| L298N ENB | 11 |
| L298N IN1 | 2 |
| L298N IN2 | 3 |
| L298N IN3 | 4 |
| L298N IN4 | 5 |

Connect the sensor VCC to the supply specified for your HC-SR04 module and connect all grounds together. Connect the motors to the L298N motor output terminals.

## How it works

1. The ultrasonic sensor sends a trigger pulse and measures the echo time.
2. The sketch converts the echo duration into an approximate distance in centimetres.
3. If no echo is received before the timeout, the sketch returns `400` cm.
4. If the measured distance is **15 cm or less**, the robot:
   - Stops for 300 ms.
   - Moves backward for 600 ms.
   - Stops for 300 ms.
   - Turns right for 700 ms.
   - Stops for 200 ms.
5. If the distance is greater than 15 cm, the robot moves forward.

## Adjusting speed and obstacle distance

In `arduino-obstacle-avoiding-robot.ino`:

```cpp
int speedA = 75;
int speedB = 75;
```

The sketch uses PWM values from 0 to 255. Change these values to tune the motor speed for your chassis.

The obstacle threshold is currently:

```cpp
if (dist <= 15)
```

Change `15` if you want a different detection distance.

## Upload instructions

1. Install Arduino IDE.
2. Connect the Arduino board to your computer using USB.
3. Open `arduino-obstacle-avoiding-robot.ino`.
4. Select the correct board and COM port in Arduino IDE.
5. Upload the sketch.
6. Open Serial Monitor at **9600 baud** to view distance and movement messages.

## Safety and testing notes

- Test with the wheels lifted off the ground first, then test on a clear floor at low speed.
- Use a suitable motor supply for the motors; do not power DC motors directly from Arduino GPIO pins.
- Ensure the motor driver, Arduino, and sensor share a common ground.
- Check the L298N ENA/ENB jumper arrangement. If using PWM speed control on pins 6 and 11, remove the corresponding enable jumpers as required by your module.
- The code uses timed reverse and right-turn movements; actual turning direction and angle depend on motor wiring, battery level, wheel traction, and chassis.
- Confirm the voltage level of the HC-SR04 ECHO output is safe for your Arduino board. For a 3.3V board, use a voltage divider.

## Repository contents

```text
arduino-obstacle-avoiding-robot/
├── arduino-obstacle-avoiding-robot.ino
├── README.md
├── WIRING.md
└── .gitignore
```

## Future improvements

- Add left/right distance scanning with a servo
- Add adjustable obstacle threshold
- Add Bluetooth or Wi-Fi manual control
- Add a more precise turning algorithm using encoders
