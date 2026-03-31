#ifndef NETWORK_H
#define NETWORK_H

#include <openssl/ssl.h>
#include <openssl/err.h>
#include <sys/epoll.h>
#include <netinet/in.h>

#define MAX_EVENTS 1024
#define PORT 8443

typedef struct {
    int fd;
    SSL *ssl;
    int is_websocket;
    int authenticated;
    int handshake_done;
    // Buffer for partial frames or congestion holding
    unsigned char *write_buf;
    size_t write_buf_len;
    size_t write_buf_sent;
} client_t;

int create_and_bind(int port);
int make_socket_non_blocking(int sfd);
SSL_CTX *create_ssl_context(void);
void configure_ssl_context(SSL_CTX *ctx);

#endif
