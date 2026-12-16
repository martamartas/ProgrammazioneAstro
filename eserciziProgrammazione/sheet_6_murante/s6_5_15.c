#include <stdio.h>
#include <string.h>


/*inserisco nel programma presentato nelle dispense anche il flag -f
per non fare differenza tra lower e upper case, mantenendo la possibilità di usare anche -n e -r*/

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

//nuove funzioni per considerare la flag -f
int foldcmp(char *s1, char *s2);
char to_lower_ascii(char c);


/* sort input lines */
int main(int argc, char *argv[])
{
    int nlines; /* number of input lines read */
    int numeric = 0; /* 1 if numeric sort */
    int fold = 0;    /* 1 se maiuscole=minuscole (-f) */

    if (argc > 1 && (strcmp(argv[1], "-n") == 0 ||
        (argc > 2 && strcmp(argv[2], "-n") == 0) ||
        (argc > 3 && strcmp(argv[3], "-n") == 0)))
        numeric = 1;

    if (argc > 1 && (strcmp(argv[1], "-f") == 0 ||
        (argc > 2 && strcmp(argv[2], "-f") == 0) ||
        (argc > 3 && strcmp(argv[3], "-f") == 0)))
        fold = 1;

    if ((nlines = readlines(lineptr, MAXLINES)) >= 0){

        //definisc0/assegno comp prima cosa
        int (*comp)(void *, void *) =
            (int (*)(void *, void *))(numeric ? numcmp : (fold ? foldcmp : strcmp));

        if (argc > 1 && (strcmp(argv[1], "-r") == 0 ||
            (argc > 2 && strcmp(argv[2], "-r") == 0) ||
            (argc > 3 && strcmp(argv[3], "-r") == 0))) {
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


/* qsort: sort v[left] •..v[right] into increasing order */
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

//nuova funzione inserita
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

//nuova funzione inserita
char to_lower_ascii(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}


