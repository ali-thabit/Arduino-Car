#include <IRremote.h>

char command;
int receiver_pin = 4;
IRrecv irrecv(receiver_pin);
decode_results results;

int in1 = 5;
int in2 = 6;
int in3 = 10;
int in4 = 11;

void setup() {
  Serial.begin(9600);
  irrecv.enableIRIn();
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
}

void loop() {
  if (irrecv.decode(&results)) {
    irrecv.resume();

    if (results.value == 0xFF18E7) { // Button 2: Forward
      digitalWrite(in1, 1);
      digitalWrite(in2, 0);
      digitalWrite(in3, 1);
      digitalWrite(in4, 0);
    } else if (results.value == 0xFF10EF) { // Button 4: Turn Left
      digitalWrite(in1, 1);
      digitalWrite(in2, 0);
      digitalWrite(in3, 0);
      digitalWrite(in4, 0);
    } else if (results.value == 0xFF30CF) { // Button 1: Rotate Left
      digitalWrite(in1, 1);
      digitalWrite(in2, 0);
      digitalWrite(in3, 0);
      digitalWrite(in4, 1);
    } else if (results.value == 0xFF5AA5) { // Button 6: Turn Right
      digitalWrite(in1, 0);
      digitalWrite(in2, 0);
      digitalWrite(in3, 1);
      digitalWrite(in4, 0);
    } else if (results.value == 0xFF7A85) { // Button 3: Rotate Right
      digitalWrite(in1, 0);
      digitalWrite(in2, 1);
      digitalWrite(in3, 1);
      digitalWrite(in4, 0);
    } else if (results.value == 0xFF4AB5) { // Button 8: Backward
      digitalWrite(in1, 0);
      digitalWrite(in2, 1);
      digitalWrite(in3, 0);
      digitalWrite(in4, 1);
    } else if (results.value == 0xFF38C7) { // Button 5: Stop
      digitalWrite(in1, 0);
      digitalWrite(in2, 0);
      digitalWrite(in3, 0);
      digitalWrite(in4, 0);
    }
  }
}