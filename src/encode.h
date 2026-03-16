#ifndef ENCODE_H
#define ENCODE_H

#include <stdint.h>

/*
 * Each function packs fields into a 32-bit RISC-V machine word.
 *
 * Field widths (from the spec):
 *   opcode  [6:0]   7 bits
 *   rd      [11:7]  5 bits
 *   funct3  [14:12] 3 bits
 *   rs1     [19:15] 5 bits
 *   rs2     [24:20] 5 bits
 *   funct7  [31:25] 7 bits
 */

/* R-type:  funct7 | rs2 | rs1 | funct3 | rd | opcode */
uint32_t encode_r(unsigned opcode, unsigned funct3, unsigned funct7,
                  unsigned rd, unsigned rs1, unsigned rs2);

/* I-type:  imm[11:0] | rs1 | funct3 | rd | opcode
 * imm is sign-extended; only bits [11:0] are used. */
uint32_t encode_i(unsigned opcode, unsigned funct3,
                  unsigned rd, unsigned rs1, int imm);

/* S-type:  imm[11:5] | rs2 | rs1 | funct3 | imm[4:0] | opcode */
uint32_t encode_s(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm);

/* B-type:  imm[12|10:5] | rs2 | rs1 | funct3 | imm[4:1|11] | opcode */
uint32_t encode_b(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm);

/* U-type:  imm[31:12] | rd | opcode
 * imm is the upper 20-bit value (already shifted). */
uint32_t encode_u(unsigned opcode, unsigned rd, int imm);

/* J-type:  imm[20|10:1|11|19:12] | rd | opcode */
uint32_t encode_j(unsigned opcode, unsigned rd, int imm);

#endif /* ENCODE_H */
