//unsigned long currentMillis;
//unsigned long previousMillis;


#define encoderDxPin 19
#define encoderSxPin 18

long int encoderDxPos = 0;
long int encoderSxPos = 0;

int velocitaDX;
int velocitaSX;
int dt = 10; //tempo accelerazione in millisecondi
boolean direzione = true;
boolean rotazione = true;
boolean tick_DX = true;
boolean tick_SX = true;




#define PWM_DX 6 //pwd destro
#define PWM_SX 5 //pwd destro
#define relay_1  2 //rele destro
#define relay_2  3 //rele sinistro
#define encoderDxPin A12
#define encoderSxPin A13
#define passiCir  26
#define raggio  0.07//m








void setup() {
  Serial.begin(9600);
  Serial.println("hey");

 //pinMode(encoderDxPin, INPUT_PULLUP);
 //pinMode(encoderSxPin, INPUT_PULLUP);

  
 // attachInterrupt(digitalPinToInterrupt(encoderDxPin), contaPassi_dx, CHANGE);
 // attachInterrupt(digitalPinToInterrupt(encoderSxPin), contaPassi_sx, CHANGE);
}

void loop() {
  aggiornaPassi();
  if(Serial.read() == 'm'){Serial.print("media = ");Serial.println((encoderDxPos+encoderSxPos)/2);}

 
//Serial.print("  encoderSxPos = "); Serial.print(encoderSxPos);Serial.print("  encoderDxPos = "); Serial.println(encoderDxPos);
}

/*
int contaPassi_dx(){
  
  encoderDxPos++;
  Serial.print("passi dx: " ); Serial.println(encoderDxPos);
  return encoderDxPos;
 }


 
int contaPassi_sx(){
  
  encoderSxPos++;
  Serial.print(" passi sx: "); Serial.println(encoderSxPos); 
  return encoderSxPos;
 }*/
void aggiornaPassi() {

  if (direzione == true) {
    if (analogRead(encoderDxPin) > 800 && tick_DX == true) {
      encoderDxPos++;
      tick_DX = false;
    }
    if (analogRead(encoderDxPin) < 800 && tick_DX == false) {
      encoderDxPos++;
      tick_DX = true;
    }

    if (analogRead(encoderSxPin) > 800 && tick_SX == true) {
      encoderSxPos++;
      tick_SX = false;
    }
    if (analogRead(encoderSxPin) < 800 && tick_SX == false) {
      encoderSxPos++;
      tick_SX = true;
    }
}

  if (direzione == false) {
    if (analogRead(encoderDxPin) > 800 && tick_DX == true) {
      encoderDxPos--;
      tick_DX = false;
    }
    if (analogRead(encoderDxPin) < 800 && tick_DX == false) {
      encoderDxPos--;
      tick_DX = true;
    }

    if (analogRead(encoderSxPin) > 800 && tick_SX == true) {
      encoderSxPos--;
      tick_SX = false;
    }
    if (analogRead(encoderSxPin) < 800 && tick_SX == false) {
      encoderSxPos--;
      tick_SX = true;
    }
  }
}


  
