// How many elements a vector has, written without a pattern: all of them, once. A sum over a table, a predicate's own walk, and each form
// of the counts, in x and in w. Arbace's own, EPL-1.0.
	.arch armv8-a+sve
	.text
// x0 the table of bytes, x1 its length: how many full vectors, and what is left
full:	cntb x2
	udiv x3, x1, x2
	msub x4, x3, x2, x1
	mov x5, xzr
0:	cmp x5, x1
	b.hs 1f
	incb x5
	b 0b
1:	decb x5
	ret
all:	cntb x9
	cnth x10
	cntw x11
	cntd xzr
	incb x12
	inch x13
	incw x14
	incd x15
	decb x16
	dech x17
	decw x18
	decd x19
	sqincb x20
	sqinch x21
	sqincw x22
	sqincd x23
	uqincb x24
	uqinch w25
	uqincw x26
	uqincd w27
	sqdecb x28
	sqdech x29
	sqdecw x30
	sqdecd x0
	uqdecb w1
	uqdech x2
	uqdecw w3
	uqdecd x4
