#include "BluetoothSerial.h"

// Create a BluetoothSerial object
BluetoothSerial SerialBT;

void setup() {
  // Start serial monitor
  Serial.begin(115200);
  
  // Initialize Bluetooth Serial with a name
  SerialBT.begin("ESP32_Bluetooth"); // Replace with a name you want for your device
  Serial.println("Bluetooth started! Connect to 'ESP32_Bluetooth'");
}

void loop() {
  // Check if data is available to read
  if (SerialBT.available()) {
    // Read incoming data
    char incoming = SerialBT.read();
    
    // Display received data on Serial Monitor
    Serial.print("Received: ");
    Serial.println(incoming);
    
    // Echo the received data back
    SerialBT.print("Echo: ");
    SerialBT.println(incoming);
  }
  
  // Send a message every 5 seconds
  static unsigned long lastTime = 0;
  if (millis() - lastTime > 5000) {
    lastTime = millis();
    SerialBT.println("Hello from ESP32!");
  }
}
