struct t_ds18b20 { // for DS18B20 calibration
  const byte pinPower;
  const byte pinRead;
  float refMin; // Temperature of the ice
  float refMax; // Temprature of the boiled water
  float tMin;   // Measure in the ice
  float tMax;   // Measure in the boiled water
};

struct ini_station
{
  const char* nom;
  const int station_id;
  const bool bud1_active;             // b1;
  t_ds18b20 bud1_config;      
  const bool bud2_active;             // b2;
  t_ds18b20 bud2_config;   
  const bool bud3_active;             // b3;
  t_ds18b20 bud3_config;  
  const bool bud4_active;             // b4;
  t_ds18b20 bud4_config;      
  const bool temperature_soil_active; // ts;
  t_ds18b20 tsoil_config;
};

/*
* Analog pin:
* 14=A0; 15=A1; 16=A2; 17=A3; 18=A4; 19=A5
*
* powerPin: Pin to power the sensor between a read (you need to adapt according to your needs)
* raedPin: Value read by the sensor (you need to adapt according to your needs)
* refMin; Temperature measured in the ice using a thermometer
* refMax: Temperature measured in boiling water using a thermometer
* min: Temperature measured in the ice with the DS18B20 sensor
* max: Temperature measured in boiling water with the DS18B20 sensor
*/

ini_station station = {
    "Station 29",       // Station name
    29,                 // station ID
    true,
    {1,14,0,97,0,0},    // (b1) powerPin, readPin (analog), refMin, refMax, min, max
    false,            
    {2,15,0,97,0,0},    // (b2) powerPin, readPin (analog), refMin, refMax, min, max
    false,               
    {3,16,0,97,0,0},    // (b3) powerPin, readPin (analog), refMin, refMax, min, max
    false,               
    {4,17,0,97,0,0},    // (b4) powerPin, readPin (analog), refMin, refMax, min, max
    true,               
    {5,19,0,97,0, 97},  // (ts), powerPin, readPin (analog), refMin, refMax, min, max
    
};
