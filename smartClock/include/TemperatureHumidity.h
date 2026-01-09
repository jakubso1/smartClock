#ifndef TEMPERATUREHUMIDITY_H
#define TEMPERATUREHUMIDITY_H

#include "HTS221Sensor.h"
#include "DFRobot_RGBLCD1602.h"

class TemperatureHumidity {
public:
    HTS221Sensor &sensor; // Referanse til sensoren for temperatur og fuktighet
    DFRobot_RGBLCD1602 &lcd; // Referanse til lcd skjerm

    // Variabler som lagrer temperaturen og fuktigheten
    float temperature = 0;
    float humidity = 0;

    // Konstruktør som tar imot parametre og setter dem
    TemperatureHumidity(HTS221Sensor &sensor, DFRobot_RGBLCD1602 &lcd) : sensor(sensor), lcd(lcd) {}
    
    void get(); // Funksjon for å hente temperatur og fuktighet
    void diplay(); // Funksjon for å vise temperatur og fuktighet
};

#endif