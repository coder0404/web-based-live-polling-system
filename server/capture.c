#include "capture.h"
#include "websocket.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void init_capture(void) {
    // any init logic if needed
}

void broadcast_frame(client_t *clients, int max_clients, pthread_mutex_t *clients_mutex, const char *frame_data, size_t frame_len) {
    pthread_mutex_lock(clients_mutex);
    for (int i = 0; i < max_clients; i++) {
        if (clients[i].fd != -1 && clients[i].is_websocket && clients[i].authenticated) {
            // Binary frame for jpeg image
            ws_write_frame(clients[i].ssl, frame_data, frame_len, WEBSOCKET_OPCODE_BIN);
        }
    }
    pthread_mutex_unlock(clients_mutex);
}

void *capture_thread(void *arg) {
    capture_args_t *args = (capture_args_t *)arg;
    
    // Using grim to capture Wayland screen
    // Output png image to stdout since jpeg support is disabled
    while (1) {
        FILE *fp = popen("grim -t png -", "r");
        if (!fp) {
            usleep(100000); // 100ms
            continue;
        }
        
        // Read the entire image output
        size_t capacity = 1024 * 1024; // 1MB initial
        size_t len = 0;
        char *buffer = malloc(capacity);
        
        while (!feof(fp)) {
            if (len + 4096 > capacity) {
                capacity *= 2;
                buffer = realloc(buffer, capacity);
            }
            size_t r = fread(buffer + len, 1, 4096, fp);
            len += r;
        }
        pclose(fp);
        
        if (len > 0) {
            broadcast_frame(args->clients, args->max_clients, args->clients_mutex, buffer, len);
        }
        
        free(buffer);
        usleep(100000); // ~10fps max
    }
    
    return NULL;
}
