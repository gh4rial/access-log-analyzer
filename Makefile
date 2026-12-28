CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -g3

exe/main: main.c strings.c log_parser.c hash_table.c stats.c report.c
	$(CC) $(CFLAGS) log_parser.c strings.c stats.c hash_table.c report.c main.c -o $@
