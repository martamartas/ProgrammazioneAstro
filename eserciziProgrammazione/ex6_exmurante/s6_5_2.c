#include <stdio.h>
#include <ctype.h>
#define SIZE 100

/*Exercise 5-2. Write getfloat, the floating-point analog of getint.*/

//funzioni che mi servono a leggere i caratteri ed eventualmente a reinserirli nell'input se non interessanti (numeri)
int getch(void);
void ungetch(int);

int getfloat(float *pn);


//NB: non serve che io passi nessuna stringa a getfloat, è tutto già dentro getch
int main(){

    int n, getint(int *), i;
    float array[SIZE];

    // la chiamata a getfloat avviene direttamente nella seconda indicazione del for
    for (n = 0; n < SIZE && getfloat(&array[n]) != EOF; n++)  
        ;

    printf("ecco i numeri trovati: ");
    for (i = 0; i < n ; i++) 
        printf("%f ", array[i]);
    
    printf("\n");
        
}


/* questa funzione restituisce o eof, o 0(non c'è numero iniziale), o un numero positivo,
ovvero il codice ascii di un carattere che segue un numero che abbiamo letto. inoltre, esso salva
in un array i numeri validi che vengono letti, anche se sono decimali! (al max uno per chiamata!)*/

int getfloat(float *pn){

    int c, sign, ricordaSegno;
    float power; //mi serve per inserire la parte decimale

    while (isspace(c = getch()))
        ;
    
    if (!isdigit(c) && c != EOF && c != '+' && c != '-' && c != '.') {
        ungetch(c);
        return 0;
    }

    sign = (c == '-') ? -1 : 1;

    //controllo sul segno, e sul carattere successivo al segno
    if (c == '+' || c == '-') {
        ricordaSegno = c;
        c = getch();
        if (!isdigit(c) && c != '.' && c != EOF) {
            ungetch(c);
            ungetch(ricordaSegno);
            return 0;
        }
    }

    //parte intera del numero
    for (*pn = 0.0; isdigit(c); c = getch())
        *pn = 10.0 * *pn + (c - '0');
    
    //dopo aver salvato la parte intera, controllo se c'è una parte decimale
    if (c == '.')
        c = getch();  //se c'è la parte decimale, continuo a leggere
    
    for (power = 1.0; isdigit(c); c = getch()) {
        *pn = 10.0 * *pn + (c - '0');  //aggiungo la parte decimale, trattandola come intero per ora
        power *= 10.0; //incremento sempre la potenza, per ricordare quanti decimali ho
    }

    *pn = sign * *pn / power; //trasformo l'intero in un decimale. se non è un decimale, power risulterà 1.0

    if (c != EOF)
        ungetch(c);
    return c;

}