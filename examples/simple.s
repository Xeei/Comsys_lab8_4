# simple.s — basic RV32I example

        addi  sp, sp, -16       # allocate stack frame
        sw    ra, 12(sp)        # save return address

        lui   a0, 0x00010000    # a0 = 0x10000 (upper 20 bits)
        addi  a1, x0, 5        # a1 = 5
        addi  a2, x0, 3        # a2 = 3

        add   a3, a1, a2        # a3 = a1 + a2  (8)
        sub   a4, a1, a2        # a4 = a1 - a2  (2)
        and   a5, a1, a2        # a5 = a1 & a2  (1)
        or    a6, a1, a2        # a6 = a1 | a2  (7)

        # simple countdown loop
        addi  t0, x0, 3        # t0 = 3
loop:
        addi  t0, t0, -1        # t0--
        bne   t0, x0, loop      # if t0 != 0, repeat

        # store result
        sw    a3, 0(sp)         # mem[sp+0] = a3

        lw    ra, 12(sp)        # restore return address
        addi  sp, sp, 16        # free stack frame
        jalr  x0, 0(ra)         # return
