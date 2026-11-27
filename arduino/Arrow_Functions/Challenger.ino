

void setup() {
  lcd.begin(16, 2);

  showUpArrow();
}
//seting up rando arrow loop
void loop() {
  int direction =random(0,4);

  if(direction == 0) {
    showUpArrow();
  } else if (direction == 1){
    showDownArrow();
  } else if (direction == 2){
    showLeftArrow();
  } else if (direction == 3){
    showRightArrow();
  }

  delay(2000);
  lcd.clear();
  delay(500);
}