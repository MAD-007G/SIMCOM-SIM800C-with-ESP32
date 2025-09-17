#include <HardwareSerial.h>

HardwareSerial sim800(1);  // UART1 on ESP32

void sendCommand(const char* cmd, unsigned long waitMs = 1000) {
  Serial.print(">>> ");
  Serial.println(cmd);
  sim800.println(cmd);
  unsigned long start = millis();
  while (millis() - start < waitMs) {
    while (sim800.available()) {
      Serial.write(sim800.read());
    }
  }
  Serial.println("\n------------------------");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\nESP32 SIM800C Diagnostic Start");

  // Adjust baud to match your module (9600 or 115200)
  sim800.begin(9600, SERIAL_8N1, 16, 17);  // RX=16, TX=17

  delay(3000); // wait for module to boot

  // 1. Basic test
  sendCommand("AT");

  // 2. Module info
  sendCommand("ATI");

  // 3. SIM ready?
  sendCommand("AT+CPIN?");

  // 4. Signal quality
  sendCommand("AT+CSQ");

  // 5. Network registration
  sendCommand("AT+CREG?");

  // 6. Operator name
  sendCommand("AT+COPS?");

  // 7. GPRS attach status
  sendCommand("AT+CGATT?");

  // 8. Battery voltage
  sendCommand("AT+CBC");

  Serial.println("Finished initial checks. You can now type your own AT commands below:");
}

void loop() {
  // Forward data from SIM800 to Serial Monitor
  while (sim800.available()) {
    Serial.write(sim800.read());
  }
  // Forward data from Serial Monitor to SIM800
  while (Serial.available()) {
    sim800.write(Serial.read());
  }
}
