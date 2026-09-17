Queue.o:
	gcc  -c ./Queuen/Queue.c

Queuen_rumbro.o: 
	gcc  -c ./rumbro_negra/Queuen_rumbro.c

arvore_rumbro_negra.o: Queuen_rumbro.o
	gcc  -c ./rumbro_negra/arvore_rumbro_negra.c

hash.o:
	gcc  -c ./hash/hash.c

websocket.o:
	gcc  -c ./websocket/websocket.c

http.o:
	gcc  -c ./http/http.c

monitorar.o:
	gcc  -c ./monitorar/monitorar.c

captura_signal.o:
	gcc  -c ./websocket/capturar_signal.c

bin/:
	mkdir bin

teste_live: Queue.o Queuen_rumbro.o http.o websocket.o monitorar.o arvore_rumbro_negra.o hash.o bin/ captura_signal.o
	gcc  ./teste_liverserve.c Queue.o capturar_signal.o Queuen_rumbro.o http.o websocket.o monitorar.o arvore_rumbro_negra.o hash.o   -o bin/teste_liverserve -lcrypto -pthread
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/teste_liverserve
	
	rm *.o

live_server: Queue.o Queuen_rumbro.o http.o websocket.o monitorar.o arvore_rumbro_negra.o hash.o bin/ captura_signal.o
	gcc  ./live_server.c Queue.o capturar_signal.o Queuen_rumbro.o http.o websocket.o monitorar.o arvore_rumbro_negra.o hash.o   -o bin/live_server -lcrypto -pthread

exceulte: live_server
	./bin/live_server

all: exceulte

clean:
	rm *.o
