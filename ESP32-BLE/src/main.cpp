#include <Arduino.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;
char incoming, outgoing;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  delay(300);
  SerialBT.begin("ESP32-HOME-SPP"); // Device name
  Serial.println("\n[SPP] Classic Bluetooth serial started. Pair & connect from phone.");
  Serial.println("[SPP] Tip: Use a Bluetooth terminal app (Android). iOS doesn't support SPP.");
  
}

void loop() {
  if (SerialBT.available()) {
    incoming = SerialBT.read();
    Serial.print(incoming);
    SerialBT.write(incoming); // echo
  }
  if (Serial.available()) {
    outgoing = Serial.read();
    SerialBT.write(outgoing);
  }
  if (incoming == '1') {
    digitalWrite(LED_BUILTIN, HIGH); // turn the LED on (HIGH is the voltage level)
    SerialBT.println("LED ON");
  }
  if (incoming == '0') {
    digitalWrite(LED_BUILTIN, LOW); // turn the LED off by making the voltage LOW
    SerialBT.println("LED OFF");
  }
  delay(20);
}

