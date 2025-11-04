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
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdint.h>
#include "sdmessage.pb-c.h"
#include "network_client.h"
#include "client_stub-private.h"
#include "message-private.h"

int network_connect(struct rlist_t *rlist) {
    if (rlist == NULL || rlist->server_address == NULL || rlist->server_port <= 0)
        return -1;

    struct hostent *server;
    struct sockaddr_in server_addr;

    rlist->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (rlist->sockfd < 0) {
        perror("Erro ao criar socket TCP");
        return -1;
    }

    server = gethostbyname(rlist->server_address);
    if (server == NULL) {
        perror("Erro: servidor não encontrado");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(rlist->server_port);
    memcpy(&server_addr.sin_addr.s_addr, server->h_addr_list[0], server->h_length);

    if (connect(rlist->sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Erro ao conectar-se ao servidor");
        network_close(rlist);
        return -1;
    }
    
    uint16_t msg_size;
    
    if (read_all(rlist->sockfd, &msg_size, sizeof(uint16_t)) <= 0) {
        perror("Erro ao receber mensagem do servidor");
        network_close(rlist);
        return -1;
    }
    
    msg_size = ntohs(msg_size);
    uint8_t *buffer = malloc(msg_size);
    if (buffer == NULL) {
        network_close(rlist);
        return -1;
    }
    
    if (read_all(rlist->sockfd, buffer, msg_size) <= 0) {
        free(buffer);
        perror("Erro ao receber dados da mensagem do servidor");
        network_close(rlist);
        return -1;
    }
    
    MessageT *connection = message_t__unpack(NULL, msg_size, buffer);
    free(buffer);
    
    if (connection == NULL) {
        network_close(rlist);
        return -1;
    }
    
    if (connection->opcode == MESSAGE_T__OPCODE__OP_BUSY) {
        message_t__free_unpacked(connection, NULL);
        printf("Server busy. Try again later.\n");
        network_close(rlist);
        return -1;
    }
    
    message_t__free_unpacked(connection, NULL);
    return 0;
}

MessageT *network_send_receive(struct rlist_t *rlist, MessageT *msg) {
    if (rlist == NULL || msg == NULL)
        return NULL;

    uint16_t msg_size_content;
    uint8_t *buffer;
    uint16_t msg_size;
    uint16_t msg_size_content_r;

    msg_size_content = message_t__get_packed_size(msg);
    buffer = malloc(msg_size_content);

    if (buffer == NULL) return NULL;
    
    msg_size = message_t__pack(msg, buffer);
    uint16_t msg_size_w = htons(msg_size);

    
    if (write_all(rlist->sockfd, &msg_size_w, sizeof(uint16_t)) != sizeof(uint16_t)){
        free(buffer);
        return NULL;
    }

    if (write_all(rlist->sockfd, buffer, msg_size) != msg_size){
        free(buffer);
        return NULL;
    }
    free(buffer);
 
    if (read_all(rlist->sockfd, &msg_size_content_r, sizeof(uint16_t)) != sizeof(uint16_t)) {
        return NULL;
    }

    uint16_t msg_size_r = ntohs(msg_size_content_r);
    uint8_t *buffer2 = malloc(msg_size_r);
    if (buffer2 == NULL) return NULL;
    
    if (read_all(rlist->sockfd, buffer2, msg_size_r) <= 0) {
        free(buffer2);
        return NULL;
    }

    MessageT *answer = message_t__unpack(NULL, msg_size_r, buffer2);
    free(buffer2);
    return answer;
}

int network_close(struct rlist_t *rlist) {
    if (rlist == NULL || rlist->sockfd < 0)
        return -1;
    close(rlist->sockfd);
    rlist->sockfd = -1;
    return 0;
}