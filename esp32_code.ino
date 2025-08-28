#include <WiFi.h>
#include <HTTPClient.h>
#include <stdlib.h>

const char* ssid = "your_SSID";
const char* password = "your_PASSWORD";
const char* server = "http://[yourIP]/insert_data.php";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting...");
  }
  Serial.println("Connected to WiFi");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(server);
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    float randomTemperature = random(200, 350) / 10.0; // Random value between 20.0 and 35.0
    String postData = "device_id=1&sensor_type=Temperature&sensor_value=" + String(randomTemperature);
    int httpResponseCode = http.POST(postData);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println(response);
    }

    http.end();
  }
  delay(300000); // Send data every 5 minutes
}