#include <stdio.h>
#include <stdlib.h>
#include "../src/registers.h"

static int passed = 0;
static int failed = 0;

static void check(const char *label, int got, int expected)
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
    printf("=== test_registers ===\n\n");

    /* numeric x-form */
    printf("-- numeric x-form --\n");
    check("x0",  parse_register("x0"),  0);
    check("x1",  parse_register("x1"),  1);
    check("x15", parse_register("x15"), 15);
    check("x31", parse_register("x31"), 31);

    /* special / pointer registers */
    printf("-- special registers --\n");
    check("zero", parse_register("zero"), 0);
    check("ra",   parse_register("ra"),   1);
    check("sp",   parse_register("sp"),   2);
    check("gp",   parse_register("gp"),   3);
    check("tp",   parse_register("tp"),   4);
    check("fp",   parse_register("fp"),   8);

    /* temporaries */
    printf("-- temporaries --\n");
    check("t0", parse_register("t0"),  5);
    check("t1", parse_register("t1"),  6);
    check("t2", parse_register("t2"),  7);
    check("t3", parse_register("t3"), 28);
    check("t4", parse_register("t4"), 29);
    check("t5", parse_register("t5"), 30);
    check("t6", parse_register("t6"), 31);

    /* saved registers */
    printf("-- saved registers --\n");
    check("s0",  parse_register("s0"),   8);
    check("s1",  parse_register("s1"),   9);
    check("s2",  parse_register("s2"),  18);
    check("s11", parse_register("s11"), 27);

    /* argument / return-value registers */
    printf("-- argument registers --\n");
    check("a0", parse_register("a0"), 10);
    check("a1", parse_register("a1"), 11);
    check("a7", parse_register("a7"), 17);

    /* invalid inputs */
    printf("-- invalid inputs --\n");
    check("NULL",  parse_register(NULL),   -1);
    check("empty", parse_register(""),     -1);
    check("x32",   parse_register("x32"),  -1);
    check("x-1",   parse_register("x-1"),  -1);
    check("xabc",  parse_register("xabc"), -1);
    check("bad",   parse_register("bad"),  -1);
    check("X0",    parse_register("X0"),   -1);
    check("A0",    parse_register("A0"),   -1);

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
