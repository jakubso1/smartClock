#ifndef WEATHER_H
#define WEATHER_H

#include "NetworkManager.h"
#include "Location.h"
#include "Screen.h"
#include "DFRobot_RGBLCD1602.h"
#include <string>

class Weather {
public:
    // Referanser
    NetworkManager &network;
    Location &location;
    Screen &currentScreen;
    DFRobot_RGBLCD1602 &lcd;

    // Variabler for informasjon om været
    std::string weatherDescription;
    float temperature;
    bool response = false;

    Weather(NetworkManager &network, Location &location, Screen &currentScreen, DFRobot_RGBLCD1602 &lcd) : network(network), location(location), currentScreen(currentScreen), lcd(lcd) {}

    void get(); // Funksjon som henter været
    void thread(); // Funksjon for vær tråd
    void display(); // Funksjon som viser været på skjermen
};

#endif