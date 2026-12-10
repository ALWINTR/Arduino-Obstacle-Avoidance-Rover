/*
 * Obstacle Avoidance Robot
 * Components:
 *   - Arduino Uno
 *   - HC-SR04 Ultrasonic Sensor
 *   - SG90 Micro Servo (panning mount)
 *   - L293D Motor Driver (IC or Breakout Module)
 *   - 2x DC Gear Motors
 */

#include <Servo.h>

// ======================== PIN DEFINITIONS ========================
// Ultrasonic Sensor (HC-SR04)
const int TRIG_PIN = A0;
const int ECHO_PIN = A1;

// Servo Motor
const int SERVO_PIN = 10;

// L293D Motor Driver
// Left Motor
const int ENA = 5;  // PWM speed control (optional, tie HIGH if not using PWM)
const int IN1 = 6;
const int IN2 = 7;

// Right Motor
const int ENB = 3;  // PWM speed control (optional, tie HIGH if not using PWM)
const int IN3 = 8;
const int IN4 = 9;

// ======================== CONFIGURATION ========================
const int DISTANCE_THRESHOLD = 25; // Distance in cm to trigger avoidance
const int MOTOR_SPEED = 180;        // Default PWM speed (0 - 255)
const int TURN_SPEED = 190;         // PWM speed during turns

// Servo scan angles
const int SERVO_CENTER = 90;
const int SERVO_RIGHT  = 20;
const int SERVO_LEFT   = 160;

Servo scanServo;

// ======================== SETUP ========================
void setup() {
  Serial.begin(9600);

  // Ultrasonic pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Motor pins
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Servo setup
  scanServo.attach(SERVO_PIN);
  scanServo.write(SERVO_CENTER);
  delay(500);

  stopMotors();
  Serial.println("Obstacle Avoidance Robot Initialized.");
}

// ======================== SENSOR FUNCTIONS ========================
// Measure distance using HC-SR04 with timeout handling
int readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout after 30ms (~5 meters max)
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return 400; // Out of range or no echo returned
  }

  int distanceCm = duration * 0.0343 / 2;
  return distanceCm;
}

// ======================== MOTOR FUNCTIONS ========================
void setSpeed(int speedLeft, int speedRight) {
  analogWrite(ENA, speedLeft);
  analogWrite(ENB, speedRight);
}

void moveForward() {
  setSpeed(MOTOR_SPEED, MOTOR_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  setSpeed(MOTOR_SPEED, MOTOR_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  setSpeed(TURN_SPEED, TURN_SPEED);
  // Left motor backward, Right motor forward
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  setSpeed(TURN_SPEED, TURN_SPEED);
  // Left motor forward, Right motor backward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  setSpeed(0, 0);
}

// ======================== SCANNING & AVOIDANCE ========================
void avoidObstacle() {
  // 1. Stop and back up slightly to create turning room
  stopMotors();
  delay(150);
  moveBackward();
  delay(300);
  stopMotors();
  delay(150);

  // 2. Scan Right
  scanServo.write(SERVO_RIGHT);
  delay(400);
  int rightDistance = readDistance();
  Serial.print("Right Distance: ");
  Serial.println(rightDistance);

  // 3. Scan Left
  scanServo.write(SERVO_LEFT);
  delay(500);
  int leftDistance = readDistance();
  Serial.print("Left Distance: ");
  Serial.println(leftDistance);

  // 4. Return to Center
  scanServo.write(SERVO_CENTER);
  delay(300);

  // 5. Decision logic: choose the clearer path
  if (rightDistance < DISTANCE_THRESHOLD && leftDistance < DISTANCE_THRESHOLD) {
    // Both sides blocked -> 180-degree turnaround
    Serial.println("Trapped! Turning around...");
    turnRight();
    delay(700);
  } else if (rightDistance >= leftDistance) {
    Serial.println("Turning Right...");
    turnRight();
    delay(400); // Adjust duration based on chassis turning rate
  } else {
    Serial.println("Turning Left...");
    turnLeft();
    delay(400);
  }

  stopMotors();
  delay(150);
}

// ======================== MAIN LOOP ========================
void loop() {
  int forwardDistance = readDistance();
  Serial.print("Distance: ");
  Serial.print(forwardDistance);
  Serial.println(" cm");

  if (forwardDistance > 0 && forwardDistance <= DISTANCE_THRESHOLD) {
    avoidObstacle();
  } else {
    moveForward();
  }

  delay(40); // Short cycle delay
}
