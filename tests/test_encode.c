#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../src/encode.h"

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

int main(void)
{
    printf("=== test_encode ===\n\n");

    /* ── R-type ───────────────────────────────────────────────────────────
     * add x1, x2, x3  ->  0x003100B3
     *   opcode=0x33 funct3=0x0 funct7=0x00  rd=1 rs1=2 rs2=3
     * sub x1, x2, x3  ->  0x40310033  (wait — rd=1,rs1=2,rs2=3, op=0x33)
     *   funct7=0x20 -> 0x403100B3
     */
    printf("-- R-type --\n");
    check("add x1,x2,x3",  encode_r(0x33, 0x0, 0x00, 1, 2, 3), 0x003100B3);
    check("sub x1,x2,x3",  encode_r(0x33, 0x0, 0x20, 1, 2, 3), 0x403100B3);
    /* or: funct7=0 rs2=7 rs1=6 funct3=6 rd=5 opcode=0x33
     *  = 0<<25 | 7<<20 | 6<<15 | 6<<12 | 5<<7 | 0x33
     *  = 0x007362B3 -- recalc */
    check("or  x5,x6,x7 v2", encode_r(0x33, 0x6, 0x00, 5, 6, 7), 0x007362B3);
    check("and x8,x9,x10", encode_r(0x33, 0x7, 0x00, 8, 9, 10), 0x00A4F433);

    /* ── I-type ───────────────────────────────────────────────────────────
     * addi x1, x2, 4   -> imm=4 rs1=2 funct3=0 rd=1 opcode=0x13
     *   = 4<<20 | 2<<15 | 0<<12 | 1<<7 | 0x13
     *   = 0x00410093
     * addi x1, x2, -1  -> imm=-1 = 0xFFF
     *   = 0xFFF<<20 | 2<<15 | 0<<12 | 1<<7 | 0x13
     *   = 0xFFF10093
     * lw x3, 8(x4)     -> imm=8 rs1=4 funct3=2 rd=3 opcode=0x03
     *   = 8<<20 | 4<<15 | 2<<12 | 3<<7 | 0x03
     *   = 0x00822183
     */
    printf("-- I-type --\n");
    check("addi x1,x2,4",   encode_i(0x13, 0x0, 1, 2,  4), 0x00410093);
    check("addi x1,x2,-1",  encode_i(0x13, 0x0, 1, 2, -1), 0xFFF10093);
    check("lw   x3,8(x4)",  encode_i(0x03, 0x2, 3, 4,  8), 0x00822183);
    check("jalr x0,0(x1)",  encode_i(0x67, 0x0, 0, 1,  0), 0x00008067);

    /* ── S-type ───────────────────────────────────────────────────────────
     * sw x2, 4(x3)  -> imm=4 rs1=3 rs2=2 funct3=2 opcode=0x23
     *   imm[11:5]=0  imm[4:0]=4
     *   = 0<<25 | 2<<20 | 3<<15 | 2<<12 | 4<<7 | 0x23
     *   = 0x0021A223  -- wait: 4<<7=0x200, 2<<12=0x2000, 3<<15=0x18000
     *     2<<20=0x200000, opcode=0x23
     *   = 0x0021A223
     * sw x5, -4(x6) -> imm=-4=0xFF...FC, imm[11:5]=0x7F, imm[4:0]=0x1C
     *   = 0x7F<<25 | 5<<20 | 6<<15 | 2<<12 | 0x1C<<7 | 0x23
     *   = 0xFE532E23
     */
    printf("-- S-type --\n");
    check("sw x2, 4(x3)",  encode_s(0x23, 0x2, 3, 2,  4), 0x0021A223);
    check("sw x5,-4(x6)",  encode_s(0x23, 0x2, 6, 5, -4), 0xFE532E23);
    check("sb x1, 0(x2)",  encode_s(0x23, 0x0, 2, 1,  0), 0x00110023);

    /* ── B-type ───────────────────────────────────────────────────────────
     * beq x1,x2, 8  -> imm=8=0b1000
     *   imm[12]=0 imm[10:5]=0 rs2=2 rs1=1 funct3=0 imm[4:1]=4 imm[11]=0
     *   = 0<<31|0<<25|2<<20|1<<15|0<<12|4<<8|0<<7|0x63
     *   = 0x00208463
     * bne x3,x4,-8 -> imm=-8=0x...FF8
     *   imm[12]=1 imm[11]=1 imm[10:5]=0x3F imm[4:1]=0xC
     *   = 1<<31|0x3F<<25|4<<20|3<<15|1<<12|0xC<<8|1<<7|0x63
     *   = 0xFE419CE3
     */
    printf("-- B-type --\n");
    check("beq x1,x2,8",   encode_b(0x63, 0x0, 1, 2,  8), 0x00208463);
    check("bne x3,x4,-8",  encode_b(0x63, 0x1, 3, 4, -8), 0xFE419CE3);
    check("blt x0,x1,4",   encode_b(0x63, 0x4, 0, 1,  4), 0x00104263);

    /* ── U-type ───────────────────────────────────────────────────────────
     * lui x1, 0x12345000  -> imm=0x12345000 rd=1 opcode=0x37
     *   = 0x12345000 | 1<<7 | 0x37 = 0x123450B7
     * auipc x2, 0x1000    -> imm=0x1000<<12=0x1000000? No:
     *   lui/auipc: imm already contains the upper 20 bits *shifted*
     *   auipc x2, 0x00001000 -> 0x00001097
     */
    printf("-- U-type --\n");
    check("lui   x1,0x12345000", encode_u(0x37, 1, 0x12345000), 0x123450B7);
    check("auipc x2,0x1000",     encode_u(0x17, 1, 0x00001000), 0x00001097);

    /* ── J-type ───────────────────────────────────────────────────────────
     * jal x1, 4  -> imm=4=0b100
     *   imm[20]=0 imm[10:1]=2 imm[11]=0 imm[19:12]=0 rd=1 opcode=0x6F
     *   = 0<<31|2<<21|0<<20|0<<12|1<<7|0x6F
     *   = 0x004000EF
     * jal x0, -4 -> imm=-4=0xFFFFFFFC
     *   imm[20]=1 imm[10:1]=0x3FE imm[11]=1 imm[19:12]=0xFF
     *   = 1<<31|0x3FE<<21|1<<20|0xFF<<12|0<<7|0x6F
     *   = 0xFFDFF06F
     */
    printf("-- J-type --\n");
    check("jal x1, 4",   encode_j(0x6F, 1,  4), 0x004000EF);
    check("jal x0,-4",   encode_j(0x6F, 0, -4), 0xFFDFF06F);

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed ? EXIT_FAILURE : EXIT_SUCCESS;
}
