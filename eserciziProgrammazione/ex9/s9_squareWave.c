/*l'esercizio chiede di propagare un'onda quadrata su una griglia di 340 punti equally spaced,
per una durata arbitraria.
A lezione abbiamo visto che ciò è descritto da un'equazione di avvezione unidimensionale e lineare.
Viene chiesto quindi di integrare questa equazione (che è una PDE) per approssimare la soluzione 
utilizzando diversi metodi: FTCS, LAX, UPWIND 1, UPWIND 2, LAX-WENDROFF.
Condizioni iniziali date: onda quadra alta 1, larghezza da 5 a 55, con centro in 30. 
Viene detto che possiamo usare dx=1 e v=5.
Non viene dato dt, dunque sta a noi sceglierlo (uguale a determinare il Courant number)
  -> lascio che C venga scelto dall'user, e dal C dato determino il dt.

L'utente sceglie anche t_f*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>


#define N 340 //numero di punti

typedef struct{
    int x;
    double u; //ampiezza dell'onda
} punto; 

//funzioni 
void condizioni_iniziali(punto *p, int dx);
void metodo_FTCS(punto *p1, punto *p2, double c);
void metodo_LAX(punto *p1, punto *p2, double c);
void metodo_UPWIND1(punto *p1, punto *p2, double c);
void metodo_UPWIND2(punto *p1, punto *p2, double c);
void metodo_LAXWENDROFF(punto *p1, punto *p2, double c);
int salvaPunti(punto *p, const char *nome_file);



int main(){

    int dx=1, v=5, i, j;
    double c, t_f, dt;
    int nsteps;

    //chiedo all'utente i dati che mancano
    printf("Inserire il valore del tempo finale: \n");
    scanf("%lf",&t_f);
    printf("Inserire il valore del numero di Courant: \n");
    scanf("%lf",&c);

    //controlli
    if(t_f <= 0 || c <= 0){
        printf("errore, valori non validi per t_f e/o c\n");
        return 1;
    }

    //avviso se c>1, che dà soluzione non stabile
    if(c>1){
        printf("\n");
        printf("-------------------------------------------------------------------\n");
        printf("Attenzione: è stato inserito c>1, la soluzione non sarà stabile\n");
        printf("-------------------------------------------------------------------\n\n");
    }
    
    dt=c*dx/v;
    printf("  ---> dt risulta essere %lf \n", dt);
    nsteps=round(t_f/dt);  //tempo finale effettivo è dato da nsteps*dt,
                           //non è detto che t_f sia multiplo di dt
    
    /*per salvare i punti uso due array di strutture punto (uno per punti successivi, uno per precedenti). 
    quando ho finito con un metodo, salvo i risultati su un file e poi "azzero" i miei array*/
    punto *puntiVecchi; 
    punto *puntiNuovi;                              
    puntiVecchi = malloc(N * sizeof(punto));
    puntiNuovi = malloc(N * sizeof(punto));
    if(puntiVecchi == NULL || puntiNuovi == NULL){
        printf("errore nella creazione dell'array per i punti\n");
        return 1;
    }

    //creo un array di puntatori a funzione per semplificare la lettura
    void (*metodi[])(punto *, punto *, double) = 
            { metodo_FTCS, metodo_LAX, metodo_UPWIND1, metodo_UPWIND2, metodo_LAXWENDROFF};

    //creo un array coi nomi dei file dove andrò a salvare i punti
    char *nomi_file[] = { "ftcs.txt", "lax.txt", "upwind1.txt",
                            "upwind2.txt", "laxwendroff.txt" };

    //salvo le condizioni iniziali in un file
    condizioni_iniziali(puntiVecchi, dx);
    salvaPunti(puntiVecchi, "condIniziali.txt");

    for(i = 0; i < 5; i++){

        //imposto le condizioni iniziali
        condizioni_iniziali(puntiVecchi, dx);
        condizioni_iniziali(puntiNuovi, dx);
    
            for (j = 0; j < nsteps; j++) {

                //chiamata al metodo "i"
                metodi[i](puntiVecchi, puntiNuovi, c);

                //metto puntiNuovi in puntiVecchi per preparare il passo successivo
                punto *temp = puntiVecchi;
                puntiVecchi = puntiNuovi;
                puntiNuovi = temp;
            }

        //salvo i punti finali sull'opportuno file. Le info sono su puntiVecchi!
        //faccio anche già subito il controllo, così se qualcosa va storto ho return 1
        if(salvaPunti(puntiVecchi, nomi_file[i]) != 0){
            return 1;
        }

    }

    printf("\n");
    printf("----------------------------------------------------------\n");
    printf("soluzioni salvate nei file .txt\n");


    free(puntiNuovi);
    free(puntiVecchi);

    return 0;

}


/*per le condizioni iniziali:
  - tutti i p[i].u tra x=5 e x=55 valgono 1
  - tutti gli altri p[i].u valgono 0 */
void condizioni_iniziali(punto *p, int dx){

    for(int i=0; i < N; i++){
        p[i].x=i*dx;
        p[i].u= (p[i].x >= 5 && p[i].x <= 55) ? 1 : 0;
    }
    
}


void metodo_FTCS(punto *p1, punto *p2, double c){
    int i, d, s;
    //uso d e s come indici di elemento a destra (d) ed elemento a sinistra (s)
    for(i=0; i<N; i++){
        
        d = i+1;
        s = i-1;

        //mi occupo dei bordi
        if(i == 0)
            s=N-1;
        if(i == N-1)
            d=0;
        
        p2[i].u = p1[i].u - (c/2)*(p1[d].u - p1[s].u); //formula specifica di FTCS

    }
}


void metodo_LAX(punto *p1, punto *p2, double c){
    int i, d, s;
    //uso d e s come indici di elemento a destra (d) ed elemento a sinistra (s)
    for(i=0; i<N; i++){
        
        d = i+1;
        s = i-1;

        //mi occupo dei bordi
        if(i == 0)
            s=N-1;
        if(i == N-1)
            d=0;
        
        p2[i].u = (p1[d].u + p1[s].u)/2 - (c/2)*(p1[d].u - p1[s].u); //formula specifica di LAX

    }

}


void metodo_UPWIND1(punto *p1, punto *p2, double c){

    //questo metodo usa solo il vicino sinistro
    int i, s;
    
    for(i=0; i<N; i++){
        s = i-1;

        //mi occupo del bordo, solo quello a sinistra
        //(questo metodo usa solo i vicini sinistri, non destri)
        if(i == 0)
            s=N-1;
        
        p2[i].u = p1[i].u - c*(p1[i].u - p1[s].u); //formula specifica di UPWIND1

    }
}


void metodo_UPWIND2(punto *p1, punto *p2, double c){

    //questo metodo usa DUE vicini sinistri: s1=i-1, s2=i-2
    int i, s1, s2;

    for(i=0; i<N; i++){
        s1 = i-1;
        s2 = i-2; 

        //mi occupo del bordo, solo quello a sinistra. NB: sia i==0 che i==1 dan prolemi!
        if(i == 0){
            s1 = N-1;
            s2 = N-2;
        }

        if(i == 1){
            s2 = N-1;
        }

        p2[i].u = p1[i].u - (c/2)*(3*p1[i].u - 4*p1[s1].u + p1[s2].u); //formula specifica di UPWIND2

    }
}


void metodo_LAXWENDROFF(punto *p1, punto *p2, double c){

    int i, d, s;
    //uso d e s come indici di elemento a destra (d) ed elemento a sinistra (s)
    for(i=0; i<N; i++){
        d = i+1;
        s = i-1;

        //mi occupo dei bordi
        if(i == 0)
            s=N-1;
        if(i == N-1)
            d=0;
        
        //formula specifica per LAXWENDROFF
        p2[i].u = p1[i].u - (c/2)*(p1[d].u - p1[s].u) + (pow(c,2)/2)*(p1[d].u -2*p1[i].u + p1[s].u);
    }
}


int salvaPunti(punto *p, const char *nome_file){

    FILE *f = fopen(nome_file, "w");  

    //controllo
    if(f == NULL){
        printf("errore nell'apertura del file %s\n", nome_file);
        return 1;
    }

    //scrivo punti
    for(int i = 0; i < N; i++){
        fprintf(f, "%d %lf\n", p[i].x, p[i].u);   
    }

    fclose(f);
    return 0;
}