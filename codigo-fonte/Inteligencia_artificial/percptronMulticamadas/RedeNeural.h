#ifndef REDE_NEURAL
#define REDE_NEURAL
#include "camada.h"
#include <stdarg.h>

typedef struct 
{
    int size;
    double amostra, taxaAprendizado, deltaFinal;
    Camada *camadas;
} RedeNeural;

RedeNeural newRedeNeural(double taxaAprendizado, double amostra,double bias,int size, int *Array);
void mostrarRede(RedeNeural *redaNeural);
void freeRede(RedeNeural *rede);
struct Array feedforward(RedeNeural *redeNeural, struct Array *entrada);
struct Array backpropagation(RedeNeural *redeNeural, struct Array *entrada, struct Array *alvo, double (*calculoErro)(double entrada, double alvo));
double diferenca(double entrada, double alvo);

#endif
