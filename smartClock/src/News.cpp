#include "News.h"
#include <cstring>
#include <string>

void News::get() {
    response = false;
    const char* hostname = "feeds.thelocal.com";
    char request[] = "GET /rss/no HTTP/1.1\r\n"
                    "Host: feeds.thelocal.com\r\n"
                    "Connection: close\r\n"
                    "\r\n";
    static char buffer[5000]; // Buffer for å lagre responsen
    memset(buffer, 0, 5000); // Nullstill hele bufferen
    network.send_request(news_root_ca_cert, hostname, request, buffer, sizeof(buffer));

    //printf("Buffer content: %s\n", buffer);

    char* ptr = buffer; // Lage en peker som peker på starten av teksten i buffer
    int newsFound = 0; // Variabel for å holde styr på hvor mange nyheter vi har så langt

    // Loop som kjører så lenge vi har mindre enn 3 nyheter
    while (newsFound < 3) {
        // Finne item tag
        ptr = strstr(ptr, "<item");
        if (!ptr) break;

        // Så finne title taggen
        ptr = strstr(ptr, "<title>");
        if (!ptr) break;
        ptr += strlen("<title>");  // hopp over selve tag-open

        // Så finne slutten på title taggen
        char* end = strstr(ptr, "</title>");
        if (!end) break;

        // Fjerne unødvendige tegn    
        char* start = ptr;
        while (*start==' ' || *start=='\n' || *start=='\r') {
            start++;
        }
        char* finish = end - 1;
        while (finish > start && (*finish==' ' || *finish=='\n' || *finish=='\r')) {
            finish--;
        }

        // Beregne lengden på nyhets-teksten
        size_t len = finish - start + 1;
        // Vi må sørge for at vi ikke overskrider bufferstørrelsen
        if (len > sizeof(headline[newsFound]) - 1) {
            len = sizeof(headline[newsFound]) - 1;
        }
        // Kopier nyhetsteksten inn i headline-arrayet
        memcpy(headline[newsFound], start, len);
        //Legge til null-terminator
        headline[newsFound][len] = '\0';

        newsFound++; // Øke antall funnet
        ptr = end + strlen("</title>"); // Flytte pekeren for å lette etter neste nyhet
    }
    response = true;
}

// Funksjon for nyhets tråd
void News::thread() {
    while (true) {
        ThisThread::sleep_for(15min);
        get();
    }
}

void News::display() {
    lcd.clear(); 
    lcd.setCursor(0, 0);
    lcd.printf("The Local Norway");

    // Sett sammen teksten som skal scrolles gjennom
    std::string newsText = std::string(headline[0]) + " --- " + headline[1] + " --- " + headline[2] + " --- ";
    std::string scrollText = newsText + newsText.substr(0, 16);
    
    // For loop for å scrolle gjennom nyhetene horisontalt
    for (size_t i = 0; i + 16 <= scrollText.size(); ++i) {
        //Sjekker om den har blitt false, det betyr at bt4 ble trykket og vi skal til neste screen
        if (!newsScrolling) {
            return;
        }
        lcd.setCursor(0,1);
        // Skrive ut 16 tegn om gangen
        lcd.printf("%-16s", scrollText.substr(i,16).c_str());
        ThisThread::sleep_for(200ms);
    }
}