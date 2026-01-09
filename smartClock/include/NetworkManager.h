#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include "mbed.h"
#include "root_ca_cert.h"
#include "json.hpp"
    
class NetworkManager {
public:
    //Lage peker til default network interface
    NetworkInterface *network = NetworkInterface::get_default_instance();

    // Funksjon for å koble til nettverk
    void connect();
    // Funksjon for å sende en forespørsel
    void send_request(const char* root_ca_cert, const char* hostname, char* request, char* buffer, int buffer_size);
};


#endif