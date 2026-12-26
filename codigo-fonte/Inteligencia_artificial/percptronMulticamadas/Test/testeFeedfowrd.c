#include "../salvarDados.h"
#include "testes/testes.h"

TEST_CASE(pass)
{
    MESSAGE("TESTANDO FEEDFOWORD")
    int Array[3]  = {2,3, 1 };
    double entradas[] = {1.0, 0.0};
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
    double entradas[] = {1.0,0.0};

     struct Array entrada = {
        .size = 2,
        .data = entradas
    };
    RedeNeural p = newRedeNeural(0.96, 0.1, 0.5,3,  Array);
    struct Array saida = (struct Array){.size = 0, .data = NULL};
    double ultima =  0.0;
    for (int i = 0; i < 50; i++) {
        saida = feedforward(&p, &entrada);
        double atual = *saida.data ;
        EXPECT_COND(atual > ultima);
        ultima = atual;
        backpropagation(&p, &entrada, (struct Array *)&alvos, diferenca);
        MESSAGE("RESULTADO ARRAY SAIDA")
        mostrarArray(&saida);
        free(saida.data);
    }
    freeRede(&p);
    TESTE_PASS()
}

TEST_CASE(Treinar)
{
    const int Array[] = {2, 3,1};
    RedeNeural p = newRedeNeural(0.96, 0.1, 0.6, 3, (int *)Array);
    const double entrada[4][2] = {
        {1.0,0.0},
        {0.0,0.0},
        {0.0,1.0},
        {1.0,1.0},
    };
    const struct Array entradas[] = 
    {
        (struct Array){.size = 2, .data = (double *)entrada[0]},
        (struct Array){.size = 2, .data = (double *)entrada[1]},
        (struct Array){.size = 2, .data = (double *)entrada[2]},
        (struct Array){.size = 2, .data = (double *)entrada[3]}
    };
    const double alvo[] = {1.0, 0.0};
    const struct Array alvos[] = {
        (struct Array){.size = 1, .data = (double *)&alvo[0]},
        (struct Array){.size = 1, .data = (double *)&alvo[1]},
        (struct Array){.size = 1, .data = (double *)&alvo[0]},
        (struct Array){.size = 1, .data = (double *)&alvo[1]},
    };
    treinar(&p, entradas, alvos, 4, 1000);
    freeRede(&p);
    TESTE_PASS()
}


TEST_CASE(save)
{
    const int Array[] = {2, 3,1};
    RedeNeural p = newRedeNeural(0.96, 0.1, 0.6, 3, (int *)Array);
    const double entrada[4][2] = {
        {1.0,0.0},
        {0.0,0.0},
        {0.0,1.0},
        {1.0,1.0},
    };
    const struct Array entradas[] = 
    {
        (struct Array){.size = 2, .data = (double *)entrada[0]},
        (struct Array){.size = 2, .data = (double *)entrada[1]},
        (struct Array){.size = 2, .data = (double *)entrada[2]},
        (struct Array){.size = 2, .data = (double *)entrada[3]}
    };
    const double alvo[] = {1.0, 0.0};
    const struct Array alvos[] = {
        (struct Array){.size = 1, .data = (double *)&alvo[0]},
        (struct Array){.size = 1, .data = (double *)&alvo[1]},
        (struct Array){.size = 1, .data = (double *)&alvo[0]},
        (struct Array){.size = 1, .data = (double *)&alvo[1]},
    };
    treinar(&p, entradas, alvos, 4, 1000);
    mostrarRede(&p);
    salvarData(&p);
    freeRede(&p);
    TESTE_PASS()
}
TEST_CASE(readR)
{
    RedeNeural p = lerData();
    mostrarRede(&p);
    freeRede(&p);
    
    TESTE_PASS()
}

TEST_SUITE(save, readR)
