# Inteligencia_artificial

Projeto de inteligência artificial em C contendo implementações de perceptron simples e rede neural multicamadas.

## Conteúdo do diretório

| Arquivo / pasta | Descrição |
|-----------------|-----------|
| `Makefile` | Regras `perptronAND` e `perptronXOR` que compilam `perceptronAND.c` / `perceptronXOR.c` com `bibliotecas.o` e ligam `-lm`. |
| `bibliotecas.c` | Biblioteca base compartilhada pelos exemplos de perceptron simples. |
| `perceptronAND.c` | Exemplo de perceptron simples treinado para a porta lógica AND. |
| `perceptronXOR.c` | Exemplo de perceptron simples para a porta lógica XOR. |
| `perceptron.h` | Declarações da struct `Perceptron` e funções auxiliares (`newPerceptron`, `mostrarPerceptron`, `freePerceptron`). |
| `treinarPerceptron.c` | Programa auxiliar de treino de perceptron simples. |
| `percptronMulticamadas/` | Subprojeto: rede neural multicamadas (MLP) para XOR com backpropagation, feedforward e persistência de dados. Veja `percptronMulticamadas/README.md`. |

## Como compilar e executar (diretório raiz)

```sh
make perptronAND   # gera e executa o binário da porta AND
make perptronXOR   # gera e executa o binário da porta XOR
```

Os alvos compilam com `gcc` e ligam a biblioteca matemática (`-lm`). Para trabalhar com a rede neural multicamadas, entre em `percptronMulticamadas/` e siga seu próprio `README.md`.
