#include "RedeNeural.h"
#include "camada.h"
#include "perceptron.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

RedeNeural newRedeNeural(double taxaAprendizado, double amostra,double bias, int size, int *Array)
{
    /*
     Cria uma rede neural que em sua base e um amontoado de Camadas,
     com parametros,
     taxaAprendizado = um valor de ponot flutuante para acelerar o treinamento
     amostra = um valor de ponot flutuante para acelerar o treinamento
     size = tamanho array do parametro "Array"
     Array = um array de int que vai dizer como a rede sera oganizada.
        Ex:
        [1,2,3]
        O index 0 : uma camada com apenas um perceptron e a quantidade de pesos,
            sera levada em conta o index 1
        O index 1 : uma camada com dois perceptrons e a quantidade de pesos,
            sera levada em conta o index 2
        ...
        
        E assim sucessivamente
    */
    RedeNeural redaNeural = {.taxaAprendizado = taxaAprendizado,.amostra = amostra, .size = size, .camadas= malloc(sizeof(Camada) * size), .deltaFinal = 0.0 };
    for (int i = 0 ; i < size ; i++)
    {
        int numPerceptron = Array[i];
        int tamanhoEntrada = (i + 1 < size) ? Array[i + 1] : 0;
        redaNeural.camadas[i] = newCamada(tamanhoEntrada, numPerceptron,  bias);
    }
    return redaNeural;
}
 
void mostrarRede(RedeNeural *redaNeural)
{
    printf("Taxa aprendizado %.4lf, amostra %.4lf, tamanho %d, Delta final %.4lf\n", redaNeural->taxaAprendizado, redaNeural->amostra, redaNeural->size, redaNeural->deltaFinal);
    for (int i = 0; i < redaNeural->size; i++) { printf("%d ",i + 1);mostrarCamada(&redaNeural->camadas[i]); }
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
    const int size = redeNeural->size;
    struct Array resultado;
    for (int i = 0; i < size; i++)
    {
        int proxSize = (i  < size - 1) ? redeNeural->camadas[i + 1].size : redeNeural->camadas[i].size;
        Camada camadaAtual = redeNeural->camadas[i];
        struct Array entradaAtual = (i  == 0) ? *entrada : entradaAtual;
        double *freeProx = entradaAtual.data;
        entradaAtual = calculoCamada(&camadaAtual, proxSize, entradaAtual.data, funcaoSeguinoide);
        if( i == size -1) resultado = entradaAtual;
        free(freeProx);
    }
    return  resultado;
}
double derivadaSeguinoide(double entrada){ return entrada * (1 - entrada);}

double diferenca(double entrada, double alvo) { return entrada - alvo; }
inline double deltaCamadaS(double peso, double deltaFinal, double deivadaS) { return deivadaS * peso * deltaFinal; }
void atualizarPerceptron(Perceptron *perceptron, RedeNeural *rede)
{
    const double deltaFinal = rede->deltaFinal;
    const double pesoSize = perceptron->size;
    const double momento = rede->amostra;
    const double txAprendizado = rede->taxaAprendizado;
    for ( int i = 0; i < pesoSize; i++ ) {
        double ultimaEntrada = perceptron->entrada;
        double deltaEscondida = derivadaSeguinoide(ultimaEntrada) * perceptron->pesos[i] * deltaFinal;
        perceptron->pesos[i] = (perceptron->pesos[i] * momento) + (ultimaEntrada * deltaEscondida * txAprendizado);
    }
}

void atualizarCamada(Camada *camada, RedeNeural *rede)
{
    const int sizeCamada = camada->size;
    for (int i = 0; i < sizeCamada; i++)
    {
        Perceptron *perceptronAtual = &camada->perceptrons[i];
        atualizarPerceptron(perceptronAtual, rede);
    }
}

void backpropagation(RedeNeural *redeNeural, struct Array *entrada, struct Array *alvo, double (*calculoErro)(double entrada, double alvo))
{
    if(redeNeural == NULL) return;
    struct Array operationArray = feedforward(redeNeural, entrada);
    const int sizeArray = operationArray.size;
    struct Array saida = newArray(sizeArray);

    for (int i = 0; i < sizeArray; i++)
    {
        double resultadoFeed = operationArray.data[i];
        double alvoAtual = alvo->data[i];
        saida.data[i] = calculoErro(resultadoFeed, alvoAtual);
    }
    redeNeural->deltaFinal = saida.data[0] *  derivadaSeguinoide(operationArray.data[0]);
    free(operationArray.data);
    for (int i = redeNeural->size - 2; i >= 0; i-- ) {
        Camada *camadaAtual = &redeNeural->camadas[i];
        atualizarCamada(camadaAtual, redeNeural);
    }
}
