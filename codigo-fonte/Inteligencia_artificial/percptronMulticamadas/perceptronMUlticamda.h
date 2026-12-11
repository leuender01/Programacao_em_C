#ifndef PERCEPTRON_MULTICAMDA
#define PERCEPTRON_MULTICAMDA
#include "../perceptron.h"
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
void mostrasRede(RedeNeural *rede);
RedeNeural criarCamada(int size, int num_perceptrons);
struct saidaCamada calculoCamada(RedeNeural *camada, struct saidaCamada *entrada, void func(struct saidaCamada *saida));
void freeCamada(RedeNeural *camada);
void mostrarVetorSaida(struct saidaCamada* saida);
double calculoFinal(struct saidaCamada *entrada);

#endif
