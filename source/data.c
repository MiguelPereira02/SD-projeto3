/**
 * Projeto: Sistemas Distribuídos 2025/2026
 * Trabalho realizado por:
 * Martim Cardoso 61876
 * Miguel Mota 61878
 * Miguel Pereira 61798
 * Grupo 50
 */

#include "data.h"
#include <stdlib.h>
#include <string.h> 

struct data_t *data_create(int ano, float preco, enum marca_t marca, const char *modelo, enum combustivel_t combustivel){
    struct data_t *data = malloc(sizeof(struct data_t));
    if (data == NULL)
        return NULL;
    data->modelo = malloc((strlen(modelo) + 1) * sizeof(char));
    if (!data->modelo)
    {
        free(data);
        return NULL;
    }
    data->ano = ano;
    data->preco = preco;
    data->marca = marca;
    strcpy(data->modelo, modelo);
    data->combustivel = combustivel;

    return data;
}

    
int data_destroy(struct data_t *data){
    if (data == NULL)
        return -1;
    free(data->modelo);
    free(data);
    return 0;
}

    
struct data_t *data_dup(struct data_t *data){
    if (data == NULL)
        return NULL;
    return data_create(data->ano, data->preco, data->marca, data->modelo, data->combustivel);
}

    
int data_replace(struct data_t *data, int ano, float preco, enum marca_t marca, const char *modelo, enum combustivel_t combustivel){
    if (data == NULL || modelo == NULL)
        return -1;
    if(strcmp(data->modelo, modelo) != 0){ 
        free(data->modelo);
        data->modelo = malloc((strlen(modelo) + 1) * sizeof(char));
        if (!data->modelo)
            return -1;
        strcpy(data->modelo, modelo);
    }
    data->ano = ano;
    data->preco = preco;
    data->marca = marca;
    data->combustivel = combustivel;

    return 0;
}



