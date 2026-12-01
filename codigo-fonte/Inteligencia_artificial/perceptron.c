#include <stdio.h>
#include "perceptron.h"

int main(void){
    Perceptron p = {
        .bies = 0.0,
        .pesos = {0.0, 0.0},
        .taxa_aprendizado = 0.01
    };
    const double entradas[4][NUM_MAXIMO] = {
        {0.0, 0.0},
        {0.0, 1.0},
        {1.0,0.0},
        {1.0, 1.0}
    };
    const int alvos[4] = {0,0,0,1};
    printf("Parametos antes treinar bies = %f, peso1 = %f, peso2 = %f, taxa_aprendizado = %f\n", p.bies, p.pesos[0], p.pesos[1], p.taxa_aprendizado);
    treinar(&p, entradas, alvos, 4, 50);
    printf("Parametos depois treinar bies = %f, peso1 = %f peso2 = %f, taxa_aprendizado = %f\n", p.bies, p.pesos[0], p.pesos[1], p.taxa_aprendizado);
    const double entradaTeste[][NUM_MAXIMO] = {
        {1.0, 0.0},
        {0.0, 0.0},
        {0.0,1.0},
        {1.0,1.0},
    };
    for (int i = 0; i < 4; i++) {
        printf("resultado %d entradas %d AND  %d\n", 
                prever(&p, entradaTeste[i]),
                (int)entradaTeste[i][0],
                (int)entradaTeste[i][1]
                );
    }
    
    return 0;
}

