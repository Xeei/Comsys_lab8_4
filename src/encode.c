#include "encode.h"

/* ── Bit-field helpers ───────────────────────────────────────────────────── */

/* Extract bits [hi:lo] from value (zero-extended). */
#define BITS(val, hi, lo) (((unsigned)(val) >> (lo)) & ((1u << ((hi)-(lo)+1)) - 1u))

/* ── R-type ──────────────────────────────────────────────────────────────── *
 *  31      25 24   20 19   15 14  12 11    7 6      0
 *  [ funct7 ][  rs2 ][  rs1 ][funct3][  rd  ][ opcode]
 * -------------------------------------------------------------------------- */
uint32_t encode_r(unsigned opcode, unsigned funct3, unsigned funct7,
                  unsigned rd, unsigned rs1, unsigned rs2)
{
    return ((funct7 & 0x7F) << 25)
         | ((rs2    & 0x1F) << 20)
         | ((rs1    & 0x1F) << 15)
         | ((funct3 & 0x07) << 12)
         | ((rd     & 0x1F) <<  7)
         |  (opcode & 0x7F);
}

/* ── I-type ──────────────────────────────────────────────────────────────── *
 *  31        20 19   15 14  12 11    7 6      0
 *  [ imm[11:0] ][  rs1 ][funct3][  rd  ][ opcode]
 * -------------------------------------------------------------------------- */
uint32_t encode_i(unsigned opcode, unsigned funct3,
                  unsigned rd, unsigned rs1, int imm)
{
    return ((unsigned)(imm & 0xFFF) << 20)
         | ((rs1    & 0x1F) << 15)
         | ((funct3 & 0x07) << 12)
         | ((rd     & 0x1F) <<  7)
         |  (opcode & 0x7F);
}

/* ── S-type ──────────────────────────────────────────────────────────────── *
 *  31      25 24   20 19   15 14  12 11     7 6      0
 *  [imm[11:5]][  rs2 ][  rs1 ][funct3][imm[4:0]][ opcode]
 * -------------------------------------------------------------------------- */
uint32_t encode_s(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm)
{
    return (BITS(imm, 11, 5) << 25)
         | ((rs2    & 0x1F) << 20)
         | ((rs1    & 0x1F) << 15)
         | ((funct3 & 0x07) << 12)
         | (BITS(imm,  4, 0) <<  7)
         |  (opcode & 0x7F);
}

/* ── B-type ──────────────────────────────────────────────────────────────── *
 *  31     30    25 24   20 19   15 14  12 11    8  7     6      0
 *  [imm12][imm10:5][  rs2 ][  rs1 ][funct3][imm4:1][imm11][ opcode]
 * -------------------------------------------------------------------------- */
uint32_t encode_b(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm)
{
    return (BITS(imm, 12, 12) << 31)
         | (BITS(imm, 10,  5) << 25)
         | ((rs2    & 0x1F)   << 20)
         | ((rs1    & 0x1F)   << 15)
         | ((funct3 & 0x07)   << 12)
         | (BITS(imm,  4,  1) <<  8)
         | (BITS(imm, 11, 11) <<  7)
         |  (opcode & 0x7F);
}

/* ── U-type ──────────────────────────────────────────────────────────────── *
 *  31          12 11    7 6      0
 *  [  imm[31:12] ][  rd  ][ opcode]
 * -------------------------------------------------------------------------- */
uint32_t encode_u(unsigned opcode, unsigned rd, int imm)
{
    return ((unsigned)(imm & 0xFFFFF000))   /* keep bits [31:12] */
         | ((rd     & 0x1F) << 7)
         |  (opcode & 0x7F);
}

/* ── J-type ──────────────────────────────────────────────────────────────── *
 *  31     30      21  20    19      12 11    7 6      0
 *  [imm20][imm10:1][imm11][imm19:12  ][  rd  ][ opcode]
 * -------------------------------------------------------------------------- */
uint32_t encode_j(unsigned opcode, unsigned rd, int imm)
{
    return (BITS(imm, 20, 20) << 31)
         | (BITS(imm, 10,  1) << 21)
         | (BITS(imm, 11, 11) << 20)
         | (BITS(imm, 19, 12) << 12)
         | ((rd     & 0x1F)   <<  7)
         |  (opcode & 0x7F);
}
