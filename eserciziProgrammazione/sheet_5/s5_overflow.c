#include <stdio.h>
//verificare quando avviene l'overflow nel calcolo di un fattoriale di un numero

int calcoloFattorialeInt(int n);
float calcoloFattorialeFloat(int n);

int main()
{
    int num;
    //int factInt;
    float factFloat;
    printf("inserire il numero di cui si desidera avere il fattoriale: \n");
    scanf("%d", &num);
    /*factInt=calcoloFattorialeInt(num); //inserendo num=3 non ci sono problemi, inserendo num=35 -> overflow
    printf("il fattoriale di %d risulta essere %d\n", num, factInt);*/
    factFloat=calcoloFattorialeFloat(num);
    printf("il fattoriale di %d risulta essere %f\n", num, factFloat);
    /*nel caso float, prima di dare il risultato "inf" vengono dati dei risultati 
    non precisi, togliendo alcune cifre (es: togliendo degli 0)*/
    return 0;

}

int calcoloFattorialeInt(int n)
{
    int f=1;
    for(int i=1;i<=n;i++)
    {
        f=f*i;
    }
    return f;
}

float calcoloFattorialeFloat(int n)
{
    float f=1;
    for(int i=1;i<=n;i++)
    {
        f=f*i;
    }
    return f;
}