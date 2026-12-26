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
    RedeNeural redaNeural = (RedeNeural){.taxaAprendizado = taxaAprendizado,.amostra = amostra, .size = size, .camadas= malloc(sizeof(Camada) * size)};
    for (int i = 0 ; i < size ; i++)
    {
        int numPerceptron = Array[i];
        int tamanhoEntrada = (i + 1 == size) ? 0 : Array[i + 1] ;
        redaNeural.camadas[i] = newCamada(tamanhoEntrada, numPerceptron,  bias);
    }
    return redaNeural;
}
 
void mostrarRede(RedeNeural *redaNeural)
{
    printf("Taxa aprendizado %.4lf, amostra %.4lf, tamanho %d", redaNeural->taxaAprendizado, redaNeural->amostra, redaNeural->size);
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
    struct Array entradaAtual = *entrada;
    struct Array resultado = {0};

    for (int i = 0; i < size; i++)
    {
        int numEntradas = (i == 0) ? entrada->size : redeNeural->camadas[i - 1].size;
            Camada camadaAtual = redeNeural->camadas[i];
        struct Array saida = calculoCamada(&camadaAtual, numEntradas, entradaAtual.data, funcaoSeguinoide);

        if (i > 0) {
            free(entradaAtual.data);
        }

        if (i == size - 1) {
            resultado = saida;
        } else {
            entradaAtual = saida;
        }
    }
    return  resultado;
}
double derivadaSeguinoide(double entrada){ return entrada * (1 - entrada);}

double diferenca(double entrada, double alvo) { return entrada - alvo; }
inline double deltaCamadaS(double peso, double deltaFinal, double deivadaS) { return deivadaS * peso * deltaFinal; }
void atualizarPerceptron(Perceptron *perceptron, Camada  *prox)
{

}

void backpropagation(RedeNeural *redeNeural, struct Array *entrada, struct Array *alvo, double (*calculoErro)(double entrada, double alvo))
{
    if(redeNeural == NULL) return;
    struct Array operationArray = feedforward(redeNeural, entrada);
    const int sizeArray = operationArray.size;

}
