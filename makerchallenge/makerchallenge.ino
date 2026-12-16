#include "ESP32Servo.h"

Servo converyerServo;
Servo peanutwheelServo;

bool endOfTrackReached = 0;

// === uC-Pin-Setup ===
#define LED_ONBOARD 2
#define SERVO_CONTROL_PEANUT_WHEEL 10
#define SERVO_CONTROL_CONVEYER 11

// === STARTUP ==========================================================================================
void setup() {
  startupBlink();

  // init Converyer-Servo
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  peanutwheelServo.setPeriodHertz(50);                              // standard 50 hz servo
  peanutwheelServo.attach(SERVO_CONTROL_PEANUT_WHEEL, 500, 2400);
  converyerServo.setPeriodHertz(50);
  converyerServo.attach(SERVO_CONTROL_CONVEYER, 500, 2400);
}

// === OPERATIONAL ======================================================================================
void loop() {
  // running the Conveyer
  for (pos = 0; pos <= 360; pos += 1) { // goes from 0 degrees to 180 degrees in steps of 1 degree
    converyerServo.write(pos);          // tell servo to go to position in variable 'pos'
    delay(15);                          // waits 15ms for the servo to reach the position

    // TODO this condition needs to be triggered by a sensor input signal
    if(endOfTrackReached) {
      break;
      }
  }

  // running the peanut dispenser
  for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees in steps of 1 degree
    peanutwheelServo.write(pos);        // tell servo to go to position in variable 'pos'
    delay(15);                          // waits 15ms for the servo to reach the position
  }
}

// === FUNCTIONS ========================================================================================
void startupBlink () {
  pinMode(LED_ONBOARD,OUTPUT);
  
  digitalWrite(LED,HIGH);
  delay(500);
  digitalWrite(LED,LOW);
  delay(500);
  digitalWrite(LED,HIGH);
  delay(500);
  digitalWrite(LED,LOW);
}