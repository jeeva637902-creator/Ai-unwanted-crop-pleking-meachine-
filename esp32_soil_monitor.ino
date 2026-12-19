/*
  AI Smart Farming Assistant - ESP32 sensor sender
  Example wiring:
  Capacitive soil moisture sensor analog output -> GPIO 34
  DHT temperature sensor data -> GPIO 4 (requires DHT library)
  For this starter sketch, temperature is a placeholder.
  Update Wi-Fi credentials and server URL for your network.
*/
#include <WiFi.h>
#include <HTTPClient.h>

const char* WIFI_NAME = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* SERVER_URL = "http://YOUR_COMPUTER_IP:5000/api/readings";
const int SOIL_PIN = 34;

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWi-Fi connected");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    int raw = analogRead(SOIL_PIN);
    // Calibrate these two values for your own sensor and soil.
    int dryValue = 3200;
    int wetValue = 1400;
    float moisture = 100.0 * (dryValue - raw) / (dryValue - wetValue);
    moisture = constrain(moisture, 0, 100);
    float temperature = 28.0; // Replace with a calibrated temperature sensor reading.

    HTTPClient http;
    http.begin(SERVER_URL);
    http.addHeader("Content-Type", "application/json");
    String body = "{\"soil_moisture\":" + String(moisture, 1) +
                  ",\"temperature\":" + String(temperature, 1) + "}";
    int code = http.POST(body);
    Serial.printf("POST status: %d | %s\n", code, body.c_str());
    http.end();
  }
  delay(10000);
}
