#include "RedeNeural.h"
#include "camada.h"
#include <stdlib.h>

int main(void)
{
    int Array[3]  = {2,3, 1 };
    double *entradas = malloc(sizeof(double) * 2);

    entradas[0] = 1.0;
    entradas[1] = 0.0;
    struct Array entrada = {
        .size = 2,
        .data = entradas
    };

    double alvo[] = {1.0};
    struct Array alvos = {
        .size = 1,
        .data = alvo

    };

    RedeNeural p = newRedeNeural(0.0, 0.0, 0,3,  Array);
    mostrarRede(&p);

    struct Array resultado = backpropagation(&p, &entrada, &alvos, diferenca ) ;
    mostrarArray(&resultado);


    free(resultado.data);
    freeRede(&p);
    return 0;
}
