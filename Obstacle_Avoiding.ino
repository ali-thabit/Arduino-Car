#include <NewPing.h>
#include <Servo.h>

#define TRIG_PIN A4
#define ECHO_PIN A5
#define MAX_DISTANCE 200

NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);
Servo myservo;

boolean goesForward = false;
int distance = 100;

int in1 = 5;
int in2 = 6;
int in3 = 10;
int in4 = 11;

void setup() {
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  myservo.attach(9);
  myservo.write(115);
  delay(2000);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
  distance = readPing();
  delay(100);
}

void loop() {
  int distanceR = 0;
  int distanceL = 0;
  delay(40);

  if (distance <= 20) {
    moveStop();
    delay(100);
    moveBackward();
    delay(300);
    moveStop();
    delay(200);
    distanceR = lookRight();
    delay(200);
    distanceL = lookLeft();
    delay(200);

    if (distanceR >= distanceL) {
      turnRight();
      moveStop();
    } else {
      turnLeft();
      moveStop();
    }
  } else {
    moveForward();
  }
  distance = readPing();
}

int lookRight() {
  myservo.write(50);
  delay(500);
  int distance = readPing();
  delay(100);
  myservo.write(115);
  return distance;
}

int lookLeft() {
  myservo.write(170);
  delay(500);
  int distance = readPing();
  delay(100);
  myservo.write(115);
  return distance;
}

int readPing() {
  delay(70);
  int cm = sonar.ping_cm();
  if (cm == 0) {
    cm = 250;
  }
  return cm;
}

void moveStop() {
  digitalWrite(in4, 0);
  digitalWrite(in3, 0);
  digitalWrite(in2, 0);
  digitalWrite(in1, 0);
}

void moveForward() {
  digitalWrite(in4, 0);
  digitalWrite(in2, 0);
  digitalWrite(in3, 1);
  digitalWrite(in1, 1);
}

void moveBackward() {
  digitalWrite(in3, 0);
  digitalWrite(in1, 0);
  digitalWrite(in4, 1);
  digitalWrite(in2, 1);
}

void turnRight() {
  digitalWrite(in4, 1);
  digitalWrite(in2, 0);
  digitalWrite(in3, 0);
  digitalWrite(in1, 1);
  delay(300);
  moveForward();
}

void turnLeft() {
  digitalWrite(in4, 0);
  digitalWrite(in2, 1);
  digitalWrite(in1, 0);
  digitalWrite(in3, 1);
  delay(300);
  moveForward();
}