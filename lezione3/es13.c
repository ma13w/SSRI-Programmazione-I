#include <stdio.h>

int main(){
    int previsioniBuone, piove, giornoPari, domenica;
    char scelta;
    
    previsioniBuone = piove = giornoPari = domenica = 0;

    do{
        printf("Le previsioni meterorilogiche odierne sono buone? (S/N): ");
        scelta = getchar();
        if(scelta == 'S') previsioniBuone = 1;
        while(getchar() != '\n');
    }while(scelta != 'N' && scelta != 'S');

    do{
        printf("Oggi piove? (S/N): ");
        scelta = getchar();
        if(scelta == 'S') piove = 1;
        
        while(getchar() != '\n');
    }while(scelta != 'N' && scelta != 'S');

    do{
        printf("Il giorno del mese di oggi è pari? (S/N): ");
        scelta = getchar();
        if(scelta == 'S') giornoPari = 1;
        
        while(getchar() != '\n');
    }while(scelta != 'N' && scelta != 'S');

    do{    
        printf("Oggi è domenica? (S/N): ");
        scelta = getchar();
        if(scelta == 'S') domenica = 1;

        while(getchar() != '\n');
    }while(scelta != 'N' && scelta != 'S');

    if(domenica == 1){
        if(piove == 1 || previsioniBuone == 0) printf("Il signor Pignolino oggi e' uscito per recarsi dalla signora Precisina. Ha portato con se' un ombrello."); 
        else printf("Il signor Pignolino oggi e' uscito per recarsi dalla signora Precisina. Ha portato con se' un parasole."); 
    }else{
        if(previsioniBuone == 0 && piove == 1) printf("Il signor Pignolino oggi non è uscito.");
        else{
            if(giornoPari == 1) printf("Il signor Pignolino oggi e' uscito per recarsi ai giardini pubblici. Ha portato con se' un libro.");
            else printf("l signor Pignolino oggi e' uscito per recarsi al Caffe'. Ha portato con se' il suo diario.");
        }
    }

    printf("\n");
    return 0;
}