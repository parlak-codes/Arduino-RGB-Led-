#include <IRremote.h>
#include <dht11.h>      // Dht kütüphane (yeni)
#include <Servo.h>      // Ser4vo kütüüüüphane

Servo G_servo;       // Gaz servosu (vana)
Servo S_servo;       // Su servosu (vana)
#define Dht_Pin 7    // DHT sensörünü tanımlama
dht11 dht_sensor;    // DHT sensör
int kumandaPin = 12;
IRrecv kumanda (kumandaPin);
decode_results sonuclar;
 

#define mqxx_analogPin A0     // Gaz sensör pini = A0
#define alevsensor A1         // Alev sensörü pini = A1
#define SUsensorPin A2        // Su sensörü pini = A2

#define buzzer 6              // Buzzer pini = 6
#define pir_sensor 8          // Pır sensör pini = 8
#define mz80_sensor 17        // MZ80 kızılötesi pini = 17

#define acil_led 5            // Acil_led durum 5
#define su_led 14             // Su led = 14
#define gaz_led 15            // Gaz led = 15
#define elektrik_led 9        // Elektrik = 9
int hava_led = 10;           // Hava değişkeni = 10
#define mz80_led 24           // MZ80 led = 20

#define su_buton  18          // Su buton = 18
#define gaz_buton 19          // Gaz buton = 19
#define elektrik_buton 2      // Elektrik buton = 2
#define hava_buton 3
 
int su_butdrm;                // Su buton durum
int gaz_butdrm;               // Gaz buton durum 
int elektrik_butdrm;
int hava_butdrm;
int veri;

int bayrak1 = 0;   // bayrak 1
int bayrak2 = 0;   // bayrak 2
int bayrak3 = 0;   // bayrak 3

int chk;                      // chk değişkeni
uint8_t hareket = 0;          // Hareket değişkeni = 0
uint8_t mesafe = 0;           // Mesafe değişkeni
uint8_t esikDegeri = 100;     // Su eşik değeri = 100

uint16_t alev_durum;          // Alev Durum değişkeni (analog 10 bit olduğu için 16 bit değişken yazdık)
uint16_t mqxx_deger;          // Mqxx değişkeni (analog 10 bit olduğu için 16 bit değişken yazdık)

bool gaz_durum, elektrik_durum, su_durum, su_alarmi;

int btn_etki_E = 0;     // Buton etki elektrik = 0
int btn_etki_G = 0;     // Buton etki gaz = 0
int btn_etki_S = 0;     // Buton etki su = 0
int btn_etki_H = 0;

const byte interruptPin1 = 2;      // İnterrupt 2 = ELEKTRİK
const byte interruptPin2 = 19;     // İnterrupt 19 = GAZ 
const byte interruptPin3 = 18;     // İnterrupt 18 = SU
const byte interruptPin4 = 3;

volatile byte stateE = LOW;
volatile byte stateG = LOW;
volatile byte stateS = LOW;
volatile byte stateH = LOW;



void Acil_led(){
  for(uint8_t i=0;i<4;i++){   //döngü
    digitalWrite(acil_led, HIGH);
    delay(50);
    digitalWrite(acil_led, LOW);
    delay(50);
  }
}

void setup(){
  Serial.begin(9600);             // Serial port başlama 9600
  S_servo.attach(21);             // Su servo = 4.pin
  G_servo.attach(11);             // Gaz servo = 3.pin
  pinMode(buzzer, OUTPUT);        // Buzzerı çıkış olarak ayarlama
  pinMode(acil_led, OUTPUT);      // Acil ledi çıkış olarak ayarlama
  pinMode(su_led, OUTPUT);        // Su ledi çıkış olarak ayarlama
  pinMode(gaz_led, OUTPUT);       // Gaz ledi çıkış olarak ayarlama
  pinMode(elektrik_led, OUTPUT);  // Elektirik ledi çıkış olarak ayarlama
  pinMode(hava_led, OUTPUT);      // Hava değişkenini çıkış olarak ayarlama
  pinMode(mz80_led, OUTPUT);      // MZ80 ledi çıkış olarak ayarlama 
  pinMode(mz80_sensor, INPUT);    // Mz80 ledi giriş olarak ayarlama
  
  pinMode(su_buton, INPUT);             // Su butonunu giriş olarak ayarlama
  pinMode(gaz_buton, INPUT);            // Gaz butonunu giriş olarak ayarlama
  pinMode(elektrik_buton, INPUT);       //  Elektrik butonunu giriş olarak ayarlama
  pinMode(hava_buton, INPUT);
  kumanda.enableIRIn();
  
  S_servo.write(90);                 // Su servosunun (vana) başlangıç açısını 90 yap    
  G_servo.write(90);                 // Gaz servosunun (vana) başlandıç açısını 90 yap
  digitalWrite(elektrik_led, HIGH);  // Elektriği başlangıçta yüksek yap
  digitalWrite(gaz_led, HIGH);       // Gazı başlangıçta yüksek yap
  digitalWrite(su_led, HIGH);        // Suyu başlangıçta yüksek yap
  digitalWrite(acil_led, LOW);       // Acili başlangıçta düşük yap
  digitalWrite(hava_led, LOW);       // Hava değişkenini başlangıçta düşük yap
  digitalWrite(buzzer, LOW);         // Buzzerı başlangıçta düşük yap

  pinMode(interruptPin1, INPUT_PULLUP);
  pinMode(interruptPin2, INPUT_PULLUP);
  pinMode(interruptPin3, INPUT_PULLUP);
  pinMode(interruptPin4, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(interruptPin1),butY,HIGH);
  attachInterrupt(digitalPinToInterrupt(interruptPin2),butW,HIGH);
  attachInterrupt(digitalPinToInterrupt(interruptPin3),butB,HIGH);
 
} // void setup bitiş

