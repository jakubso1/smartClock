#ifndef LOCATION_H
#define LOCATION_H

#include "NetworkManager.h"
#include "DFRobot_RGBLCD1602.h"
#include <string>

class Location {
public:
    // Referanser
    NetworkManager &network;
    DFRobot_RGBLCD1602 &lcd;

    // Variabler for å lagre info
    double unix_epoch_time;
    int time_zone;
    std::string daylight_saving_time;
    float latitude;
    float longitude;
    std::string city;

    //Variabel for å vite om koordinater er satt manuelt
    bool isManualLatLonSet = false;

    // Variabler for å sette latitude og longitude
    int latInt = 0;
    int latDec1 = 0;
    int latDec2 = 0;
    int latDec3 = 0;
    int latDec4 = 0;
    int lonInt = 0;
    int lonDec1 = 0;
    int lonDec2 = 0;
    int lonDec3 = 0;
    int lonDec4 = 0;

    // Konstruktør som tar imot referanser og setter dem
    Location(NetworkManager &network, DFRobot_RGBLCD1602 &lcd) : network(network), lcd(lcd) {}

    void get(); // Funksjon for å sende forespørsel
    void startup(); // Funksjon for å vise epoch time, koordinater og by
    void set(); // Funksjon som viser lat og lon når vi setter dem manuelt
};

// 'States' når vi setter lat og lon manuelt
enum LocationEdit {
    LATINT,
    LATDEC1,
    LATDEC2,
    LATDEC3,
    LATDEC4,
    LONINT,
    LONDEC1,
    LONDEC2,
    LONDEC3,
    LONDEC4
};

#endif