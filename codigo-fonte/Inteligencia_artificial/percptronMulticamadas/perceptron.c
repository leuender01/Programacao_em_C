#include "perceptron.h"
#include <stdio.h>
#include <stdlib.h>

/*
 Lida com criação e liberação de memoria da struct Perceptron 
*/

Perceptron newPerceptron(int size, double bies)
{
    /*
     Cria um perceptron,
     size = quantidade de pesos
     bies = numero de bias
    */
    if(size == 0) return (Perceptron){.bies = bies, .pesos = NULL, .size = size};
    Perceptron p =  (Perceptron){ .bies = bies, .pesos = malloc( sizeof(double) * size), .size = size, .entrada = 0.0 , .delta = 0.0};
    for (int i = 0; i < size; i++) {
        p.pesos[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }
    return p;
}

void mostrarPerceptron(Perceptron *perceptron)
{
    printf("ultima entrada = %lf \n", perceptron->entrada);
    printf("delta = %lf \n", perceptron->delta);
    printf("bias = %lf \n", perceptron->bies);
    for (int i = 0; i < perceptron->size; i++) {
        printf(" %.3lf ", perceptron->pesos[i]);
    }
    puts(" ");
    for (int i = 0; i < perceptron->size; i++) {
        printf("   |   ");
    }
    puts(" ");
    for (int i = 0; i < perceptron->size; i++) {
        printf("   V   ");
    }
    puts(" ");
    
}
void freePerceptron(Perceptron *perceptron){ free(perceptron->pesos); }
