#include "mbed.h"
#include "DFRobot_RGBLCD1602.h"

// Inkludere alle filene som inneholder klasser og funksjoner
#include "Screen.h"
#include "ButtonManager.h"
#include "NetworkManager.h"
#include "Alarm.h"
#include "TemperatureHumidity.h"
#include "Location.h"
#include "Weather.h"
#include "News.h"

//Initialisere pins som bruker interruptin med pullup mode (vil gå fra høy til lav når trykket)
InterruptIn btn1(A3, PullUp);
InterruptIn btn2(A2, PullUp);
InterruptIn btn3(A1, PullUp);
InterruptIn btn4(A0, PullUp);

//Initialiserer PWM utgang
PwmOut piezoBuzzer(D0);

//Initialisere I2C-grensesnitt og LCD skjerm
I2C i2c_lcd(A4, A5);
DFRobot_RGBLCD1602 lcd(&i2c_lcd);

//Initialisere intern I2C2- SDA, SCL og sensor
DevI2C devI2C(PB_11, PB_10);
HTS221Sensor sensor(&devI2C);

// Tråder for funksjoner som skal kjøre i bakgrunnen
Thread clockThread;
Thread weatherThread(osPriorityNormal, 8*1024);
Thread newsThread(osPriorityNormal, 8*1024);

int main() {
    //Initialisere og skru på skjerm
    lcd.init();
    lcd.display();

    //Initialisere og skru på sensor
    sensor.init(NULL);
    sensor.enable();

    // Lage en instanse av skjerm for klokke og for brukerinput
    Screen currentScreen = Screen::CLOCK_ALARM;
    LocationEdit locationEdit = LocationEdit::LATINT;
    
    // Lage en instanse av nettverksklassen for å koble oss på nettet og sende forespørsler
    NetworkManager network;
    network.connect(); // Koble seg på nettet

    Location location(network, lcd);
    location.get(); // Hente ipgeolokasjon
    location.startup(); // Skrive ut epoch, lat, lon og city

    // Opprette instanser av klasser for funksjonaliteten til smart klokka
    Alarm alarm(currentScreen, piezoBuzzer, location, lcd);
    Weather weather(network, location, currentScreen, lcd);
    News news(network, lcd);
    TemperatureHumidity tempHum(sensor, lcd);
    ButtonManager button(alarm, currentScreen, location, locationEdit, news, btn1, btn2, btn3, btn4);
    
    // Starte klokketråd i bakgrunnen
    clockThread.start(callback(&alarm, &Alarm::alarmClock));

    // Variabler for å holde styr på om spesifikke tråder er aktive 
    bool weatherThreadStarted = false;
    bool newsThreadStarted = false;

    // Evig loop
    while (true) {
        switch(currentScreen) {
            case Screen::CLOCK_ALARM:
                // Stoppe tråd som henter nyheter hvis den er aktiv
                if (newsThreadStarted) {
                    newsThread.terminate();
                    newsThreadStarted = false;
                }
                alarm.display(); // Vis klokke/alarm
                break;
            case Screen::SET_ALARM: alarm.set(); break; // Skjerm for når bruker setter alarm
            case Screen::TEMPERATURE_HUMIDITY: tempHum.diplay(); break; // Vise temperatur og fuktighet
            case Screen::WEATHER: 
                // Starte vær tråd
                if (!weatherThreadStarted) {
                    weather.get();
                    weatherThread.start(callback(&weather, &Weather::thread)); // Starte tråd for å hente vær hver 15 min
                    weatherThreadStarted = true;
                }
                // Hvis brukeren setter koordinatene manuelt skal været bli oppdatert
                if (location.isManualLatLonSet) {
                    weather.get();
                    location.isManualLatLonSet = false;
                }
                if (weather.response) {
                    weather.display();
                }
                break;
            case Screen::SET_LOCATION: location.set(); break;
            case Screen::NEWS: 
                // Stoppe vær tråd
                weatherThread.terminate();
                weatherThreadStarted = false;
                
                // Starte nyhets tråd
                if (!newsThreadStarted) {
                    news.get();
                    newsThread.start(callback(&news, &News::thread));
                    newsThreadStarted = true;
                }
                if (news.response) {
                    news.display();
                    news.newsScrolling = true;
                }
                break;
        }
        ThisThread::sleep_for(200ms); //Sjekke hvilken hvilken skjerm vi er på hver 200ms
    }
}
