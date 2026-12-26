start:
	./bin/perceptronXOR

build: perceptron.c camada.o perceptron.o salvarDados.o RedeNeural.o
	gcc -g salvarDados.o camada.o perceptron.o RedeNeural.o perceptron_XOR.c -o bin/perceptronXOR -lm
	
camada.o: camada.c
	gcc -g -c camada.c
perceptron.o: perceptron.c
	gcc -g -c perceptron.c
salvarDados.o: salvarDados.c
	gcc -g -c salvarDados.c

RedeNeural.o: RedeNeural.c
	gcc -g -c RedeNeural.c

clean:
	rm *.o
