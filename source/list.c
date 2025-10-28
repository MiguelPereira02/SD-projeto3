/**
 * Projeto: Sistemas Distribuídos 2025/2026
 * Trabalho realizado por:
 * Martim Cardoso 61876
 * Miguel Mota 61878
 * Miguel Pereira 61798
 * Grupo 50
 */

#include "list.h"
#include "list-private.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


struct list_t *list_create(){
   
    struct list_t *list = malloc(sizeof(struct list_t));
    if (list == NULL)
        return NULL;

    list->size = 0;
    list->head = NULL;
    return list;
}


int list_destroy(struct list_t *list){
    if (list == NULL)
        return -1;

    struct car_t *current = list->head;
    struct car_t *next;

    while (current != NULL){

        next = current->next;
        data_destroy(current->data);
        free(current);
        current = next;
    }

    free(list);
    return 0;
}


int list_add(struct list_t *list, struct data_t *car){
    if (list == NULL || car == NULL)
        return -1;

    struct car_t *new_car = malloc(sizeof(struct car_t));
    if (new_car == NULL)
        return -1;

    new_car->data = car;
    new_car->next = NULL;

    if (list->head == NULL)
        list->head = new_car;
    
    else{
        struct car_t *current = list->head;
        while (current->next != NULL)
            current = current->next;

        current->next = new_car;
    }

    list->size++;
    return 0;
}

int list_remove_by_model(struct list_t *list, const char *modelo){
    if (list == NULL || modelo == NULL)
        return -1;

    if (list->head == NULL) {
        return 0;
    }
    struct car_t *current = list->head;
    struct car_t *previous = NULL;
    while (current != NULL){
        if (strcmp(current->data->modelo, modelo) == 0){
            if (previous == NULL)
                list->head = current->next;
            else
                previous->next = current->next;

            data_destroy(current->data);
            free(current);
            list->size--;
            return 0; 
        }
        previous = current;
        current = current->next;
    }
    return 1; 
}


struct data_t *list_get_by_marca(struct list_t *list, enum marca_t marca){
    if(list == NULL || list->head == NULL)
        return NULL;

    struct car_t *current = list->head;
    while(current != NULL){
        if(current->data->marca == marca)
            return data_dup(current->data); 

        current = current->next;
    }
    return NULL;
}

struct data_t **list_get_by_year(struct list_t *list, int ano){
    if (list == NULL || list->head == NULL)
        return NULL;

    struct data_t **result = NULL;
    if(ano < 0){
        result = malloc((list->size + 1) * sizeof(struct data_t *));
    }
    else{
        int count = 0;
        struct car_t *current = list->head;
        while (current != NULL) {
            if (current->data->ano == ano){
                count++;
                current = current->next;
            }       
        }
    result = malloc((count + 1) * sizeof(struct data_t *));
    }
    if (result == NULL)
        return NULL;
    int i = 0;
    struct car_t *current = list->head;
    while (current != NULL) {
        if (current->data->ano == ano || ano < 0) {
            result[i] = data_dup(current->data);
            i++;
        }
        current = current->next;
    }
    result[i] = NULL; 
    return result;
}


int list_order_by_year(struct list_t *list){
    if (list == NULL)
        return -1;

    if (list->head == NULL)
        return 0;

    int troca;
    struct car_t *current;

    do{
        current = list->head;
        troca = 0;  
        while (current->next != NULL) {
            if (current->data->ano > current->next->data->ano) {
                struct data_t *temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                troca = 1;
            }
            current = current->next;
        }
    } while (troca); 

    return 0;
}


int list_size(struct list_t *list){
    if (list == NULL)
        return -1;
    return list->size;
}   


char**list_get_model_list(struct list_t *list){
    if (list == NULL)
        return NULL;

    char **models = malloc((list->size + 1) * sizeof(char *));
    if (models == NULL)
        return NULL;

    struct car_t *current = list->head;
    int i = 0;
    while (current != NULL) {
        models[i] = malloc((strlen(current->data->modelo) + 1) * sizeof(char));
        strcpy(models[i], current->data->modelo);
        i++;
        current = current->next;
    }
    models[i] = NULL; 

    return models;
}

int list_free_model_list(char **models){
    if (models == NULL)
        return -1;

    for (int i = 0; models[i] != NULL; i++)
        free(models[i]);

    free(models);
    return 0;
}

