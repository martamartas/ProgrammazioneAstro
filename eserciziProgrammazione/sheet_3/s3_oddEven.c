#include <stdio.h>

//ricevere in input un intero e controllare se è pari o dispari

int main()
{
    int n;
    printf("inserire un numero intero: ");
    scanf("%d", &n);
    enum boolean {EVEN, ODD};
    enum boolean evenOdd=(n%2==0)?EVEN:ODD;
    printf("il numero è pari se, dividendolo per 2, il resto è 0, è dispri se il resto è 1\n");
    printf("il resto di %d risulta essere: %d\n", n, evenOdd);
    //if(n%2==0)
        //printf("il numero %d è pari\n", n);
    //else
        //printf("il numero %d èdispari\n", n);
    return 0;
}