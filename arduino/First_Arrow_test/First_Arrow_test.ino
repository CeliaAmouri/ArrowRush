#include <LiquidCrystal.h>

//Pins connected to arduino and lcd : RS, E, D4, D5, d6, d7
LiquidCrystal lcd(12,11,5,4,3,2);

//myarrows

//top left piece
byte topLeft[8] = {
  B00000,
  B00000,
  B00000,
  B00001,
  B00011,
  B00111,
  B01111,
  B11111
};

//top middle
byte topMiddle[8] = {
  B00100,
  B01110,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111
};

byte topRight[8] = {
  B00000,
  B00000,
  B00000,
  B10000,
  B11000,
  B11100,
  B11110,
  B11111
};

byte bottomMiddle[8] = {
  B01110,
  B01110,
  B01110,
  B01110,
  B01110,
  B01110,
  B01110,
  B01110
};




void setup() {
  //sets up display, stores arrow in lcd custom char slot and calls function.
  lcd.begin(16,2);
  lcd.clear();
  lcd.createChar(0, topLeft);
  lcd.createChar(1, topMiddle);
  lcd.createChar(2, topRight);
  lcd.createChar(3, bottomMiddle);
  showUpArrow();
 
}


void loop() {

}

//up arrow function
void showUpArrow() {
  lcd.setCursor(6,0);
  lcd.write(byte(0));
  lcd.write(byte(1));
  lcd.write(byte(2));

  lcd.setCursor(7, 1);
  lcd.write(byte(3));
}
