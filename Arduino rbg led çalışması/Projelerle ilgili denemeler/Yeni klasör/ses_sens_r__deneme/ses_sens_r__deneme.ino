 int led = 9;
 void setup() {
  pinMode(22,INPUT);
  pinMode(led, OUTPUT);
  pinMode(A3,INPUT);
  Serial.begin(9600);
}
void loop() {
  // Ses seviyesini dijital olarak oku (dijital pin)
  if (digitalRead(22)> 650) // Gürültü miktarını eşik değeri ile kıyasla
  {
    Serial.print("Gürültü eşik değer üstünde...");
    digitalWrite(led, HIGH);
  }
  else 
  {
    Serial.print("Gürültü eşik değer altında...");
  }
  
  // Ses seviyesini analog olarak oku (analog pin)
    
  int deger = analogRead(A3);  // Gürültü miktarını 0-1024 arasında oku
  Serial.println(deger);  
  
  delay(2000);  // Bir sonraki okuma için 2 saniye bekle
}
