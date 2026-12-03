#ifndef PERCEPTRON_H
#define PERCEPTRON_H
#define NUM_MAXIMO 2
#define PERECEPTRON_NAME "perceptron.vd"
typedef  struct{
    int size;
    double *pesos;
    double bies;
    double taxa_aprendizado;
} Perceptron;

void funcao_degrau(void *z, double* value);
void treinar(
        Perceptron *p,
        const double **entradas,
        const int alvos[],
        int num_amostras,
        int epocas
        );

Perceptron  criarNeuronio(int size);
void mostrarPesos(Perceptron *p);
void funcaSeguinoide(void *z, double* value);
void prever(Perceptron *p, const double *entradas,  void (*func)(void *z, double *resultado), double *out);

#endif
