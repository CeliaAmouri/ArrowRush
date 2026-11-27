const int joystickX = A0;
const int joystickY = A1;

//Direction numbers for comparisons
const int up = 0;
const int down = 1;
const int left =2;
const int right = 3;
const int center = -1; 

int correct = 0;
int wrong = 0;


void setup() {
  lcd.begin(16, 2);

  Serial.begin(9600);
}
//seting up rando arrow loop
void loop() {
  int arrowDirection =random(0,4);
  displayDirection(arrowDirection);

  int playerDirection = center;

  while (playerDirection == center) {
    playerDirection = readJoystick();
  }

  if (playerDirection  == arrowDirection) {
    Serial.println("CORRECT");
    correct += 1;
  } else {
    Serial.println("WRONG");
    wrong += 1;
  }

  while ( readJoystick() != center) {
  }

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
