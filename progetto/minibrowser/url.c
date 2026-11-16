#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int findprotocol(char url[], char protocol[]){
    strcpy(protocol, url);
    for(int i = 0; i < strlen(protocol); i++) protocol[i] = tolower(protocol[i]);
    char *fineprotocollo = strstr(protocol, "://");

    if(fineprotocollo == NULL) return 0;
    *fineprotocollo = '\0';

    if(strcmp(protocol, "http") == 0 || strcmp(protocol, "https") == 0){
        return 1;
    }

    return 0;
}

int findhost(char url[], char host[]){
    strcpy(host, url);
    for(int i = 0; i < strlen(host); i++) host[i] = tolower(host[i]);
    
    char *inizio = strstr(url, "://");
    if(inizio == NULL) return 0;

    inizio += 3; //salta ://

    int i;
    for(i = 0; inizio[i] != '\0' && inizio[i] != '/' && inizio[i] != ':' && inizio[i] != '?' && inizio[i] != '#'; i++) host[i] = inizio[i];
    host[i] = '\0';

    return i > 0; //quanti caratteri ha copiato (minimo 1)
}

int findport(char url[], char port[], char protocol[]){
    strcpy(port, url);

    char *inizio = strstr(port, "://");
    if(inizio == NULL) return 0;
    inizio += 3; //salta ://

    char *inizio_port = strstr(inizio, ":");
    if(inizio_port != NULL){
        inizio_port += 1; //salta i :

        int i;
        for(i = 0; inizio_port[i] != '\0' && inizio_port[i] != '/' && inizio_port[i] != '?' && inizio_port[i] != '#'; i++) port[i] = inizio_port[i];
        port[i] = '\0';

        return i > 0; //quanti caratteri ha copiato (minimo 1)
    }else{
        if(strcmp(protocol, "http") == 0) strcpy(port, "80");
        else if(strcmp(protocol, "https") == 0) strcpy(port, "443");
        else return 1;
    }
    
    return 1;
}
int findpath(char url[], char path[]){
    char *inizio = strstr(url, "://");
    if(inizio == NULL) return 0;
    inizio += 3; //salta ://

    char *inizio_path = strstr(inizio, "/");
    if(inizio_path == NULL){
        strcpy(path, "/");
        return 1;
    }else{
        strcpy(path, inizio_path);
        return 1;
    }

    return 0;
}