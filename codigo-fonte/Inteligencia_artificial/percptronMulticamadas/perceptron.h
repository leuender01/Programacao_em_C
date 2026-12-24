#ifndef PERCEPTRON_H
#define PERCEPTRON_H

typedef  struct {
    double entrada;
    double delta;
    double *pesos;
    double bies;
    int size;
}
Perceptron ;
Perceptron newPerceptron(int size, double bies);
void mostrarPerceptron(Perceptron *perceptron);
void freePerceptron(Perceptron *perceptron);

#endif
