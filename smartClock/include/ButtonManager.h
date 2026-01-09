#ifndef BUTTONMANAGER_H
#define BUTTONMANAGER_H

#include "Screen.h"
#include "Alarm.h"
#include "Location.h"
#include "News.h"

class ButtonManager {
public:
    Screen &currentScreen; // Referanse til nåværende skjerm
    Alarm &alarm; // Referanse til alarm
    Location &location; // Referanse til lokasjon (brukt for å sette lat og lon)
    LocationEdit &LocationEdit; // Referanse til klasse for å sette lat og lon manuelt
    News &news; //Referanse til news for å stoppe å scrolle gjennom nyhetene

    // Referanse til knapper
    InterruptIn &btn1;
    InterruptIn &btn2;
    InterruptIn &btn3;
    InterruptIn &btn4;

    bool debounceActive = false; // Variabel for debaouncing
    Timeout debounce_timer; // Timer for debouncing

    //Konstruktor som tar imot referanser og setter dem
    ButtonManager(Alarm &alarm ,Screen &currentScreen, Location &location, enum LocationEdit &locationEdit, News &news, InterruptIn &btn1, InterruptIn &btn2, InterruptIn &btn3, InterruptIn &btn4) : alarm(alarm), currentScreen(currentScreen), location(location), LocationEdit(locationEdit), news(news), btn1(btn1), btn2(btn2), btn3(btn3), btn4(btn4) {
        // Koble hver knapp til sin interrupt funksjon
        btn1.fall(callback(this, &ButtonManager::btn1_interrupt));
        btn2.fall(callback(this, &ButtonManager::btn2_interrupt));
        btn3.fall(callback(this, &ButtonManager::btn3_interrupt));
        btn4.fall(callback(this, &ButtonManager::btn4_interrupt));
    } 
    // Funksjoner for håndering av debouncing
    void enableButton();
    bool click();

    // Interrupt funksjoner for alle knapper
    void btn1_interrupt();
    void btn2_interrupt();
    void btn3_interrupt();
    void btn4_interrupt();
    
    // Funksjoner for når bruker skal sette latitude og longitude manuelt
    void btn1EditLocation();
    void btn2EditLocation();
    void btn3EditLocation();
    void btn4EditLocation();
};

#endif