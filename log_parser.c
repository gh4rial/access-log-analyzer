#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

#include "log_parser.h"
#include "strings.h"

static bool parse_number(const char *s, long *out)
{
    if (!s || !out) {
        return false;
    }

    errno = 0;

    char *endptr;
    long val = strtol(s, &endptr, 10);
    if (errno) {
        perror("strtol");
        return false;
    } else if (s == endptr) {
        fprintf(stderr, "ERROR: no valid numeric value found\n");
        return false;
    } else if (*endptr != '\0') {
        fprintf(stderr, "ERROR: trailing garbage\n");
        //fprintf(stderr, "Garbage: `%s`\n", endptr);
        return false;
    }

    *out = val;

    return true;
}

void print_log_entry(Log_Entry *entry)
{
    printf("Client IP: %.*s\n", (int)entry->client_ip.len, entry->client_ip.data);
    printf("Request path: %.*s\n", (int)entry->request_path.len, entry->request_path.data);
    printf("Status code: %d\n", entry->status_code);
    printf("Response bytes: %lld\n", entry->response_bytes);
}

// 192.168.1.10 - - [26/Dec/2026:10:00:00 +0530] "GET /index.html HTTP/1.1" 200 2048

bool parse_log_entry(Log_Entry *entry, const char *line, size_t line_len)
{
    if (!entry || !line || !line_len) {
        return false;
    }

    String_View log_line = string_view_from_parts(line, line_len);

    String_View client_ip = string_view_take_word(&log_line);

    String_View identity = string_view_take_word(&log_line);
    String_View user = string_view_take_word(&log_line);

    string_view_take_till(&log_line, '[');

    if (!string_view_consume(&log_line, '[')) {
        return false;
    }

    String_View timestamp = string_view_take_till(&log_line, ']');

    if (!string_view_consume(&log_line, ']')) {
        return false;
    }

    string_view_take_till(&log_line, '"');

    if (!string_view_consume(&log_line, '"')) {
        return false;
    }

    // skip request verb
    String_View method = string_view_take_word(&log_line);

    // collect request path
    String_View request_path = string_view_take_word(&log_line);

    // skip HTTP version
    String_View http_ver = string_view_take_till(&log_line, '"');

    if (!string_view_consume(&log_line, '"')) {
        return false;
    }

    String_View status_code_text = string_view_take_word(&log_line);
    String_View response_bytes_text = string_view_take_word(&log_line);

    // string_view_consume returns false when character not found
    // no need to check return value since line ending is consumed only if present
    string_view_consume(&log_line, '\r');
    string_view_consume(&log_line, '\n');

    if (log_line.len) {
        return false;
    }

    if (!client_ip.len || !identity.len || !user.len ||
            !timestamp.len || !method.len || !request_path.len ||
            !http_ver.len || !status_code_text.len || !response_bytes_text.len) {
        return false;
    }

    //printf("%.*s\n", (int)status_code_text.len, status_code_text.data);

    String tmp = {0};
    if (!string_view_to_string(&tmp, status_code_text)) {
        free(tmp.items);
        return false;
    }

    long status_code;
    if (!parse_number(tmp.items, &status_code)) {
        free(tmp.items);
        return false;
    }

    tmp.len = 0;

    //printf("%.*s\n", (int)response_bytes_text.len, response_bytes_text.data);

    if (!string_view_to_string(&tmp, response_bytes_text)) {
        free(tmp.items);
        return false;
    }

    long response_bytes;
    if (!parse_number(tmp.items, &response_bytes)) {
        free(tmp.items);
        return false;
    }

    if (status_code < 100 || status_code > 599 || response_bytes < 0) {
        free(tmp.items);
        return false;
    }

    entry->client_ip = client_ip;
    entry->request_path = request_path;
    entry->status_code = status_code;
    entry->response_bytes = response_bytes;

    free(tmp.items);

    return true;
}
