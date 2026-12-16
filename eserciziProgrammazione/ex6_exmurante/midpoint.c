#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

//ho una certa ode  dρ*/dt = c* · ρg / tg
//la parte sinistra è la nostra derivata, f(Xn,Yn) -> ci serve la parte destra

/*il testo chiede come scegliere h:
considerando che viene chiesto di stampare l'output ogni tg/5, 
allora h deve essere tale che tg/5 sia un multiplo di h (altrimenti non si sa quando stampare l'output!)*/

double c_star, rhoG, tG; //sono poi da inizializzare nel main

//definisco questa struttura per aiutarmi a maneggiare i risultati dati da midpoint method
typedef struct {
    double t;
    double y;
} punto;


//due diversi integratori, per un sistema non accoppiato e per un sistema accoppiato
void midpointMethod(double (*fun)(double, double), double h, int numOut, 
                        double freqOut, double x0, double y0, punto *p);


void midpointCoupledS(void (*fun)(double, double, double, double *, double *),
                     double h, int numOut, double freqOut,
                     double x0, double y10, double y20,
                     punto *p1, punto *p2);

//calcolo delle derivate per 3 casi differenti (parte destra ODE)
double ODErhoGas(double t, double rho);
double ODErhoGas2(double t, double rho);
void ODEcoupledS(double x, double y1, double y2, double *d1, double *d2);


int main(int argc, char *argv[]){

    /*se da command line viene inserito 1, viene risolta dy/dx= c_star * rhoG / tG
      se da command line viene inserito 2, viene risolto dy/dx=c_star * (rhoG / tG) * x
      se da command line viene inserito 3, viene risolto un sistema accoppiato di DE, 
      considerando che rhoGas non è costante */

    if (argc != 2) {
        printf("c'è stato un errore, oltre a chiamare %s bisogna inserire 1 o 2, null'altro\n", argv[0]);
        return 1;
    }

    //dichiario e inizializzo h, intervallo totale considerato, frequenza output, numero totale output
    int numOut;
    double h, freqOut, tmax;

    printf("inserire l'intervallo totale che si vuole considerare (tmax): \n");
    scanf("%lf", &tmax);
    printf("inserire la frequenza con cui si vuole ricere l'output con la funzione aggiornata (in unità di t):\n");
    scanf("%lf",&freqOut);
    numOut=(int)round(tmax / freqOut);
    printf("inserire il time step (h): \n");
    scanf("%lf",&h);

    /*per controllare h non posso fare semplicementr freqOut%h==0,
    perchè il modulo funziona solo con tipo int. devo fare una cosa simile, chiedendo 
    che il resto sia trascurabile (minore di 1e-9*freqOut)*/
    int n = (int)round(freqOut / h);   
    if (n < 1 || fabs(n * h - freqOut) > 1e-9 * freqOut) { 
        printf("freqOut deve essere un multiplo di h\n");
        return 1;
    } 

    //dichiaro variabili iniziali
    double t0, rho0;

    punto *puntiOut;                                 
    puntiOut = malloc((numOut + 1) * sizeof(punto)); //ho adesso un puntatore a un blocco di caselle di tipo punto
                                                     //NB: per adesso non c'è niente in queste caselle! sono solo puntate

    //parte in cui si chiede allo user le condizioni iniziali e costanti
    printf("quali valori si desiderano per le costanti? \n");
    printf("----> c_star\n");
    scanf("%lf",&c_star);
    printf("----> tG\n");
    scanf("%lf", &tG);

    printf("inserire le condizioni iniziali:  \n");
    printf("-> rho0 \n");
    scanf("%lf", &rho0);
    printf("-> t0 \n");
    scanf("%lf", &t0);
    printf("-> rhoG (costante nei casi 1 e 2)\n");
    scanf("%lf", &rhoG);


    //chiamata a midpointmethod, a seconda della ODE scelta dal command line
    //controllo il tempo
    clock_t inizio = clock();

    if (strcmp(argv[1], "1") == 0 ){
        double (*functP)(double, double) = ODErhoGas;
        midpointMethod(functP, h, numOut, freqOut, t0, rho0, puntiOut);
    }else if (strcmp(argv[1], "2") == 0 ) {
        double (*functP)(double, double) = ODErhoGas2;
        midpointMethod(functP, h, numOut, freqOut, t0, rho0, puntiOut);
    } else if (strcmp(argv[1], "3") == 0 ) {
        punto *puntiOut2;                                 
        puntiOut2 = malloc((numOut + 1) * sizeof(punto));
        void (*functP)(double, double, double, double *, double *) = ODEcoupledS;
        midpointCoupledS(functP, h, numOut, freqOut, t0, rho0, rhoG, puntiOut, puntiOut2);
        printf("i punti per rho gas risultano essere: \n");
        for (int i = 0; i <= numOut; i++)
            printf("%f  %f\n", puntiOut2[i].t, puntiOut2[i].y);
        free(puntiOut2);
    } else {
        printf("scelta non valida: usa 1, 2 o 3\n");
        free(puntiOut);
        return 1;
    }

    printf("tempo: %e s\n", (double)(clock() - inizio) / CLOCKS_PER_SEC);

    //stampa risultati
    printf("i punti per rho star risultano essere: \n");
    for (int i = 0; i <= numOut; i++)
        printf("%f  %f\n", puntiOut[i].t, puntiOut[i].y); 

    free(puntiOut);
    return 0;

}

