#include <ESP32ServoController.h>

using namespace MDO::ESP32ServoController;

ServoController ServoConveyer, ServoPeanutWheel;

// Process Variables
bool endOfTrackReached = 0;

// === uC-Pin-Setup ===
#define LED_ONBOARD 2
#define SERVO_CONTROL_PEANUT_WHEEL 10
#define SERVO_CONTROL_CONVEYER 11

// === STARTUP ==========================================================================================
void setup() {
  startupBlink();

  // init Converyer-Servo
  BestAvailableFactory oTimerChannelFactory;
  ServoFactoryDecorator oFactoryDecorator(oTimerChannelFactory);  // ServoFactoryDecorator definiert Servo-Frequenz und weiteres
  ServoPeanutWheel.begin(oFactoryDecorator, SERVO_CONTROL_PEANUT_WHEEL);
  ServoConveyer.begin(oFactoryDecorator, SERVO_CONTROL_CONVEYER);
}

// === OPERATIONAL ======================================================================================
void loop() {
  // running the Conveyer
  for (pos = 0; pos <= 360; pos += 1) { // goes from 0 degrees to 180 degrees in steps of 1 degree
    ServoConveyer.moveTo(pos, 0, false);          // tell servo to go to position in variable 'pos'
    delay(15);                          // waits 15ms for the servo to reach the position

    // TODO this condition needs to be triggered by a sensor input signal
    if(endOfTrackReached) {
      break;
      }
  }

  // running the peanut dispenser
  for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees in steps of 1 degree
    ServoPeanutWheel.moveTo(pos, 0, false);        // tell servo to go to position in variable 'pos'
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