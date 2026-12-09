#include "perceptron.h"
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    Perceptron p1 = criarNeuronio(2);
    double **entradas = malloc(sizeof(double *) * 4);
    entradas[0] = (double[]){0.0, 0.0};
    entradas[1] = (double[]){0.0, 1.0};
    entradas[2] = (double[]){1.0, 0.0};
    entradas[3] = (double[]){1.0, 1.0};
    
    double resultado = 0.0;
    prever(&p1, entradas[0], funcaSeguinoide, &resultado);
    printf("resultado funcao seguinoide: %f\n", resultado );
    
    free(p1.pesos);


    return 0;
}
