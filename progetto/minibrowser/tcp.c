#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

int connectTCP(char ip[], char port[]){
    int sockfd = socket(AF_INET, SOCK_STREAM, 0); //AF_INET = IPv4 e SOCK_STREAM = TCP, 0 Non specifico nessun protocollo
    if(sockfd == -1) return -1;

    struct sockaddr_in server = {0}; //imposto tutti i campi a 0

    server.sin_family = AF_INET; //imposto IPv4
    server.sin_port = htons(atoi(port)); //htons converte il numeo nel formato di rete
    
    if(inet_pton(AF_INET, ip, &server.sin_addr) <=0 ){//inet_pton da IP testuale a binario
        close(sockfd);
        return -1;
    }

    if(connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) { close(sockfd); return -1; } 
    //connect(socket, indirizzo server, dimensione dell'indirizzo server)

    return sockfd;
}

int sendHTTPRequest(int sockfd, char host[], char path[]){
    char request[1024];

    //sprintf scrive nel buffer e non stampa
    sprintf(request,
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Connection: close\r\n"
        "User-Agent: cali-minibrowser/1.0\r\n"
        "\r\n",
        path, host
    );

    // invia effettivamente i byte della richiesta nel socket 
    if(send(sockfd, request, strlen(request), 0) == -1) return 0;

    return 1;
}

int receiveHTTPResponse(int sockfd) {
    char buffer[1024];
    int received;

    // salva il numero di byte ricevuti e continua solo se received > 0
    while((received = recv(sockfd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[received] = '\0';
        printf("%s", buffer);
    }

    // errore durante la connessione
    if(received == -1) return 0;

    return 1;
}