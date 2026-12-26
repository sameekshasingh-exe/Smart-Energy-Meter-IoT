# Smart-Energy-Meter-IoT
ESP32-based smart energy meter with simulated current imbalance detection and IoT monitoring.

Smart Energy Meter with Electricity Theft Alert

## Project Overview
An ESP32-based IoT smart energy meter prototype developed using Wokwi simulation and ThingSpeak cloud monitoring.

The system simulates supply and load current readings, calculates power and energy consumption, and identifies abnormal current differences.

<img width="1576" height="1564" alt="image" src="https://github.com/user-attachments/assets/427e3279-17d7-4cf2-932a-74f23b3f08cc" />

flowchart TD
    A["Supply Potentiometer<br/>GPIO 34"] --> ESP["ESP32"]
    B["Load Potentiometer<br/>GPIO 35"] --> ESP

    ESP --> C["Read simulated currents"]
    C --> D["Calculate current difference"]
    C --> E["Calculate power and energy"]

    D --> F{"Difference > 0.5 A?"}
    F -->|Yes| G["Alert = 1"]
    F -->|No| H["Normal = 0"]

    G --> LCD["16x2 I2C LCD<br/>SDA 21, SCL 22"]
    H --> LCD
    E --> LCD

    ESP --> WIFI["Wi-Fi"]
    WIFI --> TS["ThingSpeak Cloud<br/>Upload every 20 seconds"]

    TS --> DATA["Fields 1–6<br/>Supply, Load, Power,<br/>Energy, Difference, Alert"]



## Features
- ESP32-based monitoring
- Simulated current sensing using potentiometers
- Supply and load current comparison
- Abnormal current difference alert
- LCD 16x2 display
- Power calculation
- Energy consumption calculation (Wh and kWh)
- ThingSpeak cloud dashboard
- Wi-Fi connectivity

## Components
- ESP32
- 2 Potentiometers
- LCD 1602 I2C
- Wokwi Simulator
- ThingSpeak IoT Platform

## Pin Connections

| Component | ESP32 |
|---|---|
| Supply potentiometer | GPIO 34 |
| Load potentiometer | GPIO 35 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |
| LCD VCC | 5V |
| LCD GND | GND |

## Technologies
- Embedded C++
- ESP32
- Arduino Framework
- Wokwi
- ThingSpeak
- Wi-Fi
- I2C

## Working Principle
1. Two potentiometers simulate supply and load current.
2. ESP32 reads both analog inputs.
3. The system calculates the current difference.
4. An alert is generated when the difference exceeds 0.5 A.
5. Power and accumulated energy are calculated.
6. Readings are displayed on the LCD.
7. Data is uploaded to ThingSpeak every 20 seconds.

## Limitations
This is currently a simulation prototype. Current measurements are
simulated, and the alert indicates an abnormal current imbalance,
not confirmed electricity theft.

## Future Improvements
- Real isolated current sensors
- Accurate voltage measurement
- Improved theft detection
- PCB design
- Mobile monitoring dashboard

## Simulation Results

### 1. Normal Operation
![Normal Operation](images/01-normal-operation.webp)

### 2. Alert Triggered
![Alert Triggered](images/02-alert-triggered.webp)

### 3. ThingSpeak IoT Dashboard
![ThingSpeak Dashboard](images/03-thingspeak-dashboard.webp)
