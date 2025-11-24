#include <Wire.h>


#define REL_SX1  4
#define REL_SX2  5
#define REL_DX1 8
#define REL_DX2  9
#define pwm_dx 7
#define pwm_sx 6
#define SENSORE_DX A15
#define SENSORE_SX A14

//mpu 9260

#define    MPU9250_ADDRESS            0x68
#define    MAG_ADDRESS                0x0C
 
#define    GYRO_FULL_SCALE_250_DPS    0x00  
#define    GYRO_FULL_SCALE_500_DPS    0x08
#define    GYRO_FULL_SCALE_1000_DPS   0x10
#define    GYRO_FULL_SCALE_2000_DPS   0x18
 
#define    ACC_FULL_SCALE_2_G        0x00  
#define    ACC_FULL_SCALE_4_G        0x08
#define    ACC_FULL_SCALE_8_G        0x10
#define    ACC_FULL_SCALE_16_G       0x18


void I2Cread(uint8_t Address, uint8_t Register, uint8_t Nbytes, uint8_t* Data)
{
   Wire.beginTransmission(Address);
   Wire.write(Register);
   Wire.endTransmission();
 
   Wire.requestFrom(Address, Nbytes);
   uint8_t index = 0;
   while (Wire.available())
      Data[index++] = Wire.read();
}
 
 
// Funcion auxiliar de escritura
void I2CwriteByte(uint8_t Address, uint8_t Register, uint8_t Data)
{
   Wire.beginTransmission(Address);
   Wire.write(Register);
   Wire.write(Data);
   Wire.endTransmission();
}
 
 
 

int velocita_iniziale = 200;

long errore = 0;
float correzione_potenza = 1;

boolean newRead_dx = true;
boolean newRead_sx = true;

 long contatore_dx = 0;
 boolean verso_dx = true;
 

 long contatore_sx = 0;
 boolean verso_sx = true;


void setup() {
Serial.begin(115200);
 Wire.begin();

//continous mode mpu
 // Configurar acelerometro
   I2CwriteByte(MPU9250_ADDRESS, 28, ACC_FULL_SCALE_16_G);
   // Configurar giroscopio
   I2CwriteByte(MPU9250_ADDRESS, 27, GYRO_FULL_SCALE_2000_DPS);
   // Configurar magnetometro
   I2CwriteByte(MPU9250_ADDRESS, 0x37, 0x02);
   I2CwriteByte(MAG_ADDRESS, 0x0A, 0x16);



  
  pinMode(pwm_sx, OUTPUT);
  pinMode(pwm_dx, OUTPUT);
  pinMode(REL_SX1, OUTPUT);
  pinMode(REL_SX2, OUTPUT);
  pinMode(REL_DX1, OUTPUT);
  pinMode(REL_DX2, OUTPUT);

 pinMode(SENSORE_DX, INPUT);
 pinMode(SENSORE_SX, INPUT);

  


  digitalWrite(REL_SX1, LOW);
  digitalWrite(REL_SX2, LOW);
  verso_sx = false;
  newRead_sx = true;
  digitalWrite(REL_DX1, HIGH);
  digitalWrite(REL_DX2, HIGH);
  verso_dx = false;
  newRead_dx = true;

 //calibrazione();

   delay(2000);
   
  analogWrite(pwm_sx, velocita_iniziale);
  analogWrite(pwm_dx, velocita_iniziale);



}

void loop() {

//foward(100);
//turn_right(21);

//if(abs(contatore_dx) == 13){ analogWrite(pwm_dx, velocita_iniziale*0); delay(3000);}
//if(abs(contatore_sx) == 13){ analogWrite(pwm_sx, velocita_iniziale*0); delay(3000);}
//Serial.println(analogRead(SENSORE_DX));


getData_MPU();
delay(100);
}





void conta_passi(){


if(analogRead(SENSORE_DX) < 900){newRead_dx = true;}
if(analogRead(SENSORE_SX) < 900){newRead_sx = true;}

if(newRead_dx == true){
if(analogRead(SENSORE_DX) > 900 && verso_dx == true){contatore_dx++; newRead_dx = false;}
if(analogRead(SENSORE_DX) > 900 && verso_dx == false){contatore_dx--; newRead_dx = false;}
}



if(newRead_sx == true){
if(analogRead(SENSORE_SX) > 900 && verso_sx == true){contatore_sx++; newRead_sx = false;}
if(analogRead(SENSORE_SX) > 900 && verso_sx == false){contatore_sx--; newRead_sx = false;}
} 


//else{contatore_dx = contatore_dx; contatore_sx = contatore_sx;}
calcolo_errore();
Serial.print("passi dx = ");Serial.print(contatore_dx);Serial.print(" :: ");Serial.print("passi sx = ");Serial.print(contatore_sx);Serial.println(" :: ");
//Serial.print("errore = ");Serial.print(errore);Serial.print(" :: ");Serial.print("correzione_potenza % = ");Serial.print(correzione_potenza);Serial.println(" :: ");
  
  
  
  
  
  }


void calcolo_errore(){
  
  errore = abs(abs(contatore_dx)-abs(contatore_sx));
  correzione_potenza = map(errore, 0, 3, 100, 30); correzione_potenza = correzione_potenza/100;
  if (correzione_potenza <= 0.20){correzione_potenza = 0.20; }
  }

void correzzione_velocita(){
  float diff_velocita = 0;
  float velocita_dx = velocita_iniziale;
  float velocita_sx = velocita_iniziale;


  
/*  diff_velocita = abs(velocita_sx*correzione_potenza) - (velocita_dx*correzione_potenza);

  if(diff_velocita <= 10){diff_velocita = velocita_iniziale-diff_velocita;}
  */
 
  
  if(abs(contatore_sx) > abs(contatore_dx)){ analogWrite(pwm_sx, velocita_sx*correzione_potenza); }
  else{analogWrite(pwm_dx, velocita_dx*correzione_potenza);}

  
  Serial.print("vel inizio = ");Serial.print(velocita_iniziale);Serial.print(" :: ");Serial.print("velocità dx = ");Serial.print(velocita_dx*correzione_potenza);Serial.print(" :: ");Serial.print("velocità sx = ");Serial.print(velocita_sx*correzione_potenza);Serial.print(" :: ");
  Serial.print("correzione_potenza % = ");Serial.print(correzione_potenza);Serial.println(" :: ");
  }



void calibrazione(){
  int velocita_calibrazione = 30;
  boolean DX_CALIBRATO = false;
  boolean SX_CALIBRATO = false;
  analogWrite(pwm_dx, velocita_calibrazione); 
  analogWrite(pwm_sx, velocita_calibrazione); 

while(DX_CALIBRATO == false && SX_CALIBRATO == false){
  
   
  if(analogRead(SENSORE_DX) < 900){analogWrite(pwm_dx, velocita_calibrazione*0);DX_CALIBRATO = true;}
  if(analogRead(SENSORE_SX) < 900){analogWrite(pwm_sx, velocita_calibrazione*0);SX_CALIBRATO = true;}
Serial.println("sto calibrando");
  }

}

void foward(int total_step){
  int start_step = (abs(abs(contatore_dx)+abs(contatore_sx)))/2;
  int real_step = 0;
  analogWrite(pwm_sx, velocita_iniziale);
  analogWrite(pwm_dx, velocita_iniziale);
  while(real_step < total_step){
    real_step = (abs(abs(contatore_dx)+abs(contatore_sx)))/2 - start_step;
    correzzione_velocita();
    conta_passi();
  }
  analogWrite(pwm_sx, 0);
  analogWrite(pwm_dx, 0);
  delay(4000);
}

void turn_right(int total_step){
  analogWrite(pwm_sx, velocita_iniziale);
  analogWrite(pwm_dx, 0);
  int start_step = abs(contatore_sx);
  int real_step = 0;
  while(real_step < total_step){
    real_step = abs(contatore_sx) - start_step;
    conta_passi();
    Serial.println(real_step);
  }
  analogWrite(pwm_sx, 0);
  analogWrite(pwm_dx, 0);
  delay(2000);
}


void getData_MPU (){
  
  
  
  
   uint8_t Buf[14];
   I2Cread(MPU9250_ADDRESS, 0x3B, 14, Buf);
 
   // Convertir registros acelerometro
   int16_t ax = -(Buf[0] << 8 | Buf[1]);
   int16_t ay = -(Buf[2] << 8 | Buf[3]);
   int16_t az = Buf[4] << 8 | Buf[5];
 
   // Convertir registros giroscopio
   int16_t gx = -(Buf[8] << 8 | Buf[9]);
   int16_t gy = -(Buf[10] << 8 | Buf[11]);
   int16_t gz = Buf[12] << 8 | Buf[13];
 
 
 
   // ---  Lectura del magnetometro --- 
  uint8_t ST1;
do
{
I2Cread(MAG_ADDRESS,0x02,1,&ST1);
}
while (!(ST1&0x01));

 
  
   uint8_t Mag[7];
   I2Cread(MAG_ADDRESS, 0x03, 7, Mag);
 
 
   // Convertir registros magnetometro
  int16_t mx = -(Mag[3] << 8 | Mag[2]);
   int16_t my = -(Mag[1] << 8 | Mag[0]);
 int16_t mz = -(Mag[5] << 8 | Mag[4]);


   // --- Mostrar valores ---
 
   // Acelerometro
   Serial.print("acc x: ");
   Serial.print(ax, DEC);
   Serial.print("\t");
   Serial.print("acc y: ");
   Serial.print(ay, DEC);
   Serial.print("\t");
   Serial.print("acc z: ");
   Serial.print(az, DEC);
   Serial.print("\t");
 
   // Giroscopio
   Serial.print("giro x: ");
   Serial.print(gx, DEC);
   Serial.print("\t");
    Serial.print("giro y: ");
   Serial.print(gy, DEC);
   Serial.print("\t");
    Serial.print("giro z: ");
   Serial.print(gz, DEC);
   Serial.print("\t");
 
  
  float heading = atan2(my, mx);
  //Serial.println(heading);
  
  // Once you have your heading, you must then add your 'Declination Angle',
  // which is the 'Error' of the magnetic field in your location. Mine is 0.0404 
  // Find yours here: http://www.magnetic-declination.com/
  
  // If you cannot find your Declination, comment out these two lines, your compass will be slightly off.
  float declinationAngle = 0.0404;
  heading += declinationAngle;

  // Correct for when signs are reversed.
  if(heading < 0)
    heading += 2*PI;

  // Check for wrap due to addition of declination.
  if(heading > 2*PI)
    heading -= 2*PI;

  // Convert radians to degrees for readability.
  float headingDegrees = heading * 180/M_PI;
  

 Serial.print("heading: ");
  Serial.print(headingDegrees);

 
   // Magnetometro
   Serial.print("magnetometro x: ");
   Serial.print(mx + 200 );
   Serial.print("\t");
   Serial.print("magnetometro x: ");
   Serial.print(my - 70 );
   Serial.print("\t");
   Serial.print("magnetometro x: ");
   Serial.print(mz - 700, DEC);
   Serial.print("\t");
   Serial.println("");
  }





  void controlloBussola(){
    if()
    pwm = 0;
  }
