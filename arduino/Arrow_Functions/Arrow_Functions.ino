#include <LiquidCrystal.h>

//Pins connected to arduino and lcd : RS, E, D4, D5, d6, d7
LiquidCrystal lcd(12,11,5,4,3,2);

//myarrows

//up arrow:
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

//down arror:
byte downLeft[8] = {
  B11111,
  B01111,
  B00111,
  B00011,
  B00001,
  B00000,
  B00000,
  B00000
};

byte downMiddle[8] = {
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B11111,
  B01110,
  B00100
};

byte downRight[8] = {
  B11111,
  B11110,
  B11100,
  B11000,
  B10000,
  B00000,
  B00000,
  B00000
};

//Left and right arrow pieces: 

byte leftTop[8] = {
  B00000,
  B00000,
  B00001,
  B00011,
  B00111,
  B01111,
  B11111,
  B11111
};

byte leftBottom[8] = {
  B11111,
  B11111,
  B01111,
  B00111,
  B00011,
  B00001,
  B00000,
  B00000
};

byte stemTop[8] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B11111,
  B11111
};

byte stemBottom[8] = {
  B11111,
  B11111,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000,
  B00000
};


byte rightTop[8] = {
  B00000,
  B00000,
  B10000,
  B11000,
  B11100,
  B11110,
  B11111,
  B11111
};

byte rightBottom[8] = {
  B11111,
  B11111,
  B11110,
  B11100,
  B11000,
  B10000,
  B00000,
  B00000
};





void setup() {
  //sets up display, stores arrow in lcd custom char slot and calls function.
  lcd.begin(16,2);
  lcd.clear();

  lcd.createChar(3, bottomMiddle);
  
}

//looping arrows
void loop() {
  showUpArrow();
  delay(2000);
  showDownArrow();
  delay(2000);
  showLeftArrow();
  delay(2000);
  showRightArrow();
  delay(2000);
  
}




//up arrow function
void showUpArrow() {
  lcd.clear();

  lcd.createChar(0, topLeft);
  lcd.createChar(1, topMiddle);
  lcd.createChar(2, topRight);
  lcd.createChar(3, bottomMiddle);

  

  lcd.setCursor(6,0);
  lcd.write(byte(0));
  lcd.write(byte(1));
  lcd.write(byte(2));

  lcd.setCursor(7, 1);
  lcd.write(byte(3));
}

//down arrow function
void showDownArrow() {
  lcd.clear();
  // Loading pieces
  lcd.createChar(0, downLeft);
  lcd.createChar(1,downMiddle);
  lcd.createChar(2,downRight);
  lcd.createChar(3, bottomMiddle);
   
  //stem of arror at the top 
  lcd.setCursor(7,0);
  lcd.write(byte(3));
  
  //arrowhead is doan
  lcd.setCursor(6,1);
  lcd.write(byte(0));
  lcd.write(byte(1));
  lcd.write(byte(2));
}

void showLeftArrow() {
  lcd.clear();
//pieces set up
  lcd.createChar(0,leftTop);
  lcd.createChar(1,leftBottom);
  lcd.createChar(2,stemTop);
  lcd.createChar(3,stemBottom);

  //Top row?
  lcd.setCursor(6,0);
  lcd.write(byte(0));
  lcd.write(byte(2));
  lcd.write(byte(2));

  // bottom row
  lcd.setCursor(6,1);
  lcd.write(byte(1));
  lcd.write(byte(3));
  lcd.write(byte(3));
}

void showRightArrow() {
  lcd.clear();
//load pieces
  lcd.createChar(0, rightTop);
  lcd.createChar(1, rightBottom);
  lcd.createChar(2, stemTop);
  lcd.createChar(3, stemBottom);

//top row
  lcd.setCursor(6,0);
  lcd.write(byte(2));
  lcd.write(byte(2));
  lcd.write(byte(0));


//bottom row 
  lcd.setCursor(6,1);
  lcd.write(byte(3));
  lcd.write(byte(3));
  lcd.write(byte(1));
}
