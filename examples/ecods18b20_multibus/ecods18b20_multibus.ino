/*
 * The scrpt is distributed  WITHOUT WARRANTY
 * and you may need to adapt it following your needs, specially if you
 * do not use a configuration file. (There are enough comments to do it :) )
 * 
 * NOTE: Serveral OneWire sensors can be on the same bus. 
 * I wrote this script to respond to my needs because my board
 * do not have only one commun wire (all sensors are not on the same bus/pin) 
 * But you can adapt it easly.
 */
 
#include <OneWire.h>
#include <Ecods18b20.h>
#include "station-29.h"                     // Configuration file

#define PCF                                 // If you are using a PCF8574 (GPIO Port Expander)
                                            // If you don't, comment it
#if defined(PCF)
  #include <Wire.h>                         // Required for I2C communication
  #include "PCF8574.h"                      // Required for PCF8574
  PCF8574 expander;
  // I am using PCF8574 to power the DS18B20 sensors during a measure
#endif

OneWire onewire(19);                        // read the sensors at the pin 19 (A1). It's required to define a pin here

// byte pinPower1=10;
// byte pinRead1=19; //A1

float temperature_soil;

Ecods18b20 ecods18b20;

void setup() {
  
  Serial.begin(9600);

  delay(9000);                        // Add a delay to have time to open the terminal and see the events

  Serial.println(F("\r\n******************************************"));
  Serial.println(F("*               DS18B20                  *"));
  Serial.println(F("*              EcoSensors                *"));
  Serial.println(F("******************************************"));
  Serial.println(station.nom);
  Serial.println();
  
  #if defined(PCF)
    // Igone the following lines if you are not using a PCF8574
    Wire.begin();                          // Wire is ony needed because of the PCF8574
    Serial.println(F("# PCF8574"));
    
    
    expander.begin(0x27);                // Start PCF8574 with it address

    for (int p = 1; p < 7; p++)
    {
      expander.pinMode(p, OUTPUT);        // Define the pin (1-6)
      expander.digitalWrite(p, LOW);      // Put pin LOW
      delay(50);
      Serial.print(p); Serial.print(F(":"));
      Serial.println(expander.digitalRead(p) ? "HIGH" : "LOW");
      delay(50);
    }
  #endif

  /*
  * If you have other DS18B20 sensors in different bus (pin), 
  * you need to setup the pinMode for each of them
  *  
  * Note1: pinPower1 will power the sensor for the reading. After the reading, I would not keep the sensors powered.
  * Note2: Avoid powering two sensor at the same time. Keep a short delay between two measures.
  *
  * pinMode(pinPower1, OUTPUT);
  * digitalWrite(pinPower1,LOW);
  *
  * pinMode(pinRead1, INPUT_PULLUP); (1-Wire data line)
  */

  /*
  * Configuration of the pin(s)
  * ---------------------------
  * I am using a configuration file to configure the pins of my sensors.
  * You may not have a configuration, then comment those lines and uncomment the lines above. 
  */

  Serial.println(F("\r\n# pinMode as INPUT_PULLUP"));
  // Checking if the firt sensor is activate and set the pinMode of the read pin as INPUT_PULLUP (1-Wire data line)
  if(station.bud1_active == true){
    pinMode(station.bud1_config.pinRead, INPUT_PULLUP);          // (A1)
  }

  // Checking if the second sensor is activate and set the pinMode of the read pin as INPUT_PULLUP (1-Wire data line)
  if(station.bud2_active == true){
    pinMode(station.bud2_config.pinRead, INPUT_PULLUP);          // (A2)
  }

  // Checking if the third sensor is activate and set the pinMode of the read pin as INPUT_PULLUP (1-Wire data line)
  if(station.bud3_active == true){
    pinMode(station.bud3_config.pinRead, INPUT_PULLUP);          // (A3)
  }

  // Checking if the fourth sensor is activate and set the pinMode of the read pin as INPUT_PULLUP (1-Wire data line)
  if(station.bud4_active == true){
    pinMode(station.bud4_config.pinRead, INPUT_PULLUP);          // (A4)
  }

  // Checking if the last sensor is activate and set the pinMode of the read pin as INPUT_PULLUP (1-Wire data line)
  if(station.temperature_soil_active == true){
    pinMode(station.tsoil_config.pinRead, INPUT_PULLUP);        // (A5)
  }


  /*  
  * Read the value of the DS18B20 sensors
  *
  * First sensor
  */

  if(station.bud1_active == true){
      Serial.println(F("\r\n# Read the sensors 1"));
      onewire.begin(station.bud1_config.pinRead);     // Define the new bus (1-Wire data line)
      
      // Power the sensor
      #if defined(PCF)
        // You should not consider this section, as you may not use a PCF port expender
        expander.digitalWrite(station.bud1_config.pinPower, HIGH);  // Put pin HIGH
      #else
        // You should consider this section if you are not using a PCF port expender
        digitalWrite(station.bud1_config.pinPower1,HIGH);       // If you dont
      #endif

      delay(750);
      
      // Read the value
      if(ecods18b20.get_temperature(&onewire, &temperature_soil, true)==1)
      {
        Serial.print(F("Measure: "));
        Serial.print((int16_t)temperature_soil);
        Serial.println(F("C"));
      }
      delay(100);
      
      // Power off the sensor
      #if defined(PCF)
        expander.digitalWrite(station.bud1_config.pinPower, LOW);  // Put pin LOW
      #else
        digitalWrite(station.bud1_config.pinPower,LOW);       // If you dont
      #endif
  } // END if(station.bud1_active == true){

  /*
  * You can repeat the above code for other sensors by adapting the variable
  station.bud2_active and station.bud2_config
  */

}


void loop() {
  /*
  * Read the temperature of second DS18B20 sensor each 5 seconds
  *
  * You can duplicate the code for other sensors by adapting the variable station.temperature_soil_active and station.bud2_config.pinPower
  * with station.bud1_active and station.bud1_config or station.bud2_active and station.bud3_config, etc...
  */
  
  if(station.bud2_active == true){
    Serial.println(F("\r\n# Read the sensors 5"));
    // Power the sensor
    #if defined(PCF)
      expander.digitalWrite(station.bud2_config.pinPower, HIGH);  // Put pin HIGH
    #else
      // You should consider this section if you are not using a PCF port expender
      digitalWrite(station.bud2_config.pinPower,HIGH);
    #endif

    delay(750);

    // Read the value
    if(ecods18b20.get_temperature(&onewire, &temperature_soil, true)==1)
    {
      Serial.print(F("Measure: "));
      Serial.print((int16_t)temperature_soil); Serial.println(F("C"));
    }
    delay(100);

    // Power off the sensor
    #if defined(PCF)
      expander.digitalWrite(station.bud2_config.pinPower, LOW);  // Put pin LOW
    #else
      // You should consider this section if you are not using a PCF port expender
      digitalWrite(station.bud2_config.pinPower,LOW);                                 // If you dont
    #endif
  

    /* Accurated measures:
    * 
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
    * rawRange = tMax - tMin
    * refRange= refMax - refMin
    */

    float rawRange = station.bud2_config.tMax-station.bud2_config.tMin;
    float refRange = station.bud2_config.refMax-station.bud2_config.refMin;

    serial.println(F("Compensated value:"));
    Serial.println(ecods18b20.corrected(temperature_soil, station.bud2_config.tMin, station.bud2_config.refMin, rawRange, refRange));

    

  } // END if(station.temperature_soil_active == true){
  

  

  delay(5000);
  temperature_soil = 0;                                               // (Not really needed)

}
