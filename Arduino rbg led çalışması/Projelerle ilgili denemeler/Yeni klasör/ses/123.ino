int ses = A3;
int e_led = 9;
int g_led = 15;
int s_led = 14;  

void setup() {
  pinMode(e_led, OUTPUT);
  pinMode(g_led, OUTPUT);
  pinMode(s_led, OUTPUT);
  Serial.begin(9600);
   
}

void loop() {
  Serial.println(analogRead(ses));
  delay(300);

  if (analogRead(ses)>375) {
    digitalWrite(e_led, 1);
    digitalWrite(g_led, 1);
    digitalWrite(s_led, 1);
    delay(1000);
//    if (analogRead(ses)<365) {
//    digitalWrite(e_led, 0);
//    digitalWrite(g_led, 0);
//    digitalWrite(s_led, 0);
//    }
  }


//  
//  if (analogRead(ses)>400) {
//    digitalWrite(e_led, 0);
//    digitalWrite(g_led, 0);
//    digitalWrite(s_led, 0);
//    delay(100);
//  }



//    delay(2000);
//    digitalWrite(e_led, 0);
//    digitalWrite(g_led, 0);
//    digitalWrite(s_led, 0);
// 
//  if (analogRead(ses)>675) {
//    digitalWrite(e_led, 1);
//    digitalWrite(g_led, 1);
//    digitalWrite(s_led, 0);
//  }
//
//  if (analogRead(ses)>685) {
//    digitalWrite(e_led, 1);
//    digitalWrite(g_led, 1);
//    digitalWrite(s_led, 1);
//  }








//    if(Serial.println(analogRead(ses))) {
     

//    if (analogRead(ses)<70) {
//     digitalWrite(elektrik_led, 0);
//     digitalWrite(gaz_led, 0);
//     digitalWrite(su_led, 0);
//  }
//
//    if (analogRead(ses)>83) {
//     digitalWrite(elektrik_led, 1);
//     digitalWrite(gaz_led, 1);
//     G_servo.write(90); 
//     digitalWrite(su_led, 1);
//     S_servo.write(90); 
//     delay(100);
//  }
// //} 
}
