
//--------------------------------------------------------------------------
//          TEMPERATURE PID CONTROLLER - USING TIMER INTERRUPTS
//          ===================================================
//
// This is the Arduino Uno PID temperature controller. The desired temperature
// is set to 50 Degrees C. PID algorithm is implemented in timer interrupt
//
// Author: Dogan Ibrahim
// File  : PIDtemp3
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
  Kp = 5.0;                                             // Proportional
  T = 1.0;                                              // Sample time
  Ti = 80.0;                                            // Integral
  Td = 0.0;                                             // Derivative        
  a = Kp*T/Ti;
  b = Kp*Td/T;
  pk = 0.0;
  pk_1 = 0.0;
  ek_1 = 0.0;
  adcconv = 5000.0 / 1024.0;

//
// Timer1 configuration for 1s (1Hz) interrupts
//
    TCCR1A = 0;                                   // Set to 0
    TCCR1B = 0;                                   // Set to 0
    TCNT1  = 0;                                   // Set counter to 0
    OCR1A = 15624;                                // Compare reg value
    TCCR1B |= (1 << WGM12);                       // Turn on CTC mode
    TCCR1B |= (1 << CS12) | (1 << CS10);          // Set prescaler=1024  
    TIMSK1 |= (1 << OCIE1A);                      // Enable Timer compare interrupt
    sei();                                        // Enable all interrupts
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
// This is the PID timer interrupt service routine
//
ISR(TIMER1_COMPA_vect)
{
  yk = Calc_Temperature();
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
  Serial.println(yk);
}

void loop() 
{
}
