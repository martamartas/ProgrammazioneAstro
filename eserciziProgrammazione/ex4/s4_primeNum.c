#include <stdio.h>
//dato un numero in input, ritornare se primo o meno


int main()
{
    int num, i;
    int numDiv=0;
    printf("inserire un numero intero: \n");
    scanf("%d", &num);
    printf("LISTA DEI DIVISORI DI %d \n", num);

    for(i=1; i<=num; i++)
    {
        if (num%i==0){
            printf("%d\n", i);
            numDiv++;
        }
    }

    //mi trovo con lista dei divisori a schermo e un contatore di essi.
    //se il numero è primo, allora esso ha solo 2 divisori, quindi numDiv=2
    if (numDiv==2)
    {
        printf("il numero %d è primo\n", num);
    }else{
        printf("il numero %d NON è primo\n", num);
    }

    return 0;

}

