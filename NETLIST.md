# EasyEDA Netlist / Connection Guide
**Project:** Dual Channel Current Monitor  
**Revision:** v1.0

This document defines the electrical connections for the PCB design.

## 📦 Component List (BOM)

| Designator | Component Type | Value / Part # | Footprint Ref |
| :--- | :--- | :--- | :--- |
| **U1** | Microcontroller | Seeed XIAO ESP32C3 | XIAO_ESP32C3 |
| **U2** | Display Module | 0.96" OLED SSD1306 | Header_1x4_2.54mm |
| **J1** | Connector | 3.5mm Audio Jack (CT1) | AudioJack_3.5mm_PJ307 |
| **J2** | Connector | 3.5mm Audio Jack (CT2) | AudioJack_3.5mm_PJ307 |
| **R1** | Resistor | 10kΩ | 0805 or 0603 |
| **R2** | Resistor | 10kΩ | 0805 or 0603 |
| **R3** | Resistor | 10kΩ | 0805 or 0603 |
| **R4** | Resistor | 10kΩ | 0805 or 0603 |
| **C1** | Capacitor | 10uF (>= 10V) | 0805 or 1206 |
| **C2** | Capacitor | 10uF (>= 10V) | 0805 or 1206 |

---

## 🔗 Netlist (Connections)

### Net: `+3V3` (Power)
*   **U1** (XIAO) Pin: **3V3**
*   **U2** (OLED) Pin: **VCC**
*   **R1** Pin: **1**
*   **R3** Pin: **1**

### Net: `GND` (Ground)
*   **U1** (XIAO) Pin: **GND**
*   **U2** (OLED) Pin: **GND**
*   **R2** Pin: **2**
*   **R4** Pin: **2**
*   **J1** (Jack) Pin: **Sleeve** (Common/GND)
*   **J2** (Jack) Pin: **Sleeve** (Common/GND)

### Net: `I2C_SDA`
*   **U1** (XIAO) Pin: **D4** (GPIO 6)
*   **U2** (OLED) Pin: **SDA**

### Net: `I2C_SCL`
*   **U1** (XIAO) Pin: **D5** (GPIO 7)
*   **U2** (OLED) Pin: **SCL**

### Net: `ADC_IN_CH1` (Biased Input)
*   **U1** (XIAO) Pin: **A0** (GPIO 2)
*   **R1** Pin: **2** (Divider Top)
*   **R2** Pin: **1** (Divider Bottom)
*   **C1** Pin: **2** (Output Side)

### Net: `ADC_IN_CH2` (Biased Input)
*   **U1** (XIAO) Pin: **A1** (GPIO 3)
*   **R3** Pin: **2** (Divider Top)
*   **R4** Pin: **1** (Divider Bottom)
*   **C2** Pin: **2** (Output Side)

### Net: `SIG_CT1_RAW` (Sensor Input)
*   **J1** (Jack) Pin: **Tip** (Signal)
*   **C1** Pin: **1** (Input Side)

### Net: `SIG_CT2_RAW` (Sensor Input)
*   **J2** (Jack) Pin: **Tip** (Signal)
*   **C2** Pin: **1** (Input Side)

---

## 📝 Design Notes
1.  **Capacitor Orientation:** If using Electrolytic/Tantalum capacitors, the **Positive (+)** side should face the **ADC Pin** (which is biased to ~1.65V DC), and the Negative (-) side should face the Jack (which averages 0V DC). If using Ceramics (MLCC), orientation does not matter.
2.  **Audio Jacks:** Ensure the "Sleeve" is connected to GND. Some CT sensors use the "Ring" for signal or ground, but standard SCT-013 usually uses Tip and Sleeve. Check your specific sensor plug.
