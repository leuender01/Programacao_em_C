#include "../RedeNeural.h"
#include "testes/testes.h"


TEST_CASE(pass)
{
    MESSAGE("TESTANDO FEEDFOWORD")
    int Array[3]  = {2,3, 1 };
    double *entradas = malloc(sizeof(double) * 2);

    entradas[0] = 1.0;
    entradas[1] = 0.0;
     struct Array entrada = {
        .size = 2,
        .data = entradas
    };

    RedeNeural p = newRedeNeural(0.5, 0.1, 0.6,3,  Array);
    struct Array saida = feedforward(&p, &entrada);
    mostrarRede(&p);
    mostrarArray(&saida);
    freeRede(&p);
    free(saida.data);
    TESTE_PASS();
}

TEST_CASE(back)
{
    MESSAGE("TESTANDO BACKPROPAGATION")
    double alvo[] = {1.0};
    const struct Array alvos = {
        .size = 1,
        .data = alvo

    };
    int Array[3]  = {2,3, 1 };
    double *entradas = malloc(sizeof(double) * 2);

    entradas[0] = 1.0;
    entradas[1] = 0.0;
     struct Array entrada = {
        .size = 2,
        .data = entradas
    };
    RedeNeural p = newRedeNeural(0.5, 0.1, 0.5,3,  Array);
    struct Array saida = feedforward(&p, &entrada);
    backpropagation(&p, &entrada, (struct Array *)&alvos, diferenca);
    mostrarRede(&p);
    mostrarArray(&saida);
    freeRede(&p);
    free(saida.data);
    free(entradas);
    TESTE_PASS()
}

TEST_SUITE(back)
