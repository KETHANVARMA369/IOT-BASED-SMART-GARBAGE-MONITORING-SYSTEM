#  IoT Smart Waste Management System

##  Overview
This project is an IoT-based smart waste management system that automates waste segregation and monitors bin status using sensors. It improves efficiency in waste collection and promotes smart city initiatives.

##  Features
- Automatic waste segregation (Wet/Dry)
- Ultrasonic sensors for bin level detection
- Gas detection using MQ135 sensor
- IR sensor for waste detection
- Servo motor for bin control
- LCD display for real-time monitoring
- GSM module for SMS alerts when bins are full
- Manual override using push buttons

##  Technologies Used
- Arduino (Embedded C)
- IoT Sensors-
- gas sensor
- ir sensor
- ultrasonic sensor
- pcb
- lcd
- rain moisture sensor
- GSM Communication
- Embedded Systems

##  Hardware Components
- Arduino Uno
- Ultrasonic Sensors (HC-SR04)
- IR Sensor
- Rain Sensor (Wet detection)
- MQ135 Gas Sensor
- Servo Motor
- LCD Display (16x2 I2C)
- GSM Module
- Push Buttons

##  Working Principle
1. IR sensor detects waste.
2. Rain sensor identifies wet/dry waste.
3. Servo directs waste to appropriate bin.
4. Ultrasonic sensors monitor bin level.
5. GSM sends SMS alert when bin is full.
6. LCD displays real-time data.

##  Output
- LCD shows:
  - Waste detected
  - Wet/Dry status
  - Gas detection
  - Bin status (FULL/SPACE)

##  SMS Alerts
When bins are full, alerts are sent via GSM:
- "Wet bin is FULL. Collection required!"

##  Future Improvements
- Mobile App Integration
- Cloud Data Monitoring
- AI-based waste classification
- GPS tracking for waste collection

## 👨‍💻 Author
- AB KETHAN VARMA - 23BDS0262

- "Dry bin is FULL. Collection required!"

---

## 📂 Project Structure
