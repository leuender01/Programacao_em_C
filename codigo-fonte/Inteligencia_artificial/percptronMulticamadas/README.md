# percptronMulticamadas

Implementação de uma rede neural multicamadas (MLP) em C para resolver a porta lógica XOR, com treino por backpropagation, feedforward e persistência da rede em arquivo.

## Conteúdo do diretório

| Arquivo / pasta | Descrição |
|-----------------|-----------|
| `Makefile` | Regras de build: `start`, `build`, `treinarPercptron`, objetos (`.o`) e `clean`. |
| `bin/` | Binários gerados: `perceptronXOR` e `perceptronXORTreino`. |
| `perceptron.h` / `perceptron.c` | Struct `Perceptron` (entrada, delta, pesos, bias, size) e operações de neurônio único. |
| `camada.h` / `camada.c` | Struct `Camada` (vetor de perceptrons), struct `Array`, cálculo de camada, função sigmoide e liberação de memória. |
| `RedeNeural.h` / `RedeNeural.c` | Struct `RedeNeural` (vetor de camadas, taxa de aprendizado, amostra), `newRedeNeural`, `feedforward`, `backpropagation`, `treinar`, `mostrarRede`, `freeRede`. |
| `salvarDados.h` / `salvarDados.c` | Persistência: `salvarData(RedeNeural*)` e `lerData()` para carregar/recuperar a rede treinada. |
| `perceptron_XOR.c` | `main` de inferência: carrega a rede salva, aplica entrada `{0,1}`, imprime o resultado da porta XOR e libera memória. |
| `perceptron_XOR_Treino.c` | `main` de treino: constrói rede topologia `2-3-1`, treina com as 4 amostras XOR (1000 épocas), salva a rede e libera memória. |
| `percptron.vd` | Arquivo auxiliar de visualização/depuração. |
| `Test/` | Pasta de testes. |

## Como compilar e executar

A partir deste diretório:

```sh
make build          # compila os objetos e gera bin/perceptronXOR
make treinarPercptron  # compila e gera bin/perceptronXORTreino
make start          # executa bin/perceptronXOR (inferência XOR)
make clean          # remove os arquivos .o
```

Fluxo típico:

1. `make treinarPercptron` — treina a rede XOR e salva os dados em arquivo.
2. `make start` (ou executar `./bin/perceptronXOR`) — carrega a rede salva e mostra o resultado da inferência.

Observação: os binários dependem da biblioteca matemática (`-lm`).
