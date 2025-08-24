#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <esp_wifi.h>
#include <esp_sleep.h>
#include "secrets.h"
#include <display.h>
#include "bb_epaper.h"
#include "../lib/bb_epaper/Fonts/nicoclean_8.h"

const char* ssid     = WIFI_SSID;
const char* password = WIFI_PASSWORD;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("Booting...");

  // INIT DISPLAY
  display_init();

  // CONNECT TO WIFI
  WiFi.begin(ssid, password);

  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  // GET LAN IP ADDRESS
  Serial.println("\nWi-Fi connected.");
  Serial.print("LAN IP address: ");
  String ipStr = WiFi.localIP().toString();
  Serial.println(ipStr);
  // const char* ipCStr = ipStr.c_str();

  // CONNECT ONLINE
  // WiFiClientSecure client;
  // client.setInsecure();
  // HTTPClient https;
  // String url = String("https://") + IP_CHECK_HOST + IP_CHECK_PATH;
  //
  // GET WAN IP ADDRESS
  // String response;
  //
  // if (https.begin(client, url)) {
  //   int httpCode = https.GET();
  //
  //   if (httpCode > 0) {
  //     response = https.getString();
  //     Serial.println("Public IP: " + response);
  //   } else {
  //     Serial.printf("HTTPS GET failed, error: %s\n", https.errorToString(httpCode).c_str());
  //   }
  //
  //   https.end();
  // } else {
  //   Serial.println("Unable to connect to host.");
  // }
  //
  // WiFi.disconnect(true);
  //
  // OUTPUT WAN IP ADDRESS TO DISPLAY
  // char dispText[128];
  // sprintf(dispText, "Hello from ESP32!\nYour WAN IP is:\n%s", response.c_str());
  // display_output_text(dispText);

  fetchAndDisplayPNG();

  delay(10000); // Wait 10 seconds before sleeping

  // GO TO SLEEP
  Serial.println("Going to sleep now.");
  esp_deep_sleep(5 * 60 * 1000000LL); // 5 minutes in microseconds
}

void loop() {
  // Nothing here; ESP32 deep sleep will reset on wake
}

