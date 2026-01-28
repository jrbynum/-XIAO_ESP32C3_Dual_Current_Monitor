# Design Specification: Dual Channel AC Current Monitor

## 1. Overview
A compact, IoT-enabled device capable of monitoring AC current on two separate channels (e.g., Main Phase A/B or two individual appliances) using Split-Core Current Transformers (SCTs). The system utilizes the **Seeed Studio XIAO ESP32-C3** for processing, hosting a Web Dashboard for local monitoring, a BLE interface for mobile app integration, and MQTT for Home Assistant connectivity.

## 2. Hardware Architecture

### 2.1. Microcontroller
*   **Model:** Seeed Studio XIAO ESP32-C3.
*   **Role:** ADC sampling, RMS calculation, WiFi Web Server, BLE Peripheral, MQTT Client.

### 2.2. Sensors
*   **Model:** SCT-013-000V (100A / 1V).
*   **Type:** Voltage Output Split-Core CT.
*   **Specifications:**
    *   Input: 0 - 100A AC.
    *   Output: 0 - 1V AC (RMS).
    *   *Note:* 1V RMS = ±1.414V Peak-to-Peak swing.

### 2.3. Signal Conditioning (The "Offset" Problem)
Since the ESP32-C3 ADC can only read positive voltages (0V - 2.5V/3.0V), and the CT outputs an AC waveform that swings negative, a **DC Bias Circuit** is required to "lift" the signal.

*   **Virtual Ground:** A voltage divider creating a 1.25V or 1.5V DC center point.
*   **Coupling:** The CT connects to this center point.
*   **Result:** 
    *   Zero Current = 1.25V (DC).
    *   Positive Peak = 1.25V + 1.41V = 2.66V.
    *   Negative Peak = 1.25V - 1.41V = -0.16V (Signal might slightly clip at max 100A if bias isn't perfect, but acceptable for <90A).
*   **Components per Channel:**
    *   2x 10kΩ Resistors (Divider).
    *   1x 10µF Capacitor (Filter/Stability).

### 2.4. Pin Assignment (Proposed)
| Component | Signal | XIAO Pin | GPIO | Function |
| :--- | :--- | :--- | :--- | :--- |
| **CT 1** | Output | A0 | GPIO 2 | ADC1_CH2 |
| **CT 2** | Output | A1 | GPIO 3 | ADC1_CH3 |
| **Status LED** | Anode | D6 | GPIO 21 | Connectivity Status |

---

## 3. Software Architecture

### 3.1. Core Logic
*   **Sampling Loop:**
    *   The `loop()` will periodically block for ~200ms (10-12 mains cycles) to sample the ADC at high frequency.
    *   Algorithm: Calculate **Root Mean Square (RMS)** voltage, subtract the DC offset, convert to Amps using calibration factor.
    *   Library: `EmonLib` (Energy Monitor Library) is recommended and efficient for this.

### 3.2. Connectivity
The system runs in a **Hybrid Mode** (WiFi + BLE + MQTT).

#### A. Web Server (WiFi)
*   **Mode:** Station (Connects to Home WiFi) or AP (Fallback).
*   **Framework:** `ESPAsyncWebServer`.
*   **Endpoints:**
    *   `GET /`: Serving a responsive HTML/JS Dashboard.
    *   `GET /api/status`: Returns JSON `{ "ch1_amps": 12.5, "ch2_amps": 5.2, "timestamp": 12345 }`.
    *   `GET /metrics`: Prometheus compatible format (Optional, for advanced users).

#### B. Bluetooth LE (BLE)
*   **Service Name:** `PowerMonitor`.
*   **Characteristics:**
    *   `Current_CH1` (Notify/Read): uint16 (Amps * 100).
    *   `Current_CH2` (Notify/Read): uint16 (Amps * 100).
*   **Use Case:** Quick check via phone app (nRF Connect or Custom) without needing WiFi credentials.

#### C. MQTT (Home Assistant Integration)
*   **Client:** `PubSubClient` or `AsyncMqttClient`.
*   **Discovery:** Home Assistant Auto-Discovery support (retained configs).
*   **Topics:**
    *   `homeassistant/sensor/emon_ch1/config` (Auto-discovery)
    *   `homeassistant/sensor/emon_ch2/config` (Auto-discovery)
    *   `emon/status` (Payload: JSON `{ "ch1": 12.5, "ch2": 5.2 }`)
*   **Update Interval:** User configurable (default 10s-30s) to reduce network noise.

### 3.3. Calibration
*   **Hardcoded Factors:** Initial calibration based on theoretical resistor values.
*   **Web Adjustment:** A settings page to "tweak" the multiplier if readings drift from a reference multimeter.

---

## 4. User Experience (UX)

### 4.1. Web Dashboard
*   **Visuals:** Two Gauge Charts (using `Chart.js` or simple CSS) showing 0-100A.
*   **Real-time:** Updates every 2 seconds via AJAX fetch.
*   **Historical:** Simple sparkline graph for the last minute of data (stored in RAM).
*   **MQTT Config:** Form to enter Broker IP, Port, User, Pass.

### 4.2. Mobile Experience
*   User opens a BLE Scanner app.
*   Connects to "PowerMonitor".
*   Sees two values updating in real-time.

### 4.3. Home Assistant
*   Device automatically appears in HA as "Dual Channel Energy Monitor".
*   Entities: "Current Channel 1", "Current Channel 2".

---

## 5. Bill of Materials (Rough)
1.  **XIAO ESP32-C3**.
2.  **2x SCT-013-000V** (1V Output version).
3.  **2x 3.5mm Audio Jacks** (Female) - To plug the CTs in easily.
4.  **4x 10kΩ Resistors** (Bias Dividers).
5.  **2x 10µF Capacitors** (Stable Reference).
6.  **Prototype Board / PCB**.

## 6. Development Stages
1.  **Stage 1:** Basic ADC Read. Verify we can read the raw sine wave via Serial Plotter.
2.  **Stage 2:** Implement RMS math (EmonLib). Calibrate with a known load (e.g., space heater).
3.  **Stage 3:** Add WiFi & Web Server.
4.  **Stage 4:** Add BLE functionality.
