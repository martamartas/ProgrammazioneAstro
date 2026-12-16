#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h> 

double solve1(double x);
double solve2(double x);
double bisectionMethod(double (*f)(double), double a, double b, double tol, int max_iter);

int main(int argc, char *argv[]){

    if (argc != 2) {
        printf("c'è stato un errore, oltre a chiamare %s bisogna inserire 1 o 2, null'altro\n", argv[0]);
        return 1;
    }

    double (*funct)(double); //uso un puntatore a una funzione
    double result, inizioInt, fineInt;


    if (strcmp(argv[1], "1") == 0 ) {   //confronto le due stringhe e vedo se sono uguali. se sì, ho 0.
        printf("E' stato scelto di risolvere l'equazione 3x=exp(x) \n");
        funct=solve1;
    } else if (strcmp(argv[1], "2") == 0) {
        printf("E' stato scelto di risolvere l'equazione x^3 + x +1=0 \n");
        funct=solve2;
    } else {
        printf("tipo non valido: %s\n", argv[1]);
        return 1;
    }

    printf("inserire l'inizio dell'intervallo che si vuole considerare: \n");
    scanf("%lf",&inizioInt);
    printf("inserire la fine dell'intervallo: \n");
    scanf("%lf", &fineInt);

    //adesso posso fare la chiamata della bisezione una sola volta!
    result=bisectionMethod(funct, inizioInt, fineInt, 1e-6, 1000);
    printf("Soluzione trovata: %lf\n", result);


    return 0;
}


// Metodo di bisezione che accetta un puntatore a funzione
double bisectionMethod(double (*f)(double), double inizioIntervallo, double fineIntervallo, double tol, int max_iter) {
    double root;
    
    if ((*f)(inizioIntervallo) * (*f)(fineIntervallo) >= 0) {
        printf("Errore: L'intervallo [a, b] non contiene una radice.\n");
        return 0.0;
    }
    
    for (int i = 0; i < max_iter; i++) {
        root = inizioIntervallo + (fineIntervallo - inizioIntervallo) / 2.0;
        
        // Condizione per terminare: vediamo se abbiamo trovato la radice
        if ((*f)(root) == 0.0 || (fineIntervallo - inizioIntervallo) / 2.0 < tol) {
            return root;
        }
        
        // Aggiornamento degli estremi, controllo se prendere metà destra o sinistra
        if ((*f)(root) * (*f)(inizioIntervallo) < 0) {
            fineIntervallo = root;
        } else {
            inizioIntervallo = root;
        }
    }
    return root;
}

double solve1(double x) {
    return 3.0 * x - exp(x);
}

double solve2(double x) {
    return (x*x*x) + x + 1.0;
}