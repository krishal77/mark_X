 #include <NewPing.h>

// Motor driver pins (L298N)
#define MOTOR_LEFT_PWM   11
#define MOTOR_LEFT_DIR1  12
#define MOTOR_LEFT_DIR2  13
#define MOTOR_RIGHT_PWM  9
#define MOTOR_RIGHT_DIR1 8
#define MOTOR_RIGHT_DIR2 10

// Ultrasonic sensors with trig and echo on same pin
#define ULTRASONIC_LEFT   2
#define ULTRASONIC_MID    4
#define ULTRASONIC_RIGHT  5
#define MAX_DISTANCE      100

// IR sensor pins (3 sensors)
#define IR_LEFT_PIN     A0    // Left sensor
#define IR_CENTER_PIN   A1    // Center sensor
#define IR_RIGHT_PIN    A2    // Right sensor

// Constants
#define leftBaseSpeed  180// Base speed
#define rightBaseSpeed 180
#define maxSpeed 255       // Maximum allowed speed
#define minSpeed 80        // Minimum allowed speed

NewPing sonarLeft(ULTRASONIC_LEFT, ULTRASONIC_LEFT, MAX_DISTANCE);
NewPing sonarMid(ULTRASONIC_MID, ULTRASONIC_MID, MAX_DISTANCE);
NewPing sonarRight(ULTRASONIC_RIGHT, ULTRASONIC_RIGHT, MAX_DISTANCE);

int searchAttempts = 0;
const int maxSearchAttempts = 2; 

// Line search variables
unsigned long searchStartTime = 0;
bool isSearching = false;

// Track last line seen direction: -1 = left, 1 = right, 0 = center
int lastLineSeen = 0;

// Function to move forward
void forward() {
  analogWrite(MOTOR_LEFT_PWM, leftBaseSpeed);
  analogWrite(MOTOR_RIGHT_PWM, rightBaseSpeed);
  digitalWrite(MOTOR_LEFT_DIR1, HIGH);
  digitalWrite(MOTOR_LEFT_DIR2, LOW);
  digitalWrite(MOTOR_RIGHT_DIR1, HIGH);
  digitalWrite(MOTOR_RIGHT_DIR2, LOW);
}
void Wforward() {
  analogWrite(MOTOR_LEFT_PWM, 150);
  analogWrite(MOTOR_RIGHT_PWM, 150);
  digitalWrite(MOTOR_LEFT_DIR1, HIGH);
  digitalWrite(MOTOR_LEFT_DIR2, LOW);
  digitalWrite(MOTOR_RIGHT_DIR1, HIGH);
  digitalWrite(MOTOR_RIGHT_DIR2, LOW);
}
void Sforward() {
  analogWrite(MOTOR_LEFT_PWM, 70);
  analogWrite(MOTOR_RIGHT_PWM, 70);
  digitalWrite(MOTOR_LEFT_DIR1, HIGH);
  digitalWrite(MOTOR_LEFT_DIR2, LOW);
  digitalWrite(MOTOR_RIGHT_DIR1, HIGH);
  digitalWrite(MOTOR_RIGHT_DIR2, LOW);
}
void Mforward() {
  analogWrite(MOTOR_LEFT_PWM, 255);
  analogWrite(MOTOR_RIGHT_PWM, 255);
  digitalWrite(MOTOR_LEFT_DIR1, HIGH);
  digitalWrite(MOTOR_LEFT_DIR2, LOW);
  digitalWrite(MOTOR_RIGHT_DIR1, HIGH);
  digitalWrite(MOTOR_RIGHT_DIR2, LOW);
}

void wallFollowing(int dLeft, int dMid, int dRight){
  if(dMid>10 && dLeft >9 && dRight >9){
    Wforward();
  }
  else if(dMid>10 &&dLeft <13 && dRight >13){
    adjustRight();
  }
  else if(dMid>10 &&dLeft >13 && dRight <13){
    adjustLeft();
  }
  else if(dMid<35 && dLeft>dRight){
    turnLeft();
  }
  else if(dMid<35&& dRight>dLeft){
    turnRight();
  }
}

// Function to turn left
void turnLeft() {
  analogWrite(MOTOR_LEFT_PWM, 255);
  analogWrite(MOTOR_RIGHT_PWM, 255);
  digitalWrite(MOTOR_LEFT_DIR1, LOW);
  digitalWrite(MOTOR_LEFT_DIR2, HIGH);
  digitalWrite(MOTOR_RIGHT_DIR1, HIGH);
  digitalWrite(MOTOR_RIGHT_DIR2, LOW);
}
//function to slightly turn right
void adjustRight(){
  analogWrite(MOTOR_LEFT_PWM, 255);
  analogWrite(MOTOR_RIGHT_PWM, 200);
  digitalWrite(MOTOR_LEFT_DIR1, HIGH);
  digitalWrite(MOTOR_LEFT_DIR2, LOW);
  digitalWrite(MOTOR_RIGHT_DIR1, LOW);
  digitalWrite(MOTOR_RIGHT_DIR2, LOW);
}

