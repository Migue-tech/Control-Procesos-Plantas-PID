//--------------------------------------------------------------------------
//          WATER LEVEL PID CONTROLLER
//          ==========================
//
// This is the PID water level controller for the Arduino Uno. The desired
// water level is set to 10 cm
//
// Author: Dogan Ibrahim
// File  : PIDWaterL
// Date  : July, 2022
//---------------------------------------------------------------------------
#include <Ultrasonic.h>
Ultrasonic ultrasonic(13, 12);                        // trig=13, echo=12

float d, D = 24.0;
float sk, Kp, Ti, Td, pk, pk_1, ek, ek_1, a, b, yk, qk, wk, uk, T;
int MOSFET = 3;

//
// Configure PWM pin and Initialize variables
//
void setup() 
{ 
  Serial.begin(19200);
  pinMode(MOSFET, OUTPUT);
  sk = 7.0;
  Kp = 20.0;                                             // Proportional
  T = 1.0;                                              // Sample time
  Ti = 11.0;                                            // Integral
  Td = 0.0;                                             // Derivative        
  a = Kp*T/Ti;
  b = Kp*Td/T;
  pk = 0.0;
  pk_1 = 0.0;
  ek_1 = 0.0;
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
  d = ultrasonic.read();
  yk = D - d;    
  PID();
  Serial.println(yk);
  delay(1000);                                      // Wait 1 seconds
}
