//includo standard input/output library
#include <stdio.h>

//A,B,C come input: calcolare A-B, A-B+C, A-B+C+C
int main()
{
    int a, b, c, s;
    printf("inserire il primo numero (A): ");
    scanf("%d", &a);
    printf("inserire il secondo numero(B): ");
    scanf("%d", &b);
    printf("inserire il terzo numero(C): ");
    scanf("%d", &c);

    //prima operazione
    s=a-b;
    printf("la differenza tra a e b è: %d\n", s);

    //seconda operazione
    s=s+c;
    printf("A-B+C risulta essere uguale a %d\n", s);

    //terza operazione
    s=s+c;
    printf("A-B+C+C risulta essere uguale a %d\n", s);

    return 0;  
}

