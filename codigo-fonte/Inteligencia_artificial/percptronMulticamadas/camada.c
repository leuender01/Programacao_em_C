#include "camada.h"
#include "perceptron.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>


double  funcaoSeguinoide(double entrada){ return  1.0 / (1.0 + exp(-entrada)); }

struct Array calculoCamada(Camada *atual, int proxSize, double *entrada, double funcAticacao(double entrada))
{
    /*
        realiza o calculo com base em um **Array** de tamanho variavel, recebe uma entrada,
        com o tamanho igual a quantidade de perceptrons na camada, e devolve um array
        com o mesmo tamanho da camada. 
        
         struct Array entrada[n] -> calculoCamada() -> struct Array saida[n]
     */
    struct Array resultadoA;
    int size = (proxSize > 0 ) ? proxSize : 1;
    resultadoA = (struct Array){.size = size, .data = malloc(sizeof(double) * size)};
    for(int i = 0; i < size; i++)
    {
        double resultado = calculoPerceptron(atual, entrada, i, funcAticacao);
        resultadoA.data[i] = resultado;
    }
    return resultadoA;
}

double calculoPerceptron(Camada *atual, double *entrada, int position, double funcAticacao(double entrada))
{
    /*
     Calcula os os perceptron, com base na entrada,
     e aplica a funcao de ativação que e no momento e tratada como parametro.
     
     resultado = funcAticacao(entrada[n] * pesos[position] + entrada[n] * pesos[position] +  ... ).

     retorna apenas o resultado de uma entrada.
     */ 
    double soma = 0.0;
    int size = atual->size;
    for(int i = 0; i < size; i++)
    {
        Perceptron *perceptronAtual = &atual->perceptrons[i];
        soma += (perceptronAtual->size == 0)? entrada[i] : (entrada[i] * perceptronAtual->pesos[position]);
        perceptronAtual->entrada = entrada[i];
    }
    return funcAticacao(soma);
}

void mostrarArray(struct Array *entrada)
{
    /*
     Printa os dados da struct Array, recebe apenas o endereço.
    */
    for (int i = 0; i < entrada->size; i++) { printf("%lf\n", entrada->data[i]); }
}

struct Array newArray(int size)
{
    return  (struct Array){.size = size, .data = malloc(sizeof(double) * size)};
}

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
