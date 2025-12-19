#include <SoftwareSerial.h>

SoftwareSerial bt(10, 11); // RX, TX

const int ledPin = 8;
String command = "";

void setup() {
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);
  bt.begin(9600);

  Serial.println("Bluetooth Command Mode Ready");
  bt.println("Send ON or OFF");
}

void loop() {
  while (bt.available()) {
    char c = bt.read();

    // پایان دستور با Enter یا newline
    if (c == '\n' || c == '\r') {
      processCommand(command);
      command = ""; // پاک کردن دستور
    } else {
      command += c; // اضافه کردن کاراکتر
    }
  }
}

void processCommand(String cmd) {
  cmd.trim();        // حذف فاصله‌های اضافی
  cmd.toUpperCase(); // حروف بزرگ

  Serial.print("Command: ");
  Serial.println(cmd);

  if (cmd == "ON") {
    digitalWrite(ledPin, HIGH);
    bt.println("LED is ON");
  }
  else if (cmd == "OFF") {
    digitalWrite(ledPin, LOW);
    bt.println("LED is OFF");
  }
  else {
    bt.println("Unknown Command");
  }
}
