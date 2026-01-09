#ifndef ALARM_H
#define ALARM_H

// Inkludere nødvendige filer
#include "DFRobot_RGBLCD1602.h"
#include "Location.h"
#include "Screen.h"

class Alarm {
public:
    DFRobot_RGBLCD1602 &lcd; // Referanse til lcd for å vise alarmen på skjermen
    PwmOut &piezoBuzzer; // Referanse til buzzeren slik at alarmen lager lyd når den skal
    Location &location;
    Screen &currentScreen; // Referanse til skjerm for å endre til klokke skjerm når alarmen er aktiv

    // Buffer for å lagre tiden som skal skrives ut
    char buffer[32]; 
    
    // Variabler som holder styr på når alarmen skal gå av
    int hour = 0;
    int minute = 0;

    // Variabler for å håndtere alle funksjonene til alarmen
    bool isSet = false;
    bool isActive = false;
    bool isSnoozed = false;
    bool isSnoozeSet = false;
    bool isMuted = false;
    bool isEnabled = false;

    // Variabler som lagrer hvor lenge alarmen skal snooze og mutes
    time_t snoozeUntil = 0;
    time_t muteAt = 0;

    // Konstruktør som tar imot referanser og setter dem
    Alarm(Screen &currentScreen, PwmOut &piezoBuzzer, Location &location, DFRobot_RGBLCD1602 &lcd) : currentScreen(currentScreen), piezoBuzzer(piezoBuzzer), location(location), lcd(lcd) {}

    void alarmClock(); // Hovedfunksjon som henter tid og sjekker om alarm er aktiv osv. (kjøres i egen tråd)
    void display(); // Funkson som viser klokka/alarm
    void set(); // Fuksjon som vises når bruker setter alarm
};

#endif