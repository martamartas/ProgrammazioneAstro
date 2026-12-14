#include <stdio.h>
//dato un numero in input, restituire il fattoriale usando una funzione

long calcoloFattoriale(int n);

int main()
{
    int num;
    long fact;
    printf("inserire il numero di cui si desidera avere il fattoriale: \n");
    scanf("%d", &num);
    fact=calcoloFattoriale(num);
    printf("il fattoriale di %d risulta essere %ld\n", num, fact);
    return 0;

}

long calcoloFattoriale(int n)
{
    long f=1;
    for(int i=1;i<=n;i++)
    {
        f=f*i;
    }
    return f;
}