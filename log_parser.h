#ifndef LOG_PARSER_H
#define LOG_PARSER_H

#include <stdbool.h>
#include <stddef.h>

#include "strings.h"

typedef struct {
    String_View client_ip;
    String_View request_path;
    int status_code;
    long long response_bytes;
} Log_Entry;

bool parse_log_entry(Log_Entry *entry, const char *line, size_t line_len);

#endif // LOG_PARSER_H
