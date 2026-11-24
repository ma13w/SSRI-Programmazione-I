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

    inserisciInTesta(5, &head);
    inserisciInTesta(2, &head);
    inserisciInTesta(3, &head);

    inserisciInCoda(7, &head);
    inserisciInCoda(9, &head);
    inserisciInCoda(8, &head);

    inserisciInTesta(0, &head);

    print(&head);
    rimuoviInTesta(&head);
    print(&head);
    rimuoviInCoda(&head);
    rimuoviInCoda(&head);
    print(&head);

    salva(head, "output10.1.txt");
    cancella(&head);

    printf("NEW\n");
    carica(&head, "output10.1.txt");
    print(&head);

    rimuovi(52, &head);
    rimuovi(5, &head);
    print(&head);

    printf("STAMPARICORSIVA \n");
    stampaRicorsiva(head);

    cancella(&head);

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
    else if((*head)->next == NULL){
        free(*head);
        *head = NULL;

        return 0;
    }else{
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

    char line[256], *end;
    while(fgets(line, sizeof(line), fptr) != NULL){
        line[strcspn(line, "\n")] = '\0';
        if(line[0] != '\0'){
            inserisciInTesta(atoi(line), head);
        }
    }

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