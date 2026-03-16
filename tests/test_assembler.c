#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../src/assembler.h"

static int passed = 0;
static int failed = 0;

static void check(const char *label, uint32_t got, uint32_t expected)
{
    if (got == expected) {
        printf("  PASS  %s\n", label);
        passed++;
    } else {
        printf("  FAIL  %s\n         expected 0x%08X\n         got      0x%08X\n",
               label, expected, got);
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

int main(void)
{
    printf("=== test_assembler ===\n\n");
    AssemblyResult res;

    /* ── R-type instructions ──────────────────────────────────── */
    printf("-- R-type --\n");
    {
        const char *src[] = {
            "add  x1, x2, x3",
            "sub  x1, x2, x3",
            "and  x8, x9, x10",
        };
        check_int("assemble R", assemble(src, 3, &res), 0);
        check_int("R count",    res.count, 3);
        check("add x1,x2,x3",  res.words[0], 0x003100B3);
        check("sub x1,x2,x3",  res.words[1], 0x403100B3);
        check("and x8,x9,x10", res.words[2], 0x00A4F433);
    }

    /* ── I-type arithmetic ────────────────────────────────────── */
    printf("-- I-type arithmetic --\n");
    {
        const char *src[] = {
            "addi x1, x2, 4",
            "addi x1, x2, -1",
        };
        check_int("assemble I arith", assemble(src, 2, &res), 0);
        check("addi x1,x2,4",  res.words[0], 0x00410093);
        check("addi x1,x2,-1", res.words[1], 0xFFF10093);
    }

    /* ── I-type load ──────────────────────────────────────────── */
    printf("-- I-type load --\n");
    {
        const char *src[] = { "lw x3, 8(x4)" };
        check_int("assemble lw", assemble(src, 1, &res), 0);
        check("lw x3,8(x4)", res.words[0], 0x00822183);
    }

    /* ── S-type store ─────────────────────────────────────────── */
    printf("-- S-type store --\n");
    {
        const char *src[] = { "sw x2, 4(x3)" };
        check_int("assemble sw", assemble(src, 1, &res), 0);
        check("sw x2,4(x3)", res.words[0], 0x0021A223);
    }

    /* ── B-type branch with forward label ────────────────────── */
    printf("-- B-type branch (forward label) --\n");
    {
        /*  0x00: beq x1, x2, done    -> offset = +8
         *  0x04: addi x0, x0, 0
         *  0x08: done:
         *  0x08: add x3, x4, x5
         */
        const char *src[] = {
            "beq  x1, x2, done",
            "addi x0, x0, 0",
            "done:",
            "add  x3, x4, x5",
        };
        check_int("assemble beq forward", assemble(src, 4, &res), 0);
        check_int("beq forward count", res.count, 3);
        check("beq x1,x2,+8", res.words[0], 0x00208463);
    }

    /* ── B-type branch with backward label ───────────────────── */
    printf("-- B-type branch (backward label) --\n");
    {
        /*  0x00: loop:
         *  0x00: addi x1, x1, -1
         *  0x04: bne  x1, x0, loop   -> offset = -4
         */
        const char *src[] = {
            "loop:",
            "addi x1, x1, -1",
            "bne  x1, x0, loop",
        };
        check_int("assemble bne backward", assemble(src, 3, &res), 0);
        check_int("bne backward count", res.count, 2);
        /* bne x1,x0,-4:
         *  imm=-4  rs1=1  rs2=0  funct3=1  opcode=0x63
         *  encode_b(0x63,0x1,1,0,-4) */
        check("bne x1,x0,-4", res.words[1], 0xFE009EE3);
    }

    /* ── U-type ───────────────────────────────────────────────── */
    printf("-- U-type --\n");
    {
        const char *src[] = { "lui x1, 0x12345000" };
        check_int("assemble lui", assemble(src, 1, &res), 0);
        check("lui x1,0x12345000", res.words[0], 0x123450B7);
    }

    /* ── J-type (jal with label) ─────────────────────────────── */
    printf("-- J-type jal with label --\n");
    {
        /*  0x00: jal x1, target    -> offset = +8
         *  0x04: addi x0, x0, 0
         *  0x08: target:
         *  0x08: add x0, x0, x0
         */
        const char *src[] = {
            "jal  x1, target",
            "addi x0, x0, 0",
            "target:",
            "add  x0, x0, x0",
        };
        check_int("assemble jal forward", assemble(src, 4, &res), 0);
        check("jal x1,+8", res.words[0], 0x008000EF);
    }

    /* ── Blank lines and comments are skipped ────────────────── */
    printf("-- blanks and comments --\n");
    {
        const char *src[] = {
            "",
            "# this is a comment",
            "add x1, x2, x3",
            "   ",
        };
        check_int("assemble with blanks", assemble(src, 4, &res), 0);
        check_int("blank count", res.count, 1);
        check("add after blanks", res.words[0], 0x003100B3);
    }

    /* ── Invalid mnemonic returns -1 ─────────────────────────── */
    printf("-- error handling --\n");
    {
        const char *src[] = { "mov x1, x2" };
        check_int("bad mnemonic", assemble(src, 1, &res), -1);
    }
    {
        check_int("NULL lines", assemble(NULL, 0, &res), -1);
        check_int("NULL result", assemble((const char *[]){""}, 1, NULL), -1);
    }

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
