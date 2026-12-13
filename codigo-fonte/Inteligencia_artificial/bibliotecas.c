#include "perceptron.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

Perceptron  criarNeuronio(int size)
{
    Perceptron p = {
        .size = size,
        .pesos = (double *)malloc(sizeof(double) * size),
        .bies = 0.0,
        .taxa_aprendizado = 0.1
    };
    for(int i = 0; i < size; i++)
    {
        p.pesos[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }
    return p;


}
void funcao_degrau(void *z, double* value)
{
    double resultado = (*(double *)z >= *(double *)value) ? 1 : 0;
    *value = resultado;
}

void funcaSeguinoide(void *z, double* value)
{
    double valor = *(double *)z;
    *value =  1.0 / (1.0 + exp(-valor));
//    printf("1.0 / (1.0 + e^- (%lf))\n", valor);
}

void prever(Perceptron *p, const double *entradas,  void (*func)(void *z, double *resultado), double *out)
{
    double z = p->bies;
    for (int i = 0; i < p->size; i++)
    {
        z += (entradas[i] * p->pesos[i]);
    }
    double resultado = 0.0;
    func(&z, &resultado); 
    *out = resultado;
}

void treinar(
        Perceptron *p,
        const double **entradas,
        const int alvos[],
        int num_amostras,
        int epocas
        )
{
    for (int epoca = 0; epoca < epocas; epoca++) {
        int erros_epoca = 0;
        for (int s = 0; s <num_amostras ; s++) {
            double y = 0;
            prever( p, entradas[s], funcao_degrau, &y);
            int erros = alvos[s] - (int)y;
            printf("Epoca: %d, amostra: %d, y: %d, alvo: %d, erros: %d\n", epoca + 1, s + 1, (int)y, alvos[s], erros);
            if(erros != 0)
            {
                for (int i = 0; i < p->size; i++) {
                    p->pesos[i] += p->taxa_aprendizado * erros * entradas[s][i];
                }
                p->bies += p->taxa_aprendizado + erros;
                erros_epoca++;
            }
        
        }
        
        if (erros_epoca == 0)
        {
            printf("Convergiu na epoca %d\n", epoca + 1);
            mostrarPesos(p);
            break;
        }
    }

}

void mostrarPesos(Perceptron *p)
{
    printf("Pesos: ");
    for (int i = 0; i < p->size; i++) {
        printf("%f ", p->pesos[i]);
    }
    printf("\nBias: %f\n", p->bies);
}
