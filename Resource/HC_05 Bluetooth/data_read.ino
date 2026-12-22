#include <SoftwareSerial.h>
//create bluetooth object

SoftwareSerial BTSerial(2, 3);  // Now pin 2 and pin 3 of Arduino are Serial Rx & Tx pin Respectively
void setup() {
  
  Serial.begin(9600);
  Serial.println("Starting ble module\n");
  
  
  BTSerial.begin(9600); // serial port for bluetooth module
  Serial.print("Bluetooth Module is Successfully Initialized in Data Mode\n");
}
void loop() {
  // Get Data From Serial Terminal and Push to HC-05
  if (Serial.available()) {
    BTSerial.write(Serial.read());
  }
  // Get Data from HC-05 and push to Serial Monitor
  if (BTSerial.available()) {
    char c = BTSerial.read();
    Serial.write(c);
  }
}