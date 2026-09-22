#include <sqlite3.h>
#include <stdint.h>
#include <string.h>

/*
 * Stable, scalar ABI for Mire.  The public Mire module deliberately avoids
 * exposing sqlite3's out-parameters and callback ABI, which are easy to
 * declare incorrectly in a language-level FFI.
 */
void *mire_sqlite_open(const char *path) {
    sqlite3 *database = NULL;
    if (sqlite3_open(path, &database) != SQLITE_OK) {
        if (database != NULL) sqlite3_close(database);
        return NULL;
    }
    return database;
}

int64_t mire_sqlite_close(void *database) {
    return database == NULL ? SQLITE_MISUSE : sqlite3_close((sqlite3 *)database);
}

int64_t mire_sqlite_exec(void *database, const char *sql) {
    if (database == NULL) return SQLITE_MISUSE;
    return sqlite3_exec((sqlite3 *)database, sql, NULL, NULL, NULL);
}

const char *mire_sqlite_first_text(void *database, const char *sql) {
    static char value[4096];
    sqlite3_stmt *statement = NULL;
    value[0] = '\0';
    if (database == NULL) return value;
    if (sqlite3_prepare_v2((sqlite3 *)database, sql, -1, &statement, NULL) != SQLITE_OK) {
        return value;
    }
    if (sqlite3_step(statement) == SQLITE_ROW) {
        const unsigned char *text = sqlite3_column_text(statement, 0);
        if (text != NULL) {
            strncpy(value, (const char *)text, sizeof(value) - 1);
            value[sizeof(value) - 1] = '\0';
        }
    }
    sqlite3_finalize(statement);
    return value;
}

int64_t mire_sqlite_record_run(const char *path, const char *family,
                               int64_t ok, int64_t err, int64_t ram_mb,
                               int64_t time_ms, const char *recorded_at) {
    sqlite3 *database = NULL;
    sqlite3_stmt *statement = NULL;
    const char *create_sql = "CREATE TABLE IF NOT EXISTS test_runs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, family TEXT NOT NULL,"
        "ok INTEGER NOT NULL, err INTEGER NOT NULL, ram_mb INTEGER NOT NULL,"
        "time_ms INTEGER NOT NULL, recorded_at TEXT NOT NULL)";
    const char *insert_sql = "INSERT INTO test_runs "
        "(family, ok, err, ram_mb, time_ms, recorded_at) VALUES (?, ?, ?, ?, ?, ?)";
    if (sqlite3_open(path, &database) != SQLITE_OK) goto fail;
    if (sqlite3_exec(database, create_sql, NULL, NULL, NULL) != SQLITE_OK) goto fail;
    if (sqlite3_prepare_v2(database, insert_sql, -1, &statement, NULL) != SQLITE_OK) goto fail;
    sqlite3_bind_text(statement, 1, family, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(statement, 2, ok);
    sqlite3_bind_int64(statement, 3, err);
    sqlite3_bind_int64(statement, 4, ram_mb);
    sqlite3_bind_int64(statement, 5, time_ms);
    sqlite3_bind_text(statement, 6, recorded_at, -1, SQLITE_TRANSIENT);
    if (sqlite3_step(statement) != SQLITE_DONE) goto fail;
    sqlite3_finalize(statement);
    sqlite3_close(database);
    return 1;
fail:
    if (statement != NULL) sqlite3_finalize(statement);
    if (database != NULL) sqlite3_close(database);
    return 0;
}

const char *mire_sqlite_latest(const char *path) {
    static char value[4096];
    sqlite3 *database = NULL;
    sqlite3_stmt *statement = NULL;
    value[0] = '\0';
    if (sqlite3_open(path, &database) != SQLITE_OK) goto done;
    if (sqlite3_prepare_v2(database,
            "SELECT recorded_at FROM test_runs ORDER BY id DESC LIMIT 1",
            -1, &statement, NULL) != SQLITE_OK) goto done;
    if (sqlite3_step(statement) == SQLITE_ROW) {
        const unsigned char *text = sqlite3_column_text(statement, 0);
        if (text != NULL) {
            strncpy(value, (const char *)text, sizeof(value) - 1);
            value[sizeof(value) - 1] = '\0';
        }
    }
done:
    if (statement != NULL) sqlite3_finalize(statement);
    if (database != NULL) sqlite3_close(database);
    return value;
}
