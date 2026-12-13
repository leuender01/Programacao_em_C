start: perceptronXOR.c

perceptronXOR.c: biblioteca.o perceptronMUlticamda.o
	 gcc  -g perceptronXOR.c ../bibliotecas.o perceptronMUlticamda.o -o  bin/perceptronXOR -lm
	 ./bin/perceptronXOR

perceptronMUlticamda.o: perceptronMUlticamda.c
	gcc -c -g perceptronMUlticamda.c -o perceptronMUlticamda.o

biblioteca.o: 
	gcc -c -g ../bibliotecas.c -o ../bibliotecas.o
