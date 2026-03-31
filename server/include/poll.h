#ifndef POLL_H
#define POLL_H

#include "network.h"
#include <pthread.h>

#define CURRENT_POLL_ID "poll_001"

typedef struct {
    client_t *clients;
    int max_clients;
    pthread_mutex_t *clients_mutex;
} poll_args_t;

void broadcast_poll_results(client_t *clients, int max_clients, pthread_mutex_t *clients_mutex);
void handle_vote(const char *username, int option_idx);

#endif