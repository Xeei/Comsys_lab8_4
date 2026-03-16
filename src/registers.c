#include "registers.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/* Maps ABI name -> register number */
static const struct { const char *name; int reg; } abi_names[] = {
    /* x-aliases */
    {"zero", 0},
    /* return address / stack / global / thread / frame pointers */
    {"ra",   1}, {"sp",   2}, {"gp",   3}, {"tp",   4},
    {"fp",   8},
    /* temporaries */
    {"t0",   5}, {"t1",   6}, {"t2",   7},
    {"t3",  28}, {"t4",  29}, {"t5",  30}, {"t6",  31},
    /* saved registers */
    {"s0",   8}, {"s1",   9},
    {"s2",  18}, {"s3",  19}, {"s4",  20}, {"s5",  21},
    {"s6",  22}, {"s7",  23}, {"s8",  24}, {"s9",  25},
    {"s10", 26}, {"s11", 27},
    /* function arguments / return values */
    {"a0",  10}, {"a1",  11}, {"a2",  12}, {"a3",  13},
    {"a4",  14}, {"a5",  15}, {"a6",  16}, {"a7",  17},
};

int parse_register(const char *name)
{
    if (!name) return -1;

    /* Numeric form: x0 – x31 */
    if (name[0] == 'x' && isdigit((unsigned char)name[1])) {
        char *end;
        long n = strtol(name + 1, &end, 10);
        if (*end == '\0' && n >= 0 && n <= 31)
            return (int)n;
        return -1;
    }

    /* ABI name */
    for (size_t i = 0; i < sizeof(abi_names) / sizeof(abi_names[0]); i++) {
        if (strcmp(name, abi_names[i].name) == 0)
            return abi_names[i].reg;
    }

    return -1;
}
