#include "../RedeNeural.h"
#include "testes/testes.h"
#include <unistd.h>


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
    RedeNeural p = newRedeNeural(0.96, 0.1, 0.5,3,  Array);
    struct Array saida = (struct Array){.size = 0, .data = NULL};
    for (int i = 0; i < 50; i++) {
        double ultima = (saida.data != NULL) ? *saida.data : 0;
        saida = feedforward(&p, &entrada);
        double atual = (saida.data != NULL) ? *saida.data : 0;
        EXPECT_COND(atual > ultima);
        backpropagation(&p, &entrada, (struct Array *)&alvos, diferenca);
        MESSAGE("RESULTADO ARRAY SAIDA")
        mostrarArray(&saida);
        free(saida.data);
    }
    freeRede(&p);
    free(entradas);
    TESTE_PASS()
}

TEST_SUITE(back)
