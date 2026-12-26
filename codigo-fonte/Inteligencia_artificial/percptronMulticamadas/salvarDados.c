#include "salvarDados.h"
#include "RedeNeural.h"
#include "camada.h"
#include "perceptron.h"
#include <stdio.h>
#include <stdlib.h>

void salvarData(RedeNeural *rede)
{
    FILE *fd = fopen("percptron.vd","wb");
    RedeNeural copyrede = *rede;
    copyrede.camadas = NULL;
    fwrite(&copyrede, sizeof(RedeNeural), 1 , fd);
    for(int i = 0; i < rede->size; i++)
    {
        Camada camadaAtual = rede->camadas[i]; 
        camadaAtual.perceptrons = NULL;
        fwrite(&camadaAtual, sizeof(Camada), 1, fd);
        for(int j = 0; j < camadaAtual.size; j++)
        {
            Perceptron perceptronAtual = rede->camadas[i].perceptrons[j];
            perceptronAtual.pesos = NULL;
            fwrite(&perceptronAtual, sizeof(Perceptron), 1 , fd);
            fwrite(rede->camadas[i].perceptrons[j].pesos, sizeof(double), perceptronAtual.size, fd);
        }
    }
    fclose(fd);
}

RedeNeural lerData()
{
    FILE *fd = fopen("percptron.vd", "rb");
    RedeNeural rede;
    fread(&rede, sizeof(RedeNeural), 1, fd);
    printf("size %d, taxaAprendizado %lf, amostra %lf\n", rede.size, rede.taxaAprendizado, rede.amostra);
    rede.camadas = malloc(sizeof(Camada) * rede.size);
    for(int i = 0; i < rede.size; i++)
    {
        Camada camadaAtual = {0};
        fread(&camadaAtual, sizeof(Camada), 1, fd); 
        camadaAtual.perceptrons = malloc(sizeof(Perceptron) * camadaAtual.size);
        for(int j = 0; j < camadaAtual.size; j++)
        {
            Perceptron perceptronAtual = {0};
            fread(&perceptronAtual, sizeof(Perceptron), 1,  fd);
            perceptronAtual.pesos = malloc(sizeof(double) * perceptronAtual.size );
            fread(perceptronAtual.pesos, sizeof(double), perceptronAtual.size, fd);
            camadaAtual.perceptrons[j] = perceptronAtual;
        }
        rede.camadas[i] = camadaAtual;
    }
    fclose(fd);
    return rede;
}
