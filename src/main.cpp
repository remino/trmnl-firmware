#include <Arduino.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <esp_sleep.h>
#include <creds.h>

const char* ssid     = WIFI_SSID;
const char* password = WIFI_PASSWORD;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("Booting...");

  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  delay(10000); // Wait 10 seconds before sleeping

  Serial.println("Going to sleep now.");
  esp_deep_sleep(5 * 60 * 1000000LL); // 5 minutes in microseconds
}

void loop() {
  // Nothing here; ESP32 deep sleep will reset on wake
}

