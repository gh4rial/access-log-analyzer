#ifndef STATS_H
#define STATS_H

#include <stdbool.h>

#include "hash_table.h"
#include "log_parser.h"

#define HTTP_STATUS_MIN 100
#define HTTP_STATUS_MAX 599
#define HTTP_STATUS_COUNT (HTTP_STATUS_MAX - HTTP_STATUS_MIN + 1)

typedef struct {
    long total_valid_requests;
    long total_response_bytes;
    long status_code_freqs[HTTP_STATUS_COUNT];
    Hash_Table client_ip_freqs;
    Hash_Table request_path_freqs;
    long malformed_line_count;
} Log_Stats;

bool log_stats_init(Log_Stats *stats);
bool log_stats_update(Log_Stats *stats, const Log_Entry *entry);
void log_stats_destroy(Log_Stats *stats);

#endif // STATS_H
