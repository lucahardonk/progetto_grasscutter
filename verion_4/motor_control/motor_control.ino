#define motorPin 6
#define motorPin_2 7
#define relay_1  8
#define relay_2  9
#define relay_3  4
#define relay_4  5

int velocita = 100;


void setup() {
 Serial.begin(9600);
 pinMode(motorPin, OUTPUT);
 pinMode(motorPin_2, OUTPUT);
 pinMode(relay_1, OUTPUT);
 pinMode(relay_2, OUTPUT);
  pinMode(relay_4, OUTPUT);
 pinMode(relay_3, OUTPUT);

digitalWrite(relay_1, LOW);  digitalWrite(relay_2, LOW);
digitalWrite(relay_3, HIGH);  digitalWrite(relay_4, HIGH);

}

void loop() {
analogWrite(motorPin,velocita);
analogWrite(motorPin_2,velocita);
//digitalWrite(relay_1, LOW);
//Serial.println(velocita);

if (Serial.available() > 0) {
  
if(Serial.read() == '+' ){ velocita ++; if(velocita >= 255){velocita = 255;}}
if(Serial.read() == '-' ){ velocita --; if(velocita <= 0){velocita = 0; }  }


if(Serial.read() == 'a'){analogWrite(motorPin,0 ); delay(1000); digitalWrite(relay_1, LOW);  digitalWrite(relay_2, LOW);}
if(Serial.read() == 'd'){analogWrite(motorPin,0 ); delay(1000); digitalWrite(relay_1, HIGH);  digitalWrite(relay_2, HIGH);}
//if(Serial.read() == 's'){analogWrite(motorPin,0 ); delay(1000); digitalWrite(relay_1, HIGH);  digitalWrite(relay_2, LOW);}

}
Serial.print("veloctà % = ");Serial.println(map(velocita,0,255,0,100));

 
}
