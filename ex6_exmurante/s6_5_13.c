#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*Exercise 5-13. Write the program tail, which prints the last n lines of its input. By default, n is 10,
let us say, but it can be changed by an optional argument, so that 
tail -number
prints the last number lines. The program should also accept the format 
tail -n number
The program should behave rationally no matter how unreasonable the input or the value of number. 
Write the program so it makes the best use of available storage; 
lines should be stored as in the sorting program of Section 5.6, 
not in a two-dimensional array of fixed size.***/

#define N 10
#define MAXCH 1500
#define MAXN 100

char *lineptr[MAXN]={NULL}; //scelgo un MAXN per poter dichiarare e inizializzare lineptr così

int main(int argc, char *argv[]){

    char line[MAXCH];
    char *copyL;
    int count=0;
    int n=N; //di default pongo n=10

    //controllo argomenti del command line.
    //se non c'è nessuna indicazione da command line, n=N, di default
    if(argc==2 && argv[1][0]=='-')                  //tail -"number"
        n=atoi(argv[1]+1);
    else if(argc==3 && strcmp(argv[1], "-n")==0)    //tail -n "number"
        n=atoi(argv[2]);

    if(n<=0)        //numero non valido: uso il default
        n=N;
    if(n>MAXN)      //numero troppo grande: uso il massimo
        n=MAXN;

    while(fgets(line, MAXCH, stdin)){

        copyL=malloc(strlen(line)+1);
        strcpy(copyL, line);

        free(lineptr[count % n]); //libero ciò che non mi serve
        lineptr[count % n]=copyL;   
        //con count%n mi assicuro che ci siano sempre solo N elementi lineptr (solo le ultime N righe)

        count++;
    }

    printf("ecco le ultime %d righe: \n", n);

    for(int i=0; i<N; i++){
        if (lineptr[(count + i) % n] != NULL)
            printf("%s", lineptr[(count + i) % n]);
    }

    //libero ciò che è ancora occupato da lineptr
    for (int i = 0; i < n; i++)
        free(lineptr[i]);

    return 0;

}