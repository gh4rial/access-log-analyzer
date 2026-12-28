#include <stdio.h>

#include "report.h"
#include "stats.h"

#define TOP_N 10

typedef struct {
    const char *key;
    long value;
} Ranked_Entry;

typedef struct {
    Ranked_Entry data[TOP_N];
    size_t size;
} Top_Entries;

static void collect_top_entries(const char *key, long value, void *context)
{
    Top_Entries *top_entries = context;

    size_t pos = 0;

    while (pos < top_entries->size && top_entries->data[pos].value >= value) {
        pos++;
    }

    if (pos >= TOP_N) {
        return;
    }

    if (top_entries->size < TOP_N) {
        top_entries->size++;
    }

    for (size_t i = top_entries->size-1; i > pos; i--) {
        top_entries->data[i] = top_entries->data[i-1];
    }

    top_entries->data[pos] = (Ranked_Entry){.key = key, .value = value};
}

void report_print(const Log_Stats *stats)
{
    if (!stats) {
        return;
    }

    printf("Total valid requests: %ld\n", stats->total_valid_requests);
    printf("Total response bytes: %ld\n", stats->total_response_bytes);

    printf("HTTP status frequencies:\n");

    for (size_t i = 0; i < HTTP_STATUS_COUNT; i++) {
        if (stats->status_code_freqs[i]) {
            printf("%zu appeared %ld times\n", HTTP_STATUS_MIN + i, stats->status_code_freqs[i]);
        }
    }

    Top_Entries top_client_ips = {0};
    Top_Entries top_request_paths = {0};

    printf("Top client IPs (with frequencies):\n");

    ht_foreach(&stats->client_ip_freqs, collect_top_entries, (void*)&top_client_ips);

    for (size_t i = 0; i < top_client_ips.size; i++) {
        printf("%zu. %s: %ld\n", i+1, top_client_ips.data[i].key, top_client_ips.data[i].value);
    }

    printf("Top request paths (with frequencies):\n");

    ht_foreach(&stats->request_path_freqs, collect_top_entries, (void*)&top_request_paths);

    for (size_t i = 0; i < top_request_paths.size; i++) {
        printf("%zu. %s: %ld\n", i+1, top_request_paths.data[i].key, top_request_paths.data[i].value);
    }

    printf("Malformed line count: %ld\n", stats->malformed_line_count);
}
