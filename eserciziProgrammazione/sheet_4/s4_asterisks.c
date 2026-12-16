#include <stdio.h>
//dato un numero in input, restituire un quadrato nxn di asterischi


int main()
{
    int num;
    int i,j;
    printf("inserire un numero intero positivo: \n");
    scanf("%d", &num);
    if(num<0)
    {
        printf("il numero inserito è negativo, non è possibile continuare\n");
    }else{
        printf("ecco un quadrato %dx%d di asterischi: \n", num, num);
        for(i=0; i<num; i++)
        {
            for(j=0; j<num; j++)
            {
                printf("* ");
            }
            printf("\n");
        }
    }

    return 0;
}