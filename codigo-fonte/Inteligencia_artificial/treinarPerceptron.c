#include <stdio.h>
#include "perceptron.h"

const char perceptron[] = "perptron.vd";
const double entradasPortasAND[][NUM_MAXIMO] ={
{0.0, 0.0},
{0.0, 1.0},
{1.0,0.0},
{1.0, 1.0}
};

void save(Perceptron *p, int size)
{
    FILE *fd = fopen(perceptron, "w");
    fwrite(p, size, 1, fd);
    fclose(fd);
}
Perceptron readP(int size)
{
    Perceptron p = {
        .bies = 0.0,
        .pesos = {0.0, 0.0},
        .taxa_aprendizado = 0.01
    };
    FILE *fd = fopen(perceptron, "r");
    fread(&p, size, 1, fd);
    fclose(fd);
    return  p;
}

int main()
{
    FILE *fd = fopen(perceptron, "r");
    Perceptron p = {
        .bies = 0.0,
        .pesos = {0.0, 0.0},
        .taxa_aprendizado = 0.01
    };
    int perceptronSize = sizeof(p); 
    if(fd == NULL)
    {
        puts("Criando modelo");
        if(fd == NULL) return  -1;
        const int alvos[] = {0, 0, 0, 1};
        treinar(&p, entradasPortasAND, alvos, 4, 50);
        save(&p, perceptronSize);
    }else {
        puts("lendo modelo");
        fread(&p, perceptronSize, 1, fd);
        p =  readP(perceptronSize);
        save(&p, perceptronSize);
    }
    fclose(fd);
    printf("Parametos: bies = %f, peso1 = %f, peso2 = %f, taxa_aprendizado = %f\n", p.bies, p.pesos[0], p.pesos[1], p.taxa_aprendizado);
    return 0;
}
