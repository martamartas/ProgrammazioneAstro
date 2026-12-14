#include <stdio.h>
#include <math.h>

//chiedere in input i dati per identificare e salvare poligono
//eseguire certe operazioni sul poligono (vedi fnuzioni sotto)

typedef struct {
    int nSides;
    double sideLength;
} polygon;

polygon createPolygon(void);
double calculateArea(polygon p);
double periPoli(polygon p);
void doublePeri(polygon *pp);

int main(){
    double miaA, mioPeri;

    //chiedere num lati e lunghezza lati
    polygon mioP = createPolygon();
    printf("------------ il poligono è stato salvato ------------- \n");

    //calcolare l'area
    miaA=calculateArea(mioP);
    printf("   ->  l'area del poligono risulta essere %lf \n", miaA);

    //calcolo perimetro
    mioPeri=periPoli(mioP);
    printf("   ->  il perimetro del poligono risulta essere %lf \n\n", mioPeri);


    /*raddoppiare la lunghezza dei lati
    NB: per far ciò viene chiesto di usare una funzione che non ha un return!
        si vuole quindi far usare un puntatore  */
    
    polygon *puntatoreP;  //dichiaro il puntatore
    puntatoreP= &mioP; //puntatoreP punta ora all'address di mioP
    
    //chiamo la funzione per modificare la lunghezza dei dati
    doublePeri(puntatoreP);
    printf("--------- è stata chiamata la funzione per raddoppiare la lunghezza dei lati ---------\n");

    //grazie al puntatore la modifica è stata eseguita direttamente sull'address di mioP
    printf("la lunghezza dei lati risulta ora essere %lf \n", mioP.sideLength);  

    free(puntatoreP);
    return 0;

}


polygon createPolygon(void){
    polygon p;
    printf("inserire il numero di lati del poligono: \n");
    scanf("%d",&p.nSides);
    printf("inserire la lunghezza dei lati del poligono: \n");
    scanf("%lf",&p.sideLength);
    return p;
}

double calculateArea(polygon p){
    double area;
    area= (p.nSides*pow(p.sideLength,2))/(4*tan(M_PI/p.nSides));
    return area;
}

double periPoli(polygon p){
    double perimetro;
    perimetro=p.nSides*p.sideLength;
    return perimetro;
}

void doublePeri(polygon *pp){
    pp->sideLength=2*(pp->sideLength);
}