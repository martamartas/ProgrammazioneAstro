#include <stdio.h>

//A,B come input. scambiare i contenuti
int main()
{
    int a, b, c;
    printf("inserire il primo numero (A): ");
    scanf("%d", &a);
    printf("inserire il secondo numero(B): ");
    scanf("%d", &b);

    //scambio dei contenuti
    c=a;
    a=b;
    b=c;

    printf("il nuovo valore di A è: %d\n", a);
    printf("il nuovo valore di B è: %d\n", b);

    return 0;
}