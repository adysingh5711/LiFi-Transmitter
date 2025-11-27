#include <SoftwareSerial.h>
SoftwareSerial mySerial(10, 11); // RX, TX

String inputBuffer = "";

void setup() {
  Serial.begin(9600);
  mySerial.begin(100);
}

void loop() {

  if (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      mySerial.print(inputBuffer); // NOTE: print (NO NEWLINE)
      mySerial.print('\n');        // ONE CLEAN TERMINATOR
      inputBuffer = "";
    } else {
      inputBuffer += c;
    }
  }
}
