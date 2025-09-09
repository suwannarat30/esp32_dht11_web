
#include "DHT.h"
#include <WiFi.h>
#include <HTTPClient.h>

#define DHTPIN 4       // กำหนดขาที่ต่อกับ DHT sensor
#define DHTTYPE DHT11  // ใช้ DHT11

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Web server ของคุณ (ต้องรันที่คอมพิวเตอร์/Server)
String serverName = "http://YOUR_SERVER_IP:3000/upload";  

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Connected!");
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.printf("Temp: %.2f °C  Humidity: %.2f %%\n", t, h);

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{\"temperature\":" + String(t) + ",\"humidity\":" + String(h) + "}";

    int httpResponseCode = http.POST(jsonData);

    if (httpResponseCode > 0) {
      Serial.println("Data sent successfully");
    } else {
      Serial.printf("Error sending data: %d\n", httpResponseCode);
    }
    http.end();
  }
  delay(5000); // ส่งทุก ๆ 5 วินาที
}
