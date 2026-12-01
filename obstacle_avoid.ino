
/*
  OBSTACLE AVOIDING ROBOT
  Arduino Uno + 2 BTS7960 + HC-SR04
  4WD: two motors on each side
*/

// ---------- ULTRASONIC SENSOR ----------
#define TRIG_PIN 2
#define ECHO_PIN 3

// ---------- LEFT BTS7960 ----------
#define LEFT_RPWM 5
#define LEFT_LPWM 6
#define LEFT_REN  7
#define LEFT_LEN  8

// ---------- RIGHT BTS7960 ----------
#define RIGHT_RPWM 9
#define RIGHT_LPWM 10
#define RIGHT_REN  11
#define RIGHT_LEN  12

// ---------- SETTINGS ----------
int motorSpeed = 170;       // 0 to 255
int reverseSpeed = 150;
int turnSpeed = 170;

const int safeDistance = 25; // cm

// ---------- MOTOR CONTROL ----------
// Positive = forward, negative = reverse
void setMotor(int speedValue, int rpwm, int lpwm) {

  speedValue = constrain(speedValue, -255, 255);

  if (speedValue > 0) {
    analogWrite(rpwm, speedValue);
    analogWrite(lpwm, 0);
  }
  else if (speedValue < 0) {
    analogWrite(rpwm, 0);
    analogWrite(lpwm, -speedValue);
  }
  else {
    analogWrite(rpwm, 0);
    analogWrite(lpwm, 0);
  }
}

// leftSpeed and rightSpeed range from -255 to 255
void moveRobot(int leftSpeed, int rightSpeed) {

  setMotor(leftSpeed, LEFT_RPWM, LEFT_LPWM);
  setMotor(rightSpeed, RIGHT_RPWM, RIGHT_LPWM);
}

void stopRobot() {
  moveRobot(0, 0);
}

void forward() {
  moveRobot(motorSpeed, motorSpeed);
}

void reverseRobot() {
  moveRobot(-reverseSpeed, -reverseSpeed);
}

void turnLeft() {
  moveRobot(-turnSpeed, turnSpeed);
}

void turnRight() {
  moveRobot(turnSpeed, -turnSpeed);
}

// ---------- DISTANCE MEASUREMENT ----------
long getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return 400; // No echo detected
  }

  long distance = duration * 0.0343 / 2;

  return distance;
}

// ---------- SETUP ----------
void setup() {

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LEFT_RPWM, OUTPUT);
  pinMode(LEFT_LPWM, OUTPUT);
  pinMode(LEFT_REN, OUTPUT);
  pinMode(LEFT_LEN, OUTPUT);

  pinMode(RIGHT_RPWM, OUTPUT);
  pinMode(RIGHT_LPWM, OUTPUT);
  pinMode(RIGHT_REN, OUTPUT);
  pinMode(RIGHT_LEN, OUTPUT);

  // Enable both BTS7960 drivers
  digitalWrite(LEFT_REN, HIGH);
  digitalWrite(LEFT_LEN, HIGH);

  digitalWrite(RIGHT_REN, HIGH);
  digitalWrite(RIGHT_LEN, HIGH);

  stopRobot();
  delay(1000);

  Serial.println("Obstacle Avoiding Robot Ready");
}

// ---------- MAIN LOOP ----------
void loop() {

  long distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > safeDistance) {

    forward();
  }
  else {

    // Obstacle detected
    stopRobot();
    delay(300);

    // Move backward
    reverseRobot();
    delay(500);

    stopRobot();
    delay(300);

    // Turn right to avoid obstacle
    turnRight();
    delay(650);

    stopRobot();
    delay(300);
  }

  delay(50);
}
