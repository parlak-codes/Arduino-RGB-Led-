volatile boolean elektrik_leddrm = false;
 

 
int elektrik_led = 9;
int elektrik_buton;
int elektrik_butdrm;

void setup() {
  pinMode(14, OUTPUT);
  pinMode(21, INPUT);
  attachInterrupt(0, elektrik_butdrm,FALLING);
  

}

void loop() {

  void elektrik_butdrm() ;
  {
    if(elektrik_led On) {
      elektrik_leddrm = false;
      digitalWrite(elektrik_led, LOW);  
    }
  
    else {
      elektrik_leddrm = true;
      digitalWrite((elektrik_led, HIGH);
    }
  
 
} }
