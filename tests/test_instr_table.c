#include <stdio.h>
#include <stdlib.h>
#include "../src/instr_table.h"

static int passed = 0;
static int failed = 0;

static void check_ptr(const char *label, const void *got)
{
    if (got) {
        printf("  PASS  %s\n", label);
        passed++;
    } else {
        printf("  FAIL  %s  (expected non-NULL, got NULL)\n", label);
        failed++;
    }
}

static void check_null(const char *label, const void *got)
{
    if (!got) {
        printf("  PASS  %s\n", label);
        passed++;
    } else {
        printf("  FAIL  %s  (expected NULL, got non-NULL)\n", label);
        failed++;
    }
}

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

/* Verify a full entry in one call */
static void check_entry(const char *name,
                         InstrFmt expect_fmt,
                         unsigned expect_op,
                         unsigned expect_f3,
                         unsigned expect_f7)
{
    const InstrEntry *e = instr_lookup(name);
    if (!e) {
        printf("  FAIL  %s  (not found)\n", name);
        failed++;
        return;
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "%s fmt",    name); check_int(buf, e->fmt,    expect_fmt);
    snprintf(buf, sizeof(buf), "%s opcode", name); check_int(buf, (int)e->opcode, (int)expect_op);
    snprintf(buf, sizeof(buf), "%s funct3", name); check_int(buf, (int)e->funct3, (int)expect_f3);
    snprintf(buf, sizeof(buf), "%s funct7", name); check_int(buf, (int)e->funct7, (int)expect_f7);
}

int main(void)
{
    printf("=== test_instr_table ===\n\n");

    /* ── R-type ───────────────────────────────────────────────── */
    printf("-- R-type --\n");
    check_entry("add",  FMT_R, 0x33, 0x0, 0x00);
    check_entry("sub",  FMT_R, 0x33, 0x0, 0x20);
    check_entry("sll",  FMT_R, 0x33, 0x1, 0x00);
    check_entry("slt",  FMT_R, 0x33, 0x2, 0x00);
    check_entry("sltu", FMT_R, 0x33, 0x3, 0x00);
    check_entry("xor",  FMT_R, 0x33, 0x4, 0x00);
    check_entry("srl",  FMT_R, 0x33, 0x5, 0x00);
    check_entry("sra",  FMT_R, 0x33, 0x5, 0x20);
    check_entry("or",   FMT_R, 0x33, 0x6, 0x00);
    check_entry("and",  FMT_R, 0x33, 0x7, 0x00);

    /* ── I-type arithmetic ────────────────────────────────────── */
    printf("-- I-type arithmetic --\n");
    check_entry("addi",  FMT_I, 0x13, 0x0, 0x00);
    check_entry("slti",  FMT_I, 0x13, 0x2, 0x00);
    check_entry("sltiu", FMT_I, 0x13, 0x3, 0x00);
    check_entry("xori",  FMT_I, 0x13, 0x4, 0x00);
    check_entry("ori",   FMT_I, 0x13, 0x6, 0x00);
    check_entry("andi",  FMT_I, 0x13, 0x7, 0x00);
    check_entry("slli",  FMT_I, 0x13, 0x1, 0x00);
    check_entry("srli",  FMT_I, 0x13, 0x5, 0x00);
    check_entry("srai",  FMT_I, 0x13, 0x5, 0x20);

    /* ── I-type loads ─────────────────────────────────────────── */
    printf("-- I-type loads --\n");
    check_entry("lb",  FMT_I, 0x03, 0x0, 0x00);
    check_entry("lh",  FMT_I, 0x03, 0x1, 0x00);
    check_entry("lw",  FMT_I, 0x03, 0x2, 0x00);
    check_entry("lbu", FMT_I, 0x03, 0x4, 0x00);
    check_entry("lhu", FMT_I, 0x03, 0x5, 0x00);

    /* ── I-type JALR ──────────────────────────────────────────── */
    printf("-- I-type JALR --\n");
    check_entry("jalr", FMT_I, 0x67, 0x0, 0x00);

    /* ── S-type stores ────────────────────────────────────────── */
    printf("-- S-type stores --\n");
    check_entry("sb", FMT_S, 0x23, 0x0, 0x00);
    check_entry("sh", FMT_S, 0x23, 0x1, 0x00);
    check_entry("sw", FMT_S, 0x23, 0x2, 0x00);

    /* ── B-type branches ──────────────────────────────────────── */
    printf("-- B-type branches --\n");
    check_entry("beq",  FMT_B, 0x63, 0x0, 0x00);
    check_entry("bne",  FMT_B, 0x63, 0x1, 0x00);
    check_entry("blt",  FMT_B, 0x63, 0x4, 0x00);
    check_entry("bge",  FMT_B, 0x63, 0x5, 0x00);
    check_entry("bltu", FMT_B, 0x63, 0x6, 0x00);
    check_entry("bgeu", FMT_B, 0x63, 0x7, 0x00);

    /* ── U-type ───────────────────────────────────────────────── */
    printf("-- U-type --\n");
    check_entry("lui",   FMT_U, 0x37, 0x0, 0x00);
    check_entry("auipc", FMT_U, 0x17, 0x0, 0x00);

    /* ── J-type ───────────────────────────────────────────────── */
    printf("-- J-type --\n");
    check_entry("jal", FMT_J, 0x6F, 0x0, 0x00);

    /* ── Lookup validity ──────────────────────────────────────── */
    printf("-- lookup validity --\n");
    check_ptr ("add found",     instr_lookup("add"));
    check_null("unknown NULL",  instr_lookup(NULL));
    check_null("unknown empty", instr_lookup(""));
    check_null("unknown bad",   instr_lookup("mov"));
    check_null("case sensitive",instr_lookup("ADD"));

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
