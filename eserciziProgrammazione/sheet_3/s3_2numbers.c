#include <stdio.h>
//dati due numeri, dire se essi sono uguali o chi dei due è maggiore

int main()
{
    int n1, n2;
    printf("inserire il primo numero: ");
    scanf("%d", &n1);
    printf("inserire il secondo numero: ");
    scanf("%d", &n2);
    if (n1==n2)
        printf("i due numeri sono uguali\n");
    else if (n1>n2)
        printf("%d è maggiore di %d\n", n1, n2);
    else
        printf("%d è maggiore di %d\n", n2, n1);

return 0;
}
