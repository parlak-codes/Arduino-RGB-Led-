#include <dht11.h>
#include <Servo.h>
#include <IRremote.h>


Servo G_servo;       // Gaz servosu (vana)
Servo S_servo;       // Su servosu (vana)
int kumandaPin = 12;
int su_led = 14;             // Su led = 14
int gaz_led = 15;            // Gaz led = 15
int elektrik_led = 9;       // Elektrik = 9
int hava_led = 10;           // Hava değişkeni = 10

IRrecv kumanda (kumandaPin);
decode_results sonuclar;

void setup() {
   S_servo.attach(21);              
   G_servo.attach(11);             
   kumanda.enableIRIn();
   pinMode(su_led, OUTPUT);
   pinMode(gaz_led, OUTPUT);
   pinMode(elektrik_led, OUTPUT);
   pinMode(hava_led, OUTPUT);
   Serial.begin(9600);
   S_servo.write(0);                   
   G_servo.write(0);                 
}

void loop() {
  
  if(kumanda.decode(&sonuclar)) {
    Serial.print("Tuş kodu :  ");
    Serial.println(sonuclar.value, HEX);
    kumanda.resume();


    if(sonuclar.value ==0xFFA25D) {
      digitalWrite(hava_led, HIGH);
    }
    if(sonuclar.value ==0xFF629D) {
      digitalWrite(elektrik_led, HIGH);
    }
    if(sonuclar.value ==0xFFE21D) {
      digitalWrite(gaz_led, HIGH);
      G_servo.write(90);
    }
    if(sonuclar.value ==0xFF22DD) {
      digitalWrite(su_led, HIGH);
      S_servo.write(90);  
    }
    if(sonuclar.value ==0xFF6897) {
      digitalWrite(elektrik_led, HIGH);
      digitalWrite(gaz_led, HIGH);
      digitalWrite(su_led, HIGH);
      S_servo.write(90); 
      G_servo.write(90); 
    }
    if(sonuclar.value ==0xFFB04F) {
      digitalWrite(elektrik_led, LOW);
      digitalWrite(gaz_led, LOW);
      digitalWrite(su_led, LOW);
      S_servo.write(0); 
      G_servo.write(0); 
    }
    if(sonuclar.value ==0xFF9867) {
      digitalWrite(hava_led,  LOW);
    }
    if(sonuclar.value ==0xFF02FD) {
      digitalWrite(elektrik_led, LOW);
    }
    if(sonuclar.value ==0xFFC23D) {
      digitalWrite(gaz_led, LOW);
      G_servo.write(0);
    }
    if(sonuclar.value ==0xFFE01F) {
      digitalWrite(su_led, LOW);
      S_servo.write(0);
    }
    if(sonuclar.value ==0xFF18E7) {
      digitalWrite(gaz_led, HIGH);
      G_servo.write(90);
      digitalWrite(su_led, HIGH);
      S_servo.write(90);
    }
    if(sonuclar.value ==0xFF4AB5) {
      digitalWrite(gaz_led, LOW);
      G_servo.write(0);
      digitalWrite(su_led, LOW);
      S_servo.write(0);
    }
    
  }
  delay(100);
  
}
