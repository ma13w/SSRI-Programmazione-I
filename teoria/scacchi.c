#include <stdio.h>

#define LEN 8

enum pezzi {RE, REGINA, TORRE, ALFIERE, CAVALLO, PEDONE, VUOTO};
enum colori {BIANCO, NERO, NOCOLORE};

struct casella{
    enum pezzi pezzo;
    enum colori colore;
    enum colori colore_pezzo;
};

void init(struct casella s[LEN][LEN]){
    for(int r = 0; r < LEN; r++) for(int c = 0; c < LEN; c++){
        if((r%2 == 0 && c%2 == 0) || (r%2 == 1 && c%2 == 1)) s[r][c].colore = BIANCO;
        else s[r][c].colore = NERO;

        s[r][c].pezzo = VUOTO;
        s[r][c].colore_pezzo = NOCOLORE;
    }

    enum pezzi posizionamento[LEN] = {TORRE, CAVALLO, ALFIERE, REGINA, RE, ALFIERE, CAVALLO, TORRE};
    for(int i = 0; i < LEN; i++){
        s[0][i].pezzo = posizionamento[i];
        s[1][i].pezzo = PEDONE;

        s[0][i].colore_pezzo = NERO;
        s[1][i].colore_pezzo = NERO;

        s[LEN-1][i].pezzo = posizionamento[i];
        s[LEN-2][i].pezzo = PEDONE;

        s[LEN-1][i].colore_pezzo = BIANCO;
        s[LEN-2][i].colore_pezzo = BIANCO;
    }
}

int move(struct casella *src, struct casella *dest, enum pezzi *eat){
    if(dest->pezzo != VUOTO && dest->colore_pezzo == src->colore_pezzo) return -1;

    dest->pezzo = src->pezzo;
    dest->colore_pezzo = src->colore_pezzo;

    if(dest->colore_pezzo != src->colore_pezzo) *eat = dest->pezzo;

    src->pezzo = VUOTO;
    src->colore_pezzo = NOCOLORE;

    return 0;
}

void input_casella(int *r, int *c){
    printf("Inserisci l'indice della riga: ");
    scanf("%d", r);

    printf("Inserisci l'indice della colonna: ");
    scanf("%d", c);
}

void print_scacchiera(struct casella m[LEN][LEN]){
    printf(". | ");
    for(int c = 0; c < LEN; c++) printf("%d ", c);
    printf("\n");
    for(int c = 0; c < LEN+2; c++) printf("--");
    printf("\n");

    for(int r = 0; r < LEN; r++){
        printf("%d | ", r);
        for(int c = 0; c < LEN; c++){
            printf("%d ", m[r][c].pezzo);
        }
        printf("\n");
    }
}

void print_arr(char msg[], enum pezzi arr[], int len){
    printf("%s\n", msg);
    for(int i = 0; i < len; i++) printf("%d ", arr);
}

int main(){
    struct casella scacchiera[LEN][LEN];
    enum pezzi eat_white[16], eat_black[16];
    int n_eat_white, n_eat_black;
    n_eat_black = n_eat_white = 0;

    init(&scacchiera);

    print_scacchiera(&scacchiera);

    enum colori giocatore = BIANCO;
    int src_row, src_col, dst_row, dst_col;
    while(1){
        if(giocatore == BIANCO) printf("\n\n--------- TURNO BIANCO ---------\n");
        else if(giocatore == NERO) printf("\n\n--------- TURNO NERO ---------\n");

        printf("--- Posizione di partenza ---\n");
        input_casella(&src_row, &src_col);
        printf("--- Posizione di arrivo ---\n");
        input_casella(&dst_row, &dst_col);


        if(giocatore == BIANCO){
            move(&scacchiera[src_row][src_col], &scacchiera[dst_row][dst_col], &eat_white[n_eat_white++]); 
            // TODO fare si che n_eat_color sia un puntatore perchè va incrementato!!
            giocatore = NERO;
        }else if(giocatore == NERO){
            move(&scacchiera[src_row][src_col], &scacchiera[dst_row][dst_col], &eat_black[n_eat_black++]);
            giocatore = BIANCO;
        }

        print_arr("Bianco ha mangiato: ", eat_white, n_eat_white);
        print_arr("Nero ha mangiato: ", eat_black, n_eat_black);

        print_scacchiera(&scacchiera);
    }

    return 0;
}