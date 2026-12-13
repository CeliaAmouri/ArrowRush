//Challenegr mode!!
void runChallenger() { 
  unsigned long now = millis();
  
  if(gameState != Game_Over && now - gameStart >= gameLength) {
    if(gameState == showingArrow) {
      missed += 1;
      sendLiveStats();
    }
  
  endGame();
  return;
  }

  if (gameState == showingArrow) {
    checkArrow(now);
  
  }else if (gameState == gap) {
    if (readJoystick() == center) {
      joystickReady = true;
    }

    if(now- gapStart >= gapLength){
      startArrow();
    }
  }
}


//free style plqy
void runFreeStyle() {

  unsigned long now = millis();

  if(gameState ==showingArrow){
  int playerDirection = readJoystick();
   

  if(playerDirection == center) {
    joystickReady = true;
  }
      bool missedArrow = now - arrowStart >= 3000;
      bool moved = playerDirection != center && joystickReady;

      if(missedArrow || moved){
         if (!missedArrow && playerDirection  == arrowDirection) {
            Serial.println("CORRECT");
            correct += 1;
            joystickReady = false;
            startGap();
 
          }else {
            Serial.println(missedArrow ? "Miss" : "Wrong");
            if(soundEnabled){
            tone(buzzer, 700, 250);}
            gameState = Game_Over;

            lcd.clear();
            lcd.setCursor(0,0);
            lcd.print("GAME OVER!" );

            lcd.setCursor(0,1);
            lcd.print("Score: ");
            lcd.print(correct);
            Serial.print("END,");
            Serial.print(selectedPlayer);
            Serial.print(",FREESTYLE,");
            Serial.println(correct);

            delay(5000);
            currentMode = waiting;
            checkForPlayer();
            
      }
    } 
  } else if (gameState == gap){
    if(readJoystick() == center){
      joystickReady = true;
    }

    if(now - gapStart >= gapLength){
       arrowDirection = random(0,4);
      displayDirection(arrowDirection);
      arrowStart = millis();
      gameState = showingArrow;
    }
  }    
 }


//Function to startt arrows in accordance to speeding up game using display arrows function
void startArrow() {
  unsigned long elapsed = millis() - gameStart;

  if(elapsed < 15000) {
    responseLimit = 1500;
  } else if ( elapsed < 30000) {
      responseLimit = 1000;
  }  else if ( elapsed < 45000) {
      responseLimit = 750;
  } else if ( elapsed < 60000) {
       responseLimit = 500;
  } else {
    responseLimit = 275;
  }
  
  arrowDirection = random(0,4);
  displayDirection(arrowDirection);

  arrowStart = millis();
  gameState = showingArrow;

  Serial.print("Arrow time limits: ");
  Serial.print(responseLimit);
  Serial.println(" ms");
}


//Compares player direction and records result serially, responds with buzzer if rong or missed
void checkArrow( unsigned long now) {
  int playerDirection = readJoystick();

  if(playerDirection == center) {
    joystickReady = true;
  }
    if (now - arrowStart >= responseLimit){
    Serial.println("MISS");
    missed += 1;
    sendLiveStats();
    if(soundEnabled) {
      tone(buzzer, 700, 250);
    }
    startGap();

    } else if (playerDirection != center && joystickReady) {
      joystickReady = false;

      if (playerDirection  == arrowDirection) {
      Serial.println("CORRECT");
      correct += 1;
      sendLiveStats();

    } else {
      Serial.println("WRONG");
      wrong += 1;
      sendLiveStats();
      if(soundEnabled) {
        tone(buzzer, 700, 250);
      }
    }
    startGap();
  } 
}


//Display a game over menu and tarcks serial values
void endGame() {
  gameState = Game_Over;

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("GAME OVER");
  delay(5000);
  currentMode = waiting;
  checkForPlayer();

  Serial.println("Game over"); 
  Serial.print("Correct: ");
  Serial.print(correct);
  Serial.print("  Wrong: ");
  Serial.print(wrong);
  Serial.print("  Missed: ");
  Serial.println(missed);

  Serial.print("END,");
  Serial.print(selectedPlayer);
  Serial.print(",CHALLENGER,");
  Serial.print(correct);
  Serial.print(",");
  Serial.print(wrong);
  Serial.print(",");
  Serial.println(missed);
}

//records when the screen is blank (usually between arros)
void startGap() {
  lcd.clear();
  gapStart = millis();
  gameState = gap;
}


// function used to display arrow and give each a value so they can be shown randomly by startarrow
void displayDirection(int direction) {
  if (direction == up) {
    showUpArrow();
  } else if (direction == down) {
    showDownArrow();
  } else if (direction == left) {
    showLeftArrow();
  } else if (direction == right) {
    showRightArrow();
  }
}


//reads analog values from joysticks
int readJoystick() {
  int xValue = analogRead(joystickX);
  int yValue = analogRead(joystickY);

   if (xValue < 300){
    return left;
  } else if (xValue > 700){
    return right;
  } else if (yValue < 300){
    return up;
  } else if (yValue > 700){
    return down;
  } else {
    return center;
  }
}