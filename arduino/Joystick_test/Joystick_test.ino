const int joystickX = A0;
const int joystickY = A1;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int xValue = analogRead(joystickX);
  int yValue = analogRead(joystickY);


  Serial.print(" X: ");
  Serial.print(xValue);
  Serial.print(" Y: ");
  Serial.print(yValue);

  delay(1000);
}

// Readings
// Centre: X = 506–507, Y = 512
// Left:   X = 0,       Y = 510–514
// Right:  X = 1023,    Y = 512
// Up:     X = 506–507, Y = 0
// Down:   X = 506–507, Y = 1023