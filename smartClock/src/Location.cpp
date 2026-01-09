#include "mbed.h"
#include "Location.h"
#include <string>

// Funksjon for å hente ipgeolokasjon
void Location::get() {
    const char* hostname = "api.ipgeolocation.io";
    char request[] = "GET /ipgeo?apiKey=a572cc64e06a4b6da85f9ac69bd372a5 HTTP/1.1\r\n"
                    "Host: api.ipgeolocation.io\r\n"
                    "Connection: close\r\n"
                    "\r\n";
    char buffer[3000]; // Buffer for å lagre responsen
    memset(buffer, 0, 3000); // Nullstille hele bufferen

    // Sende request
    network.send_request(location_root_ca_cert, hostname, request, buffer, sizeof(buffer));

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

    unix_epoch_time = j_object["time_zone"]["current_time_unix"]; // Hente unix epoch time
    set_time(Location::unix_epoch_time); // Sette rtc med en gang slik at vi ikke mister noen sekund
    time_zone = j_object["time_zone"]["offset_with_dst"]; // Hente time zone
    daylight_saving_time = j_object["time_zone"]["dst_start"]["utc_time"]; // Hente daylight saving time
    latitude = std::stof(j_object["latitude"].get<std::string>()); // Hente latitude
    longitude = std::stof(j_object["longitude"].get<std::string>()); // Hente longitude
    city = j_object["city"]; // Hente city 
}

// Funksjon for å vise ipgeolokasjon informasjon på skjerm
void Location::startup() {
    lcd.clear();
    lcd.printf("Unix epoch time:");
    lcd.setCursor(0, 1);
    lcd.printf("%.3f", unix_epoch_time);
    ThisThread::sleep_for(2s);

    lcd.clear();
    lcd.printf("Lat: %f", latitude);
    lcd.setCursor(0, 1);
    lcd.printf("Lon: %f", longitude);
    ThisThread::sleep_for(2s);

    lcd.clear();
    lcd.printf("City:");
    lcd.setCursor(0, 1);
    lcd.printf("%s", city.c_str());
    ThisThread::sleep_for(2s);
}

// Funksjon som viser verdiene brukeren har satt manuelt for lat og lon
void Location::set() {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.printf("Lat: %d.%d%d%d%d", latInt, latDec1, latDec2, latDec3, latDec4);
    lcd.setCursor(0,1);
    lcd.printf("Lon: %d.%d%d%d%d", lonInt, lonDec1, lonDec2, lonDec3, lonDec4);
}