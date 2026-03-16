#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assembler.h"

#define MAX_LINES    1024
#define MAX_LINE_LEN 256

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input.s> [output.bin]\n", argv[0]);
        return EXIT_FAILURE;
    }

    /* ── Read source file ──────────────────────────────────────── */
    FILE *fin = fopen(argv[1], "r");
    if (!fin) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    char   buf[MAX_LINES][MAX_LINE_LEN];
    const char *lines[MAX_LINES];
    int num_lines = 0;

    while (num_lines < MAX_LINES &&
           fgets(buf[num_lines], MAX_LINE_LEN, fin)) {
        /* strip trailing newline */
        buf[num_lines][strcspn(buf[num_lines], "\n")] = '\0';
        lines[num_lines] = buf[num_lines];
        num_lines++;
    }
    fclose(fin);

    /* ── Assemble ─────────────────────────────────────────────── */
    AssemblyResult result;
    if (assemble(lines, num_lines, &result) < 0) {
        fprintf(stderr, "Assembly failed.\n");
        return EXIT_FAILURE;
    }

    /* ── Output ───────────────────────────────────────────────── */
    if (argc >= 3) {
        /* Binary output */
        FILE *fout = fopen(argv[2], "wb");
        if (!fout) {
            perror(argv[2]);
            return EXIT_FAILURE;
        }
        fwrite(result.words, sizeof(uint32_t), (size_t)result.count, fout);
        fclose(fout);
        printf("Wrote %d instruction(s) to %s\n", result.count, argv[2]);
    } else {
        /* Hex dump to stdout */
        for (int i = 0; i < result.count; i++)
            printf("0x%08X\n", result.words[i]);
    }

    return EXIT_SUCCESS;
}
