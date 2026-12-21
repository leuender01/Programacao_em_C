#include "RedeNeural.h"
#include "camada.h"
#include <stdlib.h>

int main(void)
{
    int Array[4]  = {2,3, 3, 2 };
    double *entradas = malloc(sizeof(double) * 2);
    entradas[0] = 1.0;
    entradas[1] = 0.0;
    struct Array entrada = {
        .size = 2,
        .data = entradas
    };
    RedeNeural p = newRedeNeural(0.0, 0.0, 0,4,  Array);
    mostrarRede(&p);
    struct Array resultado = feedforward(&p, &entrada);
    mostrarArray(&resultado);
    free(resultado.data);
    freeRede(&p);
    return 0;
}