//ODE parte destra
double ODErhoGas(double t, double rho)  //NB: anche se non usiamo t e rho, è necessario avere questi 
                                        //argomenti in chiamata se no non si riesce
                                        //a passare i dati dal midpointMethod correttamente
{
    return c_star * rhoG / tG;
}


double ODErhoGas2(double t, double rho){
    return c_star * t * rhoG / tG;
}


void ODEcoupledS(double x, double y1, double y2, double *d1, double *d2)
{
    *d1 = c_star * y2 / tG;    
    *d2 = -(*d1);            
}


//integratori:

void midpointMethod(double (*fun)(double, double), double h, int numOut, 
                        double freqOut, double x0, double y0, punto *p){


    double k1=0, k2=0, x=x0, y=y0;
    p[0].t = x; p[0].y = y; //salvo il primo punto
    int numStep=(int)round(freqOut/h); //calcolo quanti step vengono fatti tra un output e l'altro

    for(int i=0; i<numOut; i++){   //ciclo per ogni output

        for(int j=0; j<numStep; j++){  //ciclo per ogni time step tra un output e l'altro

            k1=h*((fun)(x, y));
            k2=h*((fun)(x + 0.5*h, y +0.5*k1));
            y=y+k2;
            x=x+h;
        }
        p[i+1].t = x; p[i+1].y = y; //salvo i punti successivi

    }                      

}

void midpointCoupledS(void (*fun)(double, double, double, double *, double *),
                     double h, int numOut, double freqOut,
                     double x0, double y10, double y20,
                     punto *p1, punto *p2)
{

    /*adesso ho 2 variabili che cambiano, quindi ho due k1 ecc
    non è possibile fare solo k1=h*((fun)(x, y)), perchè abbiamo due ((fun)(x,y)) diversi
    stratagemma trovato: chiamare una funzione fun(x, y1, y2, &d1, &d2), che salvi in d1 e d2 
    rispettivamente ((fun)(x1,y1)) e ((fun)(x2,y2)); scrivere poi k1(y1) = h * d1 e k1(y2) = h * d2 */
   
    double k1y1, k1y2, k2y1, k2y2;
    double d1, d2;                       
    double x = x0, y1 = y10, y2 = y20;
    int numStep = (int)round(freqOut / h);

    p1[0].t = x; p1[0].y = y1;
    p2[0].t = x; p2[0].y = y2;

    for (int i = 0; i < numOut; i++) {
        for (int j = 0; j < numStep; j++) {
            fun(x,y1,y2,&d1,&d2);

            k1y1=h*d1;
            k1y2=h*d2;

            fun(x+0.5*h, y1 +0.5*k1y1, y2 +0.5*k1y2, &d1, &d2);
            k2y1=h*d1;
            k2y2=h*d2;
            y1=y1+k2y1;
            y2=y2+k2y2;
            x=x+h;
            
        }
        
        p1[i+1].t = x; p1[i+1].y = y1;
        p2[i+1].t = x; p2[i+1].y = y2;
    }


}


