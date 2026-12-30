# (kasm-1226) which symbol a relocation names, in which order the symbols stand, and when a branch is resolved
.text
f:	ret
	call f
	call later
	call und
	.globl g
	call g
g:	call g
	jmp g
	jmp und
	je und
	je g
	jmp later
	call und@PLT
	call f@PLT
	call und+4
	jmp f+1
	.weak w
w:	call w
	jmp w
	.hidden h
	.globl h
h:	call h
	jmp h
later:	ret
l2:	ret
.section .t,"ax",@progbits
impl:	ret
	.type impl,@function
	.size impl, .-impl
	.weak wa
	.set wa, impl
	.globl ga
	.set ga, impl
	.set la, impl
	.set l3, l2
	.globl g2
	.set g2, l2
	.set u, undef
	.globl gu
	.set gu, undef2
	call f
	call g
	call later
	call l2
	jmp f
	jmp later
	jmp l2
	call l2+4
	call wa
	call ga
	call la
	jmp wa
	jmp la
	call l3
	call g2
	call u
	call gu
.Lt:	call .Lt
	jmp .Lt
	call .Ld
	lea .Ld(%rip), %rax
	mov und@GOTPCREL(%rip), %rax
	mov f(%rip), %eax
	movl $1, g(%rip)
	mov $f, %eax
	mov $f, %rax
	movabs $f, %rax
	mov f, %eax
	push $f
.data
.Ld:	.quad wa, ga, la, l3, g2, u, gu, impl, f, later, .Lt, und-., f-., 2f-1f, x1@GOTOFF
1:	.long 0
2:	.globl never
	.weak neverw
	.comm common,16,8
	.lcomm local,9
	.comm c3,3
	.comm c100,100
	.local lc
	.comm lc,5
	.set n1, 1
	n1 = n1 + 1
	.long n1
	.globl n1
	.type obj STT_OBJECT
obj:	.long 0
	.size obj, .-obj
	.type fn STT_FUNC
# a local label of a mergeable section stays a symbol, made where it is first named
	.section .m,"aM",@progbits,16
	.balign 16
.Lm2:	.octa 2
.Lm1:	.octa 1
	.text
	movdqa .Lm1(%rip), %xmm1
	movdqa .Lm2(%rip), %xmm2
