#include <stdio.h>
#include "perceptron.h"

int main(void){
    FILE * fd = fopen(PERECEPTRON_NAME, "r");
    Perceptron p;
    if(fd == NULL){
        puts("Arquivo não encontrado");
        p = (Perceptron){
            .bies = 0.0,
            .pesos = {0.0, 0.0},
            .taxa_aprendizado = 0.01
        };
    }else {
        puts("arquivo encontrado");
        fread(&p, sizeof(Perceptron), 1, fd);
        fclose(fd);
    }
    
    const int alvos[4] = {0,0,0,1};
    printf("Parametos antes treinar bies = %f, peso1 = %f, peso2 = %f, taxa_aprendizado = %f\n", p.bies, p.pesos[0], p.pesos[1], p.taxa_aprendizado);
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

