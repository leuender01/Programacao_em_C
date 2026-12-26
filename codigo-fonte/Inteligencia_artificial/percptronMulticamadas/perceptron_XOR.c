#include "salvarDados.h"
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    RedeNeural portaXor = lerData();
    mostrarRede(&portaXor);
    double entradas[] = {0.0,1.0};
    struct Array entrada = {
        .size = 2,
        .data = entradas
    };
    struct Array saida = feedforward(&portaXor, &entrada );
    int resultado = -1; 
    if(saida.data[0] >= 0.9 ) resultado = 1;
    else if(saida.data[0] <= 0.1 ) resultado = 0;
    printf("RESULTADO : %d\n", resultado);
    free(saida.data);
    freeRede(&portaXor);
    return 0;
}
