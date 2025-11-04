/**
 * Projeto: Sistemas Distribuídos 2025/2026
 * Trabalho realizado por:
 * Martim Cardoso 61876
 * Miguel Mota 61878
 * Miguel Pereira 61798
 * Grupo 50
 */

#include "list_skel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <data.h>


struct list_t *list_skel_init() {
    struct list_t *list = list_create();
    if (list == NULL) {
        return NULL;
    }
    return list;
}

int list_skel_destroy(struct list_t *list) {
    if (list == NULL)
        return -1;
    return list_destroy(list);
}

int invoke(MessageT *msg, struct list_t *list) {  
    if (msg == NULL || list == NULL) return -1;

    switch (msg->opcode) {
        
        case MESSAGE_T__OPCODE__OP_ADD:
            if (msg->c_type != MESSAGE_T__C_TYPE__CT_DATA || msg->data == NULL) {
                msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
                return -1;
            }
            
            struct data_t *car = data_create(msg->data->ano,
                                             msg->data->preco,
                                             (enum marca_t) msg->data->marca,
                                             msg->data->modelo,
                                             (enum combustivel_t) msg->data->combustivel);

            if (list_add(list, car) == 0) {
                msg->opcode += 1; 
                msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
            } else {
                data_destroy(car);
                msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
            }
            break;

        case MESSAGE_T__OPCODE__OP_DEL:
            if (msg->c_type != MESSAGE_T__C_TYPE__CT_MODEL ||
                msg->models == NULL) {
                msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
                return -1;
            }
                msg->result = list_remove_by_model(list, msg->models[0]);
                if (msg->result == 0) { 
                    msg->opcode += 1;
                    msg->c_type = MESSAGE_T__C_TYPE__CT_RESULT;

                } else {
                    msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                    msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
                }
            break;

        case MESSAGE_T__OPCODE__OP_SIZE:
            msg->result = list_size(list);
            if (msg->result < 0) {
                msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
            } else {
                msg->opcode += 1;
                msg->c_type = MESSAGE_T__C_TYPE__CT_RESULT;
            }
            break;

        case MESSAGE_T__OPCODE__OP_GETMODELS:
            msg->models = list_get_model_list(list);
            if (msg->models == NULL) {
                msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
            } else {
                int count = 0;
                while (msg->models[count] != NULL) count++;
                msg->n_models = count;
                msg->opcode += 1;
                msg->c_type = MESSAGE_T__C_TYPE__CT_MODEL;
            }
            break;

        case MESSAGE_T__OPCODE__OP_GETLISTBYTEAR: 
            if(msg->result < 0){
                if(list_order_by_year(list) != 0){
                    msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                    msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
                    break;   
                }    
            }
                struct data_t **cars = list_get_by_year(list, msg->result);
                if (cars == NULL) {
                    msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                    msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
                } else {
                    int count = 0;
                    while (cars[count] != NULL) count++;
                    Data **cars_data = malloc(count * sizeof(Data*));
                    for (int i = 0; i < count; i++) {
                        cars_data[i] = malloc(sizeof(Data));
                        data__init(cars_data[i]);
                        cars_data[i]->ano = cars[i]->ano;
                        cars_data[i]->preco = cars[i]->preco;
                        cars_data[i]->marca = (Marca) cars[i]->marca;
                        cars_data[i]->modelo = strdup(cars[i]->modelo);
                        cars_data[i]->combustivel = (Combustivel) cars[i]->combustivel;
                    }
                    for (int i = 0; i < count; i++) {
                        data_destroy(cars[i]);
                    }
                    free(cars);
                    msg->cars = cars_data;
                    msg->n_cars = count;
                    msg->opcode += 1;
                    msg->c_type = MESSAGE_T__C_TYPE__CT_LIST; 
                }
                break;

        case MESSAGE_T__OPCODE__OP_GET:
            if (msg->c_type == MESSAGE_T__C_TYPE__CT_MARCA) {
                enum marca_t marca = (enum marca_t) msg->result;
                struct data_t *car = list_get_by_marca(list, marca);
                if (car == NULL) {
                    msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                    msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
                } else {
                    msg->data = malloc(sizeof(Data));
                    data__init(msg->data);
                    msg->data->ano = car->ano;
                    msg->data->preco = car->preco;
                    msg->data->marca = (Marca) car->marca;
                    msg->data->modelo = strdup(car->modelo);
                    msg->data->combustivel = (Combustivel) car->combustivel;
                    data_destroy(car);
                    msg->opcode += 1; 
                    msg->c_type = MESSAGE_T__C_TYPE__CT_DATA;
                }
            }
            else {
                msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
                msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
            }
            break;

        default:
            msg->opcode = MESSAGE_T__OPCODE__OP_ERROR;
            msg->c_type = MESSAGE_T__C_TYPE__CT_NONE;
            break;
    }

    return 0;
}