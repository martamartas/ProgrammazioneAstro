#include <stdio.h>
#include <string.h>

//dichiaro la stringa codice come array globale per poter avere 
//una maggiore dimensione (sullo stack vi sono più limiti)
char codice[10000000];

void cancellaCommenti(char *p, char start);

int main(){

    char *codiceP = codice; //puntatore a codice[0]
    char start='/';
    printf("inserire il codice: ");
    printf("si raccomanda di utilizzare il carattere \\n alla fine di ogni riga, e di NON andare a capo.\n");
    printf("(l'input deve risultare una linea continua) \n");

    //scanf non può funzionare. Ho trovato che fgets va bene per il tipo di input che chiedo
    if (fgets(codice, sizeof(codice), stdin) == NULL) {  //questa riga fa due cose: lo "scanf migliorato" dell'input e il controllo
        printf("nessun input letto\n");
        return 1;
    }
    codice[strcspn(codice, "\n")] = '\0'; 
   
    cancellaCommenti(codiceP, start);
    printf("ecco il codice senza commenti: \n");
    printf("----------------------------------------------------------- \n");
    printf("%s\n", codice);
    printf("----------------------------------------------------------- \n");

    return 0;
}

void cancellaCommenti(char *p, char start){

    /*inserisco un controllo e lo tratterò come variabile booleana:
    scorrendo la stringa, da quando incontrerò // a quando incontrerò \n assegnerò al controllo la variabile 1;
    Successivamente, se controllo=0 copierò normalmente la stringa, se controllo=1 non copierò la stringa.
    Risultato finale: la stringa copiata NON conterrà i commenti (le parti da // a \n)*/
    int controllo = 0;
    int indiceScorrimento=0, indiceCopia=0;

    /*NB: puntatori e array intercambiabili, quindi uso questa notazione,
    con la consapevolezza che *p è stato costruito in modo che la prima cella a cui punta è quella di codice[0] */

    while (p[indiceScorrimento] != '\0') {  
        
        
        if (!controllo && p[indiceScorrimento] == start && p[indiceScorrimento +1] == start){
        // if (controllo)  è soddisfatto se controllo=1. 
        //Quindi if(!controllo) è soddisfatto se controllo=0 -> ovvero se NON sono in una parte da eliminare
        //NB: i commenti inziano con //, devo controllare due elementi vicini

                controllo = 1;   
        }       

        if (controllo && p[indiceScorrimento] == '\\' && p[indiceScorrimento+1]=='n')   // if soddisfatto se ho \n e controllo=1 (ovvero che sto eliminando)
            controllo = 0;          // il \n NON va eliminato! resetto il controllo

        if (!controllo)
            p[indiceCopia++] = p[indiceScorrimento];   
            // se controllo=0, allora copio la parte di stringa. altrimenti continuo il ciclo senza far altro

        indiceScorrimento++; // continuo lo scorrimento
    }
    p[indiceCopia] = '\0';                   // inserisco, alla fine del ciclo, il nuovo terminatore
}


