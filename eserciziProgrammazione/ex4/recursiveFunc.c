#include <stdio.h>

int main()
{
    int num1, num2, result;
    printf("inserire il primo numero intero: \n");
    scanf("%d", &num1);
    printf("inserire il secondo numero intero: \n");
    scanf("%d", &num2);
    result=prodotto(num1,num2);
    printf("il prodotto dei due numeri è %d \n", result);
}

int prodotto(int a, int b)
{
    if(b==0) return 0;
    int p=prodotto(a, (b-1))+a;
    return p;
}