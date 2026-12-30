// The constants of `ldr REGISTER, =VALUE`: a pool a size, the small ones first; no constant is made by a move; an equal one is taken again; what
// no .ltorg wrote comes at the end, the pool made last first, its section's others with it. Arbace's own, EPL-1.0.
	ldr x0, =1
	ldr w1, =0x12345678
	ldr x2, =there + 4
	ldr x3, =there + 4
	ldr x4, =1
	ldrsw x5, =0x12345678
	ldr w6, =there
	nop
	.ltorg
	ldr x0, =1
	ldr q7, =-1
	ldr d8, =here
	ldr s9, =7
	ldr w10, =-2
here:	nop
	.section .t,"ax",@progbits
	ldr x0, =here
	.subsection 1
	ldr x0, =elsewhere
	.previous
	.section .u,"ax",@progbits
	ldr w0, =3
	.data
	.byte 1
	.balign 4
	.pool
