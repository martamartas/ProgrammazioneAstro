#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*inserisco nel programma presentato nelle dispense anche il flag -r
per poter ordinare in modo decrescente, mantenendo la possibilità di usare anche -n*/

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

/* sort input lines */
int main(int argc, char *argv[])
{
    int nlines; /* number of input lines read */
    int numeric = 0; /* 1 if numeric sort */

    if (argc > 1 && (strcmp(argv[1], "-n") == 0 || (argc > 2 && strcmp(argv[2], "-n") == 0)))
        numeric = 1;
    if ((nlines = readlines(lineptr, MAXLINES)) >= 0){
        if (argc > 1 && (strcmp(argv[1], "-r") == 0 || (argc > 2 && strcmp(argv[2], "-r") == 0))){
            qsort2((void **) lineptr, 0, nlines-1,
                (int (*)(void*,void*))(numeric ? numcmp : strcmp)); /* here is where the pointer to the correct function is passed */
            writelines(lineptr, nlines);
            return 0;
        } else {
            qsort1((void **) lineptr, 0, nlines-1,
                (int (*)(void*,void*))(numeric ? numcmp : strcmp)); /* here is where the pointer to the correct function is passed */
            writelines(lineptr, nlines);
            return 0; 
        }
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

void swap(void * v[], int i, int j)
{
        void * temp;
        temp = v[i];
        v[i] = v[j];
        v[j] = temp;
}

//mancano le funzioni readlines, writelines e getmyline, ma l'esercizio chiedeva 
//solo di modificare la funzione qsort e aggiungere il flag... 