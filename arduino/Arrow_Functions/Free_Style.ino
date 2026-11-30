

//Direction numbers for comparisons


bool freeStyleStart = false;
int fcorrect = 0;

void freesetup() {
  lcd.begin(16,2);
  Serial.begin(9600);
  lcd.clear();

}

void Free_Mode() {

  arrowDirection = random(0,4);
  displayDirection(arrowDirection);
  int playerDirection = readJoystick();

  if(playerDirection == center) {
    joystickReady = true;
  }
      if (playerDirection  == arrowDirection) {
      Serial.println("CORRECT");
      fcorrect += 1;

    } else {
      tone(buzzer, 700, 250);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("GAME OVER! YOU GOT: "+fcorrect);
      return;
    }
}