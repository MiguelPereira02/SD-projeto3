/**
 * Projeto: Sistemas Distribuídos 2025/2026
 * Trabalho realizado por:
 * Martim Cardoso 61876
 * Miguel Mota 61878
 * Miguel Pereira 61798
 * Grupo 50
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

#include "network_server.h"
#include "list_skel.h"

static struct list_t *list_g = NULL;
static int socket_g = -1;
extern int num_clientes_ativos;


void sigint_handler() {
    printf("\nA encerrar servidor...\n");
    network_server_close(socket_g);
    list_skel_destroy(list_g);
    printf("Servidor terminado.\n");
    exit(0);
}


int main(int argc, char **argv) {
    short port;
    struct list_t *list;

    

    if (argc != 2) {
        printf("Número inválido de argumentos.\n");
        return 1;
    }

    port = atoi(argv[1]);
    if (port <= 0) {
        printf("Porto inválido\n");
        return 1;
    }

    list = list_skel_init();
    if (list == NULL) {
        printf("Erro ao inicializar skeleton/lista.\n");
        return 1;
    }
    int socket_fd = network_server_init(port);
    if (socket_fd < 0) {
        printf("Erro ao inicializar servidor de rede.\n");
        list_skel_destroy(list);
        return 1;
    }

    list_g = list;
    socket_g = socket_fd;
    signal(SIGPIPE, SIG_IGN);
    signal(SIGINT, sigint_handler);
    printf("Server port %d.\n", port);
    printf("Server ready, waiting for connections\n");

    if (network_main_loop(socket_fd, list) < 0) {
        printf("Erro no servidor.\n");
    }

    while(1) {
        if (num_clientes_ativos == 0)
            break;
        sleep(1);
    }
    network_server_close(socket_fd);
    list_skel_destroy(list);
    printf("A encerrar servidor...\n");
    printf("Servidor encerrado.\n");
    return 0;
}