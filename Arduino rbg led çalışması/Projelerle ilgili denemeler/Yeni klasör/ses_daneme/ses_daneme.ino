 int led= 9, // ledimizi 9. pine tanımladık
sensorpin=22; // sensörümüzün çıkış pinini 4. pine tanımladık
void setup() {
pinMode(led,OUTPUT); // ledimizin bağlı olduğu pini çıkış olarak tanımladık..
pinMode(sensorpin,INPUT); // sensörün çıkışının bağlı olduğu pini giriş olarak tanımladık..
Serial.begin(9600); // usb üzerinden seri iletişimi başlattık..

}

void loop() {
int data = digitalRead(sensorpin); // sensörden alacağımız verileri yazdracağımız bir data isminde değişken tanımladık..
Serial.println(data); // aldığımız verileri serial monitöre yazmasını söyledik..
if (data == 0) { // eğer gelen veri 0 ise 
  
  digitalWrite(led,HIGH); // ledi yak !
  }
  else{
    digitalWrite(led,LOW); // değil ise ledi söndür
    }
delay(1000);
}
