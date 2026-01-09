#include "NetworkManager.h"
#include <cstdio>
#include <string>

// Funksjon for å koble seg på nettverket
void NetworkManager::connect() {
    nsapi_size_or_error_t result; 
    result = network->connect(); //Koble til nettverket

    //Sjekke om vi klarte å koble til
    if (result == 0) {
        printf("Successfully connected to WiFi\n");
    }
    else  {
        printf("Could not connect to WiFi\n");
    }
}

// Funksjon for å sende request
void NetworkManager::send_request(const char* root_ca_cert, const char* hostname, char* request, char* buffer, int buffer_size) {
    TLSSocket socket;
    SocketAddress address;
    nsapi_size_or_error_t result; 

    socket.open(network); //Åpner en socket
    socket.set_root_ca_cert(root_ca_cert); //Sette root sertifikat
    socket.set_hostname(hostname); //Sette hostname til der vi skal koble til
    address.set_port(443); //Sette portnummer vi skal koble oss på
    
    //Gjøre et dns oppslag (dns oversetter hostname til en ip-adresse)
    //For å kunne tilkoble et hostname så må vi først hente ip-adressen til det hostnamet
    network->gethostbyname(hostname, &address);

    //Koble til socket med valgt adresse og sjekke om det gikk gjennom
    result = socket.connect(address);
    if (result == 0) {
        printf("Successfully connected to the socket!\n");
    }
    else {
        printf("Failed to connect to socket: %d\n", result);
    }

    nsapi_size_t bytes_to_send = strlen(request);//Beregne hvor mange bytes som skal sendes
    nsapi_size_or_error_t bytes_sent = 0;//Telle hvor mange bytes som vi har fått sendt

    //Loope helt til bytes_to_send blir 0, da stopper loopen
    while (bytes_to_send) {
        //Sende data, første parameter er hva vi skal sende, den andre er hvor mye data vi vil sende
        bytes_sent = socket.send(request + bytes_sent, bytes_to_send);

        //Hvis en feil oppstår
        if (bytes_sent < 0) {
            printf("Error sending request");
            break;
        }
        else {
            printf("Sending %d bytes\r\n", bytes_sent);
        }
        //Redusere bytes_to_send med antallet bytes som allerede er sendt
        bytes_to_send -= bytes_sent;
    }

    //Buffer for å lagre mottatt data
    int remaining_bytes = buffer_size;//Beregner hvor mange bytes som er igjen for å motta
    int received_bytes = 0;//Variabel for å holde oversikt over hvor mange bytes som er mottatt

    //Loop som fortsetter så lenge det er data å motta
    while (remaining_bytes > 0) {
        //Motta data, starter fra hvor vi sist stoppet og chunck size på 100 bytes
        nsapi_size_or_error_t result = socket.recv(buffer + received_bytes, 100);

        //Hvis result er 0 så er det ikke noe mer å motta
        if (result == 0){
            break;
        }

        //Hvis det er negativt så har det oppstått en feil
        if (result < 0) {
            printf("Error receiving data\n");
            break;
        }
        //Oppdatere hvor mange bytes som er mottatt og hvor mange bytes som gjenstår å motta
        received_bytes += result;
        remaining_bytes -= result;
    }
    socket.close();//Lukke socket-en
    return;
}