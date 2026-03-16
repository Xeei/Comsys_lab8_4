#include "assembler.h"
#include "parser.h"
#include "registers.h"
#include "instr_table.h"
#include "symbols.h"
#include "encode.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ── helpers ─────────────────────────────────────────────────────────────── */

/* Parse "imm" or "imm(rs)" operand.
 * For load/store the format is  imm(reg).
 * Returns 0 on success, -1 on failure.
 * *reg_out is set to -1 when no register part is present. */
static int parse_imm_reg(const char *op, int *imm_out, int *reg_out)
{
    char buf[MAX_TOKEN];
    strncpy(buf, op, MAX_TOKEN - 1);
    buf[MAX_TOKEN - 1] = '\0';

    char *paren = strchr(buf, '(');
    if (paren) {
        *paren = '\0';
        char *close = strchr(paren + 1, ')');
        if (!close) return -1;
        *close = '\0';
        *imm_out = (int)strtol(buf, NULL, 0);
        *reg_out = parse_register(paren + 1);
        if (*reg_out < 0) return -1;
    } else {
        *imm_out = (int)strtol(buf, NULL, 0);
        *reg_out = -1;
    }
    return 0;
}

/* Resolve an operand that may be a register name, immediate, or label. */
static int resolve_label_or_imm(const char *op, const SymbolTable *st,
                                 unsigned pc, int *imm_out)
{
    /* Try numeric first */
    if (op[0] == '-' || isdigit((unsigned char)op[0])) {
        *imm_out = (int)strtol(op, NULL, 0);
        return 0;
    }
    /* Hex */
    if (op[0] == '0' && (op[1] == 'x' || op[1] == 'X')) {
        *imm_out = (int)strtol(op, NULL, 16);
        return 0;
    }
    /* Label */
    unsigned addr;
    if (symbols_find(st, op, &addr) == 0) {
        *imm_out = (int)(addr - pc);   /* PC-relative for branches/jumps */
        return 0;
    }
    return -1;
}

/* ── Pass 1: collect labels ──────────────────────────────────────────────── */
static int pass1(const char **lines, int num_lines, SymbolTable *st)
{
    unsigned pc = 0;
    for (int i = 0; i < num_lines; i++) {
        ParsedLine pl;
        int r = parse_line(lines[i], &pl);
        if (r < 0) return -1;
        if (r == 0) {
            /* blank / label-only: record label, don't advance PC */
            if (pl.label[0])
                if (symbols_add(st, pl.label, pc) < 0) return -1;
            continue;
        }
        /* instruction line */
        if (pl.label[0])
            if (symbols_add(st, pl.label, pc) < 0) return -1;
        pc += 4;
    }
    return 0;
}

/* ── Pass 2: encode instructions ─────────────────────────────────────────── */
static int pass2(const char **lines, int num_lines,
                 const SymbolTable *st, AssemblyResult *res)
{
    unsigned pc = 0;
    res->count = 0;

    for (int i = 0; i < num_lines; i++) {
        ParsedLine pl;
        int r = parse_line(lines[i], &pl);
        if (r <= 0) continue;   /* blank / label-only */

        if (res->count >= MAX_INSTRUCTIONS) return -1;

        const InstrEntry *e = instr_lookup(pl.mnemonic);
        if (!e) {
            fprintf(stderr, "unknown mnemonic: %s\n", pl.mnemonic);
            return -1;
        }

        uint32_t word = 0;
        int rd, rs1, rs2, imm, base;

        switch (e->fmt) {

        case FMT_R:
            /* rd, rs1, rs2 */
            rd  = parse_register(pl.operands[0]);
            rs1 = parse_register(pl.operands[1]);
            rs2 = parse_register(pl.operands[2]);
            if (rd < 0 || rs1 < 0 || rs2 < 0) return -1;
            word = encode_r(e->opcode, e->funct3, e->funct7,
                            (unsigned)rd, (unsigned)rs1, (unsigned)rs2);
            break;

        case FMT_I:
            /* rd, rs1, imm  OR  rd, imm(rs1) */
            rd = parse_register(pl.operands[0]);
            if (rd < 0) return -1;
            if (parse_imm_reg(pl.operands[1], &imm, &base) == 0 && base >= 0) {
                /* lw rd, imm(rs1) */
                rs1 = base;
            } else {
                rs1 = parse_register(pl.operands[1]);
                if (rs1 < 0) return -1;
                if (resolve_label_or_imm(pl.operands[2], st, pc, &imm) < 0)
                    return -1;
            }
            word = encode_i(e->opcode, e->funct3,
                            (unsigned)rd, (unsigned)rs1, imm);
            break;

        case FMT_S:
            /* rs2, imm(rs1) */
            rs2 = parse_register(pl.operands[0]);
            if (rs2 < 0) return -1;
            if (parse_imm_reg(pl.operands[1], &imm, &base) < 0 || base < 0)
                return -1;
            rs1 = base;
            word = encode_s(e->opcode, e->funct3,
                            (unsigned)rs1, (unsigned)rs2, imm);
            break;

        case FMT_B:
            /* rs1, rs2, label|imm */
            rs1 = parse_register(pl.operands[0]);
            rs2 = parse_register(pl.operands[1]);
            if (rs1 < 0 || rs2 < 0) return -1;
            if (resolve_label_or_imm(pl.operands[2], st, pc, &imm) < 0)
                return -1;
            word = encode_b(e->opcode, e->funct3,
                            (unsigned)rs1, (unsigned)rs2, imm);
            break;

        case FMT_U:
            /* rd, imm */
            rd = parse_register(pl.operands[0]);
            if (rd < 0) return -1;
            imm = (int)strtol(pl.operands[1], NULL, 0);
            word = encode_u(e->opcode, (unsigned)rd, imm);
            break;

        case FMT_J:
            /* rd, label|imm */
            rd = parse_register(pl.operands[0]);
            if (rd < 0) return -1;
            if (resolve_label_or_imm(pl.operands[1], st, pc, &imm) < 0)
                return -1;
            word = encode_j(e->opcode, (unsigned)rd, imm);
            break;

        default:
            return -1;
        }

        res->words[res->count++] = word;
        pc += 4;
    }
    return 0;
}

/* ── Public API ──────────────────────────────────────────────────────────── */
int assemble(const char **lines, int num_lines, AssemblyResult *result)
{
    if (!lines || !result || num_lines < 0) return -1;

    SymbolTable st;
    symbols_init(&st);

    if (pass1(lines, num_lines, &st) < 0) return -1;
    if (pass2(lines, num_lines, &st, result) < 0) return -1;
    return 0;
}
