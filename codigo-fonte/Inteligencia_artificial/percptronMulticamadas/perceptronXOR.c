#include "perceptronMUlticamda.h"
#include <stdio.h>
#include <stdlib.h>


int main(void)
{
    RedeNeural camadaEntrada, camadaOculta;
    struct saidaCamada saida,saida2, entrada;
    double entradas[] = {
        0.0, 1.0
    };
    entrada = (struct saidaCamada){
        .size = 2,
        .vetorSaida = (double *)&entradas
    };

    camadaEntrada = criarCamada(3, 2);
    mostrasRede(&camadaEntrada);
    saida = calculoCamada(&camadaEntrada, &entrada , mostrarVetorSaida);

    camadaOculta = criarCamada(1, 3);
    mostrasRede(&camadaOculta);
    saida2 = calculoCamada(&camadaOculta, &saida, mostrarVetorSaida);



    freeCamada(&camadaEntrada);
    free(saida.vetorSaida);
    free(saida2.vetorSaida);

    return 0;
}
