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
#include "data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <signal.h>

const char *marca_to_string(enum marca_t marca) {
    switch(marca) {
        case MARCA_TOYOTA: return "TOYOTA";
        case MARCA_BMW: return "BMW";
        case MARCA_RENAULT: return "RENAULT";
        case MARCA_AUDI: return "AUDI";
        case MARCA_MERCEDES: return "MERCEDES";
        default: return NULL;
    }
}

const char *combustivel_to_string(enum combustivel_t comb) {
    switch(comb) {
        case COMBUSTIVEL_GASOLINA: return "GASOLINA";
        case COMBUSTIVEL_GASOLEO: return "GASOLEO";
        case COMBUSTIVEL_ELETRICO: return "ELETRICO";
        case COMBUSTIVEL_HIBRIDO: return "HIBRIDO";
        default: return NULL;
    }
}

void client_add(struct rlist_t *rlist) {
    char *modelo = strtok(NULL, " ");
    if (modelo == NULL) {
        printf("Uso: add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
        return;
    }
    modelo[strcspn(modelo, "\n")] = 0;

    char* ano_str = strtok(NULL, " ");
    if (ano_str == NULL) {
        printf("Uso: add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
        return;
    }
    int ano = atoi(ano_str);
    if(ano <= 0){
        printf("Ano inválido. Por favor introduza um ano válido.\n");
        return;
    }

    char* preco_str = strtok(NULL, " ");
    if (preco_str == NULL) {
        printf("Uso: add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
        return;
    }
    float preco = atof(preco_str);
    if(preco <= 0){
        printf("Preço inválido. Por favor introduza um preço válido.\n");
        return;
    }

    char* marca_str = strtok(NULL, " ");
    if (marca_str == NULL) {
        printf("Uso: add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
        return;
    }
    int marca_num = atoi(marca_str);
    if (marca_num < 0 || marca_num > 4) {
        printf("Marca inválida. Por favor introduza um número entre 0-4.\n");
        return;
    }
    enum marca_t marca = (enum marca_t)marca_num;

    char* combustivel_str = strtok(NULL, " ");
    if (combustivel_str == NULL) {
        printf("Uso: add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
        return;
    }
    int combustivel_num;
    if (strcmp(combustivel_str, "0\n") == 0) {
       combustivel_num = 0;
    }
    else {
        combustivel_num = atoi(combustivel_str);
        if (combustivel_num == 0){
            printf("Uso : add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
            return;
        }
        else if (combustivel_num < 1 || combustivel_num > 3) {
        printf("Combustível inválido. Por favor introduza um número entre 0-3.\n");
        return;
        }
    }
    enum combustivel_t combustivel = (enum combustivel_t)combustivel_num;

    char *extra = strtok(NULL, " ");
    if (extra != NULL) {
        printf("Uso: add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
        return;
    }

    struct data_t *data = data_create(ano, preco, marca, modelo, combustivel);
    if (data == NULL) {
        printf("Erro ao criar dados.\n");
        return;
    }
   if (rlist_add(rlist, data) == 0) {
        printf("Carro adicionado com sucesso.\n");
    } else {
        printf("Erro ao adicionar carro.\n");
    }
    data_destroy(data);
}

void client_remove_model(struct rlist_t *rlist) {
    char *modelo = strtok(NULL, " ");
    if (modelo == NULL) {
        printf("Uso: remove <modelo>\n");
        return;
    }
    modelo[strcspn(modelo, "\n")] = 0;
    int result = rlist_remove_by_model(rlist, modelo);
    if (result == 1) {
        printf("Carro não encontrado.\n");
    } else if (result == 0) {
        printf("Carro removido com sucesso.\n");
    } else {
        printf("Erro ao remover carro.\n");
    }
}

void client_get_by_year(struct rlist_t *rlist) {
    char* arg = strtok(NULL, " ");
    if (arg == NULL) {
        printf("Uso: get_by_year <ano>\n");
        return;
    }
    int ano = atoi(arg);
    if(ano <= 0){
        printf("Ano inválido. Por favor introduza um ano válido.\n");
        return;
    }
    struct data_t **cars = rlist_get_by_year(rlist, ano);
    if (cars == NULL) {
        printf("Erro ao obter carros por ano.\n");
        return;
    }
    printf("Carros do ano %d:\n", ano);
    for (int i = 0; cars[i] != NULL; i++) {
        printf(" Preço: %.2f, Marca: %s, Modelo: %s,  Combustível: %s\n",
               cars[i]->preco, marca_to_string(cars[i]->marca), cars[i]->modelo, combustivel_to_string(cars[i]->combustivel));
        data_destroy(cars[i]);
    }
    free(cars);
}

void client_get_by_marca(struct rlist_t *rlist) {
    char* arg = strtok(NULL, " ");
    if (arg == NULL) {
        printf("Uso: get_by_marca <marca:0-4>\n");
        return;
    }
    
    for (int i = 0; arg[i] != '\0'; i++) {
        if (!isdigit((unsigned char)arg[i]) && arg[i] != '\n') {
            printf("Uso: get_by_marca <marca:0-4>\n");
            return;
        }
    }

    int marca_num = atoi(arg);
    if (marca_num < 0 || marca_num > 4) {
        printf("Marca inválida. Por favor introduza um número entre 0-4.\n");
        return;
    }
    enum marca_t marca = (enum marca_t)marca_num;

    struct data_t *car = rlist_get_by_marca(rlist, marca);
    if (car == NULL) {
        printf("Carro não encontrado para a marca introduzida.\n");
        return;
    }

    printf("Carro da marca %s:\n", marca_to_string(car->marca));
    printf(" Ano: %d, Preço: %.2f, Modelo: %s, Combustível: %s\n",
           car->ano, car->preco, car->modelo, combustivel_to_string(car->combustivel));
    data_destroy(car);
}

void client_size(struct rlist_t *rlist) {
    int size = rlist_size(rlist);
    if (size < 0) {
        printf("Erro ao obter tamanho da lista.\n");
    } else {
        printf("Número de carros na lista: %d\n", size);
    }
}

void client_get_model_list(struct rlist_t *rlist) {
    char **models = rlist_get_model_list(rlist);
    if (models == NULL) {
        printf("Erro ao obter lista de modelos.\n");
        return;
    }
    printf("Lista de modelos:\n");
    for (int i = 0; models[i] != NULL; i++) {
        printf(" %s\n", models[i]);
    }
    rlist_free_model_list(models);
}

void client_get_list_ordered_by_year(struct rlist_t *rlist) {
    struct data_t **cars = rlist_get_by_year(rlist,-1);
    if (cars == NULL) {
        printf("Erro ao obter carros por ano.\n");
        return;
    }
    printf("Carros:\n");
    for (int i = 0; cars[i] != NULL; i++) {
        printf(" Preço: %.2f, Marca: %s, Modelo: %s,  Combustível: %s, Ano: %d\n",
               cars[i]->preco, marca_to_string(cars[i]->marca), cars[i]->modelo, combustivel_to_string(cars[i]->combustivel), cars[i]->ano);
        data_destroy(cars[i]);
    }
    free(cars);
}

void interactive_client(struct rlist_t *rlist) {
    char input[100];
    char *command;

    printf("Ligado a %s\n", rlist->server_address);
    printf("Comandos disponíveis:\n");
    printf(" add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
    printf(" remove <modelo>\n");
    printf(" get_by_marca <marca:0-4>\n");
    printf(" get_by_year <ano>\n");
    printf(" get_list_ordered_by_year\n");
    printf(" size\n");
    printf(" get_model_list\n");
    printf(" help\n");
    printf(" quit\n");

    while (1) {
        printf("Command: ");
        fgets(input, sizeof(input), stdin);
        command = strtok(input, " ");

        size_t len = strlen(command);
        if (len > 0 && command[len - 1] == '\n') {
            command[len - 1] = '\0';
        }       

        if (command == NULL) {
            printf("Leitura do comando falhou. Por favor introduza um novo comando.\n");
        }
        else {
            if (strcmp(command, "add") == 0) {
                client_add(rlist);
            }
            else if(strcmp(command, "remove") == 0) {
                client_remove_model(rlist);
            }
            else if(strcmp(command, "get_by_year") == 0) {
                client_get_by_year(rlist);
            }
            else if(strcmp(command, "get_by_marca") == 0) {
                client_get_by_marca(rlist);
            }
            else if(strcmp(command, "get_list_ordered_by_year") == 0) {
                client_get_list_ordered_by_year(rlist);
            }
            else if(strcmp(command, "size") == 0) {
                client_size(rlist);
            }
            else if(strcmp(command, "get_model_list") == 0) {
                client_get_model_list(rlist);
            }
            else if(strcmp(command, "help") == 0) {
                printf("Comandos disponíveis:\n");
                printf(" add <modelo> <ano> <preco> <marca:0-4> <combustivel:0-3>\n");
                printf(" remove <modelo>\n");
                printf(" get_by_marca <marca:0-4>\n");
                printf(" get_by_year <ano>\n");
                printf(" get_list_ordered_by_year\n");
                printf(" size\n");
                printf(" get_model_list\n");
                printf(" help\n");
                printf(" quit\n");
            }
            else if(strcmp(command, "quit") == 0) {
                rlist_disconnect(rlist);
                break;
            }
            else {
                printf("Comando inválido. Por favor introduza um comando válido.\n");
            }
        }
    }
    printf("A encerrar a área cliente...\n");
    printf("Obrigado.\n");
}

int main(int argc, char **argv) {

    signal(SIGPIPE, SIG_IGN);

    if (argc != 2) {
        printf("Demasiados argumentos. %s\n", argv[0]);
        return 1;
    }

    struct rlist_t *rlist = rlist_connect(argv[1]);
    if (rlist == NULL) {
        printf("Erro ao conectar ao servidor %s\n", argv[1]);
        return 1;
    }

    interactive_client(rlist);
}

