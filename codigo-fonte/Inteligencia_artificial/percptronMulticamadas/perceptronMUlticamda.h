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
void mostrasRede(RedeNeural *rede, int profundidade);
RedeNeural criarCamada(int size, int num_perceptrons);
struct saidaCamada calculoCamada(RedeNeural *camada, struct saidaCamada *entrada, void func(struct saidaCamada *saida, char* chars));
void freeCamada(RedeNeural *camada);
void mostrarVetorSaida(struct saidaCamada* saida, char *chars);
void save(struct saidaCamada* saida, char *chars);
struct saidaCamada feedforward(
        struct saidaCamada *entrada,
        RedeNeural *camadaInicial,
        void (*func2)(RedeNeural *camada),
        void (*log)(struct saidaCamada *z, char *value)
);
double calculoErro(double entrada, double esperado);
struct saidaCamada  newVetorSaida(int size);
double derivadaSeguinoide(double entrada);
double deltaR(double entrada, double esperado);
void backPropagation(RedeNeural *camada, double momento, double alvo, double resultado, double *deltaSaida);
void treinarCamadas(
        RedeNeural *camada,
        double momento,
        struct saidaCamada *alvos,
        struct saidaCamada *entradas,
        int epocas
        );

#endif
