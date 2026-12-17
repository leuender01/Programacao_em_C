#include "RedeNeural.h"
#include "camada.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

RedeNeural newRedeNeural(double taxaAprendizado, double amostra,double bias, int size, int *Array)
{
    RedeNeural redaNeural = {.taxaAprendizado = taxaAprendizado,.amostra = amostra, .size = size, .camadas= malloc(sizeof(Camada) * size), .deltaFinal = 0.0 };
    for (int i = 0 ; i < size - 1 ; i++)
    {
        redaNeural.camadas[i] = newCamada(Array[i + 1], Array[i],  bias);
    }
    return redaNeural;
}
 
void mostrarRede(RedeNeural *redaNeural)
{
    printf("Taxa aprendizado %lf, amostra %lf, tamanho %d, Delta final %lf\n", redaNeural->taxaAprendizado, redaNeural->amostra, redaNeural->size, redaNeural->deltaFinal);
    for (int i = 0; i < redaNeural->size; i++) {
        mostrarCamada(&redaNeural->camadas[i]);
    }

}
