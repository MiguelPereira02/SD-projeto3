/**
 * Projeto: Sistemas Distribuídos 2025/2026
 * Trabalho realizado por:
 * Martim Cardoso 61876
 * Miguel Mota 61878
 * Miguel Pereira 61798
 * Grupo 50
 */

#include "message-private.h"
#include <stdio.h>
#include <unistd.h>
#include <errno.h>

int write_all(int sock, void *buf, int len) {
    int bufsize = len;
    while(len>0) {
        int res = write(sock, buf, len);
        if(res<0) {
            if(errno==EINTR) continue;
            return res;
        }
        if(res==0) return res;
        buf += res;
        len -= res;
    }
    return bufsize;
}

int read_all(int sock, void *buf, int len) {
    int bufsize = len;
    while(len>0) {
        int res = read(sock, buf, len);
        if(res<0) {
            if(errno==EINTR) continue;
            return res;
        }
        if(res==0) return res;
        buf += res;
        len -= res;
    }
    return bufsize;
}
