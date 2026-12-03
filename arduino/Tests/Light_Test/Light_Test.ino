const int lightSensor = A2;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int lightValue = analogRead(lightSensor);

  Serial.print("Light reading: ");
  Serial.println(lightValue);

  delay(300);
}