# Dual Channel AC Current Monitor (ESP32-C3)

A compact, IoT-enabled energy monitor built on the **Seeed Studio XIAO ESP32-C3**. It measures measuring AC current on two separate channels (e.g., mains phases or appliances) and provides real-time data via a **Web Dashboard**, **Bluetooth (BLE)**, **MQTT (Home Assistant)**, and a local **OLED Display**.

![Status](https://img.shields.io/badge/Status-Active-success)
![Platform](https://img.shields.io/badge/Platform-ESP32--C3-blue)

## 🌟 Key Features
*   **Dual Channel Monitoring:** Reads two SCT-013 Split-Core Current Transformers simultaneously.
*   **Hybrid Connectivity:**
    *   **WiFi Web Dashboard:** Live gauges and configuration settings hosted directly on the device.
    *   **MQTT Integration:** Auto-Discovery for **Home Assistant**. No YAML config required!
    *   **Bluetooth Low Energy (BLE):** View readings on your phone using nRF Connect or similar apps.
*   **OLED Display:** Shows IP address, connection status, and real-time Amps.
*   **Easy Configuration:** Set WiFi credentials, MQTT broker details, and Calibration factors via the Web UI. No hardcoding required.

---

## 🛠️ Hardware Bill of Materials
*   **Microcontroller:** Seeed Studio XIAO ESP32-C3
*   **Display:** 0.96" SSD1306 OLED (I2C)
*   **Sensors:** 2x SCT-013-000V (Voltage Output Type: 100A/1V)
    *   *Note:* If using the Current Output type (100A/50mA), you need to add burden resistors.
*   **Passive Components:**
    *   4x 10kΩ Resistors (for DC Bias)
    *   2x 10µF Capacitors (AC Coupling)
*   **Connectors:** 2x 3.5mm Stereo Jacks (Female)

## 🔌 Wiring Diagram
See `SCHEMATIC.txt` for the detailed ASCII schematic.

**Quick Pinout:**
*   **CT1 Input:** GPIO 2 (A0)
*   **CT2 Input:** GPIO 3 (A1)
*   **OLED SDA:** GPIO 6 (D4)
*   **OLED SCL:** GPIO 7 (D5)

---

## 🚀 Installation & Setup

### 1. Firmware Upload
1.  Open `XIAO_ESP32C3_Dual_Current_Monitor.ino` in Arduino IDE.
2.  Install required libraries:
    *   `PubSubClient` (by Nick O'Leary)
    *   `ArduinoJson` (by Benoit Blanchon)
    *   `Adafruit SSD1306` & `Adafruit GFX`
3.  Select Board: **Seeed XIAO ESP32C3**.
4.  Upload the sketch.

### 2. First-Time Configuration
1.  Power on the device.
2.  If it cannot connect to WiFi, it will create a Hotspot named **`PowerMonitor_Setup`**.
3.  Connect to this network (Password: `admin1234`).
4.  Open a browser to **`http://192.168.4.1`**.
5.  Enter your **Home WiFi SSID & Password**.
6.  (Optional) Enter your **MQTT Broker** details.
7.  Click **Save & Reboot**.

### 3. Home Assistant Integration
If MQTT is configured, the device sends Auto-Discovery messages.
*   Go to **Settings -> Devices & Services -> MQTT**.
*   You should see a new device **"Dual Current Monitor"** with two entities: `Current CH1` and `Current CH2`.

### 4. Calibration
1.  Use a Clamp Meter (multimeter) to measure the actual current of a load.
2.  Compare it with the Web Dashboard reading.
3.  Go to the dashboard configuration section.
4.  Adjust the **Multiplier** values until the readings match.

---

## 📱 Bluetooth (BLE)
*   Service Name: `PowerMonitor`
*   Characteristics:
    *   `UUID...26a8`: Channel 1 (Notify)
    *   `UUID...233e`: Channel 2 (Notify)

## 📄 License
MIT License. Open source for personal and commercial use.
