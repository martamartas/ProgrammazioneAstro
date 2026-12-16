#include <stdio.h>

int main()
{
    int num;
    long fact=1;
    printf("inserire il numero di cui si desidera avere il fattoriale: \n");
    scanf("%d", &num);
    while(num>0)
    {
        fact=fact*num;
        num--;
    }
    printf("il fattoriale risulta essere %ld\n", fact);

}