#include <stdio.h>

/*Exercise 5-9. Rewrite the routines day_of_year and month_day with pointers instead of indexing.*/


char *m[]={"error", "GEN", "FEB", "MAR", "APR", "MAG", "GIU", "LUG", "AGO", "SET", "OTT", "NOV", "DIC"};

static char daytab[2][13] = {
{0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}, 
{0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}  
} ;


void day_of_year(int year, int month, int *day)
{
    int i, leap;
    char *p;

    if(year<0 || month<1 || month>12 || *day<1 || *day>31){
        printf("errore: valore inserito di anno o mese o giorno non valido\n");
        return;
    }

    if(month==4 || month==6 || month==9 || month==11){
        if(*day>30){
            printf("il valore inserito per il giorno non è valido\n");
            return;
        }
    }


    leap = year%4 == 0  && year%100 != 0 || year%400 == 0; //viene assegnato a leap 0 o 1 (condizione falsa o vera)
    p = *(daytab + leap);  

    if(leap){
        if(month==2 && *day>29){
            printf("il valore inserito per il giorno non è valido\n");
            return;
        }
    } else {
        if(month==2 && *day>28){
            printf("il valore inserito per il giorno non è valido\n");
            return;
        }
    }

    for (i = 1; i < month; i++)
        *day += *++p; //alla fine in day avrò il giorno dell'anno, non più quello del mese
}


void month_day(int year, int yearday, char **pmonth, int *pday)
{
    int i, leap;
    char *p;

    if(year<0){
        printf("il valore inserito per l'anno non è valido\n");
        return;
    }
    

    leap = year%4 == 0 && year%100 != 0 || year%400 == 0;
    p = *(daytab + leap);  

    if(leap){
        if(yearday>366){
            printf("il valore inserito per il giorno non è valido\n");
            return;
        }
    } else {
        if(yearday>365){
            printf("il valore inserito per il giorno non è valido\n");
            return;
        }
    }

    for (i = 1; yearday> *++p; i++)
        yearday -= *p;
    *pmonth = *(m+i);
    *pday = yearday;
}

int main(){

    int scelta;
    int year, day, month;
    char *namemonth;

    printf("scegliere tipo di conversione\n");
    printf("1) anno/mese/giorno -> giorno dell'anno\n");
    printf("2) giorno dell'anno --> anno/mese/giorno\n");
    scanf("%d", &scelta);

    switch(scelta){
        case 1:
            printf("inserire l'anno\n");
            scanf("%d",&year);
            printf("inserire il mese\n");
            scanf("%d", &month);
            printf("inserire il giorno\n");
            scanf("%d",&day);
            day_of_year(year,month, &day);
            printf("conversione --> anno %d, giorno %d\n", year, day);
            break;
        
        case 2:
            printf("inserire l'anno\n");
            scanf("%d",&year);
            printf("inserire il giorno\n");
            scanf("%d",&day);
            month_day(year, day, &namemonth, &day);
            printf("conversione --> anno %d, mese %s, giorno %d\n", year, namemonth, day);
            break;
        
        default:
            printf("scelta non valida\n");
            break;
    }

    return 0;
}



