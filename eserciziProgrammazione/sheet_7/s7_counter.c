#include <stdio.h>
#include <stdlib.h>

/*  a) Write a program that counts the number of characters in a text file.
    b) Write a program that counts the number of words in a text file. Note: a "word'' is any sequence of
        non-white-space characters.
    c) Write a program that counts the number of lines in a text file.

    Have each program obtain the file name from the command line.
    
    Scrivo un unico progamma con 3 funzioni differenti per opzione a, b, c. uso un puntatore di funzione 
    che punta a una tra le tre funzioni, a seconda della scelta dall'utente*/


int count1(FILE *f);
int count2(FILE *f);
int count3(FILE *f);


int main(int argc, char *argv[]){

    int scelta=0, numElementi;
    int (*funct)(FILE *f); //uso un puntatore a una funzione

    if(argc<2){
        printf("errore, nessun file indicato, non è possibile procedere.\n");
        return 1;
    }

    //apertura e controllo apertura file
    FILE *f=fopen(argv[1], "r");
    if (f == NULL) {
        printf("errore, impossibile aprire il file %s\n", argv[1]);
        return 1;
    }

    //imposto un elenco di scelte a schermo, e poi costruisco uno switch per assegnare 
    //a funct la funzione appropriata
    printf("scegliere un'opzione:\n");
    printf("1) contare il numero di caratteri nel file\n");
    printf("2) contare il numero di parole nel file\n");
    printf("3) contare il numero di righe nel file\n");
    printf("-----------------------------------------------\n");

    scanf("%d", &scelta);

    switch (scelta){
        case 1:
            funct=count1;
            break;
        case 2:
            funct=count2;
            break;
        case 3:
            funct=count3;
            break;
        default:
            printf("errore, opzione non valida\n");
            fclose(f);
            return 1;
    }

    numElementi=funct(f);

    printf("il numero di elementi contati risulta essere %d \n", numElementi);

    fclose(f);
    return 0;

}

int count1(FILE *f){

    //solo conto dei caratteri -> mi basta fgetc
    int c, n=0;
    while((c=fgetc(f))!=EOF){
        n++;
    }

    return n;
}


int count2(FILE *f){
    int c, n=0;
    int parola=0;

    while((c=fgetc(f))!=EOF){

        if(c==' ' || c=='\n'){
            parola=0;  //se la parola è finita, imposto di nuovo parola a 0

        } else if(!parola) {  //se parola=0, allora si entra dentro questo if
            parola=1;         //mi "appunto" cos' che la parola è iniziata. al giro successivo
                              //se la parola non è finita, avro !parola==0, quindi non si entra
                              //nell'if, parola rimane 1. conto tutte le volte che entro in questo 
                              //secondo if, ovvero tutti gli inizi di parola
            n++;
        }
    }
    return n;
}


int count3(FILE *f){

    //per contare le righe, devo contare gli \n.
    //NB: l'ultima riga potrebbe non avere il carattere \n, devo controllare
    int c, n=0, salvaUltimo=EOF;

    while((c=fgetc(f))!=EOF){
        if(c=='\n'){
            n++;
        }
        salvaUltimo=c;
    }
    
    if(salvaUltimo!='\n'&&salvaUltimo!=EOF)
        n++;

    return n;
}