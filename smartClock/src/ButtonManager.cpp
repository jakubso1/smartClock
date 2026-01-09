#include "ButtonManager.h"
// ved å bruke modulus (%) så passer vi på at verdier ikke overstiger satte verdier

void ButtonManager::enableButton() {
    debounceActive = false;
}

// Funksjon for å håndtere debouncing
bool ButtonManager::click() {
    if (debounceActive) return false;
    debounceActive = true;
    // Kalle på funksjon etter en satt tidsforsinkelse
    debounce_timer.attach(callback(this , &ButtonManager::enableButton), 250ms);
    return true;
}

// Interruptfunksjon som håndterer hva som skal når btn1 blir trykket i de ulike screen states-ene
void ButtonManager::btn1_interrupt() {
    if (!click()) return; // Sjekker for debounce

    switch(currentScreen) {
        case Screen::CLOCK_ALARM: currentScreen = Screen::TEMPERATURE_HUMIDITY; break;
        case Screen::SET_ALARM: 
            alarm.isSet = true;
            alarm.isEnabled = true;
            currentScreen = Screen::CLOCK_ALARM; 
            break;
        case Screen::TEMPERATURE_HUMIDITY: currentScreen = Screen::WEATHER; break;
        case Screen::SET_LOCATION: btn1EditLocation(); break;
        case Screen::WEATHER: currentScreen = Screen::NEWS; break;
        case Screen::NEWS: news.newsScrolling = false; currentScreen = Screen::CLOCK_ALARM; break;
        default: break;
    }
}

// Interruptfunksjon som håndterer hva som skal når btn2 blir trykket i de ulike screen states-ene
void ButtonManager::btn2_interrupt() {
    if (!click()) return; // Sjekker for debounce

    switch(currentScreen) {
        case Screen::CLOCK_ALARM: 
        if (alarm.isActive) {
            alarm.isSnoozeSet = true;
            break;
        }
        else {
            currentScreen = Screen::SET_ALARM;
            break;
        }
        case Screen::SET_ALARM:  alarm.hour = 0; alarm.minute = 0; break; // Resette satt alarm
        case Screen::TEMPERATURE_HUMIDITY: break;
        case Screen::WEATHER: 
            currentScreen = Screen::SET_LOCATION;
            LocationEdit = LocationEdit::LATINT;
            btn2EditLocation();
            break;
        case Screen::SET_LOCATION:
            btn2EditLocation();
            LocationEdit = LocationEdit::LATINT;
            break;
        case Screen::NEWS: break;
        default: break;
    }
}

// Interruptfunksjon som håndterer hva som skal når btn3 blir trykket i de ulike screen states-ene
void ButtonManager::btn3_interrupt() {
    if (!click()) return; // Sjekker for debounce

    switch(currentScreen) {
        case Screen::CLOCK_ALARM:
            if (alarm.isActive || alarm.isSnoozed) {
                alarm.isMuted = true;
            }
            break;
        case Screen::SET_ALARM: alarm.minute = (alarm.minute + 5) % 60; break;
        case Screen::TEMPERATURE_HUMIDITY: break;
        case Screen::SET_LOCATION: btn3EditLocation(); break;
        case Screen::WEATHER: break;
        case Screen::NEWS: break;
        default: break;
    }
}

// Interruptfunksjon som håndterer hva som skal når btn14 blir trykket i de ulike screen states-ene
void ButtonManager::btn4_interrupt() {
    if (!click()) return; // Sjekker for debounce

    switch(currentScreen) {
        case Screen::CLOCK_ALARM: 
            if(alarm.isSet) {
                alarm.isEnabled = !alarm.isEnabled;
                alarm.isActive = false;
            }
            break;
        case Screen::SET_ALARM: alarm.hour = (alarm.hour + 1) % 24; break;
        case Screen::TEMPERATURE_HUMIDITY: break;
        case Screen::SET_LOCATION: btn4EditLocation(); break;
        case Screen::WEATHER: break;
        case Screen::NEWS: break;
    }
}

// Funksjon som bytter 'verdi'
// Hvis vi har 0.0000 setter den første (8.0000) så går vi til neste verdi når denne funksjonen kjøres
void ButtonManager::btn1EditLocation() {
    switch (LocationEdit) {
        case LATINT: LocationEdit = LATDEC1; break;
        case LATDEC1: LocationEdit = LATDEC2; break;
        case LATDEC2: LocationEdit = LATDEC3; break;
        case LATDEC3: LocationEdit = LATDEC4; break;
        case LATDEC4: LocationEdit = LONINT; break;
        case LONINT: LocationEdit = LONDEC1; break;
        case LONDEC1: LocationEdit = LONDEC2; break;
        case LONDEC2: LocationEdit = LONDEC3; break;
        case LONDEC3: LocationEdit = LONDEC4; break; 
        case LONDEC4: //Når alle verdiene er satt må det sjekkes om noen av dem var negative
            if (location.latInt < 0) {
                location.latitude = location.latInt -
                location.latDec1 / 10.0f -
                location.latDec2 / 100.0f -
                location.latDec3 / 1000.0f -
                location.latDec4 / 10000.0f;
            }
            else {
                location.latitude = location.latInt +
                location.latDec1 / 10.0f +
                location.latDec2 / 100.0f +
                location.latDec3 / 1000.0f +
                location.latDec4 / 10000.0f;
            }
            if (location.lonInt < 0) {
                location.longitude = location.lonInt -
                location.lonDec1 / 10.0f -
                location.lonDec2 / 100.0f -
                location.lonDec3 / 1000.0f -
                location.lonDec4 / 10000.0f;
            }
            else {
                location.longitude = location.lonInt +
                location.lonDec1 / 10.0f +
                location.lonDec2 / 100.0f +
                location.lonDec3 / 1000.0f +
                location.lonDec4 / 10000.0f;
            }
            currentScreen = Screen::WEATHER;
            location.isManualLatLonSet = true;
            break;
        }
}

// Funksjon for å nullstille verdiene
void ButtonManager::btn2EditLocation() {
    location.latInt = 0;
    location.latDec1 = 0;
    location.latDec2 = 0;
    location.latDec3 = 0;
    location.latDec4 = 0;
    location.lonInt = 0;
    location.lonDec1 = 0;
    location.lonDec2 = 0;
    location.lonDec3 = 0;
    location.lonDec4 = 0;
}

// Funksjon for å minke verdi, fungerer bare når vi setter heltallet #.0000
void ButtonManager::btn3EditLocation() {
    switch (LocationEdit) {
        case LATINT: location.latInt = (location.latInt - 1) % 91; break;
        case LATDEC1: break;
        case LATDEC2: break;
        case LATDEC3: break;
        case LATDEC4: break;
        case LONINT: location.lonInt = (location.lonInt - 1) % 91; break;
        case LONDEC1: break; 
        case LONDEC2: break; 
        case LONDEC3: break; 
        case LONDEC4: break; 
        default: break;
    }
}

// Funksjon for å øke verdi
void ButtonManager::btn4EditLocation() {
    switch (LocationEdit) {
        case LATINT: location.latInt = (location.latInt + 3) % 91; break;
        case LATDEC1: location.latDec1 = (location.latDec1 + 1) % 10; break;
        case LATDEC2: location.latDec2 = (location.latDec2 + 1) % 10; break;
        case LATDEC3: location.latDec3 = (location.latDec3 + 1) % 10; break;
        case LATDEC4: location.latDec4 = (location.latDec4 + 1) % 10; break;
        case LONINT: location.lonInt = (location.lonInt + 3) % 181; break;
        case LONDEC1: location.lonDec1 = (location.lonDec1 + 1) % 10; break; 
        case LONDEC2: location.lonDec2 = (location.lonDec2 + 1) % 10; break; 
        case LONDEC3: location.lonDec3 = (location.lonDec3 + 1) % 10; break; 
        case LONDEC4: location.lonDec4 = (location.lonDec4 + 1) % 10; break; 
    }
}