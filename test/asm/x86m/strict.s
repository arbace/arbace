# What the processor refuses and a kernel must not count on: reserved bits, a nested task's flag, the processor's own accesses under SMAP
# (doc/asm/KERNEL-EMU-SURVEY.md, KE1). Each line the exception, its error code, and a page fault's address; 0xffff: none.
# with: lib/pc.s
# stdout: "2 MiB, bit 13 000000000000000e 0000000000000009 00007f0000200000\n"
# stdout: "1 GiB, bit 13 000000000000000e 0000000000000009 00007f0040000000\n"
# stdout: "iretq, NT 000000000000000d 0000000000000000\n"
# stdout: "cr3, bit 63 000000000000000d 0000000000000000\n"
# stdout: "cr3, bit 60 000000000000000d 0000000000000000\n"
# stdout: "dr7, bit 32 000000000000000d 0000000000000000\n"
# stdout: "fxsave, TS 0000000000000007 0000000000000000\n"
# stdout: "clflushopt, absent 000000000000000e 0000000000000000 00007f0000005000\n"
# stdout: "invpcid, no address 000000000000000d 0000000000000000\n"
# stdout: "invpcid, a PCID without PCIDE 000000000000000d 0000000000000000\n"
# stdout: "a gate to a program's code 000000000000000d 0000000000000030\n"
# stdout: "LDT in a user's page 000000000000ffff\n"
# stdout: "LDT in a user's page, SMAP 000000000000000e 0000000000000001 00007f0000000008\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	try text, at
	lea	\at(%rip), %rax
	mov	%rax, resume(%rip)
	lea	\text(%rip), %rdi
	call	say
	.endm
	.set	V, 0x7f0000000000
_start:
	call	pc_init
	movabs	$V, %r12
	mov	%cr3, %rbx
	lea	pdpt+7(%rip), %rax
	mov	%rax, 8*(V>>39&511)(%rbx)
	lea	pd+7(%rip), %rax
	mov	%rax, pdpt(%rip)
	lea	pt+7(%rip), %rax
	mov	%rax, pd(%rip)

	movq	$0x200000+0x2083, pd+8(%rip)
	try	p_2m, 1f
	mov	0x200000(%r12), %al
1:	call	note
	movq	$0x2083, pdpt+8(%rip)
	try	p_1g, 1f
	mov	0x40000000(%r12), %al
1:	call	note

	try	p_nt, 1f
	mov	%rsp, %rcx
	pushq	$0x18
	push	%rcx
	pushfq
	pushq	$0x10
	lea	1f(%rip), %rax
	push	%rax
	pushfq
	orl	$0x4000, (%rsp)
	popfq
	iretq
1:	mov	$0x7000, %esp
	pushfq					# off again, whichever way it came here
	andl	$~0x4000, (%rsp)
	popfq
	call	note

	try	p_cr3n, 1f
	mov	%rbx, %rax
	bts	$63, %rax
	mov	%rax, %cr3
1:	call	note
	mov	%rbx, %cr3
	try	p_cr3r, 1f
	mov	%rbx, %rax
	bts	$60, %rax
	mov	%rax, %cr3
1:	call	note
	mov	%rbx, %cr3
	try	p_dr7, 1f
	movabs	$0x100000400, %rax
	mov	%rax, %dr7
1:	call	note

	mov	%cr0, %rax			# the unit's state while CR0.TS says that it is another task's
	or	$8, %rax
	mov	%rax, %cr0
	try	p_ts, 1f
	fxsave	area(%rip)
1:	clts
	call	note
	try	p_clf, 1f
	clflushopt 0x5000(%r12)
1:	call	note

	xor	%ecx, %ecx			# invpcid of one address
	movabs	$0x0000800000000000, %rax
	mov	%rax, desc+8(%rip)
	try	p_inva, 1f
	xor	%ecx, %ecx
	invpcid	desc(%rip), %rcx
1:	call	note
	movq	$1, desc(%rip)
	movq	$0, desc+8(%rip)
	try	p_invp, 1f
	xor	%ecx, %ecx
	invpcid	desc(%rip), %rcx
1:	call	note

	movw	$0x30, idt+16*0x21+2(%rip)
	try	p_gate, 1f
	int	$0x21
1:	mov	$0x7000, %esp
	call	note

	lea	page+7(%rip), %rax		# an LDT in a page of the user's half: read for the processor, not by an instruction's operand
	mov	%rax, pt(%rip)
	invlpg	(%r12)
	movabs	$0x0000820000000fff, %rax
	mov	%rax, gdt_ldt(%rip)
	movq	$V>>32, gdt_ldt+8(%rip)
	mov	$0x60, %eax
	lldt	%ax
	try	p_ldt, 1f
	mov	$0xc, %eax
	mov	%eax, %fs
1:	call	note
	mov	%cr4, %rax
	or	$0x200000, %rax
	mov	%rax, %cr4
	try	p_smap, 1f
	mov	$0xc, %eax
	mov	%eax, %fs
1:	call	note
	call	finish

	.section .rodata
p_2m:	.asciz "2 MiB, bit 13"
p_1g:	.asciz "1 GiB, bit 13"
p_nt:	.asciz "iretq, NT"
p_cr3n:	.asciz "cr3, bit 63"
p_cr3r:	.asciz "cr3, bit 60"
p_dr7:	.asciz "dr7, bit 32"
p_ts:	.asciz "fxsave, TS"
p_clf:	.asciz "clflushopt, absent"
p_inva:	.asciz "invpcid, no address"
p_invp:	.asciz "invpcid, a PCID without PCIDE"
p_gate:	.asciz "a gate to a program's code"
p_ldt:	.asciz "LDT in a user's page"
p_smap:	.asciz "LDT in a user's page, SMAP"

	.data
	.p2align 12
page:	.quad	0, 0x00cff3000000ffff		# 0xc: a data segment
	.skip	4080
	.p2align 4
desc:	.quad	0, 0
area:	.skip	512
	.bss
	.p2align 12
pdpt:	.skip	4096
pd:	.skip	4096
pt:	.skip	4096
