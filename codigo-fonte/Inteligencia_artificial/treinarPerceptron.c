#include <stdio.h>
#include "perceptron.h"

int main()
{
    const char perceptron[] = "perptron.vd";
    const double entradasPortasAND[][NUM_MAXIMO] ={
    {0.0, 0.0},
    {0.0, 1.0},
    {1.0,0.0},
    {1.0, 1.0}
    };
    return 0;
}

void save(Perceptron *p, int size)
{
    FILE *fd = fopen("perptron.vd", "w");
    fwrite(p, size, 1, fd);
    fclose(fd);
}
Perceptron readP(int size)
{
    Perceptron p = {
        .bies = 0.0,
        .pesos = NULL,
        .taxa_aprendizado = 0.01
    };
    FILE *fd = fopen("perptron.vd", "r");
    fread(&p, size, 1, fd);
    fclose(fd);
    return  p;
}
