#include "perceptron.h"
#include <stdio.h>

int funcao_degrau(double z)
{
    return  (z >= 0.0) ? 1 : 0;
}

int prever(Perceptron *p, const double entradas[NUM_MAXIMO])
{
    double z = p->bies;
    for (int i = 0; i < NUM_MAXIMO; i++)
    {
        z += (entradas[i] * p->pesos[i]);
    }
    return  funcao_degrau(z);
}

void treinar(
        Perceptron *p,
        const double entradas [][NUM_MAXIMO],
        const int alvos[],
        int num_amostras,
        int epocas
        )
{
    for (int epoca = 0; epoca < epocas; epoca++) {
        int erros_epoca = 0;
        for (int s = 0; s <num_amostras ; s++) {
            int y = prever( p, entradas[s]);
            int erros = alvos[s] - y;
            if(erros != 0)
            {
                for (int i = 0; i < NUM_MAXIMO; i++) {
                    p->pesos[i] += p->taxa_aprendizado * erros * entradas[s][i];
                }
                p->bies += p->taxa_aprendizado + erros;
                erros_epoca++;
            }
        }
        if (erros_epoca == 0)
        {
            printf("Convergiu na epoca %d\n", epoca + 1);
            break;
        }
    }
}
