#include "RedeNeural.h"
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
    printf("Taxa aprendizado %.4lf, amostra %.4lf, tamanho %d\n", redaNeural->taxaAprendizado, redaNeural->amostra, redaNeural->size);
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
    for (int i = 0; i < size - 1  ; i++)
    {
        Camada *prox =  &redeNeural->camadas[i + 1];
        Camada *camadaAtual = &redeNeural->camadas[i];
        struct Array saida = calculoCamada(camadaAtual, prox, entradaAtual.data, funcaoSeguinoide, ( i + 1 == size )? 0 : 1);
        if (i > 0) { free(entradaAtual.data); }
        if (i == size - 2) resultado = saida;
        else entradaAtual = saida; 
    }
    return  resultado;
}
double derivadaSeguinoide(double entrada){ return entrada * (1 - entrada);}

double diferenca(double entrada, double alvo) { return entrada - alvo; }
void atualizarDelta(Camada *atual, Camada  *prox)
{
    const int sizeProx = prox->size;
    const int sizeAtual = atual->size;
    for (int i = 0; i < sizeAtual; i++) {
        Perceptron *perceptronAtual = &atual->perceptrons[i];
        double soma = 0.0;
        for (int j = 0; j < sizeProx; j++) {
            Perceptron *perceptronProx = &prox->perceptrons[j];
            soma +=  perceptronAtual->pesos[j] * perceptronProx->delta ;
        }
        perceptronAtual->delta = derivadaSeguinoide(perceptronAtual->entrada) * soma;
    }
}

void atualizarRede(Camada *atual, Camada *prox, double taxa)
{
    const int atualSize = atual->size;
    const int proxSize = prox->size;
    for (int i = 0; i < atualSize; i++)
    {
        Perceptron *perceptronAtual = &atual->perceptrons[i];
        int sizePesos = perceptronAtual->size;
        for (int j = 0; j < sizePesos; j++)
        {
            Perceptron *perceptronProx = &prox->perceptrons[j];
            perceptronAtual->pesos[j] += taxa * perceptronProx->delta * perceptronAtual->entrada; 
        }
    }

    for (int i = 0; i < proxSize; i++)
    {
        Perceptron *perceptronProx = &prox->perceptrons[i];
        perceptronProx->bies += taxa * perceptronProx->delta;
    }
}

void backpropagation(RedeNeural *redeNeural, struct Array *entrada, struct Array *alvo, double (*calculoErro)(double entrada, double alvo))
{
    if(redeNeural == NULL) return;
    const int sizeRede =  redeNeural->size;
    for (int i = sizeRede - 1; i >= 1 ; i--)
    {
        Camada *camadaAtual = &redeNeural->camadas[i];
        Camada *camadaAnterior =  &redeNeural->camadas[i - 1];
        if(i == sizeRede - 1)
        {
            for (int j = 0; j < alvo->size; j++)
            {
                Perceptron *perceptronAtual = &camadaAtual->perceptrons[j];
                double posSeguinoide = funcaoSeguinoide(perceptronAtual->entrada);
                perceptronAtual->delta = calculoErro( alvo->data[j], posSeguinoide) * derivadaSeguinoide(posSeguinoide);
            }
        }
        atualizarDelta(camadaAnterior, camadaAtual);
        atualizarRede(camadaAnterior, camadaAtual, redeNeural->taxaAprendizado);
    }
}

void treinar(RedeNeural *rede, const struct Array entradas[], const struct Array *alvo, const int size, const int epoca) {
    for (int i = 0; i < epoca; i++) {
//        printf("--------Epoca[%d]------\n", i);
        int acertos = 0;
        for (int j = 0; j < size; j++) {
            struct Array entrada = entradas[j];
            struct Array alvoAtual = alvo[j];
            struct Array saida = feedforward(rede, &entrada);
            backpropagation(rede, &entrada, &alvoAtual, diferenca);
//            printf("RESULTADO [%d] EXPECT { %lf } : ", j, alvoAtual.data[0]);
//            mostrarArray(&saida);
            for (int h = 0; h < saida.size; h++)
            {
                acertos += (saida.data[h] > 0.9 || saida.data[h] < 0.1) ? 1 : -1;
            }
            free(saida.data);
        }
        if(acertos == size) return;
    }
}
