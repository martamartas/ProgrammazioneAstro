#include <stdio.h>
#include <math.h>

//chiedere in input i dati per identificare e salvare poligono
//eseguire certe operazioni sul poligono (vedi fnuzioni sotto)

struct polygon{
    int nSides;
    double sideLength;
};

struct polygon createPolygon(void);
double calculateArea(struct polygon p);
double periPoli(struct polygon p);
void doublePeri(struct polygon *pp);

int main(){
    double miaA, mioPeri;

    //chiedere num lati e lunghezza lati
    struct polygon mioP = createPolygon();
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
    
    struct polygon *puntatoreP;  //dichiaro il puntatore
    puntatoreP= &mioP; //puntatoreP punta ora all'address di mioP
    
    //chiamo la funzione per modificare la lunghezza dei dati
    doublePeri(puntatoreP);
    printf("--------- è stata chiamata la funzione per raddoppiare la lunghezza dei lati ---------\n");

    //grazie al puntatore la modifica è stata eseguita direttamente sull'address di mioP
    printf("la lunghezza dei lati risulta ora essere %lf \n", mioP.sideLength);  


    return 0;

}


struct polygon createPolygon(void){
    struct polygon p;
    printf("inserire il numero di lati del poligono: \n");
    scanf("%d",&p.nSides);
    printf("inserire la lunghezza dei lati del poligono: \n");
    scanf("%lf",&p.sideLength);
    return p;
}

double calculateArea(struct polygon p){
    double area;
    area= (p.nSides*pow(p.sideLength,2))/(4*tan(M_PI/p.nSides));
    return area;
}

double periPoli(struct polygon p){
    double perimetro;
    perimetro=p.nSides*p.sideLength;
    return perimetro;
}

void doublePeri(struct polygon *pp){ 
    pp->sideLength=2*(pp->sideLength);
}