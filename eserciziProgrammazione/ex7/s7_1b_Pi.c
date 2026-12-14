#include <stdlib.h>
#include <stdio.h>
#include <time.h>

/* Write a program that estimates the value of π using pseudo-random numbers.
Hint: estimate the area of a circle inscribed within a square and that of the encompassing square. Read
the total number of points to be used from the command line. Output on two different text files the
coordinates of the points lying inside the circle and of those falling outside of it. Then, plot them to
visualise the numbers adopted to make the estimation of π. */

typedef struct{
    double x;
    double y;
} point;

int main(int argc, char *argv[]){

    int N, i, pInside=0;
    double pi;
    point pt;

    //controllo su argv[1]: deve essere il numero di punti che farò cadere nel quadrato
    
    if(argc<2){
        printf("errore, nessuna indicazione sui N punti da inserire, non è possibile procedere.\n");
        return 1;
    }

    //conversione stringa->intero
    N=atoi(argv[1]);

    if (N <= 0) {
    printf("errore, valore di N inserito non valido.\n");
    return 1;
    }

    /*creo due file dove inserire i dati ottenuti, uno per i punti che cadono
      dentro al cerchio (inPoints), uno per quelli che cadono fuori (outPoints)*/

    FILE *inpt=fopen("inPoints.txt", "w");
    FILE *outpt=fopen("outPoints.txt", "w");

    //controllo su apertura file
    if (inpt == NULL || outpt == NULL) {
        printf("errore nell'apertura dei file.\n");
        return 1;
    }
    

    //considero un quadrato [-1,1]x[-1,1]
    //Genero N punti, con coordiante x ed y, tali che x ed y cadano nel quadrato voluto

    srand(time(NULL));

    for(i=0; i<N; i++){

        pt.x = -1.0 + 2.0 * (rand() / (double) RAND_MAX);
        pt.y = -1.0 + 2.0 * (rand() / (double) RAND_MAX);

        //controllo sul dove è il punto
        if (pt.x*pt.x + pt.y*pt.y <= 1.0) {
            pInside++;
            fprintf(inpt, "%f %f\n", pt.x, pt.y);
        } else {
            fprintf(outpt, "%f %f\n", pt.x, pt.y);
        }
        
    }

    //conto punti nel file inPoints
    pi= 4.0*pInside/N;
    printf("di seguito il valore calcolato per pi-greco: %f\n", pi);

    fclose(inpt);
    fclose(outpt);

    return 0;
    
}