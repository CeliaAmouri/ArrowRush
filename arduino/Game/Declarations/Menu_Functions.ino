//Read player input to choose game mode and button to confrim
void checkMenu() {
  int direction = readJoystick();

  if( direction == center){
    joystickReady = true;
  }

  if(joystickReady && direction == up){
    selectedMode = 1;
    joystickReady = false;
    showMenu();

  }else if (joystickReady && direction == down){

    selectedMode = 2;
    joystickReady = false;
    showMenu();
  }

  if(digitalRead(joystickButton) == HIGH){
    buttonReady = true;
  }

  if(digitalRead(joystickButton)== LOW && buttonReady){
    buttonReady = false;

    if(selectedMode == 1){
      currentMode = Challenger;

      correct = 0;
      wrong = 0;
      missed = 0;
      joystickReady = false;

      Serial.print("START,");
      Serial.print(selectedPlayer);
      Serial.println(",CHALLENGER");

      sendLiveStats();
      
      gameStart = millis();
      startArrow();
    }
    
     else if (selectedMode == 2){
      currentMode = freeStyle;

      correct = 0;
      joystickReady = false;

      Serial.print("START,");
      Serial.print(selectedPlayer);
      Serial.println(",FREESTYLE");

      arrowDirection = random(0,4);
      displayDirection(arrowDirection);

      arrowStart = millis();
      gameState = showingArrow;

    }
  }
}

//Displays menu and game mode selection
void showMenu() {
  lcd.clear();
  lcd.setCursor(0,0);
  if(selectedMode == 1){
    lcd.print(">Challenger");
  }else {
    lcd.print(" Challeneger");
  }
  
  lcd.setCursor(0,1);
  if (selectedMode == 2) {
    lcd.print(">Free Style");
  }else {
    lcd.print(" Free Style");
  }
}




//Reads player input adjusts selection, then read button to confirm
void checkPlayerMenu() {
  int direction = readJoystick();

  if(direction == center) {
    joystickReady = true;
  }

  if(joystickReady && direction == up){
  selectedPlayer -=1;

    if (selectedPlayer<1){
      selectedPlayer = 4;
    }

  joystickReady = false;
  showPlayerMenu();
  

  }else if (joystickReady && direction == down) {
    selectedPlayer += 1;
    
    if(selectedPlayer >4){
    selectedPlayer =1;
  }

  joystickReady = false;
  showPlayerMenu();
  }

  if (digitalRead(joystickButton)==HIGH){
    buttonReady = true;
  }

  if(digitalRead(joystickButton)== LOW && buttonReady){
    buttonReady = false;

    Serial.print("Selected player: ");
    Serial.println(selectedPlayer);

    currentMode = Menu;
    joystickReady = false;
    showMenu();
  }
}

//Displays player menu options and selection
void showPlayerMenu(){
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("Select player: ");
  
  lcd.setCursor(0,1);
  lcd.print(">Player ");
  lcd.print(selectedPlayer);
}



// Confirms a player is nearby before asking tem if they want to play
 void checkForPlayer () {
  if (millis() - lastDistanceCheck < 200){
    return;
  }

  lastDistanceCheck = millis();

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return;
  }

  float distance = duration * 0.0343 /2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if(currentMode == waiting && distance <= 30) {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("WANT TO PLAY?");

    welcomeStart = millis();
    currentMode = welcomeMessage;
  }
 }



//verifies game state and shows different message depending on light changes
void checkLight() {

  if(millis() - lastLightCheck < 200) {
    return;
  }
  lastLightCheck = millis();

  int lightValue = analogRead(lightSensor);
  Serial.print("LIGHT,");
  Serial.println(lightValue);

  bool canShowMessage = 
  currentMode == waiting ||
  currentMode == playerMenu ||
  currentMode == Menu;

  if(!lightIsDark && lightValue < darkThreshold){
    lightIsDark = true;

    if(canShowMessage){
      previousMode = currentMode;
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Woah, night owl!");

      lightMessageStart = millis();
      currentMode = lightMessage;
    }

  }else if (lightIsDark && lightValue > darkThreshold+50) {
    lightIsDark = false;

    if (canShowMessage) {
      previousMode = currentMode;
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Ow! My eyes!");

      lightMessageStart = millis();
      currentMode = lightMessage;
    }
  }
}
