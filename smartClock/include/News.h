#ifndef NEWS_H
#define NEWS_H

#include "NetworkManager.h"
#include "DFRobot_RGBLCD1602.h"

class News {
public:
    // Referanser til nettverk og lcd
    NetworkManager &network;
    DFRobot_RGBLCD1602 &lcd;

    char headline[3][256]; // Buffer for å lagre 3 nyheter
    bool response = false; // Variabel for å sjekke om vi har mottat en response
    bool newsScrolling = true; 

    // Konstruktør som tar imot parametre og setter dem
    News(NetworkManager &network, DFRobot_RGBLCD1602 &lcd) : network(network), lcd(lcd) {}

    void get(); // Funksjon for å hente nyheter
    void thread(); // Funksjon for nyhets tråd
    void display(); // Funkjon for å vise info på skjermen
};

#endif