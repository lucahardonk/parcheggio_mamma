#define Signal 8
#define redLed 3
#define greenLed 2

//-------------------------------------------->predefiniti

int Tempo = 0 ;
int Tempo_rosso = 0;

//-------------------------------------------->costanti

void conta(){Tempo++;delay(100);}
void test (){Serial.println(digitalRead(8));delay(500);digitalWrite(greenLed,HIGH);digitalWrite(redLed,HIGH);}


//-------------------------------------------->funzione

void setup() {
  Serial.begin(9600);
  pinMode(2,OUTPUT);
  pinMode(3,OUTPUT);
  pinMode(8,INPUT);
}

void loop() {                                                          

 while(digitalRead(Signal) == 0){digitalWrite(redLed,LOW);digitalWrite(greenLed,LOW);}
 while(digitalRead(Signal) == 1){conta();break;}
 while(Tempo > 30 && digitalRead(Signal) == 1){digitalWrite(greenLed,HIGH);digitalWrite(redLed,LOW);}
 while(Tempo > 30 &&  digitalRead(Signal) == 0){digitalWrite(redLed,HIGH);digitalWrite(greenLed,LOW);Tempo_rosso++;delay(10);Serial.println(Tempo_rosso);
                                                                                                                                                         if(Tempo_rosso >= 5000){Tempo=0;Tempo_rosso=0;}}
 

//test();


}




