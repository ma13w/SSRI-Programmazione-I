#ifndef MINIBROWSER_H
#define MINIBROWSER_H

#define MAX_FAV 100
#define MAX_HIST 100

struct favourites {
    char url[255];
    char title[255];
};

struct history {
    char url[255];
    char title[255];
    char timestamp[255]; //per semplificare timestamp sarà una stringa
};

int findprotocol(char url[], char protocol[]);
int findhost(char url[], char host[]);
int findport(char url[], char port[], char protocol[]);
int findpath(char url[], char path[]);

int resolveDNS(char host[], char ip[]);
int connectTCP(char ip[], char port[]);
int sendHTTPRequest(int sockfd, char host[], char path[]);
int receiveHTTPResponse(int sockfd);

int menu();
int visitSite(char url_req[255], struct history hist[], int *numeroHistory);
int addFavourites(char url[], char title[], struct favourites fav[], int *numeroFav);
void viewFavourites(int numeroFav, struct favourites fav[]);
void openviewFavourites(int numeroFav, struct favourites fav[], struct history hist[], int *numeroHistory);
void viewHistory(int numeroHistory, struct history hist[]);
void addToHistory(int *numeroHistory, struct history hist[], char url[], char title[]);

void info();

#endif
