#include <stdio.h>
#include <string.h>

/*inserisco nel programma presentato nelle dispense anche il flag -d
per considerare solo il rapporto tra lettere, numeri e spazi, mantenendo la possibilità di usare 
anche -n, -f e -r*/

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

//nuove funzioni inserite per il flag -d
int dircmp(const char *s1, const char *s2);
int controlloChar(char c);

//mi serve dichiarare così fold per renderla visibile anche alle funzioni 
//aggiunte per il flag -d
static int fold = 0;


/* sort input lines */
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
        if (strcmp(argv[i], "-n") == 0)
            numeric = 1;
        else if (strcmp(argv[i], "-f") == 0)
            fold = 1;
        else if (strcmp(argv[i], "-d") == 0)
            dir = 1;
        else if (strcmp(argv[i], "-r") == 0)
            reverse = 1;
    }

    if ((nlines = readlines(lineptr, MAXLINES)) >= 0){

        //definisco/assegno per comp prima cosa, ora ho più possibilità
        int (*comp)(void *, void *);

        if (numeric)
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


//nuova funzione inserita per il flag -d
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

//nuova funzione inserita per il flag -d
int controlloChar(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9') ||
           c == ' ' || c == '\t';
}
