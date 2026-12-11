start: perceptronXOR.c

perceptronXOR.c: biblioteca.o perceptronMUlticamda.o
	 gcc -o bin/perceptronXOR perceptronXOR.c ../bibliotecas.o perceptronMUlticamda.o -lm
	 ./bin/perceptronXOR

perceptronMUlticamda.o: perceptronMUlticamda.c
	gcc -c perceptronMUlticamda.c -o perceptronMUlticamda.o

biblioteca.o: 
	gcc -c ../bibliotecas.c -o ../bibliotecas.o
