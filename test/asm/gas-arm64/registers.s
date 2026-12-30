// Names for registers. Arbace's own, EPL-1.0.
	.arch_extension mops
to	.req x3
from	.req x4
Count	.req x5
vec	.req v6
again	.req to
	mov to, FROM
	mov again, count
	add COUNT, to, from, lsl #2
	ldr x0, [to, from, lsl #3]
	ldr x0, [to, #8]!
	stp to, from, [sp, #-16]!
	setp [to]!, count!, from
	cpyfp [to]!, [from]!, count!
	mov vec.16b, v7.16b
	mov w0, vec.s[1]
	ld1 {vec.4s}, [to]
	b from				// a place, not the register
from:	cbz to, from
	.unreq from
	.unreq to
to	.req w9
	mov to, w1
	.quad vec			// a name of its own
