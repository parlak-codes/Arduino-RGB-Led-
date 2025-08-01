const byte ledPin = 9;
const byte interruptPin1 = 2;
const byte interruptPin2 = 18;
volatile byte state = LOW;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(interruptPin1, INPUT_PULLUP);
  pinMode(interruptPin2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(interruptPin1),blink,CHANGE);
  attachInterrupt(digitalPinToInterrupt(interruptPin2),yes,CHANGE);


}

void loop() {
  digitalWrite(ledPin, state);
}

void blink() {
  state = !state;
}
}
