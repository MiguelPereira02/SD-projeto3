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
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/time.h>

#include "sdmessage.pb-c.h"
#include "network_server.h"
#include "list_skel.h"
#include "message-private.h"

typedef struct {
    int client_socket;
    char client_ip[INET_ADDRSTRLEN];
    int server_port;
} thread_args;

static int listening_socket = -1;
static int num_clientes_ativos = 0;
static struct list_t *global_list = NULL;
pthread_mutex_t log_mutex;
pthread_mutex_t list_mutex;
pthread_mutex_t clients_mutex;
FILE *log;

int network_server_init(short port) {
    int sockfd;
    struct sockaddr_in server_addr;
    int reuse = 1;
    
    pthread_mutex_init(&log_mutex, NULL);
    pthread_mutex_init(&list_mutex, NULL);
    pthread_mutex_init(&clients_mutex, NULL);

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

    log = fopen("server.log", "a");
    if (log == NULL) {
        perror("Erro ao abrir server.log");
        return -1;
    }

    listening_socket = sockfd;
    return sockfd;
}

int network_main_loop(int sockfd, struct list_t *list) {
    struct sockaddr_in client_addr, server_addr;
    socklen_t client_size = sizeof(client_addr);
    socklen_t server_len = sizeof(server_addr);
    pthread_t thread_id;
    char client_ip[INET_ADDRSTRLEN];
    int server_port;
    struct timeval tv;

    if (sockfd < 0 || list == NULL) return -1;
    
    global_list = list; 
    getsockname(sockfd, (struct sockaddr*)&server_addr, &server_len);
    server_port = ntohs(server_addr.sin_port);

    while (1) {
        MessageT msg = MESSAGE_T__INIT;
        int client_socket = accept(sockfd, (struct sockaddr *)&client_addr, &client_size);
        if (client_socket < 0) {
            perror("Erro em accept");
            return -1;
        }
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        
        pthread_mutex_lock(&clients_mutex);
        if (num_clientes_ativos < 5) {
            thread_args *args = malloc(sizeof(thread_args));
            args->client_socket = client_socket;
            strcpy(args->client_ip, client_ip);
            args->server_port = server_port;
            
            pthread_create(&thread_id, NULL, client_handler_thread, args);
            pthread_detach(thread_id);
            
            gettimeofday(&tv, NULL);
            pthread_mutex_lock(&log_mutex);
            fprintf(log, "%ld %s:%d CONNECT\n", tv.tv_sec, client_ip, server_port);
            fflush(log);
            pthread_mutex_unlock(&log_mutex);
            num_clientes_ativos++;
            pthread_mutex_unlock(&clients_mutex);
            
            msg.opcode = MessageT__OPCODE__OP_READY;  
            msg.c_type = MessageT__C_TYPE__CT_NONE;
            network_send(client_socket, &msg);
        } 
        else {
            pthread_mutex_unlock(&clients_mutex);
            msg.opcode = MessageT__OPCODE__OP_BUSY;
            msg.c_type = MessageT__C_TYPE__CT_NONE;
            network_send(client_socket, &msg);
            close(client_socket);
        }
    }
    return 0;
}

void* client_handler_thread(void *arg) {
    thread_args *args = (thread_args *)arg;
    int connsockfd = args->client_socket;
    char client_ip[INET_ADDRSTRLEN];
    strcpy(client_ip, args->client_ip);
    int server_port = args->server_port;
    free(args);
    
    MessageT *msg;
    struct timeval tv;
    printf("Connection established with client!\n");
    
    while ((msg = network_receive(connsockfd)) != NULL) {
        pthread_mutex_lock(&log_mutex);
        print_log_request(msg, client_ip, server_port);
        pthread_mutex_unlock(&log_mutex);
        pthread_mutex_lock(&list_mutex);
        if (invoke(msg, global_list) < 0) {
            msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
            msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
        }
        pthread_mutex_unlock(&list_mutex);
        
        if (network_send(connsockfd, msg) < 0) {
            message_t__free_unpacked(msg, NULL);
            perror("Erro ao enviar resposta ao cliente.\n A desconectar.");
            break;
        }
        message_t__free_unpacked(msg, NULL);
    }
    
    close(connsockfd);
    gettimeofday(&tv, NULL);
    pthread_mutex_lock(&log_mutex);
    fprintf(log, "%ld %s:%d CLOSE\n", tv.tv_sec, client_ip, server_port);
    fflush(log);
    pthread_mutex_unlock(&log_mutex);
    pthread_mutex_lock(&clients_mutex);
    num_clientes_ativos--;
    pthread_mutex_unlock(&clients_mutex);
    pthread_exit(NULL);
    return NULL;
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
    pthread_mutex_destroy(&log_mutex);
    pthread_mutex_destroy(&list_mutex);
    pthread_mutex_destroy(&clients_mutex);
    return 0;
}

void network_server_request_shutdown(void) {
    if (listening_socket >= 0) {
        network_server_close(listening_socket);
        listening_socket = -1;
    }
    
    if (log != NULL) {
        fclose(log);
        log = NULL;
    }
}

const char* marca_to_string(Marca marca) {
    switch(marca) {
        case MARCA__MARCA_TOYOTA: return "TOYOTA";
        case MARCA__MARCA_BMW: return "BMW";
        case MARCA__MARCA_RENAULT: return "RENAULT";
        case MARCA__MARCA_AUDI: return "AUDI";
        case MARCA__MARCA_MERCEDES: return "MERCEDES";
        default: return "UNKNOWN";
    }
}

void print_log_request(MessageT *msg, const char *client_ip, int server_port) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    switch(msg->opcode) {
        case MESSAGE_T__OPCODE__OP_ADD:
            fprintf(log, "%ld %s:%d REQUEST OP_ADD CT_DATA %s %s %d\n", tv.tv_sec, client_ip, server_port, 
                    marca_to_string(msg->data->marca), msg->data->modelo, msg->data->ano);
            break;
        case MESSAGE_T__OPCODE__OP_DEL:
            fprintf(log, "%ld %s:%d REQUEST OP_DEL CT_MODEL %s\n", tv.tv_sec, client_ip, server_port, msg->data->modelo);
            break;
        case MESSAGE_T__OPCODE__OP_GETMODELS:
            fprintf(log, "%ld %s:%d REQUEST OP_GETMODELS CT_NONE %s\n", tv.tv_sec, client_ip, server_port, 
                    marca_to_string(msg->data->marca));
            break;
        case MESSAGE_T__OPCODE__OP_GETLISTBYTEAR:
            fprintf(log, "%ld %s:%d REQUEST OP_GETLISTBYTEAR CT_NONE %d\n", tv.tv_sec, client_ip, server_port, msg->result);
            break;
        case MESSAGE_T__OPCODE__OP_GET:
            fprintf(log, "%ld %s:%d REQUEST OP_GET CT_MARCA %s\n", tv.tv_sec, client_ip, server_port, 
                    marca_to_string(msg->data->marca));
            break;
        default:
            fprintf(log, "%ld %s:%d REQUEST OP_SIZE CT_NONE\n", tv.tv_sec, client_ip, server_port);
            break;
    }
    fflush(log);
}
