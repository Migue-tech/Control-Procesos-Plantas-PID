
//--------------------------------------------------------------------------
//          READING THE TEMPERATURE OF A THERMISTOR
//          =======================================
//
// This program reads and displays the temperature of a thermistor
//
// Author: Dogan Ibrahim
// File  : thermistor2
// Date  : June, 2022
//---------------------------------------------------------------------------
int Thermistor = A0;
int B = 3950;                                       // Thermistor B
float R0 = 100000.0;                                // Thermistor R0
float Rs = 100000.0;                                // Series resistor
float Vo, Rt, R, T, Temperature, T0 = 298.15;
unsigned int adc;

//
// Configure the Serial Monitor at 9600 BAud
//
void setup() 
{ 
    Serial.begin(9600);
} 

//
// This function calculates and returns the temperature in C
//
float Calc_Temperature()
{
  adc = analogRead(Thermistor);                     // Read voltage
  Vo = adc * 5000.0 / 1024.0;
  Rt = Rs * (5000 - Vo) / Vo;                       // Thermistor resistance
  R = log(Rt / R0);
  R = R / B;
  T = R +1 / T0;
  T = 1 / T;
  T = T - 273.15;                                   // Temperature in C
  return T;
}


void loop() 
{
  Temperature = Calc_Temperature();                 // Read temperature
  Serial.println(T);                                // Display temperature
  delay(1000);                                      // Wait 1 seconds
}
