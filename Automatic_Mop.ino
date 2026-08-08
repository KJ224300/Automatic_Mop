#include <Servo.h>

// ==================================================
// PIN DEFINITIONS
// ==================================================

// Ultrasonic Sensor
#define TRIG_PIN 9
#define ECHO_PIN 10

// Servo
#define SERVO_PIN 8

// L298N Motor Driver
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 5

Servo scanner;

// ==================================================
// DISTANCE SETTINGS (in cm)
// ==================================================

// If object is closer than this, back away
const int TOO_CLOSE = 20;

// If object is farther than this, move towards it
const int FOLLOW_DISTANCE = 80;

// ==================================================
// SETUP
// ==================================================

void setup() {

  Serial.begin(9600);

  // Ultrasonic Sensor Pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Motor Driver Pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Attach servo to D8
  scanner.attach(SERVO_PIN);

  // Start by looking straight ahead
  scanner.write(90);

  // Ensure motors are stopped
  stopRobot();

  delay(1000);
}

// ==================================================
// MAIN LOOP
// ==================================================

void loop() {

  // ----------------------------
  // Scan Left
  // ----------------------------
  int leftDist = scanAtAngle(30);

  // ----------------------------
  // Scan Center
  // ----------------------------
  int centerDist = scanAtAngle(90);

  // ----------------------------
  // Scan Right
  // ----------------------------
  int rightDist = scanAtAngle(150);

  // Print values to Serial Monitor
  Serial.print("Left: ");
  Serial.print(leftDist);

  Serial.print(" | Center: ");
  Serial.print(centerDist);

  Serial.print(" | Right: ");
  Serial.println(rightDist);

  // ==================================================
  // Determine which direction has the closest object
  // ==================================================

  int minDist = centerDist;

  // 0 = center
  // 1 = left
  // 2 = right
  int direction = 0;

  if (leftDist < minDist) {
    minDist = leftDist;
    direction = 1;
  }

  if (rightDist < minDist) {
    minDist = rightDist;
    direction = 2;
  }

  // ==================================================
  // DECISION MAKING
  // ==================================================

  // Nothing detected nearby
  if (minDist > 200) {
    stopRobot();
    return;
  }

  // Object is too close
  if (minDist < TOO_CLOSE) {
    moveBackward();
    delay(300);
    stopRobot();
    return;
  }

  // Object is within comfortable range
  if (minDist <= FOLLOW_DISTANCE) {
    stopRobot();
    return;
  }

  // ==================================================
  // Object is far away
  // Move towards it
  // ==================================================

  if (direction == 1) {

    // Object is on left
    turnLeft();
    delay(250);

  }
  else if (direction == 2) {

    // Object is on right
    turnRight();
    delay(250);

  }
  else {

    // Object is straight ahead
    moveForward();
    delay(300);
  }

  stopRobot();
}

// ==================================================
// SCAN AT SPECIFIC ANGLE
// ==================================================

int scanAtAngle(int angle) {

  scanner.write(angle);

  // Give servo time to move
  delay(300);

  return getDistance();
}

// ==================================================
// ULTRASONIC DISTANCE FUNCTION
// ==================================================

int getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // No echo received
  if (duration == 0)
    return 999;

  int distance = duration * 0.034 / 2;

  return distance;
}

// ==================================================
// MOTOR FUNCTIONS
// ==================================================

void moveForward() {

  // Both motors forward

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {

  // Both motors backward

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {

  // Left motor backward
  // Right motor forward

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {

  // Left motor forward
  // Right motor backward

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {

  // Stop both motors

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}