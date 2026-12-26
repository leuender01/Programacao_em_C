#include "salvarDados.h"

int main()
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
    salvarData(&p);
    freeRede(&p);
}
