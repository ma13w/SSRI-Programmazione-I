#include <stdio.h>
#include <stdlib.h>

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