#include <stdio.h>
#include <math.h>

//chiedere in input le coordinate di 4 punti e salvarli in strutture
//calcolare perimetro e minima distanza

struct punto{
    int x;
    int y;
};


int main()
{
    struct punto p1, p2, p3, p4;
    int tipo;
    double perimetro=0;
    double minL=1000;
    double lati[4];
    printf("Quale tipo di quadrilatero si vuole considerare?\n");
    printf("1) quadrato o rettangolo     2) parallelogramma     3) rombo \n");
    scanf("%d",&tipo);

    //inserimento dei punti, nessun controllo al momento
    if(tipo<=3){
        printf("inserire le coordinate dei punti del quadrilatero\n");
        printf("(inserirli partendo da in alto a destra e proseguendo in ordine orario)\n\n");
        printf("-----------PUNTO 1----------\n");
        printf("coordinata x: ");
        scanf("%d", &p1.x);
        printf("coordinata y: ");
        scanf("%d", &p1.y);
        printf("\n");
        printf("-----------PUNTO 2----------\n");
        printf("coordinata x: ");
        scanf("%d", &p2.x);
        printf("coordinata y: ");
        scanf("%d", &p2.y);
        printf("\n");
        printf("-----------PUNTO 3----------\n");
        printf("coordinata x: ");
        scanf("%d", &p3.x);
        printf("coordinata y: ");
        scanf("%d", &p3.y);
        printf("\n");
        printf("-----------PUNTO 4----------\n");
        printf("coordinata x: ");
        scanf("%d", &p4.x);
        printf("coordinata y: ");
        scanf("%d", &p4.y);
        printf("\n");
        printf("---------------------------------------\n");
    }

    switch(tipo){
        case 1:

            //controllo rettangolo
            if(p1.x!=p2.x || p2.y!=p3.y || p3.x!=p4.x || p4.y!=p1.y || p1.y==p2.y || p2.x==p3.x || p3.y==p4.y || p4.x==p1.x){
                printf("coordinate inserite non valide\n");
                break;
            }

            //calcolo lati
            lati[0]=p1.y-p2.y;
            lati[1]=p2.x-p3.x;
            lati[2]=p4.y-p3.y;
            lati[3]=p1.x-p4.x;

            //calcolo perimetro e controllo minore
            for(int i=0; i<4; i++){
                perimetro=perimetro+lati[i];
                if(lati[i]<minL){
                    minL=lati[i];
                }
            }

            break;
        case 2:
            
            //controllo parallelogramma
            if(p1.x==p4.x && p2.x==p3.x){
                lati[0]=sqrt(pow(p1.y-p2.y,2)+pow(p1.x-p2.x,2));
                lati[1]=p2.x-p3.x;
                lati[2]=sqrt(pow(p4.y-p3.y,2)+pow(p4.x-p3.x,2));
                lati[3]=p1.x-p4.x;
            }else if (p1.y==p2.y && p4.y==p3.y){
                lati[1]=sqrt(pow(p2.y-p3.y,2)+pow(p2.x-p3.x,2));
                lati[0]=p1.y-p2.y;
                lati[3]=sqrt(pow(p1.y-p4.y,2)+pow(p1.x-p4.x,2));
                lati[2]=p4.y-p3.y;
            }else{
                printf("coordinate inserite non valide\n");
                break;
            }

            //calcolo perimetro e controllo lato minore
            for(int i=0; i<4; i++){
                perimetro=perimetro+lati[i];
                if(lati[i]<minL){
                    minL=lati[i];
                }
            }

            break;
        case 3:
            
            // controllo rombo (mancherebbe da controllare che i lati siano della stessa lunghezza....)
            //qua c'è solo il controllo delle diagonali!
            if(p1.x==p3.x && p2.y==p4.y){
                lati[0]=sqrt(pow(p1.y-p2.y,2)+pow(p1.x-p2.x,2));
                lati[1]=sqrt(pow(p2.y-p3.y,2)+pow(p2.x-p3.x,2));
                lati[2]=sqrt(pow(p4.y-p3.y,2)+pow(p4.x-p3.x,2));
                lati[3]=sqrt(pow(p1.y-p4.y,2)+pow(p1.x-p4.x,2));
            }else{
                printf("coordinate inserite non valide\n");
                break;
            }

            //calcolo perimetro e controllo lato minore
            for(int i=0; i<4; i++){
                perimetro=perimetro+lati[i];
                if(lati[i]<minL){
                    minL=lati[i];
                }
            }

            break;
        default:
            printf("operazione non consentita\n");
            return 0;
    }

    printf("il lato minore della figura risulta essere %lf e il perimetro %lf\n", minL, perimetro);


}


