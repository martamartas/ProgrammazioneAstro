#include <stdio.h>
#include <string.h>
#define MAXL 100
//eliminare alcuni caratteri da una stringa data


void deleteChar(char s1[], char s2[], int i);

int main()
{
    char string1[MAXL]="bisogna eliminare qualche carattere da qui";
    char string2[MAXL]="aei";
    printf("la vecchia stringa era:\n");
    printf("%s\n\n", string1);
    deleteChar(string1,string2, 0);
    printf("la nuova stringa é:\n");
    printf("%s\n", string1);
    printf("sono stati eliminati i seguenti caratteri: %s\n", string2);


}


void deleteChar(char s1[], char s2[], int i){
    int j, k;
    for(j=k=0; s1[j]!='\0'; j++)
        {
            if(s1[j]!=s2[i])
            {
                s1[k++]=s1[j];
            }
        }
    s1[k]='\0';
    i++;
    if(s2[i]!='\0'){
        deleteChar(s1, s2, i);
    }
}
    





