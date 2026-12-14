#include <stdio.h>

//temperatura in input in Celsius, restituire in output in Fahrenheit
int main()
{
    const float conversion=1.8;
    float cels, fahr;
    printf("inserire la temperatura (°C): ");
    scanf("%f", &cels);
    fahr=cels*conversion+32;
    printf("la temperatura %.2f°C corrisponde in Fahrenhert a %.2f°F\n", cels, fahr);
    return 0;

}
