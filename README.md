# FreeRTOS-Based IoT Monitoring & Control System using MQTT, I²C & WhatsApp Alerts

---

## 📖 Project Overview

This project is a **real-time IoT monitoring and control system** built on the **ESP32**, leveraging:

- **Dual-core FreeRTOS tasks** for concurrency  
- **MQTT** for remote communication  
- **I²C LCD** for real-time display  
- **NeoPixel RGB LEDs and Servo motor** for actuator control  
- **WhatsApp notifications via Twilio API**  
- **Node-RED dashboards** for cloud monitoring and remote control  

The system monitors temperature and humidity, updates the display, controls actuators, and sends notifications when thresholds are exceeded.

---
## 🛠 Project Photos

<img width="3285" height="1314" alt="Latest" src="https://github.com/user-attachments/assets/3b75f990-fd94-4683-a193-d1daca76f6ce" />



## 🛠 Features

- Temperature & humidity sensing (DHT22)  
- Real-time LCD display (I²C)  
- Servo motor and NeoPixel LED control  
- MQTT-based remote control and data publishing  
- WhatsApp alerts via Twilio  
- Node-RED integration for dashboards and control  
- Dual-core execution for concurrent tasks  

---

## 🔧 Dependencies

- **DHT sensor library**  
- **ESP32Servo**  
- **FastLED**  
- **LiquidCrystal_I2C**  
- **PubSubClient**  
- **WiFi & WiFiClientSecure**  
- **HTTPClient**  

> PlatformIO will automatically install the required libraries when building.

---

💻 Build & Development Using PlatformIO


1️⃣ Install VS Code & PlatformIO

Download VS Code: https://code.visualstudio.com/

Open VS Code → Extensions → Search for PlatformIO IDE → Install

2️⃣ Clone Repository
git clone <YOUR_REPO_URL>
cd <YOUR_PROJECT_FOLDER>

3️⃣ Open Project in VS Code

Open VS Code → File → Open Folder → Select the project folder

PlatformIO will detect platformio.ini automatically

4️⃣ Install Wokwi Extension for VS Code

Go to Extensions → Search for Wokwi Arduino / ESP32 Simulator → Install

🖥 Wokwi ESP32 Simulation


1️⃣ Setup Virtual Components

Add the following in the Wokwi simulation:

DHT22 sensor → Pin 25

I²C LCD (20x4) → SDA/SCL pins

Servo Motor → Pin 2

NeoPixel LEDs → Pin 27, 16 LEDs

LED → Pin 26 (optional visual indicator)

2️⃣ Configure WiFi & Twilio

Edit inc.hpp:

#define SSID "YOUR_WIFI_SSID"
#define PASSWORD "YOUR_WIFI_PASSWORD"

#define TWILIO_SID "YOUR_TWILIO_SID"
#define TWILIO_AUTH_TOKEN "YOUR_TWILIO_AUTH_TOKEN"
#define TWILIO_FROM "whatsapp:+14155238886"
#define TWILIO_TO "whatsapp:+YOUR_NUMBER"


⚠️ Wokwi simulation cannot send real WhatsApp messages; this is for logic testing only.

3️⃣ Build & Run

Click PlatformIO: Build → Compiles the code

Click PlatformIO: Upload → Upload to ESP32 hardware or run in Wokwi

Core 0: Sensor readings, LCD update, MQTT publish, WhatsApp alert

Core 1: MQTT client, actuator control

🌐 Node-RED Integration

Node-RED allows cloud visualization and actuator control via MQTT.

1️⃣ Install Node-RED
npm install -g --unsafe-perm node-red

2️⃣ Start Node-RED
node-red


Open: http://localhost:1880

3️⃣ Configure MQTT Broker

Use Mosquitto broker or a public broker: test.mosquitto.org

Subscribe/publish to topics:

TemperatureHumidity

Lights

Servo_Motor

Neopixel

4️⃣ Create Dashboard

Add UI nodes:

Temperature & humidity charts

Switch for lights

Slider for servo position

Color picker for NeoPixel LEDs

5️⃣ Test Communication

Wokwi simulation or hardware sends MQTT messages to Node-RED

Node-RED can control actuators remotely

🏁 Step-by-Step Workflow Summary

Install VS Code + PlatformIO + Wokwi extension

Clone project repository

Open project in VS Code

Configure virtual components in Wokwi

Set WiFi and Twilio credentials

Build & upload the code

Run Node-RED dashboard and configure MQTT nodes

Observe LCD, NeoPixel, Servo, and MQTT updates

Test alerts and Node-RED actuator control
