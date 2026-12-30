# (kobjtool-1226) static call sites: the jumps of every section, then the calls; the sections' symbols where they are first needed
# objtool: --static-call
	.section .discard.addressable,"aw"
	.quad __SCK__a
	.quad __SCK__b
	.text
	.globl f
	.type f,@function
f:	push %rbx
	call __SCT__a
	call __SCT__b
	jne 1f
	pop %rbx
	jmp __SCT__b
1:	pop %rbx
	je __SCT__a
	ret
	.size f,.-f
	.section .z,"ax"
	.type z,@function
z:	call __SCT__a
	ret
	.size z,.-z
	.text
	.type g,@function
g:	call __SCT__a+4
	call *__SCT__a(%rip)
	lea __SCT__a(%rip),%rax
	jmp *__SCT__b(%rip)
	.size g,.-g
	.section .noinstr.text,"ax"
	.type n,@function
n:	jmp __SCT__b
	.size n,.-n
	.section .static_call.text,"ax"
	.globl __SCT__own
	.type __SCT__own,@function
__SCT__own: jmp def
	ret
	.size __SCT__own,.-__SCT__own
	.data
	.globl __SCK__own
__SCK__own: .quad 0
	.section .init.text,"ax"
	.type k,@function
k:	call __SCT__own
	jmp __SCT__own
	.size k,.-k
	.section .altinstr_replacement,"ax"
	call __SCT__a
	.section .foo,"a"
	.byte 0xe8
	.long __SCT__a-.-4
	.long __SCT__a-4-.
