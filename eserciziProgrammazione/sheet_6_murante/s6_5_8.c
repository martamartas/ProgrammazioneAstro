#include <stdio.h>

/*Exercise 5-8. There is no error checking in day_of_year or month_ day. Remedy this defect.*/


static char daytab[2][13] = {
{0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}, /* note: in C the LAST dimension is the fastest to vary */
{0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}  /* in FORTRAN is the opposite */
} ;

/* day_of_year: set day of year from month & day */
int day_of_year(int year, int month, int day)
{
    if(year<0 || month<1 || month>12 || day<1 || day>31){
        printf("errore: valore inserito di anno o mese o giorno non valido\n");
        return 0;
    }

    if(month==4 || month==6 || month==9 || month==11){
        if(day>30){
            printf("il valore inserito per il giorno non è valido\n");
            return 0;
        }
    }

    int i, leap;
    leap = year%4 == 0  && year%100 != 0 || year%400 == 0; //viene assegnato a leap 0 o 1 (condizione falsa o vera)

    if(leap){
        if(month==2 && day>29){
            printf("il valore inserito per il giorno non è valido\n");
            return 0;
        }
    } else {
        if(month==2 && day>28){
            printf("il valore inserito per il giorno non è valido\n");
            return 0;
        }
    }

    for (i = 1; i < month; i++)
        day += daytab[leap][i];
    return day;
}

/* month_day: set month, day from day of year */
void month_day(int year, int yearday, int *pmonth, int *pday)
{
    if(year<0){
        printf("valore inserito per l'anno non valido\n");
        return;
    }

    int i, leap;

    leap = year%4 == 0 && year%100 != 0 || year%400 == 0;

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

    for (i = 1; yearday> daytab[leap][i]; i++)
        yearday -= daytab[leap][i];
    *pmonth = i;
    *pday = yearday;
}



int main(){

    int scelta;
    int dayY, year, day, month;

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
            dayY=day_of_year(year,month,day);
            printf("conversione --> anno %d, giorno %d\n", year, dayY);
            break;
        
        case 2:
            printf("inserire l'anno\n");
            scanf("%d",&year);
            printf("inserire il giorno\n");
            scanf("%d",&dayY);
            month_day(year, dayY, &month, &day);
            printf("conversione --> anno %d, mese %d, giorno %d\n", year, month, day);
            break;
        
        default:
            printf("scelta non valida\n");
            break;
    }

    return 0;
}