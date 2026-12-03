#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "symbol_table.h"

#define INITIAL_CAPACITY 100
#define HASH_SIZE 1009

int size = 0;
int capacity = INITIAL_CAPACITY;

symbol_table *sym_table = NULL;

typedef struct HashNode {
    char *name;
    int index;
    struct HashNode *next;
} HashNode;

static HashNode *hash_table[HASH_SIZE] = {NULL};

static unsigned long hashFunction(const char *str) {
    unsigned long hash = 5381;
    int c;

    while ((c = (unsigned char)*str++)) {
        hash = ((hash << 5) + hash) + c;
    }

    return hash % HASH_SIZE;
}

int insert(char *name) {

    if (name == NULL) return -1;

    if (sym_table == NULL) {
        sym_table = calloc(capacity, sizeof(symbol_table));
        if (sym_table == NULL) return -1;
    }

    unsigned long hash = hashFunction(name);
    HashNode *current = hash_table[hash];

    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current->index;
        }
        current = current->next;
    }

    if (size >= capacity) {
        int new_capacity = capacity * 2;

        symbol_table *temp = realloc(
            sym_table,
            new_capacity * sizeof(symbol_table)
        );

        if (temp == NULL) return -1;

        sym_table = temp;
        capacity = new_capacity;
    }

    int index = size;

    strcpy(sym_table[index].name, name);

    HashNode *node = malloc(sizeof(HashNode));
    if (node == NULL) return -1;

    node->name = strdup(name);

    if (node->name == NULL) {
        free(node);
        return -1;
    }

    node->index = index;
    node->next = hash_table[hash];

    hash_table[hash] = node;

    size++;

    return index;
}

symbol_table *lookup(int hash) {

    if (hash < 0 || hash >= size)
        return NULL;

    return &sym_table[hash];
}

int populate(int hash, char *type, int scope, char *value) {

    symbol_table *entry = lookup(hash);

    if (entry == NULL) return -1;

    strcpy(entry->type, type);
    entry->scope = scope;

    free(entry->value);
    entry->value = strdup(value ? value : "");

    if (entry->value == NULL) return -1;

    return 0;
}

void printToFile() {

    FILE *fp = fopen("symbol_table.txt", "w");

    if (fp == NULL) {
        perror("File opening failed");
        return;
    }

    for (int i = 0; i < size; i++) {
        fprintf(fp, "%d\t%s\t%s\t%d\t%s\n",
            i,
            sym_table[i].name,
            sym_table[i].type,
            sym_table[i].scope,
            sym_table[i].value ? sym_table[i].value : "NULL"
        );
    }

    fclose(fp);
}

