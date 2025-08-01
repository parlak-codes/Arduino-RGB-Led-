if(digitalRead(18) == HIGH){
       if (bayrak1 == 0){
         bayrak1 = 1;
         btn_etki_E = 1;
          digitalWrite(elektrik_led,HIGH);
     }
     else{
       bayrak1 = 0;
       btn_etki_E = 1;
        digitalWrite(elektrik_led,LOW);
    }
   }

     
     if(digitalRead(17) == HIGH){
       if (bayrak2 == 0){
          G_servo.write(90);
     }
     else{
       bayrak2 = 0;
       btn_etki_G = 1;
         digitalWrite(gaz_led,LOW);
         G_servo.write(0);
    }
   }
    

     if(digitalRead(16) == HIGH){
       if (bayrak3 == 0){
         bayrak3 = 1;
         btn_etki_S = 1;
          digitalWrite(su_led,HIGH);
          S_servo.write(90);  
     }
     else{
       bayrak3 = 0;
       btn_etki_S = 1;
        digitalWrite(su_led,LOW);
        S_servo.write(0);
    }
   }
 
