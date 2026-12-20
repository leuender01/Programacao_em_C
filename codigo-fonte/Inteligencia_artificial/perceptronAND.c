#include <stdio.h>
#include <stdlib.h>
#include "perceptron.h"

int main(void){
    Perceptron neuronioAnd = criarNeuronio(2);
    Perceptron neuronioOR = criarNeuronio(2);
    printf("bies: %f, taxa_aprendizado: %f, tamanho entradas: %ld, tamanho_de_entradas: %d\n", neuronioOR.bies, neuronioOR.taxa_aprendizado, sizeof(*(neuronioOR.pesos)), neuronioOR.size);
    mostrarPesos(&neuronioAnd);
    mostrarPesos(&neuronioOR);
    for(int i = 0; i < neuronioAnd.size; i++)
    {
        printf("NeuronioAND peso[%d]: %f\n", i, neuronioAnd.pesos[i]);
    }
    for(int i = 0; i < neuronioAnd.size; i++)
    {
        printf("NeuronioOR peso[%d]: %f\n", i, neuronioOR.pesos[i]);
    }

    int alvosOR[] = {0,1,1,1};
    int alvosAND[] = {0,0,0,1};
    const double **entradas = malloc(sizeof(double *) * 4);
    entradas[0] = (double[]){0.0, 0.0};
    entradas[1] = (double[]){0.0, 1.0};
    entradas[2] = (double[]){1.0, 0.0};
    entradas[3] = (double[]){1.0, 1.0};
    

    treinar(&neuronioOR, entradas, alvosOR, 4, 100);
    treinar(&neuronioAnd, entradas, alvosAND, 4, 100);
    for (int i = 0; i < 4;  i++) {
        double resultadoOR = 0;
        double resultadoAND = 0;

        prever(&neuronioOR, entradas[i], funcao_degrau, &resultadoOR);
        prever(&neuronioAnd, entradas[i], funcao_degrau, &resultadoAND);

        printf("%d OR %d = %d\n", (int)entradas[i][0], (int)entradas[i][1],  (int)resultadoOR);
        printf("%d AND %d = %d\n", (int)entradas[i][0], (int)entradas[i][1],  (int)resultadoAND);

    }
    mostrarPesos(&neuronioAnd);
    mostrarPesos(&neuronioOR);
    free(neuronioAnd.pesos);
    free(neuronioOR.pesos);
    return 0;
}

