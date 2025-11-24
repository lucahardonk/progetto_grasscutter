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
//---------------------------------------------------------------------------->

void Correzione(){
  
  Delta = calcolo_differenza(encoderDxPos, encoderSxPos);
  Delta_ABS = abs(Delta);
  if (Delta_ABS <= 5) {correzione = map(Delta_ABS, 0, 5, 100, 0);} 
  else {correzione = map(Delta_ABS, 0, 20, 100, 0);}
  correzione = correzione/100.;

 if(velocita_angolre_z == 0){
  if (Delta >= 0) {analogWrite(PWM_DX, (velocitaDX * correzione));}
  if (Delta <= 0) {analogWrite(PWM_SX, (velocitaSX * correzione));}
 }
 
 //Serial.print("delta =  "); Serial.print(Delta); Serial.print(" :: correzione =  "); Serial.println(correzione);
 //Serial.print("encoderDxPos =  "); Serial.print(encoderDxPos); Serial.print(" :: encoderSxPos =  "); Serial.println(encoderSxPos);
 
}


//---------------------------------------------------------------------------->


int calcolo_differenza (int contoDX , int contoSX) {
  Delta = contoDX - contoSX;
  return Delta;
}

//------------------------------------------------------------------------------->

void cambio_direzione (boolean dir) {
  /*
     schema direzioni
     relay 1 low &&  relay 2 high ------> avanti -------> direzione = true
     relay 1 high &&  relay 2 low ------> indietro -------> direzione = false
  */

  if (dir == true) {digitalWrite(relay_1, LOW);  digitalWrite(relay_2, !LOW); direzione = dir; }
  if (dir == false) { digitalWrite(relay_1, !LOW);  digitalWrite(relay_2, LOW); direzione = dir; }
}

//------------------------------------------------------------------------------->

void cambio_rotazione (boolean rotazionee) {

  if (rotazionee == true) { //orario
    digitalWrite(relay_1, LOW);  digitalWrite(relay_2, LOW); rotazione = rotazionee;
  }

  if (rotazionee == false) {//antoriarion
    digitalWrite(relay_1, HIGH);  digitalWrite(relay_2, HIGH); rotazione = rotazionee;
  }

}

//------------------------------------------------------------------------------->


void display_ros_velocities(float linear_vel, float angular_vel){
 
  lcd.setCursor(0,0);
  lcd.print("linear  = ");
  lcd.setCursor(10,0);
lcd.print(linear_vel);
  
  lcd.setCursor(0,1);
  lcd.print("angular = ");
  lcd.setCursor(10,1);
  lcd.print(angular_vel);


    
    }  

//--------------------------------------------------------------------------------------->
//  calcolo_velocita_DX ();
//  trigger_calcolo_vel_DX();

void trigger_calcolo_vel_DX() {
  maxPassiDX = encoderDxPos % 27;
  aggiornaPassi();
}

void calcolo_velocita_DX () {
   aggiornaPassi();
  if (maxPassiDX >= passiCir && calcolato_DX == false) {
    maxPassiDX = 0;
    variazione_tempo_totale_DX = (millis()-variazione_tempo_DX)%32767;
    variazione_tempo_DX=millis();
    velocita_destra_calcolata = passiCir * 0.4396 / variazione_tempo_totale_DX * 1000; // calcolato con raggio 0.07 m
    calcolato_DX = true;
    //Serial.print("velocita : "); Serial.println(velocita_destra_calcolata);
    aggiornaPassi();
  }
  if (maxPassiDX == 1) {
    calcolato_DX = false;
  }

}


//--------------------------------------------------------------------------------------->
//  calcolo_velocita_SX ();
//  trigger_calcolo_vel_SX();

void trigger_calcolo_vel_SX() {
  maxPassiSX = encoderSxPos % 27;
  aggiornaPassi();
}

void calcolo_velocita_SX () {
  aggiornaPassi();
  
  if (maxPassiSX >= passiCir && calcolato_SX == false) {
    maxPassiSX = 0;
    variazione_tempo_totale_SX = (millis()-variazione_tempo_SX)%32767;
    variazione_tempo_SX=millis();
    velocita_sinistra_calcolata = passiCir * 0.4396 / variazione_tempo_totale_SX * 1000; // calcolato con raggio 0.07 m
    calcolato_SX = true;
    //Serial.print("velocita : "); Serial.println(velocita_sinistra_calcolata);
    aggiornaPassi();
  }
  if (maxPassiSX == 1) {
    calcolato_SX = false;
  }

}


  
 
