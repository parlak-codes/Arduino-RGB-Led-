int m_p=0;
int y_p=0;
int k_p=0;
const int m_l=6;
const int y_l=5;
const int k_l=3;
void setup() {
pinMode(6,OUTPUT);
pinMode(5,OUTPUT);
pinMode(3 ,OUTPUT); 

}

void loop() {
  // put your main code here, to run repeatedly:
k_p=analogRead(A0);
y_p=analogRead(A1);
m_p=analogRead(A2);
k_p=map(k_p,0,1023,0,255);
y_p=map(y_p,0,1023,0,255);
m_p=map(m_p,0,1023,0,255);
analogWrite(k_l,k_p);
analogWrite(y_l,y_p);
analogWrite(m_l,m_p);
}
