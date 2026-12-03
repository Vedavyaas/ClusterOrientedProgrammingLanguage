#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

typedef struct symbol_table {
	char name[50];
	char type[20];
	int scope;
	char *value;
} symbol_table;

int insert(char *name);
symbol_table *lookup(int hash);
int populate(int hash, char *type, int scope, char *value);
void printToFile();

#endif
