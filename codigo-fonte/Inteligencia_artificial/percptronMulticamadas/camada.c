#include "camada.h"
#include "perceptron.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double  funcaoSeguinoide(double entrada){ return  1.0 / (1.0 + exp(-entrada)); }

struct Array calculoCamada(Camada *atual, int proxSize, double *entrada, double funcAticacao(double entrada))
{
    struct Array resultadoA;
    int size = (proxSize > 0 ) ? proxSize : 1;
    resultadoA = (struct Array){.size = size, .data = malloc(sizeof(double) * size)};
    for(int i = 0; i < size; i++)
    {
        double resultado = calculoPerceptron(atual, entrada, i, funcAticacao);
        printf("resultado = %lf\n", resultado);
        resultadoA.data[i] = resultado;
    }
    return resultadoA;
}

double calculoPerceptron(Camada *atual, double *entrada, int position, double funcAticacao(double entrada))
{
    double soma = 0.0;
    for(int i = 0; i < atual->size; i++)
    {
        Perceptron perceptronAtual = atual->perceptrons[i];
        printf("%lf * %lf \n", entrada[i], perceptronAtual.pesos[position]);
        soma += ((entrada[i] * perceptronAtual.pesos[position]));
    }
    printf("resultado soma = %lf\n", soma);
    return funcAticacao(soma);
}

void mostrarArray(struct Array *entrada)
{
    for (int i = 0; i < entrada->size; i++) { printf("%lf\n", entrada->data[i]); }
}

void freeCamada(Camada *camada)
{
    if(camada == NULL) return;
    for (int i = 0; i < camada->size; i++) { freePerceptron(&camada->perceptrons[i]); }
    free(camada->perceptrons);
    return;
}


Camada  newCamada(int size, int numPerceptron, double bias)
{
    Camada camada = {.size = numPerceptron,  .perceptrons = malloc(sizeof(Perceptron) * numPerceptron)};
    for(int i = 0; i < numPerceptron; i++) { camada.perceptrons[i] = newPerceptron(size, bias); }
    return camada;
}

void mostrarCamada(Camada *camada)
{
    if(camada == NULL) return;
    printf("tamanho camada %d\n", (int)camada->size);
    int size = camada->size;
    for (int i = 0; i < size; i++) { mostrarPerceptron(&camada->perceptrons[i]); }
}
