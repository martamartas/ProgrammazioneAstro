#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX 100

//Exercise 5-4: Write the function strend (s ,t), which returns 1 if the string t occurs at 
//the end of the string s, and zero otherwise.

int strend(char *s, char *t);


int main(){

    int risultato;

    //costruisco due puntatori che puntino ciascuno alla prima casella di 100 (array di 100 caratteri=la nostra stringa)
    char *s1 = malloc(MAX);       
    if (s1 == NULL)
        return 1;               

    char *s2 = malloc(MAX);       
    if (s2 == NULL)
        return 1;

    printf("inserire la prima stringa: \n");
    fgets(s1, MAX, stdin);

    printf("inserire la seconda stringa: \n");
    fgets(s2, MAX, stdin);

    risultato=strend(s1,s2);
    if(risultato==1){
        printf("la prima stringa contiene la seconda, alla fine\n");
    }else{
        printf("controllo avvenuto: non risulta che la condizione sia vera\n");
    }
    
    free(s2);
    free(s1);                    
    return 0;
}

int strend(char *s, char *t){

    int ls = strlen(s);
    int lt = strlen(t);

    if(lt>ls)
        return 0;

    return strcmp(s + (ls - lt), t) == 0;   
    /*avviene prima un controllo: strcmp restituisce 0 se le due stringhe che paragona sono uguali;
    se si, allora il controllo risulta vero, e viene quindi restituito un 1. altrimenti il controllo
    risulta falso e viene restituito uno 0*/

}

