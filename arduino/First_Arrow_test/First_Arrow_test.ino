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

void setup() {
  //sets up display, stores arrow in lcd custom char slot and calls function.
  lcd.begin(16,2);
  lcd.createChar(0, upArrow);
  showUpArrow();

}

void loop() {

}

//up arrow function
void showUpArrow() {
  lcd.setCursor(0,0);
  lcd.write(byte(0));
}
