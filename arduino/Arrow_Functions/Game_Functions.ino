//Joystick inpuuts on arduino
const int joystickX = A0;
const int joystickY = A1;
const int joystickButton = 7;


//Direction numbers for comparisons
const int up = 0;
const int down = 1;
const int left =2;
const int right = 3;
const int center = -1; 

//Game state values
const int showingArrow = 0;
const int gap = 1;
const int Game_Over = 2;


//length of Challenger mode
const unsigned long gameLength = 75000;
const unsigned long gapLength = 500;

//Time saved values
unsigned long gameStart;
unsigned long  arrowStart;
unsigned long gapStart;
unsigned long responseLimit;


//Flag for joystick
bool joystickReady = false;

//Saving game related data
int correct = 0;
int wrong = 0;
int missed = 0;
int arrowDirection;



//Challenegr mode!!
void runChallenger() { 
  unsigned long now = millis();
  
  if(gameState != Game_Over && now - gameStart >= gameLength) {
    if(gameState == showingArrow) {
      missed += 1;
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
            tone(buzzer, 700, 250);
            gameState = Game_Over;

            lcd.clear();
            lcd.setCursor(0,0);
            lcd.print("GAME OVER!" );

            lcd.setCursor(0,1);
            lcd.print("Score: ");
            lcd.print(correct);
            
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
    responseLimit = 2000;
  } else if ( elapsed < 30000) {
      responseLimit = 1200;
  }  else if ( elapsed < 45000) {
      responseLimit = 900;
  } else if ( elapsed < 60000) {
       responseLimit = 500;
  } else {
    responseLimit = 200;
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
    tone(buzzer, 700, 250);
    startGap();

    } else if (playerDirection != center && joystickReady) {
      joystickReady = false;

      if (playerDirection  == arrowDirection) {
      Serial.println("CORRECT");
      correct += 1;

    } else {
      Serial.println("WRONG");
      wrong += 1;
      tone(buzzer, 700, 250);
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

  Serial.println("Game over"); 
  Serial.print("Correct: ");
  Serial.print(correct);
  Serial.print("  Wrong: ");
  Serial.print(wrong);
  Serial.print("  Missed: ");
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


