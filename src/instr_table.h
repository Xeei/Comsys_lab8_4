#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

/* Instruction formats (RISC-V base ISA) */
typedef enum {
    FMT_R,   /* rd, rs1, rs2          */
    FMT_I,   /* rd, rs1, imm          */
    FMT_S,   /* rs1, rs2, imm         */
    FMT_B,   /* rs1, rs2, label       */
    FMT_U,   /* rd, imm               */
    FMT_J,   /* rd, label             */
} InstrFmt;

typedef struct {
    const char *name;   /* mnemonic, e.g. "add"  */
    InstrFmt    fmt;    /* instruction format     */
    unsigned    opcode; /* 7-bit opcode           */
    unsigned    funct3; /* 3-bit funct3 (0 for U/J) */
    unsigned    funct7; /* 7-bit funct7 (0 if N/A)  */
} InstrEntry;

/* Look up an instruction by mnemonic.
 * Returns a pointer into the table, or NULL if not found. */
const InstrEntry *instr_lookup(const char *name);

#endif /* INSTR_TABLE_H */
