#include "perceptron.h"
#include <stdio.h>
#include <stdlib.h>
typedef struct  redeNeural
{
    int size;
    struct redeNeural *prox;
    Perceptron *perceptrons;
} RedeNeural;

struct saidaCamada {
    int size;
    double *vetorSaida;
};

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

struct saidaCamada calculoCamada(RedeNeural *camada, double *entrada, void func(struct saidaCamada *saida))
{
    int size = camada->perceptrons[0].size;
    double *saida = malloc( sizeof(double) * size);
    for(int j = 0; j < camada->size; j++){
        Perceptron *perceptron = &camada->perceptrons[j];
        for (int i = 0; i < size; i++)
        {
            saida[i] += entrada[j] * perceptron->pesos[i];
        }
    }
    for(int i = 0; i < size; i++)
    {
        funcaSeguinoide(&saida[i], &saida[i]);
    }
    struct saidaCamada saidas = (struct saidaCamada){ .size = size, .vetorSaida = saida};
    if(func != NULL)
    {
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


int main(void)
{
    RedeNeural camadaEntrada, camadaOculta;
    struct saidaCamada saida;
    struct saidaCamada saida2;

    camadaEntrada = criarCamada(3, 2);
    camadaOculta = criarCamada(3, 3);
    double **entradas = malloc(sizeof(double *));
    entradas[0] = (double[]){1.0, 0.0};

    saida =  calculoCamada(&camadaEntrada, *entradas, mostrarVetorSaida);
    mostrasRede(&camadaEntrada);

    saida2 =  calculoCamada(&camadaOculta, saida.vetorSaida, mostrarVetorSaida);
    mostrasRede(&camadaOculta);

    printf("%lf\n", calculoFinal(&saida2));
    /*
    camadaOculta = criarCamada(1, 3);
    camadaSaida = criarCamada(1, 1);
    camadaEntrada.prox = &camadaOculta;
    camadaOculta.prox = &camadaSaida;
    mostrasRede(&camadaEntrada);
    Perceptron p1 = criarNeuronio(2);
    double **entradas = malloc(sizeof(double *) * 4);
    entradas[0] = (double[]){0.0, 0.0};
    entradas[1] = (double[]){0.0, 1.0};
    entradas[2] = (double[]){1.0, 0.0};
    entradas[3] = (double[]){1.0, 1.0};
    
    double resultado = 0.0;
    prever(&p1, entradas[0], funcaSeguinoide, &resultado);
    printf("resultado funcao seguinoide: %f\n", resultado );
    
    free(p1.pesos);
    freeCamada(&camadaOculta);
    freeCamada(&camadaSaida);

    */
    freeCamada(&camadaEntrada);
    free(saida.vetorSaida);
    free(saida2.vetorSaida);

    return 0;
}
