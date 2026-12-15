#ifndef  CAMADA_H
#define CAMADA_H
#include "perceptron.h"

typedef struct camada{
    Perceptron *perceptrons;
    struct camada *prox;
    double taxaAprendizado, amostra;
    int size;
} Camada;

#endif
