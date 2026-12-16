#include <stdio.h>
//chiedere in input di inserire un numero ripetutamente, fino a che non verrà
//inserito un numero negativo


int main()
{
    int num;
    do
    {
        printf("inserire un numero non-negativo per continuare, uno negativo per terminare\n");
        scanf("%d", &num);
        if(num>=0)
        {
            printf("%d\n", num);
        }
    }while(num>=0);
    return 0;
}