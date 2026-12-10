# 4DOF-Robot Arm

A 4DOF-Robot Arm controlled by Arduino Nano

# Introduction

This project focuses on designing and developing
a 4-DOF robotic arm capable of performing basic
pick-and-place operations.

The system uses Arduino Nano as the main controller
and PCA9685 as a PWM driver to control servo motors.

# Features

- 4-DOF robotic arm control.
- Joystick-based manual control.
- Servo motor control via PCA9685.
- Object gripping and pick-and-place operations.
- External power supply for servo motors.

# How to develop your own

Read hardware/ and circuit/ to understand how to connect components. Install files from libs/, script/ and run on Arduino IDE.
No copyright required, you can use and develop more features such as motion recording, motion interpolation,...

# License

This repo is licensed under MIT Licensed. 
See the LICENSE file for details.

# Note

The servotest.ino file is used to test for one servo. In the arm, each servo has it own speed and range of angle, so make sure your are testing the right servo, check main.ino for details.
