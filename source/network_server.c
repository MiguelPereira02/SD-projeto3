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
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "sdmessage.pb-c.h"
#include "network_server.h"
#include "list_skel.h"
#include "message-private.h"

static int listening_socket = -1;
static int num_clientes_ativos = 0;

int network_server_init(short port) {
    int sockfd;
    struct sockaddr_in server_addr;
    int reuse = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Erro ao criar socket");
        return -1;
    }
    
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        perror("Erro em setsockopt");
        network_server_close(sockfd);
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(port);

    
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Erro em bind");
        network_server_close(sockfd);
        return -1;
    }

    if (listen(sockfd, 0) < 0) {
        perror("Erro em listen");
        network_server_close(sockfd);
        return -1;
    }

    listening_socket = sockfd;
    return sockfd;
}

int network_main_loop(int sockfd, struct list_t *list) {
    struct sockaddr_in client_addr;
    socklen_t client_size = sizeof(client_addr);
    pthread_t thread_id;

    if (sockfd < 0 || list == NULL) return -1;

    while (1) {
        int client_socket = accept(sockfd, (struct sockaddr *)&client_addr, &client_size);
        if (client_socket < 0) {
            perror("Erro em accept");
            return -1;
        }
        pthread_mutex_lock(&mutex);
        if (num_clientes_ativos < 5) {
            pthread_create(&thread_id, NULL, handle_client_thread, client_socket);
            num_clientes_ativos++;
            pthread_mutex_unlock(&mutex);
} else {  
        MessageT *msg = NULL;  
        msg->opcode = MessageT__OPCODE__OP_BUSY;  
        msg->c_type = MessageT__C_TYPE__CT_NONE;
        network_send(client_socket, msg);
        close(client_socket);  
        return -1;
    }
}
}

void* client_handler_thread() {
    MessageT *message;
    printf("Connection established with client!\n");
    while ((message = network_receive(connsockfd))!= NULL) {

            if (invoke(msg, list) < 0) {
                msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
            }

            if (network_send(client_socket, msg) < 0) {
                message_t__free_unpacked(msg, NULL);
                perror("Erro ao enviar resposta ao cliente.\n A desconectar.");
                network_server_close(client_socket);
                break;
            }
            message_t__free_unpacked(msg, NULL);
        }
    }

    return 0;
}


MessageT *network_receive(int client_socket) {
    uint16_t msg_size_content;

    if (read_all(client_socket, &msg_size_content, sizeof(uint16_t)) <= 0) {
        return NULL;
    }

    uint16_t msg_size = ntohs(msg_size_content);
    uint8_t *buffer = malloc(msg_size);

    if (buffer == NULL) return NULL;
    
    if (read_all(client_socket, buffer, msg_size) <= 0) {
        free(buffer);
        return NULL;
    }

    MessageT *msg = message_t__unpack(NULL, msg_size, buffer);
    free(buffer);
    return msg;
}

int network_send(int client_socket, MessageT *msg) {
    uint16_t msg_size_content;
    uint8_t *buffer;
    uint16_t msg_size;

    msg_size_content = message_t__get_packed_size(msg);
    buffer = malloc(msg_size_content);
    if (buffer == NULL) {
        return -1;
    }

    msg_size = message_t__pack(msg, buffer);
    uint16_t msg_size_w = htons(msg_size);
    if (write_all(client_socket, &msg_size_w, sizeof(uint16_t)) <= 0) {
        free(buffer);
        return -1;
    }

    if (write_all(client_socket, buffer, msg_size) <= 0) {
        free(buffer);
        return -1;
    }
    free(buffer);
    return 0;
}

int network_server_close(int sockfd) {
    if (sockfd >= 0)
        close(sockfd);
    return 0;
}

void network_server_request_shutdown(void) {
    if (listening_socket >= 0) {
        network_server_close(listening_socket);
        listening_socket = -1;
    }
}