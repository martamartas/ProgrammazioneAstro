#include <stdio.h>


/*dati dei numeri in input, calcolare la radice di essi 
usando il metodo di Newton*/

double square_root(double a, double prec); 

int main()
{
    double sRoot, prec, num;
    for(int i=0; i<10; i++)
    {
        printf("inserire un numero, ne verrà calcolata la radice: \n");
        scanf("%lf", &num);
        printf("A quante cifre decimali si desidera approsimato il risultato? \n");
        scanf("%lf", &prec);
        sRoot = square_root(num,prec);
        printf("la radice quadrata di %.2f è %lf\n", num, sRoot);
    }
}

double square_root(double a, double prec)
{
    double arrayResults[1000];
    arrayResults[0] = a;
    int i=0;
    do{
        arrayResults[i+1]=0.5*(arrayResults[i]+(a/arrayResults[i])); 
        i++; 
    }while(arrayResults[i]-arrayResults[i+1]<=prec);

    /*non ho ben capito se questa variabile "prec" è il numero di cifre decimali
    a cui l'utente vuole approssimare il risultato. se così è allora, in alcuni casi, 
    il corretto valore della radice non verrà raggiunto: 
    prendiamo num=64, prec=2; già alla prima iterazione avremo
    array[1]-array[2]=32.5 - 0 > prec, e quindi si uscirà subito dal ciclo! */


    printf("per giungere al risultato sono servite %d iterazioni\n", i);
    return arrayResults[i];
}