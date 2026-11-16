#include <stdio.h>
#include <string.h>

#include "minibrowser.h"

int main(){
    int choose;
    char url[255], title[255];

    struct favourites fav[MAX_FAV];
    int numeroFav = 0;

    struct history hist[MAX_HIST];
    int numeroHistory = 0;

    do{
        choose = menu();
        switch(choose){
            case 1:
                visitSite("", hist, &numeroHistory);
                break;
            case 2:
                printf("1. Lista preferiti\n");
                printf("2. Apri un sito nei preferiti\n");
                printf("3. Aggiungi sito nei preferiti\n");

                printf("\nScelta: ");
                scanf("%d", &choose);
                while(getchar() != '\n');

                switch(choose){
                    case 1:
                        viewFavourites(numeroFav, fav);
                        break;
                    case 2:
                        openviewFavourites(numeroFav, fav, hist, &numeroHistory);
                        break;
                    case 3:
                        printf("Inserisci l'URL del sito da aggiungere ai preferiti: ");
                        fgets(url, sizeof(url), stdin);
                        url[strcspn(url, "\n")] = '\0'; // rimuovo a capo di fgets

                        printf("Inserisci il titolo del sito: ");
                        fgets(title, sizeof(title), stdin);
                        title[strcspn(title, "\n")] = '\0'; // rimuovo a capo di fgets

                        if (addFavourites(url, title, fav, &numeroFav)) {
                            printf("Sito aggiunto ai preferiti!\n");
                        } else {
                            printf("Errore nell'aggiunta ai preferiti!\n");
                        }
                        break;
                }
                break;
            case 3:
                viewHistory(numeroHistory, hist);
                break;
            case 4:
                info();
                break;
            case 5:
                printf("Grazie per aver utilizzato il Mini Browser!\n");
                break;
            default:
                printf("Scelta non valida!\n");
        }
    }while(choose != 5);

    return 0;

}