#
 # Projeto: Sistemas Distribuídos 2025/2026
 # Trabalho realizado por:
 # Martim Cardoso 61876
 # Miguel Mota 61878
 # Miguel Pereira 61798
 # Grupo 50
#
CC = gcc
CFLAGS = -Wall -Wextra -g -I./include
LDFLAGS = -lprotobuf-c

SRC_DIR = source
OBJ_DIR = object
LIB_DIR = lib
INC_DIR = include
BIN_DIR = binary

LIB_SRCS = $(SRC_DIR)/data.c $(SRC_DIR)/list.c
LIB_OBJS = $(OBJ_DIR)/data.o $(OBJ_DIR)/list.o
LIB_STATIC = $(LIB_DIR)/liblist.a

COMMON_SRCS = $(SRC_DIR)/message-private.c $(SRC_DIR)/sdmessage.pb-c.c
COMMON_OBJS = $(OBJ_DIR)/message-private.o $(OBJ_DIR)/sdmessage.pb-c.o

CLIENT_SRCS = $(SRC_DIR)/list_client.c $(SRC_DIR)/client_stub.c $(SRC_DIR)/network_client.c
CLIENT_OBJS = $(OBJ_DIR)/list_client.o $(OBJ_DIR)/client_stub.o $(OBJ_DIR)/network_client.o

SERVER_SRCS = $(SRC_DIR)/list_server.c $(SRC_DIR)/network_server.c $(SRC_DIR)/list_skel.c
SERVER_OBJS = $(OBJ_DIR)/list_server.o $(OBJ_DIR)/network_server.o $(OBJ_DIR)/list_skel.o

CLIENT_BIN = $(BIN_DIR)/list_client
SERVER_BIN = $(BIN_DIR)/list_server

all: liblist list_client list_server

$(OBJ_DIR) $(LIB_DIR) $(BIN_DIR):
	mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB_STATIC): $(LIB_OBJS) | $(LIB_DIR)
	ar -rcs $(LIB_STATIC) $(LIB_OBJS)

liblist: $(LIB_STATIC)

$(CLIENT_BIN): $(CLIENT_OBJS) $(COMMON_OBJS) $(LIB_STATIC) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(CLIENT_OBJS) $(COMMON_OBJS) -L$(LIB_DIR) -llist -o $(CLIENT_BIN) $(LDFLAGS)

list_client: $(CLIENT_BIN)

$(SERVER_BIN): $(SERVER_OBJS) $(COMMON_OBJS) $(LIB_STATIC) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(SERVER_OBJS) $(COMMON_OBJS) -L$(LIB_DIR) -llist -o $(SERVER_BIN) $(LDFLAGS)

list_server: $(SERVER_BIN)

clean:
	rm -f $(OBJ_DIR)/*.o
	rm -f $(LIB_STATIC)
	rm -f $(CLIENT_BIN) $(SERVER_BIN)

.PHONY: all liblist list_client list_server clean