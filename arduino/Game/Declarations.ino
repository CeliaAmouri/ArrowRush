//Game:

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




//Menu:
//Game state co,nstants
const int Menu = 0;
const int Challenger = 1;
const int freeStyle = 2;
const int playerMenu = 3;
const int waiting = 4;
const int welcomeMessage = 5;
const int lightMessage = 6;


//Digital pin declaration for components
const int buzzer = 8;
const int trigPin = 9;
const int echoPin = 10;

const int lightSensor = A2;


//Ultrasonic sensor and LDr time avrialbles
unsigned long lastDistanceCheck = 0;
unsigned long welcomeStart = 0;

unsigned long lastLightCheck = 0;
unsigned long lightMessageStart = 0;

//flags for player selection and light changes
bool buttonReady = false;
bool lightIsDark = false;

//For saving Game progression and comparing
int gameState = showingArrow;
int currentMode = waiting;
int previousMode;

//Player choices
int selectedMode =1;
int selectedPlayer = 1;



//Arrow:
#include <LiquidCrystal.h>

//Pins connected to arduino and lcd : RS, E, D4, D5, d6, d7
LiquidCrystal lcd(12,11,5,4,3,2);



//Live stats function for node-red:

void sendLiveStats() {
  Serial.print("LIVE,");
  Serial.print(selectedPlayer);
  Serial.print(",CHALLENGER,");
  Serial.print(correct);
  Serial.print(",");
  Serial.print(wrong);
  Serial.print(",");
  Serial.println(missed);
}