/*rifaccio l'esercizio dei commenti utilizzando i file:
Il codice da modificare non sarà più dato da terminale ma sarà scritto in un file, 
il cui nome sarà dato da command line; il codice modificato sarà salvato su un altro file*/

#include <stdio.h>
#include <string.h>

//dichiaro la stringa codice come array globale per poter 
//avere una maggiore dimensione (sullo stack vi sono più limiti)
char codice[10000000];

void cancellaCommenti(char *p, char start);

int main(int argc, char *argv[]){

    int c, i=0;
    char *codiceP = codice; //puntatore a codice[0]
    char start='/';

    //controllo sui dati inseriti da command line
    if (argc != 3) {
        printf("uso: %s file_input file_output\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], argv[2]) == 0) {   //evito di sovrascrivere il file originale
        printf("il file di output deve essere diverso da quello di input\n");
        return 1;
    }

    //lettura del file col codice: leggo un carattere per volta e lo metto su codice
    FILE *fileInput = fopen(argv[1], "r");
    if (fileInput == NULL) {
        printf("errore nell'aperture del file\n");
        return 1;
    }

    c = fgetc(fileInput);
    while (c != EOF && i < sizeof(codice) - 1) {   //lascio un posto per '\0'
        codice[i] = c;
        i++;
        c = fgetc(fileInput);
    }

    codice[i] = '\0';  //ultimo carattere, lo imposto infatti DOPO il ciclo while

    if (c != EOF) {          //se resta ancora qualcosa, il file non ci sta
        printf("file troppo grande\n");
        fclose(fileInput);
        return 1;
    }

    fclose(fileInput);

    //chiamata alla funzione che cancella i commenti
    cancellaCommenti(codiceP, start);

    //scrittura del nuovo codice nel file di output
    FILE *fileOutput = fopen(argv[2], "w");
    if (fileOutput == NULL) {
        printf("errore nell'aperture del file\n");;
        return 1;
    }

    fputs(codice, fileOutput);   //scrivo la stringa nel file
    fclose(fileOutput);

    printf("codice senza commenti salvato in %s\n", argv[2]);
    return 0;
}


void cancellaCommenti(char *p, char start){
    /*controllo indica dove mi trovo:
    0 -> codice normale, copio
    1 -> commento //, non copio fino a \n
    2 -> commento a blocco, non copio fino alla chiusura (asterisco seguito da slash)*/
    int controllo = 0;
    int indiceScorrimento=0, indiceCopia=0;

    while (p[indiceScorrimento] != '\0') {

        //considero entrambi i tipi di commenti, // e /*
        //caso 1
        if (!controllo && p[indiceScorrimento] == start && p[indiceScorrimento+1] == start){
            controllo = 1;
        }

        //caso 2
        if (!controllo && p[indiceScorrimento] == start && p[indiceScorrimento+1] == '*'){
            controllo = 2;
            indiceScorrimento += 2;     //salto l'apertura, così /*/ non viene scambiato per una chiusura
            continue;
        }

        //azzero controllo se la parte commentata finisce (con \n nel caso 1 o con */ nel caso 2)
        if (controllo == 1 && p[indiceScorrimento] == '\n')
            controllo = 0;              // il \n non va eliminato

        if (controllo == 2 && p[indiceScorrimento] == '*' && p[indiceScorrimento+1] == start){
            controllo = 0;
            p[indiceCopia++] = ' ';     //uno spazio al posto del commento, per non unire due parole
            indiceScorrimento += 2;     //salto la chiusura
            continue;
        }

        if (!controllo)
            p[indiceCopia++] = p[indiceScorrimento];
            // se controllo=0, allora copio la parte di stringa. 
            //altrimenti continuo il ciclo senza far altro

        indiceScorrimento++;
    }
    p[indiceCopia] = '\0';              // nuovo terminatore
}