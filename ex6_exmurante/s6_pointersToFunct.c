#include <stdio.h>
#include <math.h>
#include <stdlib.h>


void solve(double *coeffA, double *coeffB, double *coeffC, double (*sol)[2]);

int main()
{
    //dichiariamo e inizializziamo i puntatori
    double *a, *b, *c;
    a=(double *)malloc(5*sizeof(double));
    b=(double *)malloc(5*sizeof(double));
    c=(double *)malloc(5*sizeof(double));
  
    double sols[5][2];   //matrice delle soluzioni
    
    for (int i = 0; i < 5; i++) {
        printf("Inserisci a[%d]: ", i);
        scanf("%lf", &a[i]);  //potrei alternativamente scrivere a+1, senza &
    }

    for (int i = 0; i < 5; i++) {
        printf("Inserisci b[%d]: ", i);
        scanf("%lf", &b[i]);  
    }

    for (int i = 0; i < 5; i++) {
        printf("Inserisci c[%d]: ", i);
        scanf("%lf", &c[i]);  
    }

    //chiamo la funzione per risolvere le equazioni
    solve(a,b,c,sols);
    printf("ecco le soluzioni:\n");
    for(int i=0; i<5; i++){
        printf("radice 1: %.2f, radice 2: %.2f\n", sols[i][0], sols[i][1]);
    }

    free(sols);
    free(c);
    free(b);
    free(a);

}


void solve(double *coeffA, double *coeffB, double *coeffC, double (*sol)[2]){
    double root1, root2;
    double delta=0;

    for (int i = 0; i < 5; i++) {
        double a = coeffA[i], b = coeffB[i], c = coeffC[i];

        if (a == 0) {                         /* equazione lineare */
            if (b != 0)
                sol[i][0] = sol[i][1] = -c / b;
            else
                sol[i][0] = sol[i][1] = NAN;
            continue;
        }

        double delta = b * b - 4 * a * c;

        if (delta < 0) {
            printf("non esistono soluzioni reali per l'equazione %d\n", i + 1);
            sol[i][0] = sol[i][1] = NAN;
        } else {
            double sq = sqrt(delta);
            sol[i][0] = (-b + sq) / (2 * a);
            sol[i][1] = (-b - sq) / (2 * a);
        }
    }
}
