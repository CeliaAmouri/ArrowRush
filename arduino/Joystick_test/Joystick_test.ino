// Readings
// Centre: X = 506–507, Y = 512
// Left:   X = 0,       Y = 510–514
// Right:  X = 1023,    Y = 512
// Up:     X = 506–507, Y = 0
// Down:   X = 506–507, Y = 1023

const int joystickX = A0;
const int joystickY = A1;

//allows coms with computer
void setup() {
  Serial.begin(9600);
}
 
 // Read the joystick's two axes
void loop() {
  int xValue = analogRead(joystickX);
  int yValue = analogRead(joystickY);

  //decide the direction the sticks mobing
  if (xValue < 300){
    Serial.println("LEFT");
  } else if (xValue > 700){
    Serial.println("RIGHT");
  } else if (yValue < 300){
    Serial.println("UP");
  } else if (yValue > 700){
    Serial.println("DOWN");
  } else {
    Serial.println("CENTER");
  }

//prints the values
  Serial.print(" X: ");
  Serial.print(xValue);
  Serial.print(" Y: ");
  Serial.println(yValue);

  delay(1000);
}



