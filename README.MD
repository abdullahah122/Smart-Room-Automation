Smart Room Automation & Energy Awareness System

An ESP32-based smart room system that monitors environmental conditions, detects occupancy, and responds automatically to changes in the room.

Project Overview

I created this project to develop my technical skills with the ESP32 and learn more about embedded systems. I thought it would be interesting to build a system that could monitor my room's temperature and conditions, detect whether someone was inside, and automatically respond to those conditions.

The completed system monitors temperature, humidity, ambient light, and room occupancy. The information is displayed on an OLED screen, while an LED provides a visual response based on the room's conditions.

Features
Detects motion and determines room occupancy
Measures temperature and humidity
Monitors ambient light levels
Displays real-time room information on an OLED screen
Automatically responds to room occupancy and lighting conditions
Uses colour indicators to show whether the temperature is comfortable
How It Works

The ESP32 acts as the main controller of the system.

Inputs
PIR Motion Sensor — Detects motion and room occupancy
DHT11 — Measures temperature and humidity
LDR — Measures ambient light levels
Outputs
OLED Display — Displays real-time room information
RGB LED — Provides a visual indication of the room's temperature condition
Automation Logic

The system follows these rules:

Motion detected → Room is marked as occupied
No motion for 30 seconds → Room is marked as empty
Room is occupied and dark → Smart light activates
Temperature below 23°C or above 26°C → Red LED
Temperature between 23°C and 26°C → Blue LED
Room is empty or bright → Smart light turns off
Hardware Used
ESP32
PIR Motion Sensor
DHT11 Temperature and Humidity Sensor
LDR (Photoresistor)
10kΩ Resistor
OLED Display
RGB LED
Breadboard and jumper wires
Software Used
C++
Visual Studio Code
PlatformIO
Arduino Framework
Challenges and What I Learned

I started this project with limited experience using the ESP32. Throughout the project, I learned more about GPIO pins, connecting sensors and outputs, reading analog and digital inputs, and using I2C communication with an OLED display.

I also had to troubleshoot several issues involving the PIR sensor, RGB LED, LDR readings, OLED wiring, and the integration of multiple components into one system. Working through these problems helped me better understand the relationship between hardware and software and improved my troubleshooting skills.

Circuit Diagram

![Circuit Diagram](Images/Smart Room system - circuit diagram.drawio.png)

Testing and Results

The completed prototype was tested under different conditions to verify that the sensors and automation logic worked as intended.

### Final Prototype

![Final Prototype](Images/IMG_9507)

### OLED Display

![OLED Display](Images/IMG_9502)

### Red LED

![Red LED](Images/IMG_9508)

### Blue LED

![Blue LED](Images/IMG_9506)

The system successfully:

Detected room occupancy
Measured temperature and humidity
Detected changes in ambient light
Displayed real-time information on the OLED
Activated the appropriate LED response based on temperature and room conditions
Future Improvements
Add Wi-Fi connectivity and a remote dashboard
Control real appliances such as a lamp or fan
Monitor energy usage
Store sensor data for later analysis
Add more advanced automation rules
