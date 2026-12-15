bin/perceptronXOR: perceptron.c camada.o perceptron.o
	gcc -g camada.o perceptron.o perceptron_XOR.c -o bin/perceptronXOR -lm
	rm *.o
	./bin/perceptronXOR

camada.o: camada.c
	gcc -g -c camada.c
perceptron.o: perceptron.c
	gcc -g -c perceptron.c
