# gas: --64
# (khost-1226) Which jumps grow, asked where others before them have grown in the same round: a jump forward over an alignment is reckoned
# to where its target stood, one with none between, to where it will stand; one that grew once stays long though it would fit again.
	.text
back:	.zero 200, 0x90
# three that grow at once, by 11 bytes, and an alignment behind that takes 5 of them up and one that takes up all
	jmp	back
	jne	back
	jne	back
	js	over
	.zero 100, 0x90
	.p2align 4
	.zero 16, 0x90
over:	nop
	.p2align 6
	.globl second
second:	.zero 200, 0x90
	jmp	second
	jne	second
	jne	second
	js	plain
	.zero 120, 0x90
plain:	nop
	.p2align 6
third:	.zero 200, 0x90
	jne	third
	jne	third
	js	far
before:	nop
	jne	third
	.zero 40, 0x90
	.p2align 4
	.zero 68, 0x90
	jmp	before
	.zero 6, 0x90
far:	nop
