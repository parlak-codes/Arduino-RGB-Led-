 #include <dht11.h>      // Dht kütüphane (yeni)
#include <Servo.h>      // Ser4vo kütüüüüphane

Servo G_servo;       // Gaz servosu (vana)
Servo S_servo;       // Su servosu (vana)
#define Dht_Pin 7    // DHT sensörünü tanımlama
dht11 dht_sensor;

#define mqxx_analogPin A0     // Gaz sensör pini = A0
#define alevsensor A1         // Alev sensörü pini = A1
#define SUsensorPin A2        // Su sensörü pini = A2


#define buzzer 6              // Buzzer pini = 6
#define pir_sensor 8          // Pır sensör pini = 8
#define mz80_sensor 19        // MZ80 kızılötesi pini = 19

#define acil_led 5            // Acil_led durum 5
#define su_led 14             // Su led = 14
#define gaz_led 15            // Gaz led = 15
#define elektrik_led 9        // Elektrik = 9
#define hava_led 10           // Hava değişkeni = 10
#define mz80_led 20           // MZ80 led = 20

#define su_buton  16          // Su buton = 16
#define gaz_buton 17          // Gaz buton = 17
#define elektrik_buton 18     // Elektrik buton = 18

int su_butdrm;
int gaz_butdrm;
int elektrik_butdrm;

int bayrak1 = 0;
int bayrak2 = 0;
int bayrak3 = 0;

int chk;                      // chk değişkeni
uint8_t hareket = 0;
uint8_t mesafe = 0;
uint8_t esikDegeri = 100;     // Su eşik değeri = 100

uint16_t alev_durum;          // Alev Durum değişkeni (analog 10 bit olduğu için 16 bit değişken yazdık)
uint16_t mqxx_deger;          // Mqxx değişkeni (analog 10 bit olduğu için 16 bit değişken yazdık)

bool gaz_durum, elektrik_durum, su_durum, su_alarmi;

int btn_etki_E = 0;
int btn_etki_G = 0;
int btn_etki_S = 0;

const byte interruptPin1 = 2;
const byte interruptPin2 = 19;
const byte interruptPin3 = 18;

volatile byte stateE = LOW;
volatile byte stateG = LOW;
volatile byte stateS = LOW;



void Acil_led(){
  for(uint8_t i=0;i<4;i++){
    digitalWrite(acil_led, HIGH);
    delay(50);
    digitalWrite(acil_led, LOW);
    delay(50);
  }
}

void setup(){
  Serial.begin(9600);             // Serial port başlama 9600
  S_servo.attach(26);             // Su servo = 4.pin
  G_servo.attach(3);              // Gaz servo = 3.pin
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



  attachInterrupt(digitalPinToInterrupt(interruptPin1),butY,HIGH);
  attachInterrupt(digitalPinToInterrupt(interruptPin2),butW,HIGH);
  attachInterrupt(digitalPinToInterrupt(interruptPin3),butB,HIGH);
 
}

void loop(){ 

   if((su_alarmi == 0)&&(mqxx_deger < 330)){
     digitalWrite(acil_led, LOW);       // Acili düşük yap
    digitalWrite(hava_led, LOW);       // Hava led değişkenini düşük yap
    digitalWrite(buzzer, LOW);         // Buzzerı başlangıçta düşük yap
   }
   if((su_alarmi == 0)&&(mqxx_deger < 330)&&(btn_etki_E < 1)){
    digitalWrite(elektrik_led, HIGH);  // Elektriği yüksek yap
   }
   if((su_alarmi == 0)&&(mqxx_deger < 330)&&(btn_etki_G < 1)){
    G_servo.write(90);                 // Gaz servosunun açısını 90 yap
    digitalWrite(gaz_led, HIGH);       // Gazı yüksek yap
   }
   if((su_alarmi == 0)&&(mqxx_deger < 330)&&(btn_etki_S < 1)){
    S_servo.write(90);                 // Su servosunun açısını 90 yap    
    digitalWrite(su_led, HIGH);        // Suyu yüksek yap
   }
 
   
     
    alev_durum = analogRead(alevsensor);   // Alev sensörünü oku
    hareket = digitalRead(pir_sensor);     // pır sensörünü oku
//  int chk = dht_sensor.read(Dht_Pin);    // Dht sensörünü oku
    mesafe  = digitalRead(mz80_sensor);    // MZ80 sensörünü oku
    Serial.print(mesafe);                  // Serial porta bilgiyi yazdır

//
//butonlar
 
    //////////////////////////////////////////////////////
    if(mesafe==1){                       // MZ80 SENSÖRÜ   
      digitalWrite(mz80_led, HIGH);      // MZ80 sensörünü yüksek yap 
      Serial.println(" Kapı Açıldı ");   // Serial porta "Kapı açıldı" yazdır
    }
    else{
      digitalWrite(mz80_led, LOW);       // MZ80 ledini düşük yap
    }
   ///////////////////////////////////////////////////////
   

     int chk = dht_sensor.read(Dht_Pin);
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


  while (mqxx_deger > 200){  // Tehlike aralığı(değer)               * // GAZ TEHLİKESİ "WHİLE" \\ *
     Serial.println(mqxx_deger);      
     digitalWrite(buzzer, HIGH);      // Buzzerı yüksek yap
     Serial.println("           DİKKAT TEHLİKELİ              ");
     Serial.println("\t");   //bir tab boşluk
     Serial.println(" Havalandırma çalışıyor ");
     digitalWrite(hava_led, HIGH);        // Havayı yüksek yap
     digitalWrite(elektrik_led, LOW); 
     digitalWrite(su_led, LOW);   
     S_servo.write(0);
     digitalWrite(gaz_led, LOW); 
     G_servo.write(0);
     btn_etki_E = 0;
     btn_etki_G = 0;
     btn_etki_S = 0;
     Acil_led();
     mqxx_deger = analogRead(mqxx_analogPin);
     delay(700);
  }
  
   while(alev_durum > 999){          // YANGIN KOMUTU
     Serial.println(  " YANGIN VAR ! "  );
     S_servo.write(0);
     G_servo.write(0);
     digitalWrite(buzzer, HIGH);
     digitalWrite(elektrik_led, LOW);    
     digitalWrite(su_led, LOW);    
     digitalWrite(gaz_led, LOW);     
     digitalWrite(hava_led, HIGH);
     Acil_led();
     alev_durum = analogRead(alevsensor);
     Serial.println(alev_durum);
  }   
   
  while(analogRead(SUsensorPin) > esikDegeri && su_alarmi == 0){  // SU SENSÖR 
    Serial.print("\t");
    Serial.println(" EVİ SU BASIYOR ! ");
    delay(100);
    Serial.println(" Vanalar kapatıldı ");
    digitalWrite(buzzer, HIGH);
    digitalWrite(elektrik_led, LOW);   
    digitalWrite(su_led, LOW);  
    digitalWrite(gaz_led, LOW);     
    digitalWrite(acil_led, HIGH);
    btn_etki_E = 0;
    btn_etki_G = 0;
    btn_etki_S = 0;
    delay(50);
    digitalWrite(acil_led, LOW);
    delay(50);
    digitalWrite(acil_led, HIGH);
    delay(50);
    digitalWrite(acil_led, LOW);
    delay(1000);
    digitalWrite(buzzer, LOW);
    S_servo.write(0);
    G_servo.write(0);
    Acil_led();
    su_alarmi = 1;
    }

        
 }//Bitiş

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
     if (stateS == HIGH){
      digitalWrite(su_led, LOW);
      btn_etki_S =1;
     }
}
