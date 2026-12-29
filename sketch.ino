#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <ESP32Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo lockServo;

char keys[4][4] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[4] = {32, 33, 25, 26};
byte colPins[4] = {19, 18, 17, 16};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);

const String PASSWORD = "1234";
String entered = "";

void showPrompt() {
  lcd.clear();
  lcd.print("Enter Password:");
  entered = "";
}

void setup() {
  lcd.init();
  lcd.backlight();
  lockServo.attach(23);
  lockServo.write(0);        // locked
  showPrompt();
}

void loop() {
  char key = keypad.getKey();
  if (!key) return;

  if (key == '*') {          // clear
    showPrompt();
  } else if (key == '#') {   // enter
    lcd.clear();
    if (entered == PASSWORD) {
      lcd.print("Door Unlocked");
      lockServo.write(90);
      delay(5000);
      lockServo.write(0);
    } else {
      lcd.print("Wrong Password");
      delay(2000);
    }
    showPrompt();
  } else if (entered.length() < 16) {
    entered += key;
    lcd.setCursor(entered.length() - 1, 1);
    lcd.print('*');
  }
}
