#include <LiquidCrystal.h>

//Pins connected to arduino and lcd : RS, E, D4, D5, d6, d7
LiquidCrystal lcd(12,11,5,4,3,2);

//myarrow
byte upArrow[8] = {
  B00100,
  B01110,
  B10101,
  B00100,
  B00100,
  B00100,
  B00100,
  B00000
};

byte downArrow[8] = {
  B00100,
  B00100,
  B00100,
  B00100,
  B10101,
  B01110,
  B00100,
  B00000
};

byte leftArrow[8] = {
  B00100,
  B01000,
  B11111,
  B01000,
  B00100,
  B00000,
  B00000,
  B00000
};

byte rightArrow[8] = {
  B00100,
  B00010,
  B11111,
  B00010,
  B00100,
  B00000,
  B00000,
  B00000
};

void setup() {
  //sets up display, stores arrow in lcd custom char slot and calls function.
  lcd.createChar(1, downArrow);
  lcd.createChar(2, leftArrow);
  lcd.createChar(3, rightArrow);
 
}

void loop() {
  showArrow(0);  // Up
  delay(2000);

  showArrow(1);  // Down
  delay(2000);

  showArrow(2);  // Left
  delay(2000);

  showArrow(3);  // Right
  delay(2000);

}

//up arrow function
void showArrow(byte arrowNumber) {
  lcd.setCursor(0, 0);
  lcd.write(arrowNumber);
}
