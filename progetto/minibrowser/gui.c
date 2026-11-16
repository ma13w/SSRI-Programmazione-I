#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#include <unistd.h>
#include <stdint.h>
#include <time.h>

#include "minibrowser.h"

int menu() {
    int choose;
    printf("================================\n");
    printf("          MINI BROWSER\n");
    printf("================================\n\n");

    printf("1. Visita un sito\n");
    printf("2. Preferiti\n");
    printf("3. Cronologia\n");
    printf("4. Informazioni sul browser\n");
    printf("5. Esci\n");

    printf("\nScelta: ");

    scanf("%d", &choose);
    while(getchar() != '\n');
    return choose;
}

int visitSite(char url_req[255], struct history hist[], int *numeroHistory){
    char url[255], protocol[255], host[255], port[255], path[255];

    if(url_req[0] == '\0'){
        printf("Inserisci url: ");
        fgets(url, sizeof(url), stdin);
        url[strcspn(url, "\n")] = '\0'; // rimuovo a capo di fgets
    }else{
        strcpy(url, url_req);
    }

    if (!findprotocol(url, protocol)) return 1;
    if (!findhost(url, host)) return 1;
    if (!findport(url, port, protocol)) return 1;
    if (!findpath(url, path)) return 1;

    if (strcmp(protocol, "http") != 0) {
        printf("Errore: HTTPS non è supportato!\n");
        return 1;
    }

    // DNS resolving
    char ip[INET_ADDRSTRLEN];

    if (!resolveDNS(host, ip)) {
        printf("Errore risoluzione DNS!\n");
        return 1;
    }

    printf("Indirizzo IP: %s\n", ip);

    // connect TCP
    int sockfd = connectTCP(ip, port);
    if (sockfd == -1) return 1;

    // HTTP REQUEST
    if (!sendHTTPRequest(sockfd, host, path)) {
        close(sockfd);
        return 1;
    }

    // HTTP RESPONSE
    if (!receiveHTTPResponse(sockfd)) {
        close(sockfd);
        return 1;
    }

    // Chiudo il socket
    close(sockfd);

    addToHistory(numeroHistory, hist, url, host); // Aggiungo alla cronologia

    return 0;
}

int addFavourites(char url[], char title[], struct favourites fav[], int *numeroFav){
    if (*numeroFav >= MAX_FAV) {
        printf("Hai raggiunto il numero massimo di preferiti!\n");
        return 0;
    }
     
    strcpy(fav[*numeroFav].title, title);
    strcpy(fav[*numeroFav].url, url);
    (*numeroFav)++;

    return 1;
}

void viewFavourites(int numeroFav, struct favourites fav[]){
    if(numeroFav == 0){
        printf("Non ci sono preferiti!\n");
        return;
    }

    for (int i = 0; i < numeroFav; i++) printf("%d. %s - %s\n", i + 1, fav[i].title, fav[i].url);
}

void openviewFavourites(int numeroFav, struct favourites fav[], struct history hist[], int *numeroHistory){
    int index;
    if(numeroFav == 0){
        printf("Non ci sono preferiti!\n");
        return;
    }

    viewFavourites(numeroFav, fav);

    printf("Inserisci l'indice: ");
    scanf("%d", &index);
    while(getchar() != '\n');

    visitSite(fav[index - 1].url, hist, numeroHistory);
}

void viewHistory(int numeroHistory, struct history hist[]){
    if (numeroHistory == 0) {
        printf("La cronologia è vuota!\n");
        return;
    }

    printf("\nCRONOLOGIA: \n");

    for (int i = 0; i < numeroHistory; i++) {
        printf("%d. %s\n", i + 1, hist[i].url);
    }
}
void addToHistory(int *numeroHistory, struct history hist[], char url[], char title[]){
    if(*numeroHistory >= MAX_HIST) {
        printf("Hai raggiunto il numero massimo di cronologia!\n");
        return;
    }
    
    strcpy(hist[*numeroHistory].url, url);
    strcpy(hist[*numeroHistory].title, title);

    // calcola timestamp
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
        sprintf(hist[*numeroHistory].timestamp, "%04d-%02d-%02d %02d:%02d:%02d",
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
            t->tm_hour, t->tm_min, t->tm_sec);
    
    (*numeroHistory)++;
}

void info(){
    printf("Mini Browser v1.0\n");
    printf("Sviluppato da Matteo Cali'\n");
    printf("Universita' degli Studi di Milano\n");
    printf("Corso di Programmazione I\n");
    printf("Anno Accademico 2026/2027\n\n");
}
