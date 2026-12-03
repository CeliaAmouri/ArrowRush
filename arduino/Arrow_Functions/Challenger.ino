const int trigPin = 9;
const int echoPin = 10;

const int waiting = 4;
const int welcomeMessage = 5;

unsigned long lastDistanceCheck = 0;
unsigned long welcomeStart = 0;

const int joystickX = A0;
const int joystickY = A1;
const int joystickButton = 7;

const int Menu = 0;
const int Challenger = 1;
const int freeStyle = 2;
const int playerMenu = 3;

const int buzzer = 8;


//Direction numbers for comparisons
const int up = 0;
const int down = 1;
const int left =2;
const int right = 3;
const int center = -1; 

//length of Challenger mode
const unsigned long gameLength = 75000;

const unsigned long gapLength = 500;


int correct = 0;
int wrong = 0;
int missed = 0;

unsigned long gameStart;
unsigned long  arrowStart;
unsigned long gapStart;
unsigned long responseLimit;


bool joystickReady = false;
int arrowDirection;

const int showingArrow = 0;
const int gap = 1;
const int Game_Over = 2;

int gameState = showingArrow;

int currentMode = waiting;
int selectedMode =1;
int selectedPlayer = 1;
bool buttonReady = false;


const int lightSensor = A2;

const int lightMessage = 6;

bool lightIsDark = false;
unsigned long lastLightCheck = 0;
unsigned long lightMessageStart = 0;

int previousMode;


void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  pinMode(echoPin, INPUT);
  pinMode(joystickButton, INPUT_PULLUP);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lightIsDark = analogRead(lightSensor) < 100;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Waiting...");
}

void loop() {
  checkLight();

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

void showPlayerMenu(){
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("Select player: ");
  
  lcd.setCursor(0,1);
  lcd.print(">Player ");
  lcd.print(selectedPlayer);
}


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
      gameStart = millis();
      startArrow();
    }
    
     else if (selectedMode == 2){
      currentMode = freeStyle;

      correct = 0;
      joystickReady = false;

      arrowDirection = random(0,4);
      displayDirection(arrowDirection);

      arrowStart = millis();
      gameState = showingArrow;

    }
  }
}


//run challe berg game mode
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



void startArrow() {
  unsigned long elapsed = millis() - gameStart;

  if(elapsed < 15000) {
    responseLimit = 3000;
  } else if ( elapsed < 30000) {
      responseLimit = 2000;
  }  else if ( elapsed < 45000) {
      responseLimit = 1000;
  } else if ( elapsed < 60000) {
       responseLimit = 700;
  } else {
    responseLimit = 500;
  }
  
  arrowDirection = random(0,4);
  displayDirection(arrowDirection);

  arrowStart = millis();
  gameState =showingArrow;

  Serial.print("Arrow time limits: ");
  Serial.print(responseLimit);
  Serial.println(" ms");
}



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

void startGap() {
  lcd.clear();
  gapStart = millis();
  gameState = gap;
}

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
  Serial.print(" cm");

  if(distance <= 30) {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("WANT TO PLAY?");

    welcomeStart = millis();
    currentMode = welcomeMessage;
  }
 }

void checkLight() {

  if(millis() - lastLightCheck < 200) {
    return;
  }
  lastLightCheck = millis();

  int lightValue = analogRead(lightSensor);

  bool canShowMessage = 
  currentMode == waiting ||
  currentMode == playerMenu ||
  currentMode == Menu;

  if(!lightIsDark && lightValue < 100){
    lightIsDark = true;

    if(canShowMessage){
      previousMode = currentMode;
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Woah, night owl!");

      lightMessageStart = millis();
      currentMode = lightMessage;
    }

  }else if (lightIsDark && lightValue > 150) {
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
