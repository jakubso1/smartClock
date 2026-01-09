#include "Weather.h"

void Weather::get() {
    response = false;
    const char* hostname = "api.openweathermap.org";
    char request[256];

    // Legge til requesten i request bufferen
    snprintf(request, sizeof(request),
            "GET /data/2.5/weather?lat=%f&lon=%f&appid=4cb11088666ef1cd075b59f043d3509e&units=metric HTTP/1.1\r\n"
            "Host: api.openweathermap.org\r\n"
            "Connection: close\r\n"
            "\r\n", location.latitude, location.longitude);
    
    char buffer[3000]; // Buffer for å lagre responsen
    memset(buffer, 0, 3000); // Nullstille hele bufferen

    // Sende request
    network.send_request(weather_root_ca_cert, hostname, request, buffer, sizeof(buffer));

    // Finne start på json (første {)
    char *json_data_start = strchr(buffer, '{');
    uint32_t json_source_size = strlen(buffer);

    while (json_source_size > 0) {
        if (json_data_start[json_source_size] == '}') {
            break;  // Stoppe på den avsluttende }
        } 
        else {
            json_data_start[json_source_size] = '\0';
        }
        json_source_size--;
    }

    // Parse json-strengen til et json-objekt
    nlohmann::json j_object = nlohmann::json::parse(json_data_start, nullptr, false);
    
    Weather::weatherDescription = j_object["weather"][0]["description"]; // Hente vær
    Weather::temperature = j_object["main"]["temp"]; // Hente temperatur
    response = true;
}

// Funksjon som bli brukt i tråd for å hente vær
void Weather::thread() {
    while (true) {
        ThisThread::sleep_for(15min);
        get();
    }
}

// Funksjon for å vise på skjerm
void Weather::display() {
    lcd.clear(); 
    lcd.printf("%s", weatherDescription.c_str());
    lcd.setCursor(0, 1);
    lcd.printf("%.f degrees", temperature);
}