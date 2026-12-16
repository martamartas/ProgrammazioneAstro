#include <stdio.h>
#include <ctype.h>
#define SIZE 100

/*Exercise 5-1. As written, getint treats a + or - not followed by a digit as a valid representation of zero. 
Fix it to push such a character back on the input.*/


//funzioni che mi servono a leggere i caratteri ed eventualmente a reinserirli nell'input se non interessanti (numeri)
int getch(void);
void ungetch(int);

int getint(int *pn);


//NB: non serve che io passi nessuna stringa a getint, è tutto già dentro getch
int main(){

    int n, array[SIZE], getint(int *), i;

    // la chiamata a getint avviene direttamente nella seconda indicazione del for
    for (n = 0; n < SIZE && getint(&array[n]) != EOF; n++)  
        ;

    /*se viene inserita una stringa del tipo "xt 42", o "+ 42", allora in array[] non viene mai salvato nulla.
    il for continua comunque incrementando n, ma getint, a ogni chiamata, si ferma prima di modificare array[n] 
    e ritorna sempre uno 0, fino a eof*/

    printf("ecco i numeri trovati: ");
    for (i = 0; i < n ; i++) 
        printf("%d ", array[i]);
    
    printf("\n");
        
}


/* questa funzione restituisce o eof, o 0(non c'è numero iniziale), o un numero positivo,
ovvero il codice ascii di un carattere che segue un numero che abbiamo letto. inoltre, esso salva
in un array i numeri validi che vengono letti (al max uno per chiamata!)*/

int getint(int *pn)
    {
        int c, sign, ricordoSegno;

        while (isspace(c = getch()))  //finchè legge spazi, non effetua nulla
            ;
        
        //una volta trovato un carattere diverso da spazio, controlla cosa sia questo carattere
        if (!isdigit(c) && c != EOF && c != '+' && c != '-'){    //se non è un numero, non è + o -, non è OEF...ritorna 0
            ungetch(c); 
            return 0;
        }

        
        sign = (c == '-') ? -1 : 1;  //se c'è nu segno -1, viene memorizzato. altrimenti è un num positivo

        //controllo della presenza del segno
        if (c == '+' || c == '-') {
        ricordoSegno = c;          // inserisco ricordoSegno per memorizzare il segno 
        c = getch();

        /* inserisco un nuvo blocco per far si che, se un segno non seguito da una cifra viene letto,
        esso viene rimesso nell'input PRIMA che il for venga eseguito, ovvero prima che il segno risulti come valore '0'*/
        if (!isdigit(c)) {     // controllo il carattere successivo al segno: se non è una cifra...
            if (c != EOF)       //se non è un OEF...
                ungetch(c);    // allora il carattere successivo non è interessante e deve essere rimesso nell'input
            ungetch(ricordoSegno);     
            return 0;
            }
        }

        for (*pn = 0; isdigit(c); c = getch())
            *pn = 10 * *pn + (c - '0');
        
        *pn *= sign; //fuori dal for, una volta posizionato il numero, si mette l'eventuale segno

        if (c != EOF)
            ungetch (c) ;

        return c;  //il codice ascii del carattere successivo al numero viene restituito
                    //NB: se si arriva fin qui, o ho un nuovo carattere (non cifra) o eof
    }
