#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Nodo {
    int valore;
    struct Nodo *next;
};

void print(struct Nodo **head){
    struct Nodo *current = *head;
    if(current == NULL) printf("Lista vuota\n");
    else{
        printf("\n\n---------- LISTA ----------\n");
        while(current != NULL){
            printf("%d\t\t%p\n", current->valore, (void *)current->next);
            current = current->next;
        }
    }
}

int inserisciInTesta(int n, struct Nodo **head);
int inserisciInCoda(int n, struct Nodo **head);
int rimuoviInTesta(struct Nodo **head);
int rimuoviInCoda(struct Nodo **head);
void cancella(struct Nodo **head);

int salva(struct Nodo *head, char *s);
int carica(struct Nodo **head, char *s);
int rimuovi(int n, struct Nodo **head);
void stampaRicorsiva(struct Nodo *node);

int main(){
    struct Nodo *head = NULL;
    int input, data;
    char fileName[BUFSIZ];

    do{
        printf("\n\n------------------------\n");
        printf("1 Aggiungi un elemento in testa (inserito dall’utente)\n");
        printf("2 Rimuovi un elemento dalla testa\n");
        printf("3 Aggiungi un elemento in coda (inserito dall’utente)\n");
        printf("4 Rimuovi un elemento dalla coda\n");
        printf("5 Rimuovi un elemento in lista (inserito dall’utente)\n");
        printf("6 Carica lista da file\n");
        printf("7 Salva lista su file\n");
        printf("8 Stampa\n");
        printf("9 Stampa la lista in ordine inverso\n");
        printf("10 Cancella gli elementi di una lista\n");
        printf("0 Esci dal programma\n");

        do{
            printf("Menu:\n>>> ");

            if(scanf("%d", &input) != 1){
                while(getchar() != '\n');
                input = -1;
            }
        }while(input < 0 || input > 10);

        switch(input){
            case 1:
                printf("Inserisci il numero da inserire in testa: ");
                scanf("%d", &data);
                inserisciInTesta(data, &head);
                break;
            case 2:
                rimuoviInTesta(&head);
                break;
            case 3:
                printf("Inserisci il numero da inserire in coda: ");
                scanf("%d", &data);
                inserisciInCoda(data, &head);
                break;
            case 4:
                rimuoviInCoda(&head);
                break;
            case 5:
                printf("Inserisci il numero da eliminare: ");
                scanf("%d", &data);
                rimuovi(data, &head);
                break;
            case 6:
                printf("Inserisci il nome del file da caricare: ");
                scanf("%255s", fileName);

                carica(&head, fileName);
                break;

            case 7:
                printf("Inserisci il nome del file su cui salvare: ");
                scanf("%255s", fileName);

                salva(head, fileName);
                break;
            case 8:
                print(&head);
                break;
            case 9:
                stampaRicorsiva(head);
                break;
            case 10:
                cancella(&head);
                printf("Lista cancellata.\n");
                break;
            case 0:
                cancella(&head);
                printf("Programma terminato.\n");
                break;
            default: 
                printf("Scelta non valida!\n");
                break;
        }
    }while(input != 0);

    return 0;
}

int inserisciInTesta(int n, struct Nodo **head){
    struct Nodo *newNode = (struct Nodo *)malloc(sizeof(struct Nodo));
    if(newNode == NULL) return -1;

    newNode->valore = n;
    newNode->next = *head;

    *head = newNode;

    return newNode->valore;
}

int inserisciInCoda(int n, struct Nodo **head){
    struct Nodo *current;

    struct Nodo *newNode = (struct Nodo *)malloc(sizeof(struct Nodo));
    if(newNode == NULL) return -1;

    newNode->valore = n;
    newNode->next = NULL;

    if(*head == NULL) *head = newNode;
    else{
        current = *head;
        while(current->next != NULL) current = current->next;
        current->next = newNode;
    }
    
    return newNode->valore;
}

int rimuoviInTesta(struct Nodo **head){
    if(*head == NULL) return -1;
    
    struct Nodo *old = *head;
    *head = (*head)->next;

    free(old);
    return 0;
}

int rimuoviInCoda(struct Nodo **head){
    struct Nodo *current;

    if(*head == NULL) return -1;
    else{
        current = *head;
        while((current->next)->next != NULL) current = current->next;
        free(current->next);
        current->next = NULL;
    }

    return 0;
}

void cancella(struct Nodo **head){
    struct Nodo *current, *nextNode;
    current = *head;

    while(current != NULL){
        nextNode = current->next;
        free(current);
        current = nextNode;
    }

    *head = NULL;
}

int salva(struct Nodo *head, char *s){
    FILE *fptr;
    fptr = fopen(s, "w");
    if(fptr == NULL){
        printf("Errore! File non aperto.\n");
        return -1;
    }

    struct Nodo *current = head;
    while(current != NULL){
        fprintf(fptr, "%d\n", current->valore);
        current = current->next;
    }

    fclose(fptr);
    return 0;
}

int carica(struct Nodo **head, char *s){
    FILE *fptr;
    fptr = fopen(s, "r");
    if(fptr == NULL){
        printf("Errore! File non aperto.\n");
        return -1;
    }

    char line[256];
    while(fgets(line, sizeof(line), fptr) != NULL){
        line[strcspn(line, "\n")] = '\0';
        if(line[0] != '\0'){
            inserisciInTesta(atoi(line), head);
        }
    }

    // METODO DUE: PIU SEMPLICE
    // int n;
    // while(fscanf(fptr, "%d\n", &n)==1){
    //     inserisciInTesta(n, head);
    // }

    fclose(fptr);
    return 0;
}

int rimuovi(int n, struct Nodo **head){
    if(*head == NULL) return -1;

    struct Nodo *previous, *current;
    previous = current = *head;

    if(current->valore == n){
        rimuoviInTesta(head);
        return n;
    }else{
        while(current != NULL){
            if(current->valore == n){
                previous->next = current->next;
                free(current);
                return n;

            }
            previous = current;
            current = current->next;
        }
    }

    return -1;
}

void stampaRicorsiva(struct Nodo *node){
    if(node == NULL) return;
    stampaRicorsiva(node->next);
    printf("%d\n", node->valore);
}