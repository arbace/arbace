# dropped-words-2-1224, abf570's reading of 2026-12-24 beside gas 2.45.1: the rep family before nop with no operand (pause's
# bytes), bsf and bsr (tzcnt's, lzcnt's), and rep, repe and repz before montmul and xsha1, taken in both syntaxes; before a nop
# with an operand, SSE's movsd and cmpsd, and repne before montmul, refused; lock with {evex} refused (our words, gas's not sent).
	.text
	rep nop
	repe nop
	repz nop
	repne nop
	repnz nop
	rep bsfl %eax, %ecx
	repe bsrq (%rdi), %rax
	repne bsfw %ax, %cx
	rep montmul
	repe xsha1
	repz montmul
	rep movsl
	repne scasb
	.intel_syntax noprefix
	rep nop
	rep bsf eax, ecx
	repnz bsr rax, qword ptr [rdi]
	.att_syntax prefix
	rep nopw (%rax)
	repne nopl (%rax)
	repne montmul
	rep movsd %xmm0, %xmm1
	rep cmpsd $1, %xmm0, %xmm1
	{evex} lock addl %eax, (%rdi)
