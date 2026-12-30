/* What unit.S brings in. */
#define ENTER(n) .globl n; .type n, %function; .balign 8; n:
#define LEAVE(n) ret; .size n, . - n
#define OFFSET(k) (4 * (k))
#define NAMED(w) #w
	.macro	adr_to r, at
	adrp	\r, \at
	add	\r, \r, :lo12:\at
	.endm
