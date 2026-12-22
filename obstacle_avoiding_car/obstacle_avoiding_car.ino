#include <Servo.h>
#include <NewPing.h>

// L298N control pins
const int LeftMotorForward   = 7;
const int LeftMotorBackward  = 6;
const int RightMotorForward  = 5;
const int RightMotorBackward = 4;

// Sensor pins
#define trig_pin A1
#define echo_pin A2
#define maximum_distance 200

// Tunable settings
const int OBSTACLE_CM      = 45;   // stop and avoid below this
const int SIDE_BLOCKED_CM  = 20;   // side considered blocked below this
const int TURN_MS          = 250;  // approx. 90 degree turn (adjust for battery/floor)
const int SERVO_CENTER     = 115;
const int SERVO_RIGHT      = 50;
const int SERVO_LEFT       = 170;

bool goesForward = false;
int distance = 100;

NewPing sonar(trig_pin, echo_pin, maximum_distance);
Servo servo_motor;

void setup() {
  Serial.begin(9600);

  pinMode(RightMotorForward, OUTPUT);
  pinMode(LeftMotorForward, OUTPUT);
  pinMode(LeftMotorBackward, OUTPUT);
  pinMode(RightMotorBackward, OUTPUT);

  servo_motor.attach(10);
  servo_motor.write(SERVO_CENTER);
  delay(2000);

  for (int i = 0; i < 4; i++) distance = readPing();  // warm up sensor
}

void loop() {
  distance = readPing();

  // Confirm obstacle with a second reading to ignore noise
  if (distance <= OBSTACLE_CM) {
    distance = readPing();
  }

  if (distance <= OBSTACLE_CM) {
    moveStop();
    delay(300);
    moveBackward();
    delay(400);
    moveStop();
    delay(300);

    int distanceRight = lookRight();
    delay(200);
    int distanceLeft = lookLeft();
    delay(200);

    if (distanceRight < SIDE_BLOCKED_CM && distanceLeft < SIDE_BLOCKED_CM) {
      turnAround();
    } else if (distanceRight >= distanceLeft) {
      turnRight();
    } else {
      turnLeft();
    }
  } else {
    moveForward();
  }
}

int lookRight() {
  servo_motor.write(SERVO_RIGHT);
  delay(500);
  int d = readPing();
  Serial.print("Right: ");
  Serial.println(d);
  servo_motor.write(SERVO_CENTER);
  delay(300);
  return d;
}

int lookLeft() {
  servo_motor.write(SERVO_LEFT);
  delay(500);
  int d = readPing();
  Serial.print("Left: ");
  Serial.println(d);
  servo_motor.write(SERVO_CENTER);
  delay(300);
  return d;
}

int readPing() {
  delay(40);                 // NewPing needs >= 29 ms between pings
  int cm = sonar.ping_cm();
  if (cm == 0) cm = 250;     // 0 = no echo, treat as clear
  return cm;
}

void moveStop() {
  goesForward = false;
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(RightMotorBackward, LOW);
  digitalWrite(LeftMotorBackward, LOW);
}

void moveForward() {
  if (!goesForward) {
    goesForward = true;
    digitalWrite(LeftMotorBackward, LOW);
    digitalWrite(RightMotorBackward, LOW);
    digitalWrite(LeftMotorForward, HIGH);
    digitalWrite(RightMotorForward, HIGH);
  }
}

void moveBackward() {
  goesForward = false;
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(LeftMotorBackward, HIGH);
  digitalWrite(RightMotorBackward, HIGH);
}

void turnRight() {
  goesForward = false;
  digitalWrite(LeftMotorBackward, LOW);
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(LeftMotorForward, HIGH);
  digitalWrite(RightMotorBackward, HIGH);
  delay(TURN_MS);
  moveStop();
}

void turnLeft() {
  goesForward = false;
  digitalWrite(LeftMotorForward, LOW);
  digitalWrite(RightMotorBackward, LOW);
  digitalWrite(LeftMotorBackward, HIGH);
  digitalWrite(RightMotorForward, HIGH);
  delay(TURN_MS);
  moveStop();
}

void turnAround() {
  goesForward = false;
  digitalWrite(LeftMotorBackward, LOW);
  digitalWrite(RightMotorForward, LOW);
  digitalWrite(LeftMotorForward, HIGH);
  digitalWrite(RightMotorBackward, HIGH);
  delay(TURN_MS * 2);
  moveStop();
}
