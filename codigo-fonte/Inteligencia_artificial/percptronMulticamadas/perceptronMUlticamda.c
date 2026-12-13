#include "perceptronMUlticamda.h"
#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mostrasRede(RedeNeural *rede, int profundidade)
{
    RedeNeural *atual = rede;
    int i = 0;
    while (atual != NULL) {
        if(i == profundidade) break;
        printf("Percptrons\n");
        for (int i = 0; i < atual->size; i++) {
            mostrarPesos(&atual->perceptrons[i]);
        }
        i++;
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


struct saidaCamada calculoCamada(RedeNeural *camada, struct saidaCamada *entrada, void func(struct saidaCamada *saida, char *chars))
{
    if(entrada->size != camada->size) { return (struct saidaCamada){ .vetorSaida=NULL, .size = 0 }; }
    char menssagem[60];
    int size = camada->perceptrons[0].size;
    double *saida = calloc(size, sizeof(double));
    for(int passoCamada = 0 ; passoCamada < camada->size; passoCamada++)
    {
        Perceptron perceptronAtual = camada->perceptrons[passoCamada];
        for(int passoPeso = 0; passoPeso < size; passoPeso++)
        {
            saida[passoPeso] += entrada->vetorSaida[passoCamada] * perceptronAtual.pesos[passoPeso]; 
            sprintf(menssagem,"[%d] => %.2lf * %.2lf = %.2lf\n", passoCamada + 1, entrada->vetorSaida[passoCamada], perceptronAtual.pesos[passoPeso], saida[passoPeso]);
            if(func != NULL)
            {
                func(NULL, menssagem);
            }
        }

    }
    for (int i  = 0; i < size; i++) {
        funcaSeguinoide((void *)&saida[i], &saida[i]);
    
    }
    struct saidaCamada saidas = {.size = size, .vetorSaida = saida};
    if(func != NULL){
        func(&saidas, NULL);
    }
    return  saidas;
}

void mostrarVetorSaida(struct saidaCamada* saida, char *chars)
{
    if(saida != NULL){
        for(int i = 0; i < saida->size; i++)
        {
            printf("%.2f\n", saida->vetorSaida[i]);
        }
    }
    if (chars != NULL) {
        printf("%s\n",chars);
    }
}

void save(struct saidaCamada *saida, char *chars)
{
    FILE *fd = fopen("perceptron.log","a");
    if(saida != NULL){ 
        int size = saida->size;
        for (int i = 0; i < size; i++) {
            char message[50] = {0};
            sprintf((char *)message, "Resultado = %.2f\n", saida->vetorSaida[i] );
            fwrite(message, strlen(message), 1, fd);
        }
    }
    if(chars != NULL){ fwrite(chars, strlen(chars), 1, fd); }
    fclose(fd);
}

struct saidaCamada feedforward(
        struct saidaCamada *entrada,
        RedeNeural *camadaInicial,
        void (*func2)(RedeNeural *camada),
        void (*log)(struct saidaCamada *z, char *value)
        )
{
    struct saidaCamada resultado = {.vetorSaida = NULL, .size = 0};
    RedeNeural *camadaAtual = camadaInicial;
    resultado = *entrada;
    double *freeVetor = NULL;
    double *entradaOriginal = resultado.vetorSaida;
    if(func2 != NULL) { func2(camadaInicial); }

    while (camadaAtual != NULL) {
        freeVetor = resultado.vetorSaida;
        resultado = calculoCamada(camadaAtual, &resultado, log);
        if(freeVetor != NULL && freeVetor != entradaOriginal) free(freeVetor);
        camadaAtual = camadaAtual->prox;
    }
    return resultado;
}

struct saidaCamada  newVetorSaida(int size)
{
    return (struct saidaCamada ) {
        .size = size,
        .vetorSaida = malloc( sizeof(double) * size)
    };

}

double calculoErro(double entrada, double esperado)
{
    return esperado - entrada;
}

double derivadaSeguinoide(double entrada) { return entrada * (1 - entrada); }

double deltaR(double entrada, double esperado){
    double erro = calculoErro( entrada, esperado );
    double dSeguinoide = derivadaSeguinoide( entrada );
//    printf("%.3lf * %.3lf = %.3lf", erro, dSeguinoide, erro * dSeguinoide);
    return  erro * dSeguinoide;
}

void backPropagation(RedeNeural *camada, double momento, double alvos, double resultado, double* deltaSaida)
{
    if(camada == NULL) return;
    if(camada->prox == NULL)
    {
        double erro = alvos - resultado;
        printf("Erro: %.3lf - %.3lf = %.3lf\n", alvos, resultado, erro);
        double derivadaSegui = derivadaSeguinoide(resultado);
        *deltaSaida = erro * derivadaSegui;
    }
    backPropagation(camada->prox, momento, alvos, resultado, deltaSaida);
    for(int i = 0; i < camada->size; i++)
    {
        Perceptron *perceptron = &camada->perceptrons[i];
        for(int j = 0; j < perceptron->size; j++)
        {
            double derivadaSegui = derivadaSeguinoide(resultado);
            double deltaEscondida = derivadaSegui * perceptron->pesos[j] * *deltaSaida;
//            printf("Seguinoide Derivada = %0.3lf, Delta Escondida = %0.3lf, Delta Saida = %.3lf\n",
//                       derivadaSegui, deltaEscondida, *deltaSaida);
//            puts("Antes dos calculos");
//            mostrarPesos(perceptron);
            double newPeso = (perceptron->pesos[j] * momento) + (resultado * deltaEscondida * perceptron->taxa_aprendizado);
            printf("(%lf - %lf) + (%lf * %lf * %lf) = %lf\n", perceptron->pesos[j], momento, resultado, deltaEscondida, perceptron->taxa_aprendizado, newPeso);
            perceptron->pesos[j] = newPeso;
//            puts("Depois dos calculos");
//            mostrarPesos(perceptron);
        }
    }
    return;
}

void treinarCamadas(
        RedeNeural *camada,
        double momento,
        struct saidaCamada *alvos,
        struct saidaCamada *entradas,
        int epocas
        )
{
    struct saidaCamada saida;
    for (int epoca = 0 ; epoca < epocas ; epoca++) {
        double media = 0;
    
        for (int i = 0; i < alvos->size; i++) {
            char message[30];
            double deltaSaida = 0.0;
            puts("\033[20;1m ENTRADAS \033[0m");
            printf("%d\n", entradas[0].size);
            mostrarVetorSaida(&entradas[i],NULL);
            saida = feedforward(&entradas[i], camada, NULL, NULL);
            printf("resultado feedforward = %.3lf\n", saida.vetorSaida[0]);
            backPropagation(camada, momento, alvos->vetorSaida[i] , saida.vetorSaida[i], &deltaSaida);
            free(saida.vetorSaida);
            media += calculoErro(saida.vetorSaida[0], alvos->vetorSaida[i]);
        }
        media = media/ 4;
        printf("epoca [%d] = Meida erro = %lf\n", epoca, media);
    }

}
