/*
About This Code
______________________________________________________________________________________________________________________
This sketch sets up an ESP32 to talk to a SIMCOM SIM800C GSM/GPRS module over a secondary UART (UART1) and 
automatically runs a series of diagnostic AT commands. It’s intended as a quick way to verify that your module
is powered correctly, the SIM card is detected, and the GSM network connection is working.
-------------------------------------------------------------------------------------------------------------------------
*/

#include <HardwareSerial.h>

// Use UART1 (pins 16=RX, 17=TX) to communicate with SIM800C
HardwareSerial sim800(1);

// Function to send AT commands and display responses
void sendCommand(const char* cmd, unsigned long waitMs = 1500) {
  Serial.println("\n------------------------------------------------");
  Serial.print("Sending Command: ");
  Serial.println(cmd);

  sim800.println(cmd);  // send command to SIM800C

  unsigned long start = millis();
  while (millis() - start < waitMs) {
    // Print any incoming data from SIM800C to Serial Monitor
    while (sim800.available()) {
      Serial.write(sim800.read());
    }
  }
  Serial.println("\n------------------------------------------------");
}

void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n================ ESP32 SIM800C Diagnostic Start ================");

  // Initialize SIM800C UART
  // RX=16, TX=17, baud rate 9600 (check your module's default)
  sim800.begin(9600, SERIAL_8N1, 16, 17);

  Serial.println("Waiting 3 seconds for SIM800C to boot...");
  delay(3000); // Wait for the module to initialize

  // ================== Diagnostic Commands ==================
  
  Serial.println("\n1. Basic AT test (is module responding?)");
  sendCommand("AT");

  Serial.println("2. Module Information (model, firmware, etc.)");
  sendCommand("ATI");

  Serial.println("3. SIM Card Status (is SIM ready?)");
  sendCommand("AT+CPIN?");

  Serial.println("4. Signal Quality (RSSI & BER)");
  sendCommand("AT+CSQ");

  Serial.println("5. Network Registration Status");
  sendCommand("AT+CREG?");

  Serial.println("6. Operator Name (which network?)");
  sendCommand("AT+COPS?");

  Serial.println("7. GPRS Attach Status");
  sendCommand("AT+CGATT?");

  Serial.println("8. Battery Voltage & Charge Status");
  sendCommand("AT+CBC");

  Serial.println("\n================ Initial Checks Complete =================");
  Serial.println("You can now type custom AT commands below:");
}

void loop() {
  // Forward data from SIM800C to Serial Monitor
  while (sim800.available()) {
    Serial.write(sim800.read());
  }

  // Forward data from Serial Monitor to SIM800C
  while (Serial.available()) {
    sim800.write(Serial.read());
  }
}
