#define  channel_s 11
#define  channel_a 10
#define motorDx 6
#define motorSx 5
#define relay_1  3 // realy sempre concordi
#define relay_2  2 // realy sempre concordi

int v = 255;


double periodo_ch1; 
double periodo_ch2; 

int mediaA=0;
int fermoA=0;
int maxA=0;
int minA=0;

int mediaS=0;
int fermoS=0;
int maxS=0;
int minS=0;

int frenoDx = 0;
int frenoSx = 0;

void setup() {
Serial.begin(9600);
Serial.println("sono vivo");
pinMode(channel_s,INPUT);
pinMode(channel_a,INPUT);
pinMode(motorDx, OUTPUT);
pinMode(motorSx, OUTPUT);
pinMode(relay_1, OUTPUT);
pinMode(relay_2, OUTPUT);

digitalWrite(relay_1, !LOW);  digitalWrite(relay_2, LOW);

analogWrite(motorDx, 0);
analogWrite(motorSx, 0);

calibrazione();
Serial.println("----------------------------");
Serial.print("fermoS: ");Serial.println(fermoS);
Serial.print("fermoA: ");Serial.println(fermoA);
Serial.print("maxS: ");Serial.println(maxS);
Serial.print("minS: ");Serial.println(minS);
Serial.print("maxA: ");Serial.println(maxA);
Serial.print("minA: ");Serial.println(minA);
}

void loop() {
letturaA_I(media(channel_a, 12),freno (media(channel_s, 12)));
freno(media(channel_s, 12));
delay(300);
}


int media(int periodo, int tentativi){
 long media = 0;
 int somma=0;
 int max_tentativi = tentativi;
 for(tentativi ; tentativi>0; tentativi--){
  somma = somma + pulseIn(periodo,HIGH);
  }
  somma = somma/max_tentativi;
  
  return somma;
  
  }

void calibrazione(){
  delay(1000);
  fermoS = media(channel_s, 12); Serial.print("fermoS: ");Serial.println(fermoS);
  fermoA = media(channel_a, 12); Serial.print("fermoA: ");Serial.println(fermoA);
  minS = fermoS+100;
  minA = fermoA+100;
  
  boolean autocalibrazione = true;
  

  while(autocalibrazione){
    
     if(maxS <= fermoS+50){while(media(channel_s, 12) > fermoS+250){maxS = max(maxS,media(channel_s, 12)); Serial.print("maxS: ");Serial.println(maxS);}}
     if(minS > fermoS){while(media(channel_s, 12) < fermoS-250){minS = min(minS,media(channel_s, 12)); Serial.print("minS: ");Serial.println(minS);}}

     if(maxA <= fermoS+50){while(media(channel_a, 12) > fermoA+250){maxA = max(maxA,media(channel_a, 12)); Serial.print("maxA: ");Serial.println(maxA);}}
     if(minA > fermoA){while(media(channel_a, 12) < fermoA-250){minA = min(minA,media(channel_a, 12)); Serial.print("minA: ");Serial.println(minA);}}
    
   

         
    // Serial.println("heu");
    



    if(maxS > fermoS && minS < fermoS && maxA > fermoA && minA < fermoA){autocalibrazione = false;}
    
    }
  
 /* Serial.println(fermoS);
  Serial.println(fermoA);
  Serial.println("accelerazione min...");
  delay(1000);
  for(int i=0; i<20;i++){
  minA=max(minA,media(channel_a, 12));
  }
  Serial.println(minA);
  Serial.println("accelerazione max...");
  delay(1000);
  for(int i=0; i<20;i++){
  maxA=max(maxA,media(channel_a, 12));
  }
  Serial.println(maxA);
  Serial.println("sterzo max...");
  delay(1000);
  for(int i=0; i<20;i++){
  maxS=max(maxS,media(channel_s, 12));
  }
  Serial.println(maxS);
  Serial.println("sterzo min...");
  delay(1000);
  for(int i=0; i<20;i++){
  minS=max(minS,media(channel_s, 12));
  }
  Serial.println(minS);
  delay(500);*/
}


void velocitaAvanti(int media, int freno){
  digitalWrite(relay_1, !LOW); digitalWrite(relay_2, LOW);
  
  int valore=abs(media-fermoA);
  int per = map(min(valore,abs(maxA-fermoA)) , 0 ,abs(maxA-fermoA), 0,100);
  constrain(per,0,100);
  if(per<=4){per=0;}


  float frenoDx = 1.0;
  float frenoSx = 1.0;

  if(freno >= 0){
    frenoSx = 1;
    frenoDx = map(freno, 0, 255, 100, 0);
    frenoDx = frenoDx/100;
    }
    
   if(freno < 0){
    frenoDx = 1;
    frenoSx = map(abs(freno), 0, 255, 100, 0);
    frenoSx = frenoSx/100;
    }

  Serial.print("percentuale motore dx avanti:  " ) ; Serial.println(frenoDx*v*per/100);
  Serial.print("percentuale motore sx avanti:  " ) ; Serial.println(frenoSx*v*per/100);
 // Serial.print("freno sx " ) ; Serial.println(frenoSx);
  analogWrite(motorDx, frenoDx*v*per/100);
  analogWrite(motorSx, frenoSx*v*per/100);
  
}

void velocitaIndietro(int media, int freno){
  digitalWrite(relay_1, !HIGH); digitalWrite(relay_2, HIGH);
  
  int valore=abs(media-fermoA);
  int per = map(min(valore,abs(minA+200-fermoA)) , 0 ,abs(minA+200-fermoA), 0,100); // minA+200 è solo per velocizzare la retromarcia in quanto molte volte non raggiungeva neanche la metà della velocità
  constrain(per,0,100);
  if(per<=4){per=0;}

  float frenoDx = 1.0;
  float frenoSx = 1.0;

  if(freno >= 0){
    frenoSx = 1;
    frenoDx = map(freno, 0, 255, 100, 0);
    frenoDx = frenoDx/100;
    }
    
   if(freno < 0){
    frenoDx = 1;
    frenoSx = map(abs(freno), 0, 255, 100, 0);
    frenoSx = frenoSx/100;
    }

  Serial.print("freno dx " ) ; Serial.println(frenoDx);
  Serial.print("freno sx " ) ; Serial.println(frenoSx);

  Serial.print("percentuale motore dx retro:  " ) ; Serial.println(frenoDx*v*per/100);
  Serial.print("percentuale motore sx retro:  " ) ; Serial.println(frenoSx*v*per/100);
  analogWrite(motorDx, frenoDx*v*per/100);
  analogWrite(motorSx, frenoSx*v*per/100);
}

void letturaA_I(int lettura, int freno){
  if ( lettura < fermoA){
    velocitaAvanti(lettura,freno);
  }
  if (lettura > fermoA){
    velocitaIndietro(lettura,freno);
  }
}

/*
int velocitaSterza(int media){
  int valore=abs(media-fermoSterzata);
  int per = map(valore, 0 ,minSterzata-fermoSterzata, 0,100);
  return per;
}*/



int freno (int freno){
  int Freno = map(freno,minS,maxS,-255,255);
  if (abs(Freno) < 10){Freno = 0;}
  //Serial.print("frenata " ) ; Serial.println(Freno);
  return Freno;
  
  
  
  
  }
