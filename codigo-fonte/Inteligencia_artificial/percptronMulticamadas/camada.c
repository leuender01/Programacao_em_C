#include "camada.h"
#include "perceptron.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double  funcaoSeguinoide(double entrada){ return  1.0 / (1.0 + exp(-entrada)); }

struct Array calculoCamada(Camada *atual, int proxSize, double *entrada, double funcAticacao(double entrada))
{
    struct Array resultadoA;
    resultadoA = (struct Array){.size = proxSize, .data = malloc(sizeof(double) * proxSize)};
    for(int i = 0; i < proxSize; i++)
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
    for (int i = 0; i < entrada->size; i++) {
        printf("%lf\n", entrada->data[i]);
    }
}

void freeCamada(Camada *camada)
{
    if(camada == NULL) return;
    freeCamada(camada->prox);
    for (int i = 0; i < camada->size; i++) {
        freePerceptron(&camada->perceptrons[i]);
    }
    free(camada->perceptrons);
    return;
}


Camada  newCamada(int size, int numPerceptron, double bias)
{
    Camada camada = {.size = numPerceptron, .prox = NULL,  .perceptrons = malloc(sizeof(Perceptron) * numPerceptron)};
    for(int i = 0; i < numPerceptron; i++)
    {
        camada.perceptrons[i] = newPerceptron(size, bias);
    }
    return camada;
}
