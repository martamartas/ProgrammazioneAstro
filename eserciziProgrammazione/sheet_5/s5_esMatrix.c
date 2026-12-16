#include <stdio.h>
#include <stdlib.h>

int main()
{
    int **M;
    int r, c, i, j, elem;
    int k=0;
    printf("inserire il numero di righe desiderato:\n");
    scanf("%d",&r);
    printf("inserire il numero di colonne desiderato:\n");
    scanf("%d",&c);

    M = (int**)malloc(r*sizeof(int*)); // primo pointer (alle righe)
    for (i = 0; i < r; i++)                   //secondo pointer (ogni riga->colonne)
        M[i] = (int*)malloc(c*sizeof(int));
    
    //adesso la matrice è stata creata, bisogna far inserire gli elementi:
    printf("inserire gli elementi della matrice, schiacciare enter dopo ciascuno\n");
    for(i=0; i<r; i++){
        for(j=0; j<c; j++){
            scanf("%d",&elem);
            M[i][j]=elem;
        }
    }
    printf("--------------- la matrice è stata creata -----------------\n\n");

    //controlliamo e stampiamo a schermo gli elementi tali che M[i][j]==i+j
    printf("Seguono gli elementi tali che M[i][j]==i+j (NB: i,j=0,1,2...):\n");
    for(i=0; i<r; i++){
        for(j=0; j<c; j++){
            if (M[i][j]== i+j){
                printf(" - %d", M[i][j]);
                k++;
            }
        }
    }

    printf("\n");
    if(k==0)
        printf("nessun elemento ha questa caratteristica, spiacente\n");

    return 0;    

}