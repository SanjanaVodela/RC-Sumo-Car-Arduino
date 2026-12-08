# ESP32 Wi-Fi Controlled RC Sumo Car

## About the Project

This project involves controlling an RC Sumo Car wirelessly using an ESP32 microcontroller and a web-based control interface.

The ESP32 creates its own Wi-Fi access point and hosts a web server. Users can connect their smartphones to the ESP32 network and control the car through a web browser.

## Components Used

- ESP32 Development Board
- L298N Motor Driver
- DC Motors
- RC Sumo Car Chassis
- Power Supply

## Technologies Used

- Arduino IDE
- Embedded C/C++
- ESP32 Wi-Fi
- WebServer Library
- HTML and CSS

## Features

- Wireless car control through Wi-Fi
- Browser-based control interface
- Forward and backward movement
- Left and right navigation
- Motor stop functionality
- PWM-based motor speed control

## How It Works

1. ESP32 creates a Wi-Fi access point.
2. Connect a smartphone to the ESP32 Wi-Fi network.
3. Open the IP address displayed in the Arduino Serial Monitor.
4. Use the browser interface to control the RC car.
5. The ESP32 processes commands and controls the motors through the L298N motor driver.

## Workshop Experience

This project was developed as part of a hands-on RC Sumo Cars workshop, providing practical exposure to robotics, embedded systems, Arduino programming and wireless motor control.

## Learning Outcomes

- Understanding ESP32 microcontrollers
- Working with motor drivers
- Implementing Wi-Fi communication
- Creating a simple web-based control interface
- Exploring embedded systems and robotics

## Note

This repository is maintained for educational and learning purposes. Workshop-provided code and contributions should be credited appropriately.
