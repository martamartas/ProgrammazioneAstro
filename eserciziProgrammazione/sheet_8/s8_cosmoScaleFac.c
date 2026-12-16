/*Viene chiesto di calcolare a(t) partendo dalla ODE che determina la sua evoluzione:
  da/dt= (H0*a)^2*[ om_m*(1+z)^3 + om_k*(1+z)^2 + om_DE*(1+z)^(3*(1+w))] 

  I parametri che devono essere inseriti dal line command sono H0, om_m, om_DE e w.
  (om_k = 1 - om_m - om_DE).

  Viene chiesto di integrare la ODE tra t=0 e t=14Gyr, in due modi, a passo fisso e a passo adattivo.
  confrontare poi i due metodi utilizzando diversi modelli cosmologici 
  (e quindi diversi parametri iniziali).

  NB: poichè viene dato un intervallo di integrazione in Gyr, allora H0, che ha dimensione di 1/tempo,
  deve essere in unità di 1/Gyr
  */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define KM_PER_MPC 3.0857e19    // 1 Mpc = 10^6 pc 
#define S_PER_GYR  3.15576e16   

typedef struct{
    double H0;
    double om_m;
    double om_DE;
    double w;
}cosmoModel;

typedef struct {
    double t;
    double y;
} punto;

//calcolo derivata (parte destra)
double ODEcosmoScaleFac(double t, double a, const cosmoModel *c);

//integratori
void midpoint_fixStep(double t0, double a0, double tf, int N,
                     const cosmoModel *c, punto *p);
double midpoint_step(double x, double y, double h, const cosmoModel *c);
int midpoint_adaptiveStep(double t_in, double a_in, double t_f, int N, 
                                const cosmoModel *c, punto *p, double max_err);



int main(int argc, char *argv[]){

    int N, numP;
    double t_f=14.0, max_err=1e-6;
    int ripetizioni = 1000;
    double t_metodo1, t_metodo2;

    //condizioni iniziali
    double t_in=0, a_in=1e-4; //non posso avere a_in=0, perchè è al dividendo

    printf("-------------------------------------------------------------------------------\n");
    printf("Si assume che i valori del parametri siano stati inseriti con l'uso di cifre\n");
    printf("Si assume che H0 sia dato in km/s/Mpc\n");
    printf("Si assume che i parametri del modello siano stati inseriti con il seguente ordine:\n");
    printf("HO, om_m, om_DE, w\n");
    printf("Se così non fosse, eseguire nuovamente il programma con la forma corretta\n");
    printf("-------------------------------------------------------------------------------\n");

    /*-------------------------------------------------------------
       controllo sui parametri inseriti da line command
    --------------------------------------------------------------*/
    if(argc<5){
        printf("errore, parametri del modello cosmologico non inseriti correttamente\n");
        printf("non è possibile procedere.\n");
        printf("I parametri del modello devono essere tutti presenti e avere il seguente ordine:\n");
        printf("HO, om_m, om_DE, w\n\n");
        return 1;
    }


    /*---------------------------------------------------------------------------------
       lettura dei parametri. NB: se vengono scritte parole, il valore va a zero.
       chiedo e creo anche tutte le altre variabili e strutture che mi servono
    -----------------------------------------------------------------------------------*/
    cosmoModel model;
    model.H0 = atof(argv[1]);
    model.om_m= atof(argv[2]);
    model.om_DE= atof(argv[3]);
    model.w= atof(argv[4]);

    if(model.H0<=0||model.om_m<0||model.om_DE<0){
        printf("errore, valore dei parametri inserito non valido\n");
        return 1;
    }

    //conversione di H0 in Gyr^-1
    model.H0=model.H0*S_PER_GYR/KM_PER_MPC;
    printf("   --> H0 in unità di Gyr^-1 risulta %lf \n", model.H0);

    //chiedo all'utente il valore di N, il numero di passi totale da fare
    printf("quanti passi si desidera fare?\n");
    scanf("%d",&N);
    printf("-------------------------------------------------------------------------------\n");
    if(N<=0){
        printf("errore, valore inserito per N non valido\n");
        return 1;
    }

    //creo l'array di strutture punto in cui salverò i miei punti
    punto *puntiOut1;
    punto *puntiOut2;                                 
    puntiOut1 = malloc((N + 1) * sizeof(punto));
    puntiOut2 = malloc((N + 1) * sizeof(punto));
    if(puntiOut1==NULL || puntiOut2==NULL){
        printf("errore nella creazione dell'array per i punti\n");
        return 1;
    }


    /*----------------------------------
       chiamata agli integratori
    ------------------------------------*/
    //passo fisso
     clock_t inizio=clock();
    for (int k=0; k<ripetizioni; k++) {
        midpoint_fixStep(t_in, a_in, t_f, N, &model, puntiOut1);
    }
    clock_t fine=clock();
    t_metodo1=(double)(fine - inizio) / CLOCKS_PER_SEC / ripetizioni;

    // passo adattivo
    inizio=clock();
    for (int k=0; k<ripetizioni; k++) {
        numP=midpoint_adaptiveStep(t_in, a_in, t_f, N, &model, puntiOut2, max_err);
    }
    fine=clock();
    t_metodo2=(double)(fine - inizio) / CLOCKS_PER_SEC / ripetizioni;

    printf("computing time per fixed step:    %e s\n", t_metodo1);
    printf("computing time per adaptive step: %e s (%d punti)\n", t_metodo2, numP);
    printf("ultimo valore di a(t) calcolato com step fisso: %.10f, con t=%.10f\n", 
        puntiOut1[N].y, puntiOut1[N].t);
    printf("ultimo valore di a(t) calcolato com step adattivo: %.10f, con t=%.10f\n", 
        puntiOut2[numP-1].y, puntiOut2[numP-1].t);


    /*-------------------------------------------------------------
       scrittura dati su file
    --------------------------------------------------------------*/
    FILE *f1 = fopen("punti1.txt", "w");
    FILE *f2 = fopen("punti2.txt", "w");
    if (f1 == NULL || f2 == NULL) {
        printf("errore in apertura dei file\n");
        free(puntiOut2);
        free(puntiOut1);
        return 1;
    }

    fprintf(f1, "# t[Gyr]  a\n");          
    for (int i = 0; i <= N; i++) {         
        fprintf(f1, "%.10e %.10e\n", puntiOut1[i].t, puntiOut1[i].y); //uso notazione con 10 decimali
    }

    fprintf(f2, "# t[Gyr]  a\n");          
    for (int i = 0; i < numP; i++) {         
        fprintf(f2, "%.10e %.10e\n", puntiOut2[i].t, puntiOut2[i].y); //uso notazione con 10 decimali
    }


    //chiudo e libero ciò che ho aperto
    fclose(f2);
    fclose(f1);
    free(puntiOut2);
    free(puntiOut1);

}





/*-------------------------------
       funzioni utilizzate
  -------------------------------*/

//parte destra della ODE
double ODEcosmoScaleFac(double t, double a, const cosmoModel *c){
    double om_k=1-(c->om_m)-(c->om_DE);
    double zFact=1.0/a;

    //dividerò il calcolo in due parti: prima calcolo il valore dell'espressione tra
    //radici quadrate (variabile "quadra"), poi ne calcolo la radice e unisco con H0*a
    double quadra= c->om_m*pow(zFact, 3) + om_k*pow(zFact,2) + c->om_DE*pow(zFact, 3*(1+ c->w));

    //controllo sul valore di quadra
    if (quadra < 0.0) {
        printf("errore, nel calcolo di (da/dt)^2 risulta una parte negativa\n");   
        printf("Al prossimo passo si dovrebbe calcolare la radice di ciò, \n");
        printf("ma con un valore negativo il risultato sarebbe solo NAN\n");
        return NAN;
    }

    quadra=sqrt(quadra);

    return c->H0*a*quadra;
}


//integratore a step fisso (primo metodo)
void midpoint_fixStep(double t_in, double a_in, double t_f, int N,
                     const cosmoModel *c, punto *p){

    double x=t_in, y=a_in;
    p[0].t = x; p[0].y = y; //salvo il primo punto
    double h = (t_f - t_in) / N;

    for (int i = 0; i < N; i++) {

        //devo fare una chiamata a midpoint_step:
        y=midpoint_step(x,y,h,c);
        x=x+h;

        p[i+1].t = x; p[i+1].y = y; //salvo i punti successivi
    }
    

}


//inegratore con step adattivo
/*una griglia adattiva usa h più piccoli laddove la funzione cambia più velocemente
  (usa più punti dove la funzione cambia più velocemente, in modo da diminuire l'errore).
  Per capire quando bisogna usare h minori o maggiori, vado a calcolare un certo y finale in due modi:
  1) calcolo y finale=y1 facendo un solo step h
  2) calcolo y finale=y2 facendo due step di h/2
  
  y1 e y2 avranno errori diversi, in particolare y2 avrà un errore 4 volte più piccolo di y1.
  La differenza y2-y1 è quindi un errore 3 volte quello di y2. 
  Avrò:
  errore di y2= (y2-y1)/3

  Posso usare questo errore per capire se l'h che sto usando va bene o meno.
  Diciamo che per ogni passo posso accettare un errore che è solo una piccola parte di a
  (ad esempio: accetto solo errori che sono 1/100 di a).
  La mia tolleranza è dunque toll=y2*1/100  (y2 è a!)
    --> definisco controllo=errore che ho/errore max che accetto
                           =errore di y2/toll
    --> se controllo>1, allora l'errore che ho è maggiore di quel che ho impostato come max,
        quindi l'h che ho usato non va bene, e devo cambiarlo
 
  NB: devo fare tutto il passaggio di calcolare y1 e y2 perchè non conosco l'errore di 
      nessuna delle due. posso ricavarmi però quello di y2 dalla differenza, come visto sopra

  Modifica del valoe di h:
  mi serve un h_new tale che l'errore sia pari alla TOLL=C*h_new^3.
      il mio errore attuale è err=C*h^3
      posso ottenere una relazione che mi dà informazioni su h_new senza dover conoscere C:
                    TOLL/err(=1/controllo_h)= (h_new/h)^3
      chiamo h_new/h=ratio_h, e ho che ratio_h=(1/controllo_h)^1/3.
      1) Se controllo_h > 1, (ratio_h < 1) l'errore è troppo grande: riduco h (usando ratio_h)
      2) Se controllo_h < 1, (ratio_h > 1) sono più preciso del necessario: accetto il passo,
         ma aumento h per il successivo.
      3) Se controllo_h = 1, (ratio_h = 1) h va bene.

      --> h_new=ratio_h*h
  */
int midpoint_adaptiveStep(double t_in, double a_in, double t_f, int N, 
                                const cosmoModel *c, punto *p, double max_err){

double x=t_in, y=a_in;
double y1, y2, y_medium, err_y2, toll, controllo_h, ratio_h;
int i=1;
p[0].t = x; p[0].y = y; //salvo il primo punto
double h = (t_f - t_in) / N;  //imposto il primo h

//controllo su h. deve essere fatto su ogni avanzamento
    while(x<t_f && i<N){

        if (h > t_f - x)   //per evitare che con h si superi t_f
            h = t_f - x; 
    
        //controllo su h
        y1=midpoint_step(x,y,h,c);
        y_medium=midpoint_step(x,y,h/2,c);
        y2=midpoint_step(x+h/2,y_medium,h/2,c);
        err_y2=fabs(y2-y1)/3;
        toll=fabs(y2)*max_err;
        controllo_h=err_y2/toll;
        if (isnan(controllo_h)) break; //controllo se potrò poi fare la radice di controllo_h
    
        if (controllo_h <= 1) { //h scelto accettato, procedo a salvare il punto e aggiornare y e x
            y=y2;
            x=x+h;
            p[i].t = x; p[i].y = y; //salvo i punti successivi
            i++;
        }

        //modifica di h: vale sia per step accettati che per step non accettati
        ratio_h=pow(1/controllo_h, 1.0/3.0);
        h = ratio_h * h;
    
    }

    if (x < t_f)
        printf("Attenzione: fermato a t = %g. servono più punti per completare\n", x);
    
    return i;

}



//funzione necessaria per entrambi i metodi
double midpoint_step(double x, double y, double h, const cosmoModel *c){

    double k1=h*(ODEcosmoScaleFac(x,y,c));
    double k2=h*(ODEcosmoScaleFac(x + 0.5*h, y +0.5*k1, c));
    y=y+k2;

    return y;

}