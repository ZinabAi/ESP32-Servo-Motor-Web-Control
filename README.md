# ESP32 Servo Motor Web Control

## Project Description

This project demonstrates how to control a Servo Motor using an ESP32 through a simple web page.

The ESP32 works as a WiFi Access Point and provides a web page with two buttons:

- **Open**: Moves the servo to the open position, turns the green LED ON, and turns the red LED OFF.
- **Close**: Moves the servo to the closed position, turns the red LED ON, and turns the green LED OFF.

The project was designed and simulated using Wokwi.

---

## Components

- ESP32 DevKit V1
- Servo Motor
- Green LED
- Red LED
- 2 × 220Ω Resistors
- Wokwi Simulator

---

## Circuit Connections

| Component | ESP32 Pin |
|---|---|
| Servo Signal | GPIO 18 |
| Servo VCC | VIN |
| Servo GND | GND |
| Green LED | GPIO 26 |
| Red LED | GPIO 27 |

### Green LED

```text
GPIO 26 → 220Ω Resistor → Green LED → GND
