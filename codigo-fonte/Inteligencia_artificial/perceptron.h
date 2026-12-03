#ifndef PERCEPTRON_H
#define PERCEPTRON_H
#define NUM_MAXIMO 2
#define PERECEPTRON_NAME "perceptron.vd"
typedef  struct{
    double pesos[NUM_MAXIMO];
    double bies;
    double taxa_aprendizado;
} Perceptron;

int prever(Perceptron *p, const double entradas[NUM_MAXIMO]);
int funcao_degrau(double z);
void treinar(
        Perceptron *p,
        const double entradas [][NUM_MAXIMO],
        const int alvos[],
        int num_amostras,
        int epocas
        );


#endif
