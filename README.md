# Arduino Multi-Driver Obstacle Avoidance Robot

[![Platform: Arduino Uno](https://img.shields.io/badge/Platform-Arduino_Uno-00979D?style=flat-square&logo=arduino&logoColor=white)](https://github.com/ALWINTR/Arduino-Obstacle-Avoidance-Rover)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](LICENSE)

Ultrasonic radar scanning rover built on **Arduino Uno** combining a panning **SG90 servo** (`D10`, sweeping `20°–160°`) and **HC-SR04** sensor (`A0`/`A1`) with firmware variants for **L293D discrete drivers**, **Adafruit L293D Motor Shield**, and **L298N H-bridge modules**.

## Included Firmware Variants

- `obstacle_avoidance_robot.ino` — Discrete L293D driver with calibrated `25 cm` trigger threshold
- `obstacle_avoidance_l293d_shield.ino` — AFMotor shield variant for 2WD/4WD chassis
- `obstacle_avoidance_l298n/obstacle_avoidance_l298n.ino` — High-current L298N H-bridge differential drive
