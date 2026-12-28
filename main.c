#include <stdio.h>
#include <string.h>

#include "log_parser.h"
#include "report.h"
#include "stats.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "ERROR: expected file name\n");
        return 1;
    }

    Log_Stats stats;
    if (!log_stats_init(&stats)) {
        return 1;
    }

    char buf[128];

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen");
        log_stats_destroy(&stats);
        return 1;
    }

    while (fgets(buf, sizeof buf, fp)) {
        size_t buf_len = strlen(buf);
        if (buf[buf_len-1] != '\n') {
            int c = fgetc(fp);

            if (c != '\n' && c != EOF) {
                fprintf(stderr, "ERROR: line too long\n");
                log_stats_destroy(&stats);
                fclose(fp);
                return 1;
            }

            if (ferror(fp)) {
                perror("fgetc");
                log_stats_destroy(&stats);
                fclose(fp);
                return 1;
            }
        }

        if (ferror(fp)) {
            perror("fgetc");
            log_stats_destroy(&stats);
            fclose(fp);
            return 1;
        }

        Log_Entry entry = {0};

        if (!parse_log_entry(&entry, buf, buf_len)) {
            stats.malformed_line_count++;
            continue;
        }

        if (!log_stats_update(&stats, &entry)) {
            log_stats_destroy(&stats);
            fclose(fp);
            return 1;
        }
    }

    if (ferror(fp)) {
        perror("fgets");
        log_stats_destroy(&stats);
        fclose(fp);
        return 1;
    }

    report_print(&stats);

    log_stats_destroy(&stats);
    fclose(fp);

    return 0;
}
