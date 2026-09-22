#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sqlite3.h>

/* Convert a C string pointer to a managed Mire string.
   The input is a const char* from SQLite (valid until next step/finalize).
   Returns a managed Mire string (owned by caller, will be freed by Mire GC). */
char* mire_sqlite_text_to_str(const char* cstr) {
    if (!cstr) return NULL;
    size_t len = strlen(cstr);
    char *result = malloc(24 + len + 1);
    if (!result) return NULL;
    *(int32_t*)result = 1;
    *(int64_t*)(result + 4) = (int64_t)len;
    *(int64_t*)(result + 12) = (int64_t)len;
    memcpy(result + 24, cstr, len + 1);
    return result + 24;
}

/* Read a line from stdin (for mireLSP) */
char* mire_stdin_read_line(void) {
    char *buf = NULL;
    size_t cap = 0;
    ssize_t len = 0;
    int c;
    while ((c = fgetc(stdin)) != EOF && c != '\n') {
        if (c == '\r') continue;
        if ((size_t)len + 1 >= cap) {
            cap = cap ? cap * 2 : 256;
            char *new_buf = realloc(buf, cap);
            if (!new_buf) { free(buf); return NULL; }
            buf = new_buf;
        }
        buf[len++] = (char)c;
    }
    if (c == EOF && len == 0) {
        if (!buf) buf = malloc(1);
        buf[0] = '\0';
        return buf;
    }
    if (!buf) buf = malloc(1);
    buf[len] = '\0';
    return buf;
}

/* Read exactly N bytes from stdin */
char* mire_stdin_read_bytes(int n) {
    char *buf = malloc(n + 1);
    if (!buf) return NULL;
    int total = 0;
    while (total < n) {
        int r = fread(buf + total, 1, n - total, stdin);
        if (r <= 0) break;
        total += r;
    }
    buf[total] = '\0';
    return buf;
}

/* Write string to stdout */
void mire_stdout_write(const char *data) {
    if (!data) return;
    fwrite(data, 1, strlen(data), stdout);
    fflush(stdout);
}

/* JSON helpers for mireLSP */
char* mire_json_get_string(const char *json, const char *key) {
    char pattern[256];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    const char *pos = strstr(json, pattern);
    if (!pos) {
        char *empty = malloc(1);
        empty[0] = '\0';
        return empty;
    }
    pos += strlen(pattern);
    while (*pos == ' ' || *pos == ':') pos++;
    if (*pos != '"') {
        char *empty = malloc(1);
        empty[0] = '\0';
        return empty;
    }
    pos++;
    const char *end = pos;
    while (*end && *end != '"') {
        if (*end == '\\') end++;
        end++;
    }
    int len = (int)(end - pos);
    char *val = malloc(len + 1);
    memcpy(val, pos, len);
    val[len] = '\0';
    return val;
}

long mire_json_get_int(const char *json, const char *key) {
    char pattern[256];
    snprintf(pattern, sizeof(pattern), "\"%s\"", key);
    const char *pos = strstr(json, pattern);
    if (!pos) return -1;
    pos += strlen(pattern);
    while (*pos == ' ' || *pos == ':') pos++;
    return strtol(pos, NULL, 10);
}

/* Simple test function */
long test_add(long a, long b) {
    return a + b;
}
