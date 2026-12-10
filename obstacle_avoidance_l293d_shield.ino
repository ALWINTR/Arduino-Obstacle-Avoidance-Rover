/*
 * Obstacle Avoidance Robot with L293D Motor Driver Shield
 *
 * Requirements:
 *   - Adafruit Motor Shield Library v1 (AFMotor.h)
 *     Install via Arduino IDE: Sketch -> Include Library -> Manage Libraries -> search "Adafruit Motor Shield V1"
 *
 * Connections on the Shield:
 *   - Left Motor:  Terminal M1
 *   - Right Motor: Terminal M2
 *   - Servo Motor: SERVO_1 port (Connected internally to Arduino Pin 10)
 *   - HC-SR04 Trig: Analog Pin A0
 *   - HC-SR04 Echo: Analog Pin A1
 *   - HC-SR04 VCC:  5V
 *   - HC-SR04 GND:  GND
 */

#include <AFMotor.h>
#include <Servo.h>

// ======================== PIN DEFINITIONS ========================
const int TRIG_PIN = A0;
const int ECHO_PIN = A1;
const int SERVO_PIN = 10; // SERVO_1 header on L293D shield

// ======================== HARDWARE OBJECTS ========================
AF_DCMotor motorLeft(1);  // Motor plugged into M1
AF_DCMotor motorRight(2); // Motor plugged into M2
Servo scanServo;

// ======================== CONFIGURATION ========================
const int DISTANCE_THRESHOLD = 25; // cm
const int SPEED_NORMAL = 180;       // 0 to 255
const int SPEED_TURN   = 190;       // 0 to 255

const int SERVO_CENTER = 90;
const int SERVO_RIGHT  = 20;
const int SERVO_LEFT   = 160;

// ======================== SETUP ========================
void setup() {
  Serial.begin(9600);

  // Ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Attach servo to SERVO_1 (Pin 10)
  scanServo.attach(SERVO_PIN);
  scanServo.write(SERVO_CENTER);
  delay(500);

  // Initialize motors
  motorLeft.setSpeed(SPEED_NORMAL);
  motorRight.setSpeed(SPEED_NORMAL);
  stopMotors();

  Serial.println("L293D Shield Obstacle Avoidance Robot Ready.");
}

// ======================== SENSOR READING ========================
int readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout (~5m max)
  if (duration == 0) return 400; // Open path / no echo

  return duration * 0.0343 / 2;
}

// ======================== MOTOR CONTROLS ========================
void moveForward() {
  motorLeft.setSpeed(SPEED_NORMAL);
  motorRight.setSpeed(SPEED_NORMAL);
  motorLeft.run(FORWARD);
  motorRight.run(FORWARD);
}

void moveBackward() {
  motorLeft.setSpeed(SPEED_NORMAL);
  motorRight.setSpeed(SPEED_NORMAL);
  motorLeft.run(BACKWARD);
  motorRight.run(BACKWARD);
}

void turnLeft() {
  motorLeft.setSpeed(SPEED_TURN);
  motorRight.setSpeed(SPEED_TURN);
  motorLeft.run(BACKWARD);
  motorRight.run(FORWARD);
}

void turnRight() {
  motorLeft.setSpeed(SPEED_TURN);
  motorRight.setSpeed(SPEED_TURN);
  motorLeft.run(FORWARD);
  motorRight.run(BACKWARD);
}

void stopMotors() {
  motorLeft.run(RELEASE);
  motorRight.run(RELEASE);
}

// ======================== OBSTACLE AVOIDANCE ========================
void avoidObstacle() {
  // 1. Stop and back up slightly
  stopMotors();
  delay(150);
  moveBackward();
  delay(300);
  stopMotors();
  delay(150);

  // 2. Look right
  scanServo.write(SERVO_RIGHT);
  delay(400);
  int rightDist = readDistance();
  Serial.print("Right: ");
  Serial.println(rightDist);

  // 3. Look left
  scanServo.write(SERVO_LEFT);
  delay(500);
  int leftDist = readDistance();
  Serial.print("Left: ");
  Serial.println(leftDist);

  // 4. Center the servo
  scanServo.write(SERVO_CENTER);
  delay(300);

  // 5. Navigate based on scans
  if (rightDist < DISTANCE_THRESHOLD && leftDist < DISTANCE_THRESHOLD) {
    // Both directions blocked -> turn around
    Serial.println("Both blocked! Turning around...");
    turnRight();
    delay(750);
  } else if (rightDist >= leftDist) {
    Serial.println("Turning Right...");
    turnRight();
    delay(400);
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
  int distance = readDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= DISTANCE_THRESHOLD) {
    avoidObstacle();
  } else {
    moveForward();
  }

  delay(40);
}
