
#include <SoftwareSerial.h>

SoftwareSerial bluetooth(2, 3); // Bluetooth RX = pin 2, TX = pin 3

const int LED_PIN = 13;
String bluetoothCommand = "";

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("Bluetooth module is ready");
}

void loop() {
  // Send text from the Serial Monitor to the Bluetooth module
  if (Serial.available()) {
    bluetooth.write(Serial.read());
  }

  // Read text from the Bluetooth module
  if (bluetooth.available()) {
    char received = bluetooth.read();
    Serial.write(received);

    // Build the command until Enter is pressed
    if (received == '\n' || received == '\r') {
      bluetoothCommand.trim();

      if (bluetoothCommand == "on") {
        digitalWrite(LED_PIN, HIGH);
      } else if (bluetoothCommand == "off") {
        digitalWrite(LED_PIN, LOW);
      }

      bluetoothCommand = "";
    } else {
      bluetoothCommand += received;
    }
  }
}