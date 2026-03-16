#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/parser.h"

static int passed = 0;
static int failed = 0;

static void check_int(const char *label, int got, int expected)
{
    if (got == expected) {
        printf("  PASS  %s\n", label);
        passed++;
    } else {
        printf("  FAIL  %s  (expected %d, got %d)\n", label, expected, got);
        failed++;
    }
}

static void check_str(const char *label, const char *got, const char *expected)
{
    if (strcmp(got, expected) == 0) {
        printf("  PASS  %s\n", label);
        passed++;
    } else {
        printf("  FAIL  %s  (expected \"%s\", got \"%s\")\n", label, expected, got);
        failed++;
    }
}

int main(void)
{
    printf("=== test_parser ===\n\n");
    ParsedLine pl;

    /* ── Return value: blank / comment lines ─────────────────── */
    printf("-- blank and comment lines --\n");
    check_int("empty string",    parse_line("",           &pl), 0);
    check_int("spaces only",     parse_line("   ",        &pl), 0);
    check_int("comment only",    parse_line("# comment",  &pl), 0);
    check_int("spaces+comment",  parse_line("  # hi",     &pl), 0);

    /* ── R-type: no label, three register operands ───────────── */
    printf("-- R-type instruction --\n");
    parse_line("add x1, x2, x3", &pl);
    check_str("add mnemonic",  pl.mnemonic,    "add");
    check_str("add label",     pl.label,       "");
    check_int("add num_ops",   pl.num_operands, 3);
    check_str("add op0",       pl.operands[0], "x1");
    check_str("add op1",       pl.operands[1], "x2");
    check_str("add op2",       pl.operands[2], "x3");

    /* ── I-type with offset(base) operand ────────────────────── */
    printf("-- I-type instruction --\n");
    parse_line("lw a0, 0(sp)", &pl);
    check_str("lw mnemonic",  pl.mnemonic,    "lw");
    check_int("lw num_ops",   pl.num_operands, 2);
    check_str("lw op0",       pl.operands[0], "a0");
    check_str("lw op1",       pl.operands[1], "0(sp)");

    /* ── Label + instruction ─────────────────────────────────── */
    printf("-- label + instruction --\n");
    parse_line("loop: addi x1, x1, -1", &pl);
    check_str("label name",      pl.label,       "loop");
    check_str("label mnemonic",  pl.mnemonic,    "addi");
    check_int("label num_ops",   pl.num_operands, 3);
    check_str("label op2",       pl.operands[2], "-1");

    /* ── Label-only line ─────────────────────────────────────── */
    printf("-- label-only line --\n");
    check_int("label only ret",  parse_line("start:", &pl), 0);
    check_str("label only name", pl.label,    "start");
    check_str("label only mnem", pl.mnemonic, "");

    /* ── Inline comment stripped ─────────────────────────────── */
    printf("-- inline comment --\n");
    parse_line("sub x3, x1, x2  # subtract", &pl);
    check_str("comment stripped mnemonic", pl.mnemonic,    "sub");
    check_int("comment stripped num_ops",  pl.num_operands, 3);
    check_str("comment stripped op2",      pl.operands[2], "x2");

    /* ── Leading/trailing whitespace ────────────────────────── */
    printf("-- whitespace handling --\n");
    parse_line("   or   x4, x5, x6   ", &pl);
    check_str("whitespace mnemonic", pl.mnemonic,    "or");
    check_int("whitespace num_ops",  pl.num_operands, 3);
    check_str("whitespace op0",      pl.operands[0], "x4");

    /* ── Two-operand instruction (jal) ───────────────────────── */
    printf("-- two-operand instruction --\n");
    parse_line("jal ra, func", &pl);
    check_str("jal mnemonic", pl.mnemonic,    "jal");
    check_int("jal num_ops",  pl.num_operands, 2);
    check_str("jal op0",      pl.operands[0], "ra");
    check_str("jal op1",      pl.operands[1], "func");

    /* ── Invalid / NULL input ────────────────────────────────── */
    printf("-- invalid input --\n");
    check_int("NULL line", parse_line(NULL, &pl), -1);
    check_int("NULL out",  parse_line("add x1,x2,x3", NULL), -1);

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
