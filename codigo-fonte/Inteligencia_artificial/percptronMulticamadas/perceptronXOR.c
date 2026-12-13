#include "perceptronMUlticamda.h"


int main(void)
{
    RedeNeural camadaEntrada, camadaOculta;
    struct saidaCamada saida,saida2;
    struct saidaCamada entrada[4] = {
        newVetorSaida(2),
        newVetorSaida(2),
        newVetorSaida(2),
        newVetorSaida(2),
    };
    entrada[0].vetorSaida[0] = 1.0;
    entrada[0].vetorSaida[1] = 0.0;
    entrada[1].vetorSaida[0] = 0.0;
    entrada[1].vetorSaida[1] = 1.0;
    entrada[2].vetorSaida[0] = 0.0;
    entrada[2].vetorSaida[1] = 0.0;
    entrada[3].vetorSaida[0] = 1.0;
    entrada[3].vetorSaida[1] = 1.0;

    double alvos[4] = {1.0, 1.0, 0.0,0.0};
    struct saidaCamada alvo = {
        .vetorSaida = (double *)&alvos,
        .size = 4
    };
    camadaEntrada = criarCamada(3, 2);
    camadaOculta = criarCamada(1, 3);
    camadaEntrada.prox = &camadaOculta;
//    mostrasRede(&camadaEntrada, -1);

    treinarCamadas(&camadaEntrada, 0.1, &alvo, entrada, 100);
//    mostrasRede(&camadaEntrada, -1);

    freeCamada(&camadaEntrada);
    freeCamada(&camadaOculta);
    return 0;
}
