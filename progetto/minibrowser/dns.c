#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int resolveDNS(char *dominio, char ip[]) {
    struct addrinfo opzioni = {0};
    struct addrinfo *risultato;

    opzioni.ai_family = AF_INET; // solo IPv4

    // risolvo effettivamente il dominio in un indirizzo IP
    if(getaddrinfo(dominio, NULL, &opzioni, &risultato) != 0) return 0;

    // recupero solo il primo risultato
    struct sockaddr_in *ipv4 = (struct sockaddr_in *)risultato->ai_addr;

    // transformo l'indirzzo IP in una stringa leggibile
    if(inet_ntop(AF_INET, &ipv4->sin_addr, ip, INET_ADDRSTRLEN) == NULL) {
        freeaddrinfo(risultato);
        return 0;
    }

    freeaddrinfo(risultato);

    return 1;
}