/*codice monitoraggio taglierba
 * voltage devider 1Mohm + 300 Kohm + condesatore 3.3 uf 50v max
 * tensione massima 14.8v 
 * consumo corrente 115 milliAmp --> 0.0415 ampH.
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 * 
 */




int sensor_read = 0;
float volt = 0;


void setup() {
 Serial.begin(9600);
   pinMode(A0, INPUT);

}

void loop() {
  sensor_read = analogRead(A0);
  
  volt =  map( sensor_read, 1380,4064 , 50.0 ,150.0); // map( analogRead(A0), 1390,4064 , 50 ,150)/10 ;
  volt = volt/10-0.2;
Serial.println(volt);
delay(20);
}
