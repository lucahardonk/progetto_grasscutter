//ruota destra

int R_EN_SX = 2;
int L_EN_SX = 3;
int R_PWM_SX = 4;
int L_PWM_SX = 5;

int R_EN_DX = 8;
int L_EN_DX = 9;
int R_PWM_DX = 10;
int L_PWM_DX = 11;

int tempoFermo = 500;
int velocita = 155;


void setup() {
  Serial.begin(9600);
  pinMode(R_EN_SX, OUTPUT);
  pinMode(L_PWM_SX, OUTPUT);
  pinMode(R_PWM_SX, OUTPUT);
  pinMode(L_EN_SX, OUTPUT);
  pinMode(6,INPUT);
  
  pinMode(R_EN_DX, OUTPUT);
  pinMode(L_PWM_DX, OUTPUT);
  pinMode(R_PWM_DX, OUTPUT);
  pinMode(L_EN_DX, OUTPUT);
  pinMode(7,INPUT);
}

void loop() {
  digitalWrite(R_PWM_DX, LOW);
  digitalWrite(L_PWM_DX, HIGH);
  analogWrite(R_EN_DX, velocita);
  analogWrite(L_EN_DX, velocita);

   digitalWrite(R_PWM_SX, LOW);
  digitalWrite(L_PWM_SX, HIGH);
  analogWrite(R_EN_SX, velocita);
  analogWrite(L_EN_SX, velocita);
  
  
 // delay(10);
  /*
  digitalWrite(R_PWM_SX, HIGH);
  digitalWrite(L_PWM_SX, LOW);
  analogWrite(R_EN_SX, 150);
  analogWrite(L_EN_SX, 150 );
  Serial.println(digitalRead(6));
  Serial.println(digitalRead(7));*/
  
}

/*void forward(){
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
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  analogWrite(enA,75);
  delay(tempoMotoRotatorio);
}

void moveLeft(){
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enA,75);
  delay(tempoMotoRotatorio);
}

void stopMove(){
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(tempoFermo);
}*/
