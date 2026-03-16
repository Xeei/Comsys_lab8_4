#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>

/* Trim leading and trailing whitespace in-place; returns the trimmed start. */
static char *trim(char *s)
{
    while (isspace((unsigned char)*s)) s++;
    if (*s == '\0') return s;
    char *end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end)) end--;
    *(end + 1) = '\0';
    return s;
}

/* Copy at most dst_size-1 chars of src into dst, null-terminate. */
static void safe_copy(char *dst, const char *src, size_t dst_size)
{
    strncpy(dst, src, dst_size - 1);
    dst[dst_size - 1] = '\0';
}

int parse_line(const char *line, ParsedLine *out)
{
    if (!line || !out) return -1;

    /* Working buffer */
    char buf[512];
    safe_copy(buf, line, sizeof(buf));

    /* Strip comment */
    char *comment = strchr(buf, '#');
    if (comment) *comment = '\0';

    char *p = trim(buf);

    /* Blank line */
    if (*p == '\0') return 0;

    /* Initialise output */
    memset(out, 0, sizeof(*out));

    /* ── Label detection: token ending with ':' ── */
    char *colon = strchr(p, ':');
    if (colon) {
        /* Make sure nothing between start and colon is whitespace-separated
         * (i.e. the colon belongs to the first token, not e.g. an offset). */
        char *space_before = p;
        while (space_before < colon && !isspace((unsigned char)*space_before))
            space_before++;

        if (space_before >= colon) {          /* colon is in first token */
            *colon = '\0';
            char *label = trim(p);
            safe_copy(out->label, label, MAX_TOKEN);
            p = trim(colon + 1);
        }
    }

    /* Blank after label (label-only line counts as success with no mnemonic) */
    if (*p == '\0') return 0;

    /* ── Mnemonic: first whitespace-delimited token ── */
    char *mnemonic_start = p;
    while (*p && !isspace((unsigned char)*p)) p++;
    if (*p) { *p = '\0'; p++; }

    safe_copy(out->mnemonic, mnemonic_start, MAX_TOKEN);

    /* ── Operands: comma-separated tokens ── */
    p = trim(p);
    out->num_operands = 0;

    while (*p && out->num_operands < MAX_OPERANDS) {
        /* Find end of this operand (next comma or end of string) */
        char *comma = strchr(p, ',');
        if (comma) *comma = '\0';

        char *op = trim(p);
        safe_copy(out->operands[out->num_operands], op, MAX_TOKEN);
        out->num_operands++;

        if (comma)
            p = comma + 1;
        else
            break;
    }

    return 1;
}
