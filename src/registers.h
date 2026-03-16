#ifndef REGISTERS_H
#define REGISTERS_H

/* Parse a RISC-V register name (e.g. "x0", "zero", "a0", "sp") and return
 * its register number (0–31), or -1 if the name is not recognised. */
int parse_register(const char *name);

#endif /* REGISTERS_H */
