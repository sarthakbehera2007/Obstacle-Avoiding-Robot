# Obstacle Avoiding Robot

An autonomous mobile robot that detects obstacles using an ultrasonic distance sensor and automatically changes its movement direction to avoid collisions.

## Project Overview

The Obstacle Avoiding Robot is a beginner-friendly robotics project designed to demonstrate autonomous navigation using distance measurement, embedded programming, and DC motor control.

The robot continuously measures the distance between itself and nearby objects. When an obstacle is detected within a predefined range, it stops, evaluates the available direction, and moves away from the obstacle.

## Features

- Autonomous obstacle detection
- Real-time distance measurement
- Automatic forward and reverse movement
- Left and right turning
- Collision avoidance
- Motor speed and direction control

## Hardware Requirements

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| HC-SR04 Ultrasonic Sensor | 1 |
| L298N Motor Driver | 1 |
| DC Geared Motors | 4 |
| Robot Chassis | 1 |
| Robot Wheels | 4 |
| Battery Pack | 1 |
| Jumper Wires | As required |

## Software Requirements

- Arduino IDE
- Arduino C/C++
- Ultrasonic sensor interface
- Motor driver control

## Working Principle

1. The ultrasonic sensor sends ultrasonic pulses.
2. The sensor receives the reflected signal.
3. The controller calculates the distance to the obstacle.
4. If the path is clear, the robot moves forward.
5. If an obstacle is detected, the robot stops.
6. The robot checks an alternative direction and turns.
7. The robot resumes forward movement.

## Circuit Diagram

Add your circuit diagram here:

`circuit/circuit_diagram.png`

## Wiring Diagram

Add your wiring diagram here:

`circuit/wiring_diagram.png`

## Source Code

Main Arduino program:

`code/arduino/obstacle_avoiding_robot.ino`

## Project Demonstration

Add project photographs inside the `images/` directory.

Add your demonstration video link inside:

`videos/demo.md`

## Applications

- Autonomous mobile robotics
- Basic navigation systems
- Educational robotics
- Obstacle detection systems
- Robotics competitions

## Future Improvements

- PID-based movement control
- Servo-mounted ultrasonic sensor scanning
- Bluetooth manual control
- ESP32 wireless monitoring
- AI-based object detection
- Autonomous mapping and navigation

## Author

**Sarthak Kumar Behera**

GitHub: [@sarthakbehera2007](https://github.com/sarthakbehera2007)

Project Category: IoT & Robotics
