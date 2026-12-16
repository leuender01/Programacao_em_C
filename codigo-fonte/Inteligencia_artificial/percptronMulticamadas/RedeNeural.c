#include "RedeNeural.h"
#include "camada.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

RedeNeural newRedeNeural(double taxaAprendizado, double amostra,double bias, int size, ...)
{
    RedeNeural redaNeural = {.taxaAprendizado = taxaAprendizado,.amostra = amostra, .size = size, .camadas= malloc(sizeof(Camada)), .deltaFinal = 0.0 };
    va_list args;
    va_start(args, size); 
    int atual, prox;
    for(int i = 0 ; i < size - 1; i++)
    {
        atual = va_arg(args, int);
        prox = va_arg(args, int);
        redaNeural.camadas = newCamada(atual, prox, bias);
    }
    
    va_end(args);
    return redaNeural;
}

void freeRedeNEural(RedeNeural *redeNeural)
{

}

