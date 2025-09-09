# 🚗 Smart Parking System Website

A web-based **IoT smart parking system** built with **ESP8266** and **ultrasonic sensors** to monitor and display real-time parking slot availability.  
The project provides a **responsive website interface** that shows **occupied/free slots**, **live timers**, and **parking history**.

---

## 📌 Features
- 🟢 **Real-time monitoring** of parking slots using ultrasonic sensors.  
- 📊 **Live dashboard** with total slots, occupied slots, and free slots.  
- ⏱️ **Timer** showing how long a vehicle has been parked.  
- 📜 **Parking history log** with time-in, time-out, parked duration, and slot details.  
- 📱 **Responsive UI** (works on desktop & mobile).  
- 🌐 **Hosted on ESP8266 Web Server** (no external server required).  

---

## 🛠️ Tech Stack
- **Hardware**:  
  - ESP8266 (NodeMCU)  
  - 2x Ultrasonic Sensors (HC-SR04 or equivalent)  

- **Software**:  
  - Arduino IDE (for ESP8266 code)  
  - ESP8266WiFi & ESP8266WebServer libraries  
  - HTML, CSS, JavaScript for frontend  

---

## ⚙️ How It Works
1. Each **ultrasonic sensor** measures distance to detect whether a car is present.  
2. ESP8266 processes the sensor data and updates slot status (`Empty` or `Occupied`).  
3. A **local web server** (ESP8266) hosts the website accessible via the ESP’s IP address.  
4. The website displays:  
   - Parking layout (slots with car images).  
   - Parking history table (auto-updated).  
   - Current date & time.  

---

## 📂 Project Structure
