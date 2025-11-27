#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <Wire.h>

SoftwareSerial mySerial(10, 11); // RX, TX
LiquidCrystal_I2C lcd(0x27, 16, 2);

String recvBuffer = "";
bool lineComplete = false;

void setup() {
  pinMode(10, INPUT_PULLUP);

  mySerial.begin(100);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Hi there,");

  lcd.setCursor(0, 1);
  lcd.print("Ready to tx? LFG!");

  delay(2500);

  lcd.clear();
}

void loop() {

  // RECEIVE FULL STRING
  while (mySerial.available()) {
    char c = mySerial.read();

    if (c == '\n') {
      lineComplete = true;
      delay(5);
      while (mySerial.read() != -1);
      break;
    }

    if (c >= 32 && c <= 126) {
      recvBuffer += c;
    }
  }

  // PROCESS & DISPLAY LONG TEXT
  if (lineComplete) {
    displayLongText(recvBuffer);
    recvBuffer = "";
    lineComplete = false;
  }
}

// ---------------------------
//  FUNCTION: LCD text manager
// ---------------------------
void displayLongText(String s) {
  lcd.clear();

  // CASE 1: Length ≤ 16 → fits first line only
  if (s.length() <= 16) {
    lcd.setCursor(0, 0);
    lcd.print(s);
    return;
  }

  // CASE 2: Length ≤ 32 → fits both rows
  if (s.length() <= 32) {
    lcd.setCursor(0, 0);
    lcd.print(s.substring(0, 16));

    lcd.setCursor(0, 1);
    lcd.print(s.substring(16));
    return;
  }

  // CASE 3: Length > 32 → scrolling needed
  lcd.setCursor(0, 0);
  lcd.print(s.substring(0, 16));

  lcd.setCursor(0, 1);
  lcd.print(s.substring(16, 32));

  delay(1000); // 1 sec before scrolling start

  // Marquee scrolling (left shift)
  for (int i = 1; i <= s.length() - 16; i++) {
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print(s.substring(i, i + 16));

    lcd.setCursor(0, 1);
    int start2 = i + 16;
    if (start2 < s.length())
      lcd.print(s.substring(start2, min(start2 + 16, s.length())));

    delay(300);
  }
}
