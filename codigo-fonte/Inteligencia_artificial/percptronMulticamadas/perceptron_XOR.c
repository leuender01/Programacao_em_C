#include "perceptron.h"
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Perceptron perceptron = newPerceptron(2, 0);
    printf("%ld\n", sizeof(perceptron));
    mostrarPerceptron(&perceptron);
    free(perceptron.pesos);
    return 0;
}

