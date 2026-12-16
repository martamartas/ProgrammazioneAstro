#include <stdio.h>
#include <ctype.h>

/*Write a program that converts all letters in a file to upper case. Characters other than letters
shouldn't be changed.
The program should obtain the file name from the command line and write its output to stdout.
You may want to profit from the function toupper() included in the library <ctype.h>*/


int main(int argc, char *argv[])
{
    int mioCarattere, newCarattere;

    //controllo sul file da command line
    if(argc<2){
        printf("errore, nessun file indicato, non è possibile procedere.\n");
        return 1;
    }

    FILE *f=fopen(argv[1], "r");

    if (f == NULL) {
        printf("errore con l'apertura dei file.\n");
        return 1;
    }

    //ciclo per convertire in upper case usando toupper
    while((mioCarattere=fgetc(f))!=EOF){
        newCarattere=toupper(mioCarattere); 
        fputc(newCarattere, stdout); 
    }
   
    fclose(f);

    return 0;
}