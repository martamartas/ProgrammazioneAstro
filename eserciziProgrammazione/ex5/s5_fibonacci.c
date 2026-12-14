#include <stdio.h>

//dato in input n, ritornare in output l'n-esimo numero
//della serie di Fibonacci, usando una funzione ricorsiva

int calcoloFibonacci(int a, int b, int ElementoStop, int k);

int main()
{
    int num, outFibonacci, counter=2;
    printf("quale elemento della serie di Fibonacci si desidera vedere a schermo?\n");
    printf("(inserire il numero dell'elemento)\n");
    scanf("%d",&num);
    outFibonacci=calcoloFibonacci(1, 1,num, counter);
    printf("il %d-esimo elemento della serie di Fibonacci è %d\n", num, outFibonacci);
    return 0;
}


//1,1,2,3,5,8....
int calcoloFibonacci(int a, int b, int ElementoStop, int k)
{   
    /* printf("*****************************************\n");
    printf("giro numero %d nella funzione\n", k);
    printf("*****************************************\n\n"); */
    int temp;
    if(k>=ElementoStop || ElementoStop==2)
    {
        // printf("BASE DELLA FUNZ. RICORSIVA RAGGIUNTA\n\n");
        return b;
    }else
    {
        temp=b;    //a=dietro, b=avanti, temp=avanti (nuovo dietro) ex: a=1, b=2, temp=2
        b=a+b;     //a=vecchio dietro,  b=nuovo avanti   ex: a=1, b=3
        a=temp;    //a=nuovo dietro   ex: a=2
        k++;
        /* printf("------------------------------------\n");
        printf("a=%d, b=%d, k=%d\n", a,b,k);
        printf("------------------------------------\n"); */
        b=calcoloFibonacci(a,b,ElementoStop,k);
    }
}

