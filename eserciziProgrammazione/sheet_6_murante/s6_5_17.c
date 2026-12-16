/* Exercise 5-17. Add a field-handling capability, so sorting may be done on fields within lines, 
each field sorted according to an independent set of options. 
(The index for this book was sorted with -df for the index category and -n for the page numbers')

ESEMPIO
consideriamo righe che contengono:
- una parola(anche con maiuscole e/o caratteri speciali), 
- uno spazio
- un numero
lo spazio sarà il ostro "separatore di campi": campo 1 => parola, campo 2=> numero.
Vogliamo che il campo 1 sia ordinato con -df (vedi esempio dato nel testo dell'esercizio), mentre 
il campo 2 con -n.
Se due righe sono uguali per il campo 1, allora andremo a ordinarle utilizzando il campo 2.
Per indicare da terminale come voglio ordinare un certo campo, farò come segue:
        -c1 -d -f -c2 -n 
    -> quel che sta a DX di un eventuale -c... riguarda solo il dato campo c... 
NB: non è obbligatorio che l'utente inserisca un qualche -c! se non c'è, si torna all'es s6_5_16
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

#define MAXFIELDS 10  // max numero di campi
#define MAXLEN 1000   // lunghezza max di un campo 
#define MAXLINES 5000 /* max #lines to be sorted */
char *lineptr[MAXLINES]; /* pointers to text lines */

int readlines(char *lineptr[], int nlines);
void writelines(char *lineptr[], int nlines);
void qsort1(void *lineptr[], int left, int right,
    int (*comp) (void *, void* )); /*here is where a pointer to a function, "(*comp)(void *, void *)" is used */
void qsort2(void *lineptr[], int left, int right,
    int (*comp) (void *, void* ));
void swap(void *v[], int i, int j);
int numcmp(char *, char *);
int my_getline(char *, int);
int foldcmp(char *s1, char *s2);
char to_lower_ascii(char c);
int dircmp(const char *s1, const char *s2);
int controlloChar(char c);

//nuove funzioni per la gestione dei campi
void getfield(char *s, int n, char *buf);
int fieldcmp(char *s1, char *s2);

//mi serve dichiarare così fold per renderla visibile anche alle funzioni 
//aggiunte per il flag -d
static int fold = 0;

/*aggiungo degli array per considerare i vari flag per ogni campo: 
  la posizione c di ogni array riguarda il c-esimo campo richiesto da terminale.
  se un campo ha un certo flag, allora nella posizione c-esima dell'array che considera 
  quel flag vi sarà un 1 (di default se no ci sarà uno 0)
*/
static int nfields = 0;            // quanti -k ho scritto 
static int fnum[MAXFIELDS];        // per considerare campo 1->posizione 0, campo 2-> posizione 1... 
static int fnumeric[MAXFIELDS];    // -n per quel campo 
static int fdir[MAXFIELDS];        // -d per quel campo 
static int ffold[MAXFIELDS];       // -f per quel campo 
static int freverse[MAXFIELDS];    // -r per quel campo 

int main(int argc, char *argv[])
{
    int nlines; /* number of input lines read */
    int numeric = 0;
    int dir = 0;
    int reverse = 0;

    /*siccome inizio ad avere molte flag,
    ritengo convienente definire delle nuove variabili 
    dir e reverse per "attivare" e "disattivare" le modalità -r e -d, al posto
    di fare tutti i controlli degli if che ho fatto negli altri esercizi.
    
    Uso un ciclo for perchè lascio la libertà di poter inserire più flag, 
    e con esso riesco a vedere tutti gli argomenti inseriti da terminale*/
    for (int i = 1; i < argc; i++) {

        //parte dove controllo se vi sono -c...
        if (argv[i][0] == '-' && argv[i][1] == 'c') {
            if (nfields < MAXFIELDS) {
                fnum[nfields] = atoi(argv[i] + 2); // -> assegno ad esempio "2" in fnum[1], da -c2
                nfields++;
            }
        } else if (strcmp(argv[i], "-n") == 0) {  //se non vi sono -c... faccio come sull'es s6_5_16
            if (nfields > 0) fnumeric[nfields - 1] = 1;
            else numeric = 1;
        } else if (strcmp(argv[i], "-f") == 0) {
            if (nfields > 0) ffold[nfields - 1] = 1;
            else fold = 1;
        } else if (strcmp(argv[i], "-d") == 0) {
            if (nfields > 0) fdir[nfields - 1] = 1;
            else dir = 1;
        } else if (strcmp(argv[i], "-r") == 0) {
            if (nfields > 0) freverse[nfields - 1] = 1;
            else reverse = 1;
        }
    }


    if ((nlines = readlines(lineptr, MAXLINES)) >= 0){

        //definisco/assegno comp per prima cosa, ora ho più possibilità
        int (*comp)(void *, void *);

        //considero prima il caso in cui sia stato inserito qualche -c...
        if (nfields > 0)
            comp = (int (*)(void *, void *))fieldcmp;  //nuovo comp aggiunto 
        else if (numeric)
            comp = (int (*)(void *, void *))numcmp;
        else if (dir)
            comp = (int (*)(void *, void *))dircmp;
        else if (fold)
            comp = (int (*)(void *, void *))foldcmp;
        else
            comp = (int (*)(void *, void *))strcmp;

        if (reverse) {
            qsort2((void **)lineptr, 0, nlines - 1, comp);
        } else {
            qsort1((void **)lineptr, 0, nlines - 1, comp);
        }

        writelines(lineptr, nlines);
        return 0;

    }else{
            printf("input too big to sort\n");
            return 1;
    }
}

//inserisco di seguito prima le nuove funzioni aggiunte, e poi le funzioni dall'es s6_5_17

/*costruisco getfield perchè gli altri comparatori che ho lavorano su una riga intera, 
  che finisce con /0. I campi che abbiamo però finiscono con uno spazio: 
  getfield isola un dato campo e pone alla fine /0*/
void getfield(char *s, int n, char *buf){
   
    //n mi indica quale campo getfield deve andare a isolare
    int campo = 1, i=0;

    while (*s == ' ')          //salto spazi iniziali
        s++;

    //ciclo che mi serve per arrivare al campo d'interesse con il puntatore
    while (campo<n && *s != '\0') {
        while (*s != ' ' && *s != '\0')   //passo sopra i campi che non mi interessano
            s++;
        while (*s == ' ')                 //salto spazi separatori
            s++;
        campo++;
    }

    //ciclo per copiare il campo su buf[], mettendo alla fine /0
    while (*s != ' ' && *s != '\0' && i < MAXLEN - 1)
        buf[i++] = *s++;       // copio il campo
    buf[i] = '\0';

}


//comparatore che determina chi viene prima, CAMPO PER CAMPO
int fieldcmp(char *s1, char *s2){
    char f1[MAXLEN], f2[MAXLEN];
    int c, r;

    for (c= 0; c<nfields; c++) {

        //isolo campo d'interesse: f1 e f2 dopo getfield conterranno solo il campo con alla fine /0
        getfield(s1, fnum[c], f1);
        getfield(s2, fnum[c], f2);

        fold= ffold[c];   //necessario poichè dircmp legge la variabile globale fold

        /*adesso che ho il campo, a seconda dei flag inseriti per il determinato campo,
        vado a confrontare f1 edd f2 con l'apposito comparatore.
        r vale -1, 0 o 1, a seconda se f1<f2, f1=f2 o f1>f2*/
        if (fnumeric[c])
            r= numcmp(f1, f2);
        else if (fdir[c])
            r= dircmp(f1, f2);
        else if (ffold[c])
            r= foldcmp(f1, f2);
        else
            r= strcmp(f1, f2);

        if (freverse[c])
            r= -r;

        if (r != 0)
            return r;      //i campi sono diversi, posso ordinare. se no ciclo continua con campo 2
    }

    //alla fine, se non ho già dato un return nel ciclo precedente, ritorno 0
    // -> tutti i campi sono uguali
    return 0;              
}



//funzioni dall'es s6_5_16

/* qsort1: sort v[left] •..v[right] into increasing order */
void qsort1(void *v[], int left, int right,
        int (*comp)(void *, void *) )
{
    int i, last;
    void swap(void *v[], int, int);

    if (left >= right)  /* do nothing if array contains */
        return;         /* fewer than two elements */
    swap(v, left, (left + right)/2);
    last = left;
    for (i = left+1; i <= right; i++)
        if ((*comp)(v[i], v[left]) < 0)   /* here the appropriate function is called. */
            swap(v, ++last, i);           /* so no need to write two DIFFERENT versions of qsort */
    swap(v, left, last);
    qsort1(v, left, last-1, comp);
    qsort1(v, last+1, right, comp);
} 

void qsort2(void *v[], int left, int right,       
            int (*comp)(void *, void *))
{
    int i, last;
    void swap(void *v[], int, int);

    if (left >= right)  /* do nothing if array contains */
        return;         /* fewer than two elements */
    swap(v, left, (left + right)/2);
    last = left;
    for (i = left+1; i <= right; i++)
        if ((*comp)(v[i], v[left]) > 0)        /* "< 0" -> "> 0" per ordine decrescente */
            swap(v, ++last, i);
    swap(v, left, last);
    qsort2(v, left, last-1, comp);             
    qsort2(v, last+1, right, comp);            
}

int numcmp(char *s1, char *s2){
        double v1, v2;
        v1 = atof(s1);
        v2 = atof(s2);    
        if (v1 < v2)
            return -1;
        else if (v1 > v2)
            return 1;
        else
            return 0;
}

int foldcmp(char *s1, char *s2)
{
    char buf1[MAXLINES], buf2[MAXLINES];
    int i;

    for (i = 0; i < MAXLINES - 1 && s1[i] != '\0'; i++)
        buf1[i] = to_lower_ascii(s1[i]);
    buf1[i] = '\0';

    for (i = 0; i < MAXLINES - 1 && s2[i] != '\0'; i++)
        buf2[i] = to_lower_ascii(s2[i]);
    buf2[i] = '\0';

    return strcmp(buf1, buf2);
}

char to_lower_ascii(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

 
int dircmp(const char *s1, const char *s2) 
{
    while (*s1 != '\0' || *s2 != '\0') {

        //se incontro un carattere non valido, lo salto
        while (*s1 != '\0' && !controlloChar(*s1))
            s1++;
        while (*s2 != '\0' && !controlloChar(*s2))
            s2++;

        //per ogni carattere valido faccio il controllo
        char c1 = *s1;
        char c2 = *s2;

        if (fold) {
            c1 = to_lower_ascii(c1);
            c2 = to_lower_ascii(c2);
        }

        if (c1 != c2)
            return (c1 < c2) ? -1 : 1;
        if (c1 == '\0')
            return 0;

        s1++;
        s2++;
    }
    return 0;
}


int controlloChar(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') ||
           c == ' ' || c == '\t';
}
