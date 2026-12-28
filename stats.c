#include <limits.h>
#include <stdlib.h>

#include "log_parser.h"
#include "stats.h"

bool log_stats_init(Log_Stats *stats)
{
    if (!stats) {
        return false;
    }

    *stats = (Log_Stats){0};

    if (!ht_init(&stats->client_ip_freqs)) {
        return false;
    }

    if (!ht_init(&stats->request_path_freqs)) {
        ht_destroy(&stats->client_ip_freqs);
        return false;
    }

    return true;
}

bool log_stats_update(Log_Stats *stats, const Log_Entry *entry)
{
    bool ok = false;

    if (!stats || !entry) {
        return false;
    }

    if (stats->total_valid_requests == LONG_MAX) {
        return false;
    }

    if (entry->status_code < HTTP_STATUS_MIN
            || entry->status_code > HTTP_STATUS_MAX
            || entry->response_bytes < 0) {
        return false;
    }

    if (stats->total_response_bytes > LONG_MAX - entry->response_bytes) {
        return false;
    }

    if (stats->status_code_freqs[entry->status_code - HTTP_STATUS_MIN] == LONG_MAX) {
        return false;
    }

    stats->total_valid_requests++;
    stats->total_response_bytes += entry->response_bytes;

    stats->status_code_freqs[entry->status_code - HTTP_STATUS_MIN]++;

    if (!entry->client_ip.len || !entry->request_path.len) {
        return false;
    }

    long value;

    String tmp = {0};
    if (!string_view_to_string(&tmp, entry->client_ip)) {
        goto cleanup;
    }

    if (ht_get(&stats->client_ip_freqs, tmp.items, &value)) {
        if (value == LONG_MAX) {
            goto cleanup;
        }

        if (!ht_insert(&stats->client_ip_freqs, tmp.items, value + 1)) {
            goto cleanup;
        }
    } else {
        if (!ht_insert(&stats->client_ip_freqs, tmp.items, 1)) {
            goto cleanup;
        }
    }

    tmp.len = 0;
    if (!string_view_to_string(&tmp, entry->request_path)) {
        goto cleanup;
    }

    if (ht_get(&stats->request_path_freqs, tmp.items, &value)) {
        if (value == LONG_MAX) {
            goto cleanup;
        }

        if (!ht_insert(&stats->request_path_freqs, tmp.items, value + 1)) {
            goto cleanup;
        }
    } else {
        if (!ht_insert(&stats->request_path_freqs, tmp.items, 1)) {
            goto cleanup;
        }
    }

    ok = true;

cleanup:
    free(tmp.items);

    return ok;
}


void log_stats_destroy(Log_Stats *stats)
{
    if (!stats) {
        return;
    }

    ht_destroy(&stats->client_ip_freqs);
    ht_destroy(&stats->request_path_freqs);
}

