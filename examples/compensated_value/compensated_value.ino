/*
* The scrpt is distributed  WITHOUT WARRANTY
*
* HOW TO CALIBRATE A DS18B20
* Fell free to share improvement to make it more usefull
* 
* Compensated measures:
* For more precise measurements, prepare a bowl of boiling water and a bowl of ice. 
* Measure the temperature of the boiling water and the ice with the sensor and then with a thermometer. 
* Record the measured in
*
* tMin = minimum value measured in the ice by the sensor
* tMax = maximum value measured in boiling water by the sensor
* refMin = minimum value measured in the ice by a thermometer
* refMax = maximum value measured in boiling water by the thermoter
* (report those value into the configuration file (station-29.h) or directely into the function corrected())
*
* 
* float corrected1 = ecods18b20.corrected(&rawValue, tMin, refMin, tMax - tMin, refMax - refMin);
* 
* [Update 13.12.2026] I quickly updated this file without testing it because the latest version of the EcoBoard is not ready yet.
* Forgive me if there is a small mistake. I correct it as soon as I am assemly my EcoBoard (in the near future :) )
*/

#include <OneWire.h>
#include <Ecods18b20.h>


bool powerWhenHigh = true;
int powerPin = 13;              // select the pin used power the sensor
byte pinRead=15;                // Analog pin: 14=A0; 15=A1; 16=A2; 17=A3; 18=A4; 19=A5

// Change the values after your calibration measurement
float tMin = 0.4;               // minimum value measured in the ice by the sensor
float tMax = 98;                // maximum value measured in boiling water by the sensor
float refMin= -0.4;             // minimum value measured in the ice by a thermometer
float refMax = 97.6;            // maximum value measured in boiling water by the thermoter
float rawRange = tMax-tMin;
float refRange = refMax-refMin;

OneWire ds(pinRead);  
Ecods18b20 ecods18b20;


void setup() {
  Serial.begin(9600);

  delay(8000);

  Serial.println(F("     ECOBOARD     "));
  Serial.println(F(" DS18B20 CALIBRATION "));
  Serial.println(F("------------------"));
  Serial.println(F(""));

  Serial.println(F("\r\nSETUP"));
  Serial.println(F("==================="));

  pinMode(pinRead, INPUT_PULLUP);
  pinMode(powerPin, OUTPUT)

  
}

void loop() {

  Serial.println(F("\r\nDS18B20 measures for calibration"));
  Serial.println(F("******************************"));

  float temperature_soil;

  digitalWrite(pinPower,HIGH);
  delay(750);
  
  // Read the value
  if(ecods18b20.get_temperature(&ds, &temperature_soil, true)==1)
  {
    Serial.print(F("\t"));Serial.print((int16_t)temperature_soil); Serial.println(F("C"));
    
    // Correct (compensate) the measure
    float corrected = ecods18b20.corrected(&temperature_soil, tMin, refMin, rawRange, refRange);
    
    Serial.print(F("\tCompensated measure: "));Serial.print((int16_t)corrected); Serial.println(F("C"));
  }
  
  digitalWrite(pinPower,LOW);
  
  delay(5000); // Wait for 5 sec.
}