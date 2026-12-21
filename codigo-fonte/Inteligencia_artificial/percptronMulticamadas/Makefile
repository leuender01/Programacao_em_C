start:
	./bin/perceptronXOR

build: perceptron.c camada.o perceptron.o RedeNeural.o
	gcc -g camada.o perceptron.o RedeNeural.o perceptron_XOR.c -o bin/perceptronXOR -lm
	./bin/perceptronXOR
	
camada.o: camada.c
	gcc -g -c camada.c
perceptron.o: perceptron.c
	gcc -g -c perceptron.c

RedeNeural.o: RedeNeural.c
	gcc -g -c RedeNeural.c

clean:
	rm *.o
