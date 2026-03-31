#ifndef CAPTURE_H
#define CAPTURE_H

#include <pthread.h>
#include "network.h"

typedef struct {
    client_t *clients;
    int max_clients;
    pthread_mutex_t *clients_mutex;
} capture_args_t;

void init_capture(void);
void *capture_thread(void *arg);

#endif
