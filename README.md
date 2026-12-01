# Obstacle Avoiding Robot
### 4WD | Arduino Uno | Dual BTS7960 | HC-SR04

An autonomous 4-wheel-drive robot that detects obstacles using an ultrasonic sensor and automatically changes direction to avoid collisions.

## 1. Project Overview

This robot uses an HC-SR04 ultrasonic sensor to measure the distance between the robot and nearby objects. The Arduino Uno processes the distance and controls two BTS7960 motor drivers to operate four DC motors.

**Working logic:**
- Moves forward when the path is clear.
- Stops when an obstacle is detected within 25 cm.
- Reverses briefly.
- Turns right to avoid the obstacle.
- Continues moving and scanning.

## 2. Components Required

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| BTS7960 Motor Driver | 2 |
| HC-SR04 Ultrasonic Sensor | 1 |
| DC Geared Motors | 4 |
| 4WD Robot Chassis | 1 |
| Robot Wheels | 4 |
| Battery (according to motor rating) | 1 |
| Jumper Wires | As required |
| Power Switch | 1 |

## 3. Circuit Connections

### A. HC-SR04 to Arduino Uno

| HC-SR04 Pin | Arduino Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | D2 |
| ECHO | D3 |

### B. Left BTS7960 to Arduino Uno

| BTS7960 Pin | Arduino Uno |
|---|---|
| RPWM | D5 |
| LPWM | D6 |
| R_EN | D7 |
| L_EN | D8 |
| VCC | 5V |
| GND | GND |

### C. Right BTS7960 to Arduino Uno

| BTS7960 Pin | Arduino Uno |
|---|---|
| RPWM | D9 |
| LPWM | D10 |
| R_EN | D11 |
| L_EN | D12 |
| VCC | 5V |
| GND | GND |

### D. Motor Connections

| Motor Driver | Motor Connection |
|---|---|
| Left BTS7960 M+ / M- | Two left-side motors in parallel |
| Right BTS7960 M+ / M- | Two right-side motors in parallel |

Connect each driver's two motor output terminals to its corresponding pair of motors. If the motors are mounted in opposite orientations, check their rotation and reverse individual motor polarity where necessary.

### E. Power Supply Connections

| Connection | Destination |
|---|---|
| Battery Positive (+) | Both BTS7960 B+ terminals |
| Battery Negative (-) | Both BTS7960 B- terminals |
| Arduino GND | Common GND |
| Both Driver Logic VCC | Regulated 5V |
| Both Driver Logic GND | Common GND |

**Important:** All grounds must be connected together. Do not connect the motor battery directly to Arduino 5V. Use a suitable regulated 5V supply for the Arduino and driver logic.

## 4. Connection Tree Structure

```text
                  BATTERY
                     |
          +----------+----------+
          |                     |
      BTS7960 LEFT          BTS7960 RIGHT
          |                     |
      +---+---+             +---+---+
      |       |             |       |
    Motor   Motor         Motor   Motor
    Front   Rear          Front   Rear
    Left    Left          Right   Right


                 ARDUINO UNO
                      |
          +-----------+-----------+
          |                       |
       HC-SR04              BTS7960 Drivers
          |                       |
       TRIG D2              Left: D5-D8
       ECHO D3              Right: D9-D12
       VCC 5V
       GND GND
```

## 5. Arduino Code

File location:

`code/arduino/obstacle_avoiding_robot.ino`

The program uses:
- `pulseIn()` to measure ultrasonic echo time.
- Distance calculation to detect obstacles.
- `analogWrite()` for motor speed control.
- BTS7960 RPWM/LPWM signals for forward and reverse motion.

Default settings:
- Obstacle threshold: 25 cm
- Forward speed: 170/255
- Reverse duration: 500 ms
- Turning duration: 650 ms

## 6. Working Principle

1. The HC-SR04 sends an ultrasonic pulse.
2. The echo time is converted into distance.
3. If the distance is greater than 25 cm, the robot moves forward.
4. If an obstacle is within 25 cm, the robot stops.
5. Both motor groups reverse.
6. The robot turns right and checks the path again.

## 7. Safety and Testing

- Test with wheels lifted before placing the robot on the ground.
- Verify motor direction before running the complete program.
- Check the combined stall current of the two motors connected to each BTS7960.
- Select a battery and driver with suitable voltage and current ratings.
- Use a fuse and secure all power connections.
- Avoid powering the motors from the Arduino 5V pin.

## 8. Repository Structure

```text
Obstacle-Avoiding-Robot/
│
├── README.md
│
├── code/
│   └── arduino/
│       └── obstacle_avoiding_robot.ino
│
├── circuit/
│   ├── circuit_diagram.png
│   ├── wiring_diagram.png
│   └── pin_connections.md
│
├── components/
│   └── components_list.md
│
├── images/
│   ├── robot_front.jpg
│   ├── robot_side.jpg
│   └── robot_completed.jpg
│
├── docs/
│   ├── working_principle.md
│   ├── assembly_guide.md
│   └── testing_results.md
│
└── videos/
    └── demo.md
```

## 9. Future Improvements

- Servo-mounted ultrasonic sensor for left/right scanning.
- Bluetooth manual control.
- ESP32-based wireless monitoring.
- Multiple ultrasonic sensors for improved detection.
- PID-based motor speed control.

## 10. Author

**Sarthak Kumar Behera**

GitHub: [@sarthakbehera2007](https://github.com/sarthakbehera2007)

---

⭐ If you find this project useful, consider giving the repository a star!
