/*
* The scrpt is distributed  WITHOUT WARRANTY
*/

/*
// You should consider the [compensated_value.ino file](https://github.com/ecosensors/EcoDs18b20/tree/main/examples/compensated_value)
*/

#include <OneWire.h>
#include <Ecods18b20.h>


byte pinPower=10;
byte pinRead=19; //A5
OneWire ds(pinRead); // OneWire ds(19);
//Analog pin: 14=A0; 15=A1; 16=A2; 17=A3; 18=A4; 19=A5

Ecods18b20 ecods18b20;

void setup() {
  Serial.begin(9600);
  
  pinMode(pinPower, OUTPUT);
  digitalWrite(pinPower,LOW);
  pinMode(pinRead, INPUT_PULLUP);

  float temperature_soil;

  // Power the sensor
  digitalWrite(pinPower,HIGH);
  delay(750);
  if(ecods18b20.get_temperature(&ds, &temperature_soil, true)==1)
  {
    Serial.print((int16_t)temperature_soil); Serial.println(F("C"));
  }
  digitalWrite(pinPower,LOW);

  /*
  * You should concider to compensate the value according to
  */

}

void loop() {
  // put your main code here, to run repeatedly:

}