
#include <PID_v1.h>

//Define Variables we'll be connecting to
double Setpoint_DX, Input_DX, Output_DX;
double Setpoint_SX, Input_SX, Output_SX;

//Specify the links and initial tuning parameters
double Kp=15, Ki=10, Kd=1;
PID PID_DX(&Input_DX, &Output_DX, &Setpoint_DX, Kp, Ki, Kd, DIRECT);
PID PID_SX(&Input_SX, &Output_SX, &Setpoint_SX, Kp, Ki, Kd, DIRECT);

//------------------------------------------------------------------ pid

float velocita_lineare_x;
float velocita_angolre_z;


double velocita_destra_calcolata = 0.0;
int variazione_tempo_DX = 0;
int variazione_tempo_totale_DX = 0;
boolean calcolato_DX = false;
int maxPassiDX;

double velocita_sinistra_calcolata = 0.0;
int variazione_tempo_SX = 0;
int variazione_tempo_totale_SX = 0;
boolean calcolato_SX = false;
int maxPassiSX;



double Delta;
double Delta_ABS = abs(Delta);
double correzione = 0;

#define PWM_DX 6 //pwd destro
#define PWM_SX 5 //pwd destro
#define relay_1  2 //rele destro
#define relay_2  3 //rele sinistro
#define encoderDxPin A12
#define encoderSxPin A13
#define passiCir  26
#define raggio  0.07//m


long int encoderDxPos = 0;
long int encoderSxPos = 0;

int velocitaDX;
int velocitaSX;
int dt = 10; //tempo accelerazione in millisecondi
boolean direzione = true;
boolean rotazione = true;
boolean tick_DX = true;
boolean tick_SX = true;



void setup() {
  Serial.begin(9600);
  pinMode(PWM_SX, OUTPUT);
  pinMode(PWM_DX, OUTPUT);
  pinMode(relay_1, OUTPUT);
  pinMode(relay_2, OUTPUT);
  pinMode(encoderDxPin, INPUT_PULLUP);
  pinMode(encoderSxPin, INPUT_PULLUP);

  Delta = 0;
  cambio_direzione(true);


  Input_DX = velocita_destra_calcolata;
  Input_SX = velocita_sinistra_calcolata;
  
  // cambia poi setpint con variabile velocita_lineare_x
  Setpoint_DX = 6;
  Setpoint_SX = 6;// vel registrate min +/- 3 max +/- 7

  //turn the PID on
  PID_DX.SetMode(AUTOMATIC);
  PID_SX.SetMode(AUTOMATIC);


  Serial.println("tagliaerba pronto!");

  //analogWrite(PWM_DX, 200);
  //analogWrite(PWM_SX, 200);

}
void loop() {

  Input_DX = velocita_destra_calcolata;
  Input_SX = velocita_sinistra_calcolata;
  PID_DX.Compute();
  PID_SX.Compute();
  aggiornaPassi();
  constrain(Output_DX, 0, 255);
  constrain(Output_SX, 0, 255);
  Serial.print(Output_DX); Serial.print(" :: velocita_destra_calcolata: ");Serial.println(velocita_destra_calcolata);
 // Serial.print(Output_SX); Serial.print(" :: velocita_SINISTRa_calcolata: ");Serial.println(velocita_sinistra_calcolata);
  analogWrite(PWM_DX, Output_DX);
  analogWrite(PWM_SX, Output_SX);

  

 aggiornaPassi();
 trigger_calcolo_vel_DX();
 calcolo_velocita_DX ();
 trigger_calcolo_vel_SX();
 calcolo_velocita_SX ();
  

  
  



}
