#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

extern sqlite3 *db;

int db_init(const char *db_path);
void db_close(void);
void db_log_event(const char *event_type, const char *message);
void db_record_vote(const char *username, const char *poll_id, int option_idx);
int  db_get_poll_results(const char *poll_id, int **results_out, int *num_options);
int db_has_voted(const char *username, const char *poll_id);

#endif