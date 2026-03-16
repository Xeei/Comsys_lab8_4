#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdint.h>

#define MAX_INSTRUCTIONS 1024

typedef struct {
    uint32_t words[MAX_INSTRUCTIONS];
    int      count;
} AssemblyResult;

/* Assemble a null-terminated array of source lines.
 * Pass 1: scan for labels, record address in symbol table.
 * Pass 2: encode each instruction into a 32-bit word.
 *
 * Returns  0 on success (result filled in),
 *         -1 on error (unknown mnemonic, bad operand, etc.). */
int assemble(const char **lines, int num_lines, AssemblyResult *result);

#endif /* ASSEMBLER_H */
