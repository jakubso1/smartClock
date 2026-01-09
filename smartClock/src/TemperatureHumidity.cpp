#include "TemperatureHumidity.h"

// Funksjon for å hente temperatur og fuktighet
void TemperatureHumidity::get() {
    sensor.reset(); // Resette sensoren
    sensor.get_temperature(&temperature); // Hente temperatur og lagre i variabel
    sensor.get_humidity(&humidity); // Hente fuktighet og lagre i variabel
}

// Funksjon for å vise temperatur og fuktighet
void TemperatureHumidity::diplay() {
    get(); // Hente temperatur og fuktighet
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.printf("Temp: %.2f C", temperature);
    
    lcd.setCursor(0, 1);
    lcd.printf("Humidity: %.2f %", humidity);
}