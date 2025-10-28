# Grupo 50 - Projeto 2

Projeto desenvolvido de acordo com as mensagens dos testes binários fornecidos.

| Comando                    | Mensagem de Pedido         | Mensagem de  Resposta                                  |
|----------------------------|----------------------------|-------------------------------------------------------|
| add                        | OP_ADD CT_DATA             | OP_ADD + 1 CT_NONE ou OP_ERROR CT_NONE                |
| get_by_marca               | OP_GET CT_MARCA            | OP_GET + 1 CT_DATA ou OP_ERROR CT_NONE                |
| get_by_year                | OP_GETLISTBYTEAR CT_RESULT | OP_GETLISTBYTEAR + 1 CT_LIST ou OP_ERROR CT_NONE      |
| get_model_list             | OP_GETMODELS CT_NONE       | OP_GETMODELS + 1 CT_MODEL ou OP_ERROR CT_NONE         |
| get_list_ordered_by_year   | OP_GETLISTBYTEAR CT_RESULT | OP_GETLISTBYTEAR + 1 CT_LIST ou OP_ERROR CT_NONE      |
| remove                     | OP_DEL CT_MODEL            | OP_DEL + 1 CT_NONE ou OP_ERROR CT_NONE                |
| size                       | OP_SIZE CT_NONE            | OP_SIZE + 1 CT_RESULT ou OP_ERROR CT_NONE             |
