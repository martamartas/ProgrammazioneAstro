#include <stdio.h>
#include <string.h>
//input di 8 numeri, ritornare il numero di cifre di ciascuno


int countDigits(int n);

int main()
{
    int num, numDigits;
    for(int i=0; i<8; i++){
        printf("inserire un numero intero: \n");
        scanf("%d", &num);
        numDigits=countDigits(num);
        printf("il numero di cifre di %d è %d\n", num, numDigits);
    }
}

int countDigits(int n){
    char sNum[1000];
    snprintf(sNum, sizeof(sNum), "%d", n);
    int digits=strlen(sNum);
    return digits;
}
