#ifndef  CAMADA_H
#define CAMADA_H
#include "perceptron.h"

/*
    struct para lidar com Perceptron 
    .size = quantidade de perceptrons
    .perceptrons = a onde sera armazena de maneira continua um Array
*/
typedef struct camada{
    int size;
    Perceptron *perceptrons;
} Camada;


/*
    struct para lidar com a saida das funçẽos de maneira dinamica 
    .size = quantidade de elementos
    .data = a onde esta armazenado os dados 
*/
struct Array
{
    int size;
    double *data;
};

struct Array calculoCamada(Camada *atual, int numEntradas, double *entrada, double funcAticacao(double entrada));
double calculoPerceptron(Perceptron *perceptron, double *entrada, int numEntradas, double funcAticacao(double entrada));
double  funcaoSeguinoide(double entrada);
void mostrarArray(struct Array *entrada);
void freeCamada(Camada *camada);
Camada  newCamada(int size, int numPerceptron, double bias);
void mostrarCamada(Camada *camada);
struct Array newArray(int size);

#endif
