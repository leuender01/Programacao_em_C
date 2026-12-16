#include "perceptron.h"
#include <stdio.h>
#include <stdlib.h>

Perceptron newPerceptron(int size, double bies){

    Perceptron p =  (Perceptron){ .bies = bies, .pesos = malloc( sizeof(double) * size), .size = size };
    for (int i = 0; i < size; i++) {
        p.pesos[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }
    return p;
}

void mostrarPerceptron(Perceptron *perceptron)
{
    for (int i = 0; i < perceptron->size; i++) {
        printf("Pesos[%d] = %.3lf\n",i, perceptron->pesos[i]);
    }
    printf("tamanho perceptron %d, bies %.4lf\n",perceptron->size, perceptron->bies);
}
void freePerceptron(Perceptron *perceptron)
{
    free(perceptron->pesos);
}
