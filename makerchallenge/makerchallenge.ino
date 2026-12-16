// Pin Setup
#define LED_ONBOARD 2

void setup() {
  // Setup of Pin Modes
  pinMode(LED_ONBOARD,OUTPUT);
  startupBlink();
}

void loop() {
  // put your main code here, to run repeatedly:

}

void startupBlink () {
  digitalWrite(LED,HIGH);
  delay(500);
  digitalWrite(LED,LOW);
  delay(500);
  digitalWrite(LED,HIGH);
  delay(500);
  digitalWrite(LED,LOW);
}