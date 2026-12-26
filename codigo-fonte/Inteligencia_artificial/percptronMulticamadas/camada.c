#include "camada.h"
#include "perceptron.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double  funcaoSeguinoide(double entrada){ return  1.0 / (1.0 + exp(-entrada)); }

struct Array calculoCamada(Camada *atual, Camada *prox, double *entrada, double funcAticacao(double entrada), int final)
{
    /*
        realiza o calculo com base em um **Array** de tamanho variavel, recebe uma entrada,
        com o tamanho igual a quantidade de entradas de cada perceptron, e devolve um array
        com o mesmo tamanho da camada (um resultado por perceptron).

        struct Array entrada[numEntradas] -> calculoCamada() -> struct Array saida[atual->size]
     */
    struct Array resultadoA;
    const int sizeAtual = atual->size;
    const int sizeProx =  prox->size;
    resultadoA = newArray(sizeProx);
    for (int i = 0; i < sizeAtual; i++) {
        Perceptron *perceptronAtual = &atual->perceptrons[i];
        perceptronAtual->entrada = entrada[i];
        for (int j = 0; j < sizeProx; j++) {
            resultadoA.data[j] += entrada[i] * perceptronAtual->pesos[j];
        }
    }
    for (int i = 0; i < sizeProx; i++) {
        Perceptron *perceptronProx = &prox->perceptrons[i];
        resultadoA.data[i] += perceptronProx->bies;
        if(final == 1) {
            perceptronProx->entrada = resultadoA.data[i];
        }
    }
    return calculoFuncaoAtivacao(resultadoA, funcAticacao);
}

struct Array calculoFuncaoAtivacao(struct Array array, double funcAticacao(double entrada))
{
    /*
     aplicando a funcao de ativacao como parametro.
     resultado = funcAticacao(entrada[0] * pesos[0] + entrada[1] * pesos[1]
     + ... + entrada[n-1] * pesos[n-1]).
     retorna apenas o resultado de um perceptron.
     */
    for(int i = 0; i < array.size; i++) { array.data[i] = funcAticacao(array.data[i]); }
    return array;
}

void mostrarArray(struct Array *entrada)
{
    /*
     Printa os dados da struct Array, recebe apenas o endereço.
    */
    for (int i = 0; i < entrada->size; i++) { printf("%lf\n", entrada->data[i]); }
}

struct Array newArray(int size) { return  (struct Array){.size = size, .data = calloc(size, sizeof(double))};}

void freeCamada(Camada *camada)
{
    /*
     Libera a memoria aloca pela camada.
    */
    if(camada == NULL) return;
    for (int i = 0; i < camada->size; i++) { freePerceptron(&camada->perceptrons[i]); }
    free(camada->perceptrons);
    return;
}


Camada  newCamada(int size, int numPerceptron, double bias)
{
    /*
     Cria uma camada,
     numPerceptron = quantidade de Perceptron nessa camada
     size = a quantidade de pesos de cada perceptron

     devolve uma Camada precisa liberar os .perceptrons da memoria
    */
    Camada camada = {.size = numPerceptron,  .perceptrons = malloc(sizeof(Perceptron) * numPerceptron)};
    for(int i = 0; i < numPerceptron; i++) { camada.perceptrons[i] = newPerceptron(size, bias); }
    return camada;
}

void mostrarCamada(Camada *camada)
{
    /*
     Mostra os dados da camada unico parametro e endereço da struct Camada
     * */
    if(camada == NULL) return;
    int size = camada->size;
    for (int i = 0; i < size ; i++)   {  
        printf("______");
        if(i == (size - 1 )/ 2) printf("(Camada)");
    };
    puts(" ");
    for (int i = 0; i < size; i++) { mostrarPerceptron(&camada->perceptrons[i]); }
    puts(" ");
}
