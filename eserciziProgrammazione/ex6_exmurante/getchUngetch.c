#include <stdio.h>
#include <ctype.h>

#define BUFSIZE 100

int buf[BUFSIZE];   /* buffer per ungetch */
int bufp = 0;       /* prossima posizione libera in buf */

int getch(void)
{
    return (bufp > 0) ? buf[--bufp] : getchar();
}

void ungetch(int c)
{
    if (bufp >= BUFSIZE)
        printf("ungetch: too many characters\n");
    else
        buf[bufp++] = c;
}