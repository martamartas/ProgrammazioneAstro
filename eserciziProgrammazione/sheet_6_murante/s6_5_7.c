#include <stdio.h>
#include <string.h>


/*Exercise 5-7. Rewrite readlines to store lines in an array supplied by main, 
rather than calling alloc to maintain storage.*/

/* this is the previous version:
int readlines(char *lineptr[], int maxlines)
    {
    int len, nlines;
    char *p, line[MAXLEN];

    nlines = 0;
    while((len = getline(line, MAXLEN)) > 0)       

        --> getline legge una linea dall'input, fino e compreso \n. 
        mette questa riga nell'array temporaneo line, e restituisce len=lunghezza letta, compreso \name
        (escluso \0: len sarà quindi numero caratteri + \n)

        if (nlines >= maxlines || (p = alloc(len)) == NULL)  
            return -1;

            --> qua viene fatto un controllo: se ho più linee di maxlines e se l'alloc fallisce, si esce


        else 
        {
            line[len-1] = '\0';   --> sostituisce lo \n con \0, mette quindi il terminatore
            strcpy(p, line);      --> line viene copiato nella posizione puntata da p
            lineptr[nlines++] = p;    

            --> lineptr[nlines] è un puntatore e viene posto uguale a p, un altro puntatore: 
            lineptr[nlines] punta allo stesso indirizzo a cui punta p! 
            (ovvero l'indirizzo del primo carattere messo da line in dove punta p)
            poi nlines viene aumentato. al prossimo giro p punterà a un altro indirizzo, perchè avrò un nuovo alloc
            con un nuovo len
        }
    
    return nlines;
    } */


//nuova versione: evitiamo di usare alloc, quindi p dovrà puntare a un array già esistente,
//nel quale verrano inserite i caratteri di tutte le linee, tutte in fila. -> "totlines"
//l'array line verrà copiato su questo "totlines", compreso di \0
//NB: totline deve essere sempre di tipo char e dovrà avere una max lunghezza

#define MAXLINE 5000 //num max di righe
#define MAXLTOT 1000000 //num max di posti del grande array totale: num max di caratteri complessivo di tutte lerighe
#define MAXLEN 1000 //num max di carattere per singola riga

char totlines[MAXLTOT];
char *lineptr[MAXLINE];

int getline(char*, int); 

int readlines(char *lineptr[], int maxlines, char *p, int maxtot)
{
    int len, nlines;
    char line[MAXLEN];
    char *linestop = p + maxtot;  //faccio un puntatore anche alla fine del mio totlines, per poter fare un controllo

    //NB: p qui punta direttamente al primo carattere dell'array totlines!

    nlines=0;
    while((len = getline(line, MAXLEN)) > 0){

        if (nlines >= maxlines || len > linestop - p ){
            return -1;
        } else {
            line[len-1]='\0';  //metto il terminatore a line
            strcpy(p,line);    //line viene copiato nel posto in cui punta p, ovvero in totlines
            lineptr[nlines++]=p;   //faccio puntare lineptr[i] dove punta p (in totlines)
            p += len; 
            //muovo il puntatore p della lunghezza di len, così poi potrò far si che lineptr[i+1]
            //punti alla seconda riga salvata in totlines
        }
    }
    
    return nlines;

}


/*non ho inserito main e altro perchè è presente una parte con [image.png](attachment:image.png) 
che mi dà errore,
giustamente (non è ancora stata svolta quella parte di programma a lezione) */

