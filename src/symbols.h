#ifndef SYMBOLS_H
#define SYMBOLS_H

#define MAX_SYMBOLS  256
#define MAX_SYM_NAME  64

typedef struct {
    char     name[MAX_SYM_NAME];
    unsigned address;
} Symbol;

typedef struct {
    Symbol entries[MAX_SYMBOLS];
    int    count;
} SymbolTable;

/* Initialise an empty symbol table. */
void symbols_init(SymbolTable *st);

/* Add label -> address to the table.
 * Returns  0 on success,
 *         -1 if name is NULL/empty, table is full, or label already exists. */
int symbols_add(SymbolTable *st, const char *name, unsigned address);

/* Look up a label.
 * Returns the address via *address and 0 on success,
 *         -1 if not found or arguments are NULL. */
int symbols_find(const SymbolTable *st, const char *name, unsigned *address);

#endif /* SYMBOLS_H */
