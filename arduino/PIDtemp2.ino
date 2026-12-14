
//--------------------------------------------------------------------------
//          TEMPERATURE PID CONTROLLER
//          ==========================
//
// This is teh Arduino Uno PID temperature controller. The desired temperature
// is set to 50 Degrees C
//
// Author: Dogan Ibrahim
// File  : PIDtemp2
// Date  : June, 2022
//---------------------------------------------------------------------------
int Thermistor = A0;
int B = 3950;                                           // Thermistor B
float R0 = 100000.0;                                    // Thermistor R0
float Rs = 100000.0;                                    // Series resistor
float Vo, Rt, R, T, Temperature, adcconv, T0 = 298.15;
float sk, Kp, Ti, Td, pk, pk_1, ek, ek_1, a, b, yk, qk, wk, uk;
unsigned int adc;
int MOSFET = 3;

//
// Configure PWM pin and Initialize variables
//
void setup() 
{ 
  Serial.begin(19200);
  pinMode(MOSFET, OUTPUT);
  sk = 50.0;
  Kp = 6.5;                                             // Proportional
  T = 1.0;                                              // Sample time
  Ti = 70.0;                                            // Integral
  Td = 2.0;                                             // Derivative        
  a = Kp*T/Ti;
  b = Kp*Td/T;
  pk = 0.0;
  pk_1 = 0.0;
  ek_1 = 0.0;
  adcconv = 5000.0 / 1024.0;
} 

//
// This function calculates and returns the temperature in C
//
float Calc_Temperature()
{
  adc = analogRead(Thermistor);                         // Read voltage
  Vo = adc * adcconv;
  Rt = Rs * (5000.0 - Vo) / Vo;                         // Thermistor resistance
  R = log(Rt / R0);
  R = R / B;
  T = R +1.0 / T0;
  T = 1.0 / T;
  T = T - 273.15;                                       // Temperature in C
  return T;
}

//
// This is the PID function
//
void PID()
{
  ek = sk - yk;
  pk = a*ek + pk_1;
  wk = Kp*ek;
  qk = b*(ek - ek_1);
  uk = wk + pk + qk;
  if(uk > 255.0)
    uk = 255;
  if(uk < 0)
    uk = 0;
  analogWrite(MOSFET, uk);
  pk_1 = pk;
  ek_1 = ek;
}

void loop() 
{
  yk = Calc_Temperature();
  PID();
  Serial.println(yk);
  delay(1000);                                      // Wait 1 seconds
}
