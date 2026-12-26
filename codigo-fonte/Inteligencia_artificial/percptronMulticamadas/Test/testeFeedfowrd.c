#include "../RedeNeural.h"
#include "testes/testes.h"


TEST_CASE(pass)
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
    const struct Array alvos = {
        .size = 1,
        .data = alvo

    };
    RedeNeural p = newRedeNeural(0.5, 0.1, 0,3,  Array);
    struct Array saida = feedforward(&p, &entrada);
    mostrarRede(&p);
    mostrarArray(&saida);
    freeRede(&p);
    free(saida.data);
    TESTE_PASS();
}

TEST_SUITE(pass)
