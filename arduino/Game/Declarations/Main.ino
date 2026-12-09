void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  pinMode(echoPin, INPUT);
  pinMode(joystickButton, INPUT_PULLUP);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lightIsDark = analogRead(lightSensor) < darkThreshold;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Waiting...");
}


void loop() {
  checkSerialCommands();
  checkLight();
  checkForPlayer();

  if (currentMode == waiting){
    checkForPlayer();
  
  }else if (currentMode == welcomeMessage) {
    if(millis() - welcomeStart >= 2000){
      currentMode = playerMenu;
      showPlayerMenu();
    }
  
  
  }else if (currentMode == playerMenu){
  checkPlayerMenu();

}else if (currentMode == Menu) {
  checkMenu();

}else if (currentMode == Challenger){
  runChallenger();

}else if(currentMode == freeStyle){
  runFreeStyle();
  
}else if (currentMode == lightMessage) {
  if (millis() - lightMessageStart >= 2000) {
    currentMode = previousMode;

    if (currentMode == waiting ) {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Waiting...");
   
    }else if (currentMode ==playerMenu) {
      showPlayerMenu();
    
    }else if ( currentMode == Menu){
      showMenu();
    }
  }
}
}


