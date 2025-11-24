//ruota sinistra

int enA = 8;
int in1 = 9;
int in2 = 10;
int tempoMotoRettilineo = ; //da inserire
int tempoMotoRotatorio = ; //da inserire
int tempoFermo = 500;


void setup() {
  pinMode(enA, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in1, OUTPUT);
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
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enA, 25);
  delay(tempoMotoRettilineo);
}

void back(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  analogWrite(enA, 150);
  delay(tempoMotoRettilineo);
}

void moveRight(){
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enA,75);
  delay(tempoMotoRotatorio);
}

void moveLeft(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  analogWrite(enA,75);
  delay(tempoMotoRotatorio);
}

void stopMove(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(tempoFermo);
}
