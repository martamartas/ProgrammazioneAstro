#include <stdio.h>

/*esercizio 5-5: Write versions of the library functions strncpy, strncat, and strncmp st they
 operate on at most the first n characters of their argument strings. 
For example, strncpy (s,t , n) copies at most n characters of t to s.*/
//supponiamo che n sia >0, che sia quindi già stato controllato nel main o dato positivo

void strncpyMia(char *s, char *t, int n);
int strncmpMia(char *s, char *t, int n);
void strncatMia(char *s, char *t, int n);

//main per testare le funzioni
int main(){
    char a[50]= "abcde ";
    char b[50]= "abc";

    strncatMia(a, "Efg", 3);
    printf("%s\n", a);              

    strncpyMia(a, "nuova scritta", 5);
    a[5] = '\0';          //unica funzione che non mette il terminatore           
    printf("%s\n", a);               

    printf("%d\n", strncmpMia(a, b, 3));  

    return 0;
}


/* strcpy: copy t to s; pointer version 3 */
void strncpyMia(char *s, char *t, int n){
    int i=0;
    while(i++ <n && (*s++ = *t++)) 
      ;

    if (*(s - 1) != '\0')   //inserisco il terminatore se t era minore di n
        *s = '\0';
}

/* strcmp: return <0 if s<t, 0 if s==t, >0 if s>t */
int strncmpMia(char *s, char *t, int n){
    for ( ; n > 0; s++, t++, n--) {
        if (*s != *t)
            return *s - *t;   //nei primi n caratteri c'è una differenza
        if (*s == '\0')
            return 0;         
    }
    return 0; //se i primi n caratteri sono uguali, ritorno 0
}

void strncatMia(char *s, char *t, int n){
    int i=0;

    while (*s != '\0')      // porto s sulla fine della stringa 
        s++;
    
    while(i++ <n && (*s++ = *t++)) 
      ;

    if (*(s - 1) != '\0')   //inserisco il terminatore se t era minore di n
        *s = '\0';
    
}

