#include <stdio.h>
#include <stdlib.h>
#include "../src/symbols.h"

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

static void check_uint(const char *label, unsigned got, unsigned expected)
{
    if (got == expected) {
        printf("  PASS  %s\n", label);
        passed++;
    } else {
        printf("  FAIL  %s  (expected 0x%x, got 0x%x)\n", label, expected, got);
        failed++;
    }
}

int main(void)
{
    printf("=== test_symbols ===\n\n");

    SymbolTable st;
    symbols_init(&st);
    unsigned addr = 0;

    /* ── Basic add + find ─────────────────────────────────────── */
    printf("-- basic add and find --\n");
    check_int("add 'main'",   symbols_add(&st, "main",  0x00),  0);
    check_int("add 'loop'",   symbols_add(&st, "loop",  0x04),  0);
    check_int("add 'end'",    symbols_add(&st, "end",   0x08),  0);

    check_int ("find 'main' ret",     symbols_find(&st, "main", &addr), 0);
    check_uint("find 'main' addr",    addr, 0x00);
    check_int ("find 'loop' ret",     symbols_find(&st, "loop", &addr), 0);
    check_uint("find 'loop' addr",    addr, 0x04);
    check_int ("find 'end' ret",      symbols_find(&st, "end",  &addr), 0);
    check_uint("find 'end' addr",     addr, 0x08);

    /* ── Duplicate label ──────────────────────────────────────── */
    printf("-- duplicate label --\n");
    check_int("add duplicate 'main'", symbols_add(&st, "main", 0xFF), -1);

    /* ── Non-existent label ───────────────────────────────────── */
    printf("-- non-existent label --\n");
    check_int("find 'missing'", symbols_find(&st, "missing", &addr), -1);

    /* ── Invalid arguments ────────────────────────────────────── */
    printf("-- invalid arguments --\n");
    check_int("add NULL st",    symbols_add(NULL,  "x",  0), -1);
    check_int("add NULL name",  symbols_add(&st,   NULL, 0), -1);
    check_int("add empty name", symbols_add(&st,   "",   0), -1);
    check_int("find NULL st",   symbols_find(NULL, "x",  &addr), -1);
    check_int("find NULL name", symbols_find(&st,  NULL, &addr), -1);
    check_int("find NULL addr", symbols_find(&st,  "main", NULL), -1);

    /* ── Address zero is valid ────────────────────────────────── */
    printf("-- address zero valid --\n");
    symbols_init(&st);
    check_int ("add addr 0",      symbols_add(&st, "start", 0x0000), 0);
    check_int ("find addr 0 ret", symbols_find(&st, "start", &addr), 0);
    check_uint("find addr 0 val", addr, 0x0000);

    /* ── Multiple labels, independent addresses ───────────────── */
    printf("-- multiple labels --\n");
    symbols_init(&st);
    for (int i = 0; i < 5; i++) {
        char name[16];
        snprintf(name, sizeof(name), "label%d", i);
        check_int(name, symbols_add(&st, name, (unsigned)(i * 4)), 0);
    }
    for (int i = 0; i < 5; i++) {
        char name[16];
        snprintf(name, sizeof(name), "label%d", i);
        symbols_find(&st, name, &addr);
        char msg[32];
        snprintf(msg, sizeof(msg), "%s addr", name);
        check_uint(msg, addr, (unsigned)(i * 4));
    }

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
