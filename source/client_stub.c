/**
 * Projeto: Sistemas Distribuídos 2025/2026
 * Trabalho realizado por:
 * Martim Cardoso 61876
 * Miguel Mota 61878
 * Miguel Pereira 61798
 * Grupo 50
 */

#include "client_stub.h"
#include "client_stub-private.h"
#include "network_client.h"
#include "sdmessage.pb-c.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>

struct rlist_t *rlist_connect(char *address_port){
    if(address_port == NULL){
        return NULL;
    }
    struct rlist_t *rlist = malloc(sizeof(struct rlist_t));
    if(rlist == NULL){
        return NULL;
    }
    char *address_port_copy = strdup(address_port);
    if(address_port_copy == NULL){
        free(rlist);
        return NULL;
    }
    char *hostname = strtok(address_port_copy, ":");
    char *port = strtok(NULL, ":");
    if(hostname == NULL || port == NULL){
        free(address_port_copy);
        free(rlist);
        return NULL;
    }
    rlist->server_address= strdup(hostname);
    if(rlist->server_address == NULL){
        free(address_port_copy);
        free(rlist);
        return NULL;
    }
    rlist->server_port = atoi(port);
    free(address_port_copy);
    if(network_connect(rlist) != 0){
        free(rlist->server_address);
        free(rlist);
        return NULL;
    }
    return rlist;
}

int rlist_disconnect(struct rlist_t *rlist){
    if(rlist == NULL){
        return -1;
    }
    if(network_close(rlist) != 0){
        return -1;
    }
    free(rlist->server_address);
    free(rlist);
    return 0;
}

int rlist_add(struct rlist_t *rlist, struct data_t *car){
    if(rlist == NULL || car == NULL){
        return -1;
    }
    MessageT message = MESSAGE_T__INIT;
    message.opcode = MESSAGE_T__OPCODE__OP_ADD;
    message.c_type = MESSAGE_T__C_TYPE__CT_DATA;

    Data data = DATA__INIT;
    data.ano = car->ano;
    data.preco = car->preco;
    data.marca = (Marca) car->marca;
    data.modelo = car->modelo;
    data.combustivel = (Combustivel) car->combustivel;

    message.data = &data;
    MessageT *answer = network_send_receive(rlist, &message);
    if(answer == NULL){
        return -1;
    }
    int result = -1;
    if(answer->opcode == MESSAGE_T__OPCODE__OP_ADD + 1 && answer->c_type == MESSAGE_T__C_TYPE__CT_NONE){ //perguntar ao stor se preciso de verificar se CT é NONE
        result = 0;
    }
    message_t__free_unpacked(answer, NULL);
    return result;
}

int rlist_remove_by_model(struct rlist_t *rlist, const char *modelo){
    if(rlist == NULL || modelo == NULL){
        return -1;
    }
    
    MessageT message = MESSAGE_T__INIT;
    message.opcode = MESSAGE_T__OPCODE__OP_DEL;
    message.c_type = MESSAGE_T__C_TYPE__CT_MODEL;
    message.models = malloc(sizeof(char*));
    message.models[0] = strdup(modelo);
    message.n_models = 1; 

    MessageT *answer = network_send_receive(rlist, &message);
    free(message.models[0]);
    free(message.models);

    if(answer == NULL){
        return -1;
    }
    int result = answer->result;
    message_t__free_unpacked(answer, NULL);
    return result;
}

struct data_t *rlist_get_by_marca(struct rlist_t *rlist, enum marca_t marca){
    if(rlist == NULL){
        return NULL;
    } 
    MessageT message = MESSAGE_T__INIT;
    message.opcode = MESSAGE_T__OPCODE__OP_GET;
    message.c_type = MESSAGE_T__C_TYPE__CT_MARCA;
    message.result = (int32_t) marca;
    
    MessageT *answer = network_send_receive(rlist, &message);

    if(answer == NULL){
        return NULL;
    }
    struct data_t *car = NULL;
    if(answer->opcode == MESSAGE_T__OPCODE__OP_GET + 1 && answer->c_type == MESSAGE_T__C_TYPE__CT_DATA &&
       answer->data != NULL){
        car = malloc(sizeof(struct data_t));
        if(car != NULL){
            car->ano = answer->data->ano;
            car->preco = answer->data->preco;
            car->marca = (enum marca_t) answer->data->marca;
            car->modelo = strdup(answer->data->modelo);
            car->combustivel = (enum combustivel_t) answer->data->combustivel;
        }
    }
    message_t__free_unpacked(answer, NULL);
    return car;
}

struct data_t **rlist_get_by_year(struct rlist_t *rlist, int ano){
    if(rlist == NULL){
        return NULL;
    }
    MessageT message = MESSAGE_T__INIT;
    message.opcode = MESSAGE_T__OPCODE__OP_GETLISTBYTEAR;
    message.c_type = MESSAGE_T__C_TYPE__CT_RESULT;
    message.result = ano;

    MessageT *answer = network_send_receive(rlist, &message);
    if(answer == NULL){
        return NULL;
    }
    struct data_t **cars = NULL;
    if(answer->opcode == MESSAGE_T__OPCODE__OP_GETLISTBYTEAR + 1 && answer->c_type == MESSAGE_T__C_TYPE__CT_LIST &&
       answer->n_cars > 0 && answer->cars != NULL){
        cars = malloc((answer->n_cars + 1) * sizeof(struct data_t *));
        if(cars != NULL){
            for(size_t i = 0; i < answer->n_cars; i++){
                cars[i] = malloc(sizeof(struct data_t));
                if(cars[i] != NULL){
                    cars[i]->ano = answer->cars[i]->ano;
                    cars[i]->preco = answer->cars[i]->preco;
                    cars[i]->marca = (enum marca_t) answer->cars[i]->marca;
                    cars[i]->modelo = strdup(answer->cars[i]->modelo);
                    cars[i]->combustivel = (enum combustivel_t) answer->cars[i]->combustivel;
                }
            }
            cars[answer->n_cars] = NULL; 
        }
    }
    message_t__free_unpacked(answer, NULL);
    return cars;
}

int rlist_size(struct rlist_t *rlist){
    if(rlist == NULL){
        return -1;
    }
    MessageT message = MESSAGE_T__INIT;
    message.opcode = MESSAGE_T__OPCODE__OP_SIZE;
    message.c_type = MESSAGE_T__C_TYPE__CT_NONE;
    MessageT *answer = network_send_receive(rlist, &message);
    if(answer == NULL){
        return -1;
    }
    int size = -1;
    if(answer->opcode == MESSAGE_T__OPCODE__OP_SIZE + 1 &&
       answer->c_type == MESSAGE_T__C_TYPE__CT_RESULT){
        size = answer->result;
    }
    message_t__free_unpacked(answer, NULL);
    return size;
}

char **rlist_get_model_list(struct rlist_t *rlist){
    if(rlist == NULL){
        return NULL;
    }
    MessageT message = MESSAGE_T__INIT;;
    message.opcode = MESSAGE_T__OPCODE__OP_GETMODELS;
    message.c_type = MESSAGE_T__C_TYPE__CT_NONE;

    MessageT *answer = network_send_receive(rlist, &message);
    if(answer == NULL){
        return NULL;
    }
    char **models = NULL;
    if(answer->opcode == MESSAGE_T__OPCODE__OP_GETMODELS + 1 && answer->c_type == MESSAGE_T__C_TYPE__CT_MODEL &&
       answer->n_models > 0 && answer->models != NULL){
        models = malloc((answer->n_models + 1) * sizeof(char *));
        if(models != NULL){
            for(size_t i = 0; i < answer->n_models; i++){
                models[i] = strdup(answer->models[i]);
            }
            models[answer->n_models] = NULL; 
        }
    }
    message_t__free_unpacked(answer, NULL);
    return models;
}

int rlist_free_model_list(char **models){
    if(models == NULL){
        return -1;
    }
    for(size_t i = 0; models[i] != NULL; i++){
        free(models[i]);
    }
    free(models);
    return 0;
}

int rlist_order_by_year(struct rlist_t *rlist){
    if(rlist == NULL){
        return -1;
    }
    MessageT message = MESSAGE_T__INIT;
    message.opcode = MESSAGE_T__OPCODE__OP_GETLISTBYTEAR;
    message.c_type = MESSAGE_T__C_TYPE__CT_RESULT;
    message.result = -1; 
    
    MessageT *answer = network_send_receive(rlist, &message);
    if(answer == NULL){
        return -1;
    }
    int result = -1;
   
    if(answer->opcode == MESSAGE_T__OPCODE__OP_GETLISTBYTEAR + 1 &&
       answer->c_type == MESSAGE_T__C_TYPE__CT_LIST){
        result = 0;        
    }
    message_t__free_unpacked(answer, NULL);
    return result;
}