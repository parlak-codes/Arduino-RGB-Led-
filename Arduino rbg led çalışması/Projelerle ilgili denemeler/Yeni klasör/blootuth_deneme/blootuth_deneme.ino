 #include <Servo.h>
Servo G_servo;       // Gaz servosu (vana)
Servo S_servo;       // Su servosu (vana)
int elektrik_led = 9;
int gaz_led = 15;
int su_led = 14;
int veri;
 
void setup () {
  pinMode(elektrik_led, OUTPUT);          // Su ledi çıkış olarak ayarlama
  pinMode(gaz_led, OUTPUT);       // Gaz ledi çıkış olarak ayarlama
  pinMode(elektrik_led, OUTPUT);  // Elektirik ledi çıkış olarak ayarlama
  Serial.begin(9600);
  S_servo.attach(21);             // Su servo = 4.pin
  G_servo.attach(11);             // Gaz servo = 3.pin

}

void loop () {
  if(Serial.available()) {
     veri = Serial.read(); }
  
  
  if(veri == ('E')) {
    digitalWrite(elektrik_led, HIGH);
    digitalWrite(su_led, LOW);
    S_servo.write(0);
    digitalWrite(gaz_led, LOW);
    G_servo.write(0);
  }
  if(veri == 'S') {
    digitalWrite(elektrik_led, LOW); 
    digitalWrite(su_led, HIGH);
    S_servo.write(90);
    digitalWrite(gaz_led, LOW); }
    
  if(veri == 'G') {
    digitalWrite(elektrik_led, LOW);
    digitalWrite(su_led, LOW);
    digitalWrite(gaz_led, HIGH);
    G_servo.write(90);
  }
  if(veri == 'A') {
    digitalWrite(elektrik_led, HIGH);
    digitalWrite(su_led, HIGH);
    S_servo.write(90);
    digitalWrite(gaz_led, HIGH);
    G_servo.write(90); 
  }
  if(veri == 'K'){
    digitalWrite(elektrik_led, LOW);
    digitalWrite(su_led, LOW);
    S_servo.write(0);
    digitalWrite(gaz_led, LOW);
    G_servo.write(0);
  }
  if(veri == 'V') {
    digitalWrite(elektrik_led, LOW);
    digitalWrite(su_led, HIGH);
    S_servo.write(90);
    digitalWrite(gaz_led, HIGH);
    G_servo.write(90);

  }
 }
