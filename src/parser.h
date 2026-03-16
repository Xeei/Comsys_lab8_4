#ifndef PARSER_H
#define PARSER_H

#define MAX_OPERANDS 4
#define MAX_TOKEN    64

typedef struct {
    char label   [MAX_TOKEN];   /* "" if no label          */
    char mnemonic[MAX_TOKEN];   /* e.g. "add", "lw"        */
    char operands[MAX_OPERANDS][MAX_TOKEN]; /* e.g. "x1","x2","x3" */
    int  num_operands;
} ParsedLine;

/* Parse one line of assembly into *out.
 * Strips comments (# ...) and leading/trailing whitespace.
 * Returns  1 on success (mnemonic found),
 *          0 for blank / comment-only lines,
 *         -1 on error. */
int parse_line(const char *line, ParsedLine *out);

#endif /* PARSER_H */
