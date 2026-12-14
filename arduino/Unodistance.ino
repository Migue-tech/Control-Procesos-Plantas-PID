
//--------------------------------------------------------------------------
//          HC-SR04 ULTRASONIC DISTANCE MEASUREMENT
//          =======================================
//
// This program uses the HC-SR04 ultrasonic module to measure distance
//
// Author: Dogan Ibrahim
// File  : Unodistance
// Date  : July, 2022
//---------------------------------------------------------------------------
#include <Ultrasonic.h>
Ultrasonic ultrasonic(13, 12);                        // trig=13, echo=12
int Distance;

void setup() 
{ 
    Serial.begin(9600);                               // Serial Monitor   
} 



void loop() 
{
  Distance = ultrasonic.read();                       // Get distance
  Serial.print("Distance (cm): ");                    // Heading
  Serial.println(Distance);                           // Display distance
  delay(500);                                         // 500ms delay
}
