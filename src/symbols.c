#include "symbols.h"
#include <string.h>

void symbols_init(SymbolTable *st)
{
    if (!st) return;
    st->count = 0;
}

int symbols_add(SymbolTable *st, const char *name, unsigned address)
{
    if (!st || !name || name[0] == '\0') return -1;
    if (st->count >= MAX_SYMBOLS)        return -1;

    /* Reject duplicates */
    for (int i = 0; i < st->count; i++)
        if (strcmp(st->entries[i].name, name) == 0) return -1;

    strncpy(st->entries[st->count].name, name, MAX_SYM_NAME - 1);
    st->entries[st->count].name[MAX_SYM_NAME - 1] = '\0';
    st->entries[st->count].address = address;
    st->count++;
    return 0;
}

int symbols_find(const SymbolTable *st, const char *name, unsigned *address)
{
    if (!st || !name || !address) return -1;

    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->entries[i].name, name) == 0) {
            *address = st->entries[i].address;
            return 0;
        }
    }
    return -1;
}
