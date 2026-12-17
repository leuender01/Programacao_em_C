#include "RedeNeural.h"
#include "camada.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

RedeNeural newRedeNeural(double taxaAprendizado, double amostra,double bias, int size, int *Array)
{
    RedeNeural redaNeural = {.taxaAprendizado = taxaAprendizado,.amostra = amostra, .size = size, .camadas= malloc(sizeof(Camada) * size), .deltaFinal = 0.0 };
    for (int i = 0 ; i < size ; i++)
    {
        int numPerceptron = Array[i];
        int tamanhoEntrada = (i + 1 < size) ? Array[i + 1] : Array[i];
        redaNeural.camadas[i] = newCamada(tamanhoEntrada, numPerceptron,  bias);
    }
    return redaNeural;
}
 
void mostrarRede(RedeNeural *redaNeural)
{
    printf("Taxa aprendizado %.4lf, amostra %.4lf, tamanho %d, Delta final %.4lf\n", redaNeural->taxaAprendizado, redaNeural->amostra, redaNeural->size, redaNeural->deltaFinal);
    for (int i = 0; i < redaNeural->size; i++) { mostrarCamada(&redaNeural->camadas[i]); }
}

void freeRede(RedeNeural *rede)
{
    if(rede == NULL) return;
    for(int i = 0; i < rede->size; i++) { freeCamada(&rede->camadas[i]); }
    free(rede->camadas);
}

struct Array feedforward(RedeNeural *redeNeural, struct Array *entrada)
{
    if(redeNeural == NULL) return (struct Array){0};
    int size = redeNeural->size;
    struct Array resultado;
    for (int i = 0; i < size; i++)
    {
        int proxSize = (i  < size - 1) ? redeNeural->camadas[i + 1].size : 1;
        Camada camadaAtual = redeNeural->camadas[i];
        struct Array entradaAtual = (i  == 0) ? *entrada : entradaAtual;
        double *freeProx = entradaAtual.data;
        entradaAtual = calculoCamada(&camadaAtual, proxSize, entradaAtual.data, funcaoSeguinoide);
        if( i == size -1) resultado = entradaAtual;
        free(freeProx);
    }
    return  resultado;
}
