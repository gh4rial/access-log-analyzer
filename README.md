# Access Log Analyzer

A simple HTTP access log analyzer written in C.

## Features

Tracks:
- number of valid requests
- total response bytes
- frequencies of each status code
- frequencies of each client IP
- frequencies of each path requested
- number of malformed lines

## Files

- `stats.c/.h` - Provides the `Log_Stats` structure, and functions for initializing, updating, and destroying it.
- `report.c/.h` - Summarizes the data and prints summary to stdout
- `log_parser.c/.h` - Fills out a `Log_Entry` structure for each valid log line
- `hash_table.c/.h` - Simple hash table with strings for keys and longs as values, taken from [c-programming-practice](https://github.com/gh4rial/c-programming-practice.git)
- `strings.c/.h` - Simple sized string and string view utilities for C
- `main.c` - Entry point of the program. Responsible for calling all the modules
- `Makefile` - Used to build the program
- `test-data/sample.log` - Sample data

## Structures

```c
typedef struct {
    long total_valid_requests;
    long total_response_bytes;
    long status_code_freqs[HTTP_STATUS_COUNT];
    Hash_Table client_ip_freqs;
    Hash_Table request_path_freqs;
    long malformed_line_count;
} Log_Stats;

...

typedef struct {
    String_View client_ip;
    String_View request_path;
    int status_code;
    long long response_bytes;
} Log_Entry;
```

## Requirements

- GCC (or any C11-compatible compiler)
- Make (or mingw32-make)

## Building

```bash
make
```

NOTE: ensure that a directory named `exe` exists in the root of the repository.

## Usage

```bash
./exe/main <log-file>
```

## Input Format

Expects log entries following the general structure of the **Common Log Format (CLF)**:

```text
127.0.0.1 - - [26/Dec/2026:10:15:32 +0530] "GET /index.html HTTP/1.1" 200 1024
```

The parser extracts the client IP, request path, HTTP status code, and response size. It requires non-empty fields, a status code between 100 and 599, and a non-negative response size.

The parser does not perform comprehensive validation of IP addresses, timestamps, HTTP methods, or HTTP versions.

## Example Output

```text
Total valid requests: 10
Total response bytes: 13312
HTTP status frequencies:
200 appeared 6 times
401 appeared 1 times
403 appeared 1 times
404 appeared 1 times
500 appeared 1 times
Top client IPs (with frequencies):
1. 192.168.1.10: 4
2. 192.168.1.11: 2
3. 192.168.1.12: 2
4. 192.168.1.13: 2
Top request paths (with frequencies):
1. /products: 3
2. /index.html: 3
3. /login: 2
4. /missing: 1
5. /about: 1
Malformed line count: 0
```

## Implementation Notes

Redefine `TOP_N` in `report.c` to change the number of most frequent entries tracked.

## Limitations

- Does not comprehensively validate all CLF fields.
- Maximum log entry length: 127 characters, excluding the line terminator.
