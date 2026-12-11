#include "perceptronMUlticamda.h"
#include <stdio.h>
#include <stdlib.h>

void mostrasRede(RedeNeural *rede)
{
    RedeNeural *atual = rede;
    while (atual != NULL) {
        printf("Percptrons\n");
        for (int i = 0; i < atual->size; i++) {
            mostrarPesos(&atual->perceptrons[i]);
        }
        atual = atual->prox;
    }

}

RedeNeural criarCamada(int size, int num_perceptrons)
{
    RedeNeural camada;
    camada.size = num_perceptrons;
    camada.prox = NULL;
    camada.perceptrons = (Perceptron *)malloc(sizeof(Perceptron) * num_perceptrons);
    for (int i = 0; i < num_perceptrons; i++) {
        camada.perceptrons[i] = criarNeuronio(size);
    }
    return camada;
}
 void freeCamada(RedeNeural *camada)
{
    for (int i = 0; i < camada->size; i++) {
        free(camada->perceptrons[i].pesos);
    }
    free(camada->perceptrons);
}

struct saidaCamada calculoCamada(RedeNeural *camada, struct saidaCamada *entrada, void func(struct saidaCamada *saida))
{
    if(entrada->size != camada->size)
    {
        return (struct saidaCamada){
            .vetorSaida=NULL,
            .size = 0
        };

    }
    int size = camada->perceptrons[0].size;
    double *saida = calloc(size, sizeof(double));
    for(int passoCamada = 0 ; passoCamada < camada->size; passoCamada++)
    {
        Perceptron perceptronAtual = camada->perceptrons[passoCamada];
        for(int passoPeso = 0; passoPeso < size; passoPeso++)
        {
            printf("[%d] => ", passoCamada + 1);
            mostrarPesos(&perceptronAtual);
            saida[passoPeso] += entrada->vetorSaida[passoCamada] * perceptronAtual.pesos[passoPeso]; 
            printf("%lf * %lf = %lf\n", entrada->vetorSaida[passoCamada], perceptronAtual.pesos[passoPeso], saida[passoPeso]);
        }

    }
    for (int i  = 0; i < size; i++) {
        funcaSeguinoide((void *)&saida[i], &saida[i]);
    
    }
    struct saidaCamada saidas = {.size = size, .vetorSaida = saida};
    if(func != NULL){
        func(&saidas);
    }

    return  saidas;
}

void mostrarVetorSaida(struct saidaCamada* saida)
{
    for(int i = 0; i < saida->size; i++)
    {
        printf("%lf\n", saida->vetorSaida[i]);
    }
}


double calculoFinal(struct saidaCamada *entrada)
{
    double *resultado = entrada->vetorSaida;
    double saida = 0.0;
    for(int i = 0;  i < entrada->size ; i++)
    {
        saida += resultado[i];
    }
    funcaSeguinoide( &saida , &saida);
    return saida;
}