//function to slightly turn left
void adjustLeft(){
  analogWrite(MOTOR_LEFT_PWM, 200);
  analogWrite(MOTOR_RIGHT_PWM, 255);
  digitalWrite(MOTOR_LEFT_DIR1, LOW);
  digitalWrite(MOTOR_LEFT_DIR2, LOW);
  digitalWrite(MOTOR_RIGHT_DIR1, HIGH);
  digitalWrite(MOTOR_RIGHT_DIR2, LOW);
}

// Function to turn right
void turnRight() {
  analogWrite(MOTOR_LEFT_PWM, 255);
  analogWrite(MOTOR_RIGHT_PWM, 255);
  digitalWrite(MOTOR_LEFT_DIR1, HIGH);
  digitalWrite(MOTOR_LEFT_DIR2, LOW);
  digitalWrite(MOTOR_RIGHT_DIR1, LOW);
  digitalWrite(MOTOR_RIGHT_DIR2, HIGH);
}

// Function to stop motors
void motorStop() {
  analogWrite(MOTOR_LEFT_PWM, 0);
  analogWrite(MOTOR_RIGHT_PWM, 0);
  digitalWrite(MOTOR_LEFT_DIR1, LOW);
  digitalWrite(MOTOR_LEFT_DIR2, LOW);
  digitalWrite(MOTOR_RIGHT_DIR1, LOW);
  digitalWrite(MOTOR_RIGHT_DIR2, LOW);
}

// Function to read IR sensors and return binary pattern
int getIrReading() {
  int leftValue = !digitalRead(IR_LEFT_PIN);    // Invert reading (1 for white, 0 for black)
  int centerValue = !digitalRead(IR_CENTER_PIN);
  int rightValue =! digitalRead(IR_RIGHT_PIN);
  
  // Binary pattern: leftValue * 4 + centerValue * 2 + rightValue * 1
  int pattern = (leftValue * 4) + (centerValue * 2) + rightValue;
  return pattern;
}

void setup() {
  // Motor driver pins
  pinMode(MOTOR_LEFT_PWM, OUTPUT);
  pinMode(MOTOR_LEFT_DIR1, OUTPUT);
  pinMode(MOTOR_LEFT_DIR2, OUTPUT);
  pinMode(MOTOR_RIGHT_PWM, OUTPUT);
  pinMode(MOTOR_RIGHT_DIR1, OUTPUT);
  pinMode(MOTOR_RIGHT_DIR2, OUTPUT);
  
  // IR sensor pins
  pinMode(IR_LEFT_PIN, INPUT);
  pinMode(IR_CENTER_PIN, INPUT);
  pinMode(IR_RIGHT_PIN, INPUT);
   
  Serial.begin(9600);
  motorStop();
  delay(1000);  // Initial delay to ensure everything is ready
}

void loop() {
  int pattern = getIrReading();

  int dLeft  = sonarLeft.ping_cm();
  int dMid   = sonarMid.ping_cm();
  int dRight = sonarRight.ping_cm();

  if (dLeft == 0)  dLeft = MAX_DISTANCE;
  if (dMid == 0)   dMid = MAX_DISTANCE;
  if (dRight == 0) dRight = MAX_DISTANCE;

  switch(pattern) {
    case 0b000: // No line detected
      
  int dLeft  = sonarLeft.ping_cm();
  int dMid   = sonarMid.ping_cm();
  int dRight = sonarRight.ping_cm();

  // Fail-safe: treat 0 cm as no obstacle
  if (dLeft == 0)  dLeft = MAX_DISTANCE;
  if (dMid == 0)   dMid = MAX_DISTANCE;
  if (dRight == 0) dRight = MAX_DISTANCE;

  Serial.print("L:"); Serial.print(dLeft); Serial.print("  ");
  Serial.print("M:"); Serial.print(dMid);  Serial.print("  ");
  Serial.print("R:"); Serial.println(dRight);
if(dMid>10 && dLeft >9 && dRight >9){
  forward();
}
else if(dMid>10 &&dLeft <10 && dRight >10){
  adjustRight();
}
else if(dMid>10 &&dLeft >10 && dRight <10){
  adjustLeft();
}
else if(dMid<25 && dLeft>dRight){
  turnLeft();
}
else if(dMid<25 && dRight>dLeft){
  turnRight();
}
      break;

    case 0b010: // Only center sensor on line
      lastLineSeen = 0;
      forward();
      break;

    case 0b100: // Left sensor on line
      lastLineSeen = -1;
      adjustLeft();
      break;

    case 0b110: // Left and center sensors
      lastLineSeen = -1;
      turnLeft();
      break;

    case 0b001: // Right sensor on line
      lastLineSeen = 1;
      adjustRight();
      break;

    case 0b011: // Right and center sensors
      lastLineSeen = 1;
      turnRight();
      break;

    case 0b111: // All sensors on line (likely sharp curve)
      if (lastLineSeen == -1) {
        adjustLeft();
      } else if (lastLineSeen == 1) {
        adjustRight();
      } else {
        forward(); // fallback
      }
      break;

    default:
      motorStop();  // Unknown pattern
      break;
  }

  delay(20); // Prevent rapid switching
}
 