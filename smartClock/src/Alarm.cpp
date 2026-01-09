#include "Alarm.h"
#include <ctime>

// Hovedfunksjon for å sjekke tid og alarm
void Alarm::alarmClock () {
    // Loop som vil kjøre hele tiden
    while (true) {
        // Hente nåværende tid
        time_t now = time(NULL);
        struct tm* time = localtime(&now);

        //Justere for tidssone
        time->tm_hour += location.time_zone;

        // Lagre nåværende time og minutt
        int currentHour = time->tm_hour;
        int currentMin = time->tm_min;

        //Lagre tiden i en buffer slik at vi kan printe den ut som en string
        strftime(buffer, sizeof(buffer), "%a %d %b %H:%M", time);

        // Før vi kan sjekke om alarmen skal gå av må vi sjekke om den er på og satt
        if (isEnabled && isSet) {
            // Slå på alarm på riktig tidspunkt
            if (!isMuted && !isActive && !isSnoozed && hour == currentHour && minute == currentMin) {
                currentScreen = Screen::CLOCK_ALARM;
                isActive = true; // Aktivere alarmen
                muteAt = now + 600; // Sette at den skal mutes om 10 min
            }
            // Mute alarmen etter 10 min
            if (isActive && !isSnoozed && now >= muteAt) {
                isActive = false;
            }
            // Snooze alarmen
            if (isSnoozeSet) {
                isSnoozed = true;
                isActive = false;
                snoozeUntil = now + 300; // Sette at den skal snooze i 5 min 
                isSnoozeSet = false;
            }
            // Snooze alarmen i 5 min    
            if (isSnoozed && now >= snoozeUntil) {
                currentScreen = Screen::CLOCK_ALARM;
                isSnoozed = false;
                isActive = true;
                muteAt = now + 600; // Resette etter den har blitt snoozet at den skal bli mutet etter 10 min
                snoozeUntil = 0;
            }
            // Mute alarmen
            if (isMuted) {
                isActive = false;
                isSnoozed = false;
                muteAt = 0;
                snoozeUntil = 0;
            }
        }
        ThisThread::sleep_for(1s); //Sove 1s
    }
}

// Funksjon for å vise tid/alarm på skjermen
void Alarm::display() {
    lcd.clear(); //Tømme LCD-skjerm 
    lcd.setCursor(0, 0);
    // Printe ut dag, dato, måned og tid
    lcd.printf("%s", buffer);

    // Hvis alarm er skrudd på og er satt
    if (isEnabled && isSet) {
        lcd.setCursor(0, 1);
        // Hvis alarmen er aktiv
        if (isActive) {
            lcd.printf("Alarm (A)  %02d:%02d", hour, minute);
            // Skru på buzzeren slik at den lager lyd
            piezoBuzzer.period(0.001); //Sette periode
            piezoBuzzer = 0.5; //Sette duty cycle (50% av, 50% på)
        } 
        // Hvis alarmen er satt på snooze
        else if (isSnoozed) {
            lcd.printf("Alarm (S)  %02d:%02d", hour, minute);
            piezoBuzzer = 0; // Mute buzzeren
        } 
        // Ellers hvis den er satt eller muted
        else if (isSet || isMuted){
            lcd.printf("Alarm      %02d:%02d", hour, minute);
            piezoBuzzer = 0; // Mute buzzeren
        }
    }
    else {
        piezoBuzzer = 0;
    }
}

// Funksjon som blir vist når bruker setter alarm
void Alarm::set() {
    lcd.clear(); 
    lcd.printf("Set alarm: %02d:%02d", hour, minute); 
}