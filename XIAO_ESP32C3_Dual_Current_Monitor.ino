#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <PubSubClient.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "index_html.h"

// ================= PINS & CONFIG =================
#define CT1_PIN         2  // A0 (GPIO 2)
#define CT2_PIN         3  // A1 (GPIO 3)
#define LED_PIN         21 // D6
#define SDA_PIN         6  // D4
#define SCL_PIN         7  // D5

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1 

// BLE UUIDs
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHAR_CH1_UUID       "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define CHAR_CH2_UUID       "e3223119-925b-479e-9f47-e2233e3c233e"

// ================= GLOBALS =================
Preferences prefs;
WebServer server(80);
WiFiClient espClient;
PubSubClient mqtt(espClient);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// BLE Globals
BLECharacteristic *pChar1;
BLECharacteristic *pChar2;
bool deviceConnected = false;

// Variables
float currentRMS_1 = 0;
float currentRMS_2 = 0;
unsigned long lastMqttTime = 0;
unsigned long lastSampleTime = 0;

// Config Variables
String wifi_ssid = "";
String wifi_pass = "";
String mqtt_server = "";
int mqtt_port = 1883;
String mqtt_user = "";
String mqtt_pass = "";
float cal_1 = 30.0; // Calibration factor
float cal_2 = 30.0; 

// ================= HELPER: DISPLAY =================
void drawScreen(String line1, String line2, String line3, String line4) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);   display.println(line1);
  display.setCursor(0, 16);  display.println(line2);
  display.setCursor(0, 32);  display.println(line3);
  display.setCursor(0, 48);  display.println(line4);
  display.display();
}

void updateMainScreen() {
  display.clearDisplay();
  
  // Header: WiFi/MQTT Status
  display.setTextSize(1);
  display.setCursor(0,0);
  if (WiFi.getMode() == WIFI_AP) {
      display.print("AP: PowerMonitor_Setup");
  } else {
      display.print("IP: "); 
      // Show last 2 octets to save space
      String ip = WiFi.localIP().toString();
      int lastDot = ip.lastIndexOf('.');
      int secondLastDot = ip.lastIndexOf('.', lastDot - 1);
      display.print(ip.substring(secondLastDot + 1));
      
      display.print(mqtt.connected() ? " [M]" : " [X]");
  }

  // Channel 1
  display.setCursor(0, 16);
  display.setTextSize(1); display.print("CH1: ");
  display.setTextSize(2); display.print(currentRMS_1, 2); display.setTextSize(1); display.print(" A");

  // Channel 2
  display.setCursor(0, 40);
  display.setTextSize(1); display.print("CH2: ");
  display.setTextSize(2); display.print(currentRMS_2, 2); display.setTextSize(1); display.print(" A");
  
  display.display();
}

// ================= HELPER: RMS CALCULATION =================
float calcIrms(int pin, float calibration, int samples) {
  double sumSqI = 0;
  double offsetI = 2048.0; // Start guess
  double filteredI;

  for (unsigned int n = 0; n < samples; n++) {
    int sample = analogRead(pin);
    // Digital Low Pass Filter for Offset Removal
    offsetI = offsetI + (sample - offsetI) * 0.001; 
    filteredI = sample - offsetI;
    sumSqI += filteredI * filteredI;
  }
  
  float I_RATIO = calibration * ((3.3 / 4095.0)); 
  float I_RMS = I_RATIO * sqrt(sumSqI / samples); 
  
  return I_RMS;
}

// ================= BLE CALLBACKS =================
class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) { deviceConnected = true; }
    void onDisconnect(BLEServer* pServer) { 
      deviceConnected = false; 
      BLEDevice::startAdvertising(); 
    }
};

// ================= WEB HANDLERS =================
void handleRoot() { server.send(200, "text/html", index_html); }

void handleStatus() {
  String json = "{"ch1":