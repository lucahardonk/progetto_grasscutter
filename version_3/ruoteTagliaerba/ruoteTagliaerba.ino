int enDx = 8;
int in1 = 9;
int in2 = 10;
int enSx = 2;
int in3 = 3;
int in4 = 4;
int pinInterrupt = 5;
volatile int contatore = 0;


void setup() {
  pinMode(enDx, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enSx, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(pinInterrupt), contaPassi, FALLING);
}

void loop() {
  forward();
  stopMove();
  moveLeft();
  forward();
  stopMove();
  moveRight();
  back();
  stopMove();
  moveLeft();
  back();
  stopMove();
}

void forward(){
  contatore = 0;
  while(contatore < 10){
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(enDx, 25);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enSx, 25);
  }
}

void back(){
  contatore = 0;
  while(contatore < 10){
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(enDx, 25);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    analogWrite(enSx, 25);
  }
}

void moveRight(){
  contatore = 0;
  while(contatore < 10){
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(enDx, 25);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    analogWrite(enSx, 25);
  }
}

void moveLeft(){
  contatore = 0;
  while(contatore < 10){
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(enDx, 25);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    analogWrite(enSx, 25);
  }
}

void stopMove(){
  contatore = 0;
  while(contatore < 10){
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    analogWrite(enDx, 25);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
    analogWrite(enSx, 25);
  }
}

void contaPassi(){
  contatore++;
}
