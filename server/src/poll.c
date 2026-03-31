#include "poll.h"
#include "database.h"
#include "websocket.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void broadcast_poll_results(client_t *clients, int max_clients, pthread_mutex_t *clients_mutex) {
    int *results = NULL;
    int num_options = 0;
    
    if (db_get_poll_results(CURRENT_POLL_ID, &results, &num_options) != 0) {
        return;
    }
    
    char json_payload[1024];
    int offset = snprintf(json_payload, sizeof(json_payload), "{\"type\":\"update\",\"data\":[");
    
    for (int i = 0; i < num_options; i++) {
        offset += snprintf(json_payload + offset, sizeof(json_payload) - offset,
                           "%d%s", results[i], (i == num_options - 1) ? "" : ",");
    }
    snprintf(json_payload + offset, sizeof(json_payload) - offset, "]}");
    
    size_t len = strlen(json_payload);
    
    pthread_mutex_lock(clients_mutex);
    for (int i = 0; i < max_clients; i++) {
        if (clients[i].fd != -1 && clients[i].is_websocket && clients[i].authenticated) {
            ws_write_frame(clients[i].ssl, json_payload, len, WEBSOCKET_OPCODE_TEXT);
        }
    }
    pthread_mutex_unlock(clients_mutex);
    
    free(results);
}

void handle_vote(const char *username, int option_idx) {
    if (option_idx < 0 || option_idx > 3) return; // Basic validation
    if (!db_has_voted(username, CURRENT_POLL_ID)) {
        db_record_vote(username, CURRENT_POLL_ID, option_idx);
        char log_msg[256];
        snprintf(log_msg, sizeof(log_msg), "User %s voted for option %d", username, option_idx);
        db_log_event("VOTE", log_msg);
    }
}