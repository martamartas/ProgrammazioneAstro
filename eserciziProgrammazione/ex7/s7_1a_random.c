#include <stdlib.h>
#include <stdio.h>
#include <time.h>

/*  Write a program in which the computer randomly generates an integer between 0 and 99 and asks
the user to guess that number. For each input, the user gets either a “too high” or “too low” message in
the standard output until the correct value is found. Hint: use the rand() function to generate
random values and the modulo operator to gauge the upper limit of the range of generated numbers. */

int main(){

    int numGen, nScelto=100;

    //costruisco il generatore di numeri casuali
    //utilizzo srand() per evitare di ottenere sempre la stessa sequenza

    srand(time(NULL)); 
    numGen=rand() % 100; //uso il %100 per ottenere un numero tra 0 e 99

    // printf("-------%d------", numGen);   //controllo

    printf("un numero compreso tra 0 e 99 è stato generato. Prova ad indovinarlo!\n");
    printf("quale numero pensi che sia uscito? \n\n");

    do{
        printf("  ->  inserire un valore\n");
        scanf("%d", &nScelto);
        if(numGen<nScelto)
            printf("troppo alto\n");
        if(numGen>nScelto)
            printf("troppo basso\n");

    }while(numGen!=nScelto);

    printf("esatto, il numero è proprio %d\n", nScelto);

    return 0;

}