#include <stdio.h>
#include <stdlib.h>

//void outputMatrice(int r, int col, int matrice[r][col]);
//int **creaMatrice(int r, int col);

int main()
{
    int **M;
    int **MT;
    int r, c, i, j, elem;
    printf("inserire il numero di righe desiderato:\n");
    scanf("%d",&r);
    printf("inserire il numero di colonne desiderato:\n");
    scanf("%d",&c);

    //int **M=creaMatrice(r,c);
    M = malloc(r*sizeof(int *));
    for (int i = 0; i < r; i++) {
        M[i] = malloc(c*sizeof(int));
    }
    
    //adesso la matrice è stata creata, bisogna far inserire gli elementi:
    printf("inserire gli elementi della matrice, schiacciare enter dopo ciascuno\n");
    for(i=0; i<r; i++){
        for(j=0; j<c; j++){
            scanf("%d",&elem);
            M[i][j]=elem;
        }
    }
    printf("--------------- la matrice è stata creata -----------------\n");
    //outputMatrice(r,c,M);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            printf("%d ", M[i][j]);
        }
        printf("\n");
    }
    printf("-----------------------------------------------------------\n\n");

    //creiamo la matrice trasposta:
    //int **MT=creaMatrice(c,r);
    MT = malloc(c*sizeof(int *));
    for (int i = 0; i < c; i++) {
        MT[i] = malloc(r*sizeof(int));
    }


    for(i=0; i<r; i++){
        for(j=0; j<c; j++){
            MT[j][i]=M[i][j];
        }
    }

    printf("la matrice trasposta risulta essere: \n");
    //outputMatrice(c,r,MT);
    for (int i = 0; i < c; i++) {
        for (int j = 0; j < r; j++) {
            printf("%d ", MT[i][j]);
        }
        printf("\n");
    }

    return 0;
}

/*
int **creaMatrice(int r, int col) {
    int **M = malloc(r*sizeof(int *));
    for (int i = 0; i < r; i++) {
        M[i] = malloc(col*sizeof(int));
    }
    return M;
}

void outputMatrice(int r, int col, int matrice[r][col]) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < col; j++) {
            printf("%d ", matrice[i][j]);
        }
        printf("\n");
    }
}
    */

