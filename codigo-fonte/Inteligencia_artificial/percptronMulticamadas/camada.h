#ifndef  CAMADA_H
#define CAMADA_H
#include "perceptron.h"

typedef struct camada{
    int size;
    Perceptron *perceptrons;
} Camada;

struct Array
{
    int size;
    double *data;
};

struct Array calculoCamada(Camada *atual, int proxSize, double *entrada, double funcAticacao(double entrada));
double calculoPerceptron(Camada *atual,double *entrada, int position,  double funcAticacao(double entrada));
double  funcaoSeguinoide(double entrada);
void mostrarArray(struct Array *entrada);
void freeCamada(Camada *camada);
Camada  newCamada(int size, int numPerceptron, double bias);
void mostrarCamada(Camada *camada);

#endif
