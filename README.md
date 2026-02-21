#  ESP8266 Heart Rate Monitoring System

Hi!  

This project is a simple **IoT-based heart rate monitoring system** built using an **ESP8266 (NodeMCU)** and a pulse sensor.  
It reads heartbeats in real time, calculates BPM (Beats Per Minute), and displays the result through a web page hosted directly on the ESP8266.

It’s a great beginner-friendly project if you’re learning about:
- IoT
- Embedded systems
- ESP8266
- Web servers on microcontrollers

---

##  Hardware Used

- ESP8266 (NodeMCU or Wemos D1 Mini)
- Pulse Sensor (Analog output)
- LED (for heartbeat indication)
- WiFi connection

---

##  How It Works

1. The pulse sensor sends analog signals to the ESP8266.
2. The ESP8266 reads the signal every 10 milliseconds.
3. When the signal crosses a defined threshold, it counts one heartbeat.
4. Every 10 seconds, BPM is calculated:
   
