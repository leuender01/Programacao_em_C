start:
	./bin/perceptronXOR

build: perceptron_XOR.c perceptron.o camada.o perceptron.o salvarDados.o RedeNeural.o
	gcc  salvarDados.o camada.o perceptron.o RedeNeural.o perceptron_XOR.c -o bin/perceptronXOR -lm
	
treinarPercptron: perceptron_XOR_Treino.c perceptron.o camada.o perceptron.o salvarDados.o RedeNeural.o
	gcc  salvarDados.o camada.o perceptron.o RedeNeural.o perceptron_XOR_Treino.c -o bin/perceptronXORTreino -lm
	

camada.o: camada.c
	gcc  -c camada.c
perceptron.o: perceptron.c
	gcc  -c perceptron.c
salvarDados.o: salvarDados.c
	gcc  -c salvarDados.c

RedeNeural.o: RedeNeural.c
	gcc  -c RedeNeural.c

clean:
	rm *.o
