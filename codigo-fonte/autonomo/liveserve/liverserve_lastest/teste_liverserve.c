#include "libtesetes/testes.h"
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include "websocket/websocket.h"
#include "websocket/capturar_signal.h"
#include "http/http.h"
#include "monitorar/monitorar.h"

volatile int rodando = 1;

TEST_CASE(init_http){
    EXPECTED_EQ("ESPERE QUE O RESULTADO SEJA SUCESSO", http_server(), 0);
    TESTE_PASS()
}

TEST_CASE(init_wensocket){
    signal(SIGINT, captura_signal);
    pthread_t monitor_id, websocket_id;
    void *result = NULL;
    void *resulwe = NULL;
    pthread_create(&websocket_id, NULL, websocket_serve, NULL);
    pthread_create(&monitor_id, NULL, monitorar, NULL);
    
    pthread_join(websocket_id, &resulwe);
    pthread_join(monitor_id, &result);
//    RESPONSE_PRINT((intptr_t)result);
//    RESPONSE_PRINT((intptr_t)resulwe);
    EXPECTED_EQ("ESPERE QUE O RESULTADO SEJA SUCESSO",(intptr_t)result, 0);
    EXPECTED_EQ("ESPERE QUE O RESULTADO SEJA SUCESSO",(intptr_t)resulwe, 0);
    TESTE_PASS()
}
TEST_SUITE(init_http, init_wensocket)
