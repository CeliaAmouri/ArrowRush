const int joystickX = A0;
const int joystickY = A1;

const int buzzer = 8;

//Direction numbers for comparisons
const int up = 0;
const int down = 1;
const int left =2;
const int right = 3;
const int center = -1; 

//length of Challenger mode
const unsigned long gamelength = 75000;

const unsigned long gaplength = 500;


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

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
}

//seting up rando arrow loop
void loop() {
  
  arrowDirection = random(0,4);
  displayDirection(arrowDirection);

  unsigned long arrowstart = millis();
  bool answered = false;

  while((millis() - arrowstart) < responselimit && !answered){
    
    int playerDirection = readJoystick();
    
    if (playerDirection == center){
      joystickReady = true;

    }else if (joystickReady){
      joystickReady = false;
      answered = true;


    if (playerDirection  == arrowDirection) {
      Serial.println("CORRECT");
      correct += 1;

    } else {
      Serial.println("WRONG");
      wrong += 1;
      tone(buzzer, 700, 250);
    }
  }}

  if (!answered) {
    Serial.println("MISS");
    missed += 1;
    tone(buzzer, 700, 250);
  }

  Serial.print("Correct: ");
  Serial.print(correct);
  Serial.print("  Mistakes: ");
  Serial.print(wrong);
  Serial.print("  Misses: ");
  Serial.println(missed);

  lcd.clear();
  delay(500);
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
