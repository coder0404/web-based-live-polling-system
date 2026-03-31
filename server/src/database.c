#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

sqlite3 *db = NULL;

int db_init(const char *db_path) {
    if (sqlite3_open_v2(db_path, &db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX, NULL) != SQLITE_OK) {
        fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        return -1;
    }

    const char *sql_syslogs = 
        "CREATE TABLE IF NOT EXISTS syslogs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
        "event_type TEXT,"
        "message TEXT);";
        
    const char *sql_votes = 
        "CREATE TABLE IF NOT EXISTS votes ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,"
        "username TEXT,"
        "poll_id TEXT,"
        "option_idx INTEGER,"
        "UNIQUE(username, poll_id));";

    char *err_msg = 0;
    if (sqlite3_exec(db, sql_syslogs, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error in syslogs table: %s\n", err_msg);
        sqlite3_free(err_msg);
        return -1;
    }

    if (sqlite3_exec(db, sql_votes, 0, 0, &err_msg) != SQLITE_OK) {
        fprintf(stderr, "SQL error in votes table: %s\n", err_msg);
        sqlite3_free(err_msg);
        return -1;
    }

    return 0;
}

void db_log_event(const char *event_type, const char *message) {
    if (!db) return;
    const char *sql = "INSERT INTO syslogs (event_type, message) VALUES (?, ?);";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, event_type, -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, message, -1, SQLITE_TRANSIENT);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    } else {
        fprintf(stderr, "Failed to prepare db_log_event statement\n");
    }
}

void db_record_vote(const char *username, const char *poll_id, int option_idx) {
    if (!db) return;
    const char *sql = "INSERT INTO votes (username, poll_id, option_idx) VALUES (?, ?, ?);";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, username, -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, poll_id, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 3, option_idx);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    } else {
        fprintf(stderr, "Failed to prepare db_record_vote statement\n");
    }
}

int db_get_poll_results(const char *poll_id, int **results_out, int *num_options) {
    if (!db) return -1;
    
    int max_opt = -1;
    const char *sql_max = "SELECT MAX(option_idx) FROM votes WHERE poll_id = ?;";
    sqlite3_stmt *stmt_max;
    if (sqlite3_prepare_v2(db, sql_max, -1, &stmt_max, 0) == SQLITE_OK) {
        sqlite3_bind_text(stmt_max, 1, poll_id, -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt_max) == SQLITE_ROW) {
            max_opt = sqlite3_column_int(stmt_max, 0);
        }
        sqlite3_finalize(stmt_max);
    }
    
    int opts = (max_opt >= 0) ? (max_opt + 1) : 4; 
    if (opts < 4) opts = 4;
    *num_options = opts;
    
    int *res = calloc(opts, sizeof(int));
    *results_out = res;
    
    const char *sql = "SELECT option_idx, COUNT(*) FROM votes WHERE poll_id = ? GROUP BY option_idx;";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, poll_id, -1, SQLITE_TRANSIENT);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int idx = sqlite3_column_int(stmt, 0);
            int count = sqlite3_column_int(stmt, 1);
            if (idx >= 0 && idx < opts) {
                res[idx] = count;
            }
        }
        sqlite3_finalize(stmt);
    }
    return 0;
}

int db_has_voted(const char *username, const char *poll_id) {
    if (!db) return 0;
    int voted = 0;
    const char *sql = "SELECT 1 FROM votes WHERE username = ? AND poll_id = ? LIMIT 1;";
    sqlite3_stmt *stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, username, -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, poll_id, -1, SQLITE_TRANSIENT);
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            voted = 1;
        }
        sqlite3_finalize(stmt);
    }
    return voted;
}

void db_close(void) {
    if (db) {
        sqlite3_close(db);
        db = NULL;
    }
}