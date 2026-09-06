#include <stdio.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <unistd.h>
#include "websocket/websocket.h"
#include "websocket/capturar_signal.h"
#include "http/http.h"
#include "monitorar/monitorar.h"

volatile int rodando = 1;

int main(void){
    signal(SIGINT, captura_signal);
    pid_t pid = fork();
    if(pid == 0){
        printf("%d\n", pid);
        return http_server();
    }else{
        printf("%d\n", pid);
        pthread_t monitor_id, websocket_id;
        void *result = NULL;
        void *resulwe = NULL;
        pthread_create(&websocket_id, NULL, websocket_serve, NULL);
        pthread_create(&monitor_id, NULL, monitorar, NULL);
        
        pthread_join(websocket_id, &resulwe);
        pthread_join(monitor_id, &result);
    }
    return 0;
}

