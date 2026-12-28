#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Hash_Node Hash_Node;

struct Hash_Node {
    char *key;
    long value;
    Hash_Node *next;
};

typedef struct {
    Hash_Node **buckets;
    size_t size;
    size_t capacity;
} Hash_Table;

bool ht_init(Hash_Table *table);
void ht_destroy(Hash_Table *table);

bool ht_insert(Hash_Table *table, const char *key, long value);
bool ht_get(const Hash_Table *table, const char *key, long *out);
bool ht_remove(Hash_Table *table, const char *key);

// callback must not add or remove entries from the hash table
typedef void (*Hash_Table_Visitor)(const char *key, long value, void *context);

void ht_foreach(const Hash_Table *table, Hash_Table_Visitor visitor, void *context);

#endif // HASH_TABLE_H