void loop(){ 

  stateE = digitalRead(9);
  stateG = digitalRead(15);
  stateS = digitalRead(14);
  stateS = digitalRead(10);
  
   if((su_alarmi == 0)&&(mqxx_deger < 250)){
    digitalWrite(acil_led, LOW);       // Acili düşük yap
    digitalWrite(hava_led, LOW);       // Hava led değişkenini düşük yap
    digitalWrite(buzzer, LOW);         // Buzzerı başlangıçta düşük yap
   }
   if((su_alarmi == 0)&&(mqxx_deger < 330)&&(btn_etki_E < 1)){
    digitalWrite(elektrik_led, HIGH);  // Elektriği yüksek yap
    digitalWrite(buzzer, LOW);
   }
   if((su_alarmi == 0)&&(mqxx_deger < 330)&&(btn_etki_G < 1)){
    G_servo.write(90);                 // Gaz servosunun açısını 90 yap
    digitalWrite(gaz_led, HIGH);       // Gazı yüksek yap
    digitalWrite(buzzer, LOW);
   }
   if((su_alarmi == 0)&&(mqxx_deger < 330)&&(btn_etki_S < 1)){
    S_servo.write(90);                 // Su servosunun açısını 90 yap    
    digitalWrite(su_led, HIGH);        // Suyu yüksek yap
    digitalWrite(buzzer, LOW);
   }
//----------------------------------------------------------------------- 

  if(Serial.available()) {
     veri = Serial.read();
  }

  if(veri == 'E') {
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
    digitalWrite(gaz_led, LOW);
    G_servo.write(0);
  }
  if(veri == 'G') {
    digitalWrite(elektrik_led, LOW);
    digitalWrite(su_led, LOW);
    S_servo.write(0);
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

//--------------------------------------------------------------------
     
    alev_durum = analogRead(alevsensor);   // Alev sensörünü oku
    hareket = digitalRead(pir_sensor);     // pır sensörünü oku
    int chk = dht_sensor.read(Dht_Pin);    // Dht sensörünü oku
    mesafe  = digitalRead(mz80_sensor);    // MZ80 sensörünü oku
    Serial.print(mesafe);                  // Serial porta bilgiyi yazdır

    
 
    //////////////////////////////////////////////////////
    if(mesafe==1){  //eğer ise                     // MZ80 SENSÖRÜ   
      digitalWrite(mz80_led, HIGH);      // MZ80 sensörünü yüksek yap 
      Serial.println(" Kapı Açık ");     // Serial porta "Kapı açık" yazdır
    }
    else{   //değil ise
      digitalWrite(mz80_led, LOW);       // MZ80 ledini düşük yap
    }
   ///////////////////////////////////////////////////////

   
     
     Serial.print("\t");                                // Bir tab boşluk bırak
     Serial.print("Nem Orani (%): ");                   // S.p. Nem oranını yazdır
     Serial.println((float)dht_sensor.humidity, 2);
     delay(1000);                                       // 2 saniye bekle
     Serial.print("\t");                                // Bir tab boşluk
     Serial.print("Sicaklik (Celcius): ");              // S.p. Sıcaklık derecesini yazdır
     Serial.println((float)dht_sensor.temperature, 2);
     delay(1000);                                       // 2 saniye bekle

     mqxx_deger = analogRead(mqxx_analogPin);           // Gaz sensörünü oku
     Serial.print("Gaz = ");                            // S.p. Gaz= DEĞER yazdır
     Serial.println(mqxx_deger);                  

    if(hareket==HIGH && analogRead(mqxx_analogPin) > 200){            // ETRAFTA GAZ VAR KISMI \\
      digitalWrite(buzzer, HIGH);         // Buzzerı yüksek yap
      Serial.println("Etrafta Gaz Var");  // S.p. ("Etrafta Gaz Var") yazdır
      digitalWrite(acil_led, HIGH);       // Acil ledi yüksek yap
      delay(100);    
    }


  while (mqxx_deger > 300){  // Tehlike aralığı(değer)               * // GAZ TEHLİKESİ "WHİLE" \\ *
     Serial.println(mqxx_deger);      
     digitalWrite(buzzer, HIGH);      // Buzzerı yüksek yap
     Serial.println("           DİKKAT TEHLİKELİ              ");
     Serial.println("\t");   //bir tab boşluk
     Serial.println(" Havalandırma çalışıyor ");
     digitalWrite(hava_led, HIGH);        // Havayı yüksek yap
     digitalWrite(elektrik_led, LOW);     // Elektriği düşük yap
     digitalWrite(su_led, LOW);           // Suyu düşük yap
     S_servo.write(0);                    // Su servosunun açısını 0 yap
     digitalWrite(gaz_led, LOW);          // Gazı düşük yap
     G_servo.write(0);                    // Gaz servosunu düşük yap
     btn_etki_E = 0;           // Elektrik butonun etkisini 0 yap
     btn_etki_G = 0;           // Gaz butonun etkisini 0 yap
     btn_etki_S = 0;           // Su butonun etkisini 0 yap
     Acil_led();
     mqxx_deger = analogRead(mqxx_analogPin);
     delay(700);
     digitalWrite(buzzer, LOW);
  }
  
   while(alev_durum > 999){          // YANGIN KOMUTU
     Serial.println(  " YANGIN VAR ! "  );
     S_servo.write(0);                  // Su servosunun açısını 0 yap
     G_servo.write(0);                  // Gaz servosunu açısnı 0 yap
     digitalWrite(buzzer, HIGH);        // Buzzerı yüksek yap
     digitalWrite(elektrik_led, LOW);   // Elektiriği düşük yap
     digitalWrite(su_led, LOW);         // Suyu düşük yap
     digitalWrite(gaz_led, LOW);        // Gazı düşük yap
     digitalWrite(hava_led, HIGH);      // Havalandırmayı yüksek yap
     Acil_led();
     alev_durum = analogRead(alevsensor);
     Serial.println(alev_durum);        // Serial porta alevin durumunu yaz
     digitalWrite(buzzer, LOW);
  }   
   
  while(analogRead(SUsensorPin) > esikDegeri && su_alarmi == 0){  // SU SENSÖR 
    Serial.print("\t");                       // Bir tab boşluk
    Serial.println(" EVİ SU BASIYOR ! ");     // Serial porta EVİ SU BASIYOR yazdır
    delay(100);          
    Serial.println(" Vanalar kapatıldı ");    // Serial porta Vanalar kapatıldı yazdır
    digitalWrite(buzzer, HIGH);               // Buzzerı yüksek yap
    digitalWrite(elektrik_led, LOW);          // Elektriği düşük yap
    digitalWrite(su_led, LOW);                // Suyu düşük yap
    digitalWrite(gaz_led, LOW);               // Gazı düşük yap
    digitalWrite(acil_led, HIGH);             // Acil ledi yüksek yap
    btn_etki_E = 0;           // Elektrik butonun etkisini 0 yap
    btn_etki_G = 0;           // Gaz butonun etkisini 0 yap
    btn_etki_S = 0;           // Su butonun etkisini 0 yap
    delay(50);
    digitalWrite(acil_led, LOW);    // Acil ledi düşük yap
    delay(50);
    digitalWrite(acil_led, HIGH);   // Acil ledi yüksek yap
    delay(50);
    digitalWrite(acil_led, LOW);    // Acil ledi düşük yap
    delay(1000);
    digitalWrite(buzzer, LOW);      // Buzzerı düşü yap
    S_servo.write(0);               // Su servosunun açısını 0 yap
    G_servo.write(0);               // Gaz servosunun açısını 0 yap
    Acil_led();
    su_alarmi = 1;
    }

//kumanda

    if(kumanda.decode(&sonuclar)) {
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

 //kumanda son
        
 }  //Bitiş VOİD LOOP\\

 void butY(){
     if (stateE == LOW){
      digitalWrite(elektrik_led, HIGH);
      btn_etki_E =1;
     }
     else{
      digitalWrite(elektrik_led, LOW);
      btn_etki_E =1;
     }
}  

void butW(){
     if (stateG == LOW){
      G_servo.write(90);
      digitalWrite(gaz_led, HIGH);
      btn_etki_G =1;
     }
     else{
      digitalWrite(gaz_led, LOW);
      G_servo.write(0);
      btn_etki_G =1;
     }
}  

void butB()
{
     if (stateS == LOW){
      S_servo.write(90);
      digitalWrite(su_led, HIGH);
      btn_etki_S =1;
     }
     else{
      digitalWrite(su_led, LOW);
      S_servo.write(0);
      btn_etki_S =1;
     }
}   


// Kod sonu ***
