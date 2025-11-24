/*
void leggi_tastiera () {

  if (Serial.read() == 'w') {
    digitalWrite(relay_1, LOW);
    digitalWrite(relay_2, !LOW);
    accelerazione(dt);
    direzione = true;
  }

  if (Serial.read() == 's') {
    digitalWrite(relay_1, !LOW);
    digitalWrite(relay_2, LOW);
    accelerazione(dt);
    direzione = false;
  };

  if (Serial.read() == 'x') {
    digitalWrite(relay_1, !LOW);
    digitalWrite(relay_2, LOW);
    decelerazione(dt);
    direzione = false;
  };

}

void accelerazione(int dt) {
  for (int i = 0; i < 255; i++) {
    analogWrite(PWM_DX, i);
    analogWrite(PWM_SX, i);
    aggiornaPassi();
  }
}
void decelerazione(int dt) {
  for (int i = 255; i < 0; i--) {
    analogWrite(PWM_DX, i);
    analogWrite(PWM_SX, i);
    aggiornaPassi();
  }
}

void rotazioneOraria(int velocita_angolare){
  cambio_rotazione (true);
  analogWrite(PWM_DX, velocita_angolare);
  analogWrite(PWM_SX, velocita_angolare);
}

void rotazioneAntioraria(int velocita){
  cambio_rotazione(false);
  analogWrite(PWM_DX, velocita);
  analogWrite(PWM_SX, velocita);
}

void Avanti(int velocita){
  cambio_direzione (true);
  analogWrite(PWM_DX, velocita);
  analogWrite(PWM_SX, velocita);
}

void Indietro(int velocita){
  cambio_direzione (false);
  analogWrite(PWM_DX, velocita);
  analogWrite(PWM_SX, velocita);
}


void fermo(int velocita){
  analogWrite(PWM_DX, velocita);
  analogWrite(PWM_SX, velocita);
  
   
  }*/
