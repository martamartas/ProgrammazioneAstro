#include <stdio.h>
#include <math.h>

//mostrare in output le radici di un'equazione quadratica
int main()
{
    float coeffA, coeffB, coeffC;
    float root1=0, root2=0;
    float delta=0;
    printf("inserire i coefficienti di un'equazione quadratica ax^2+bx+c=0\n"); 
    printf("coefficiente \"a\": \n");
    scanf("%f", &coeffA);
    printf("coefficiente \"b\": \n");
    scanf("%f", &coeffB);
    printf("coefficiente \"c\": \n");
    scanf("%f", &coeffC);
    if (coeffA == 0){                         /* equazione lineare: bx + c = 0 */
        if (coeffB != 0){
            root1 = -coeffC / coeffB;
            printf("l'equazione e' lineare, la soluzione e' x=%.2f\n", root1);
        } else {
            printf("equazione degenere: nessuna incognita\n");
        }
    }else{
        delta = coeffB * coeffB - 4 * coeffA * coeffC;
        if (delta < 0){
            printf("non esistono soluzioni reali all'equazione inserita\n");
        } else if (delta == 0) {
            root1 = -coeffB / (2 * coeffA);
            printf("le due radici sono entrambe pari a %.2f\n", root1);
        } else {
            root1 = (-coeffB + sqrt(delta)) / (2 * coeffA);
            root2 = (-coeffB - sqrt(delta)) / (2 * coeffA);
            printf("le due radici dell'equazione sono x1=%.2f e x2=%.2f\n", root1, root2);
        }
    }

    return 0;      

}