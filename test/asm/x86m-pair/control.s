# Two builds of one program, of our own writing, that differ in what an instruction does to the processor itself, which neither a result nor the memory says
# (doc/asm/KERNEL-EMU-SURVEY.md §8, "What a judge does not see"). A line that begins with #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a, b  the same: another register, the variables at other addresses
#   c     a translation not forgotten (invlpg left out)
#   d     one forgotten twice
#   e     another address's
#   f     CR0: writes of the kernel's to read-only pages let through
#   g     CR3 not written again
#   h     CR4: pages of all contexts not kept
#   j     the table of the interrupts: another of the same bytes
#   k     the table of the segments: another limit
#   l     a selector of no LDT not loaded
#   m     the task's register not loaded again
#   n     XCR0 without the vectors
#   o     the caches not written back
#   p     swapgs twice, nowhere
#   q     clts left out
#   r     invpcid of every context, not of one
#   s     and of another one
#   t     a debug register's address
#   u     the floating-point state taken from another place
#   v     the parts of it that are taken
#   w     the base of GS
#   x     a data segment's selector
#   y     interrupts off in a function that is called with them on
#   z     and on at a function's return
#   A     the user's pages left open to the kernel at a return
#   B     a page where a stack pointer has been, and another such
#   C     another variable locked
#   D     a bit beside the table's address in cr3
#   E     cli left out of a function that calls nothing and leaves the flags as they were
#   F     popfq with interrupts on for one instruction
#   G     sti left out before a cli
#   H     the user's pages left open between two accesses
#   I     verw left out
#   J     another line taken out of the caches
#   K     iretq to where interrupts are on for one instruction
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	call	pc_init
	mov	%cr4, %rax
	or	$0x50680, %rax			# FSGSBASE, OSXSAVE, OSFXSR, OSXMMEXCPT, PGE
	mov	%rax, %cr4
	mov	$7, %eax
	xor	%edx, %edx
	xor	%ecx, %ecx
	xsetbv
	fxsave	state(%rip)
	fxsave	other(%rip)
	mov	$7, %eax
	xsave	area(%rip)
	call	pages
	call	registers
	call	tables
	call	units
	sti
#y|	cli
	call	open
	sti
	call	shut
	cli
	call	user
	clac
	call	mask
	call	last
	cli
	hlt
	nop
	.size	_start, .-_start

	.type	pages, @function
pages:
#acdefghjklmnopqrstuvwxyzABCDEFGHIJK|	lea	mine(%rip), %rax
#b|	lea	mine(%rip), %rdx
#abdfghjklmnopqrstuvwxyzABCDEFGHIJK|	invlpg	mine(%rip)
#d|	invlpg	mine(%rip)
#e|	invlpg	yours(%rip)
	mov	%rsp, %rsi
	mov	$0x7f8000, %esp
	push	%rax
	mov	%rsi, %rsp
#abcdefghjklmnopqrstuvwxyzACDEFGHIJK|	invlpg	0x7f4000
#B|	invlpg	0x7f6000
#abcdefghjklmnopqrstuvwxyzABDEFGHIJK|	lock
#abcdefghjklmnopqrstuvwxyzABDEFGHIJK|	incl	mine(%rip)
#C|	lock
#C|	incl	yours(%rip)
#C|	decl	yours(%rip)
#C|	incl	mine(%rip)
	mov	%cr3, %rdx
#D|	or	$8, %rdx
#abcdefhjklmnopqrstuvwxyzABCDEFGHIJK|	mov	%rdx, %cr3
	mov	$1, %ecx
#s|	mov	$3, %ecx
#s|	jmp	1f
#r|	mov	$2, %ecx
1:	invpcid	context(%rip), %rcx
#abcdefghjklmnpqrstuvwxyzABCDEFGHIJK|	wbinvd
	ret
	.size	pages, .-pages

	.type	registers, @function
registers:
	mov	%cr0, %rax
#abcdeghjklmnopqrstuvwxyzABCDEFGHIJK|	or	$0x10000, %eax
#f|	and	$~0x10000, %eax
	mov	%rax, %cr0
#abcdefghjklmnoprstuvwxyzABCDEFGHIJK|	clts
	mov	%cr4, %rax
#h|	and	$~0x80, %eax
	mov	%rax, %cr4
#abcdefghjklmnopqrsuvwxyzABCDEFGHIJK|	mov	$0x1000, %eax
#t|	mov	$0x1008, %eax
	mov	%rax, %dr0
	xor	%eax, %eax
	ret
	.size	registers, .-registers

	.type	tables, @function
tables:
#abcdefghklmnopqrstuvwxyzABCDEFGHIJK|	lidt	idtr(%rip)
#j|	lea	idt(%rip), %rsi
#j|	lea	copy(%rip), %rdi
#j|	mov	$512, %ecx
#j|	rep movsq
#j|	lea	copy(%rip), %rax
#j|	mov	%rax, idtr+2(%rip)
#j|	lidt	idtr(%rip)
#j|	lea	idt(%rip), %rax
#j|	mov	%rax, idtr+2(%rip)
#k|	subw	$8, gdtr(%rip)
	lgdt	gdtr(%rip)
#k|	addw	$8, gdtr(%rip)
	xor	%eax, %eax
#abcdefghjkmnopqrstuvwxyzABCDEFGHIJK|	lldt	%ax
	movb	$0x89, gdt_tss+5(%rip)
	mov	$0x40, %eax
#abcdefghjklnopqrstuvwxyzABCDEFGHIJK|	ltr	%ax
#m|	movb	$0x8b, gdt_tss+5(%rip)
#abcdefghjklmnopqrstuvwyzABCDEFGHIJK|	mov	$0x18, %eax
#x|	mov	$0, %eax
	mov	%eax, %es
	xor	%eax, %eax
#p|	swapgs
#p|	swapgs
#abcdefghjklmnopqrstuvxyzABCDEFGHIJK|	mov	$0x1000, %eax
#w|	mov	$0x2000, %eax
	wrgsbase %rax
	xor	%eax, %eax
	ret
	.size	tables, .-tables

	.type	units, @function
units:	xor	%ecx, %ecx
	xor	%edx, %edx
#abcdefghjklmopqrstuvwxyzABCDEFGHIJK|	mov	$7, %eax
#n|	mov	$3, %eax
	xsetbv
#abcdefghjklmnopqrstvwxyzABCDEFGHIJK|	fxrstor	state(%rip)
#u|	fxrstor	other(%rip)
#abcdefghjklmnopqrstuwxyzABCDEFGHIJK|	mov	$3, %eax
#v|	mov	$1, %eax
	xrstor	area(%rip)
	xor	%eax, %eax
	ret
	.size	units, .-units

	.type	open, @function
open:	nop
	ret
	.size	open, .-open

	.type	shut, @function
shut:
#abcdefghjklmnopqrstuvwxyABCDEFGHIJK|	cli
	ret
	.size	shut, .-shut

	.type	user, @function
user:	stac
#abcdefghjklmnopqrstuvwxyzBCDEFGHIJK|	clac
	ret
	.size	user, .-user

	.type	mask, @function
mask:	pushfq
	pop	%rdx
#abcdefghjklmnopqrstuvwxyzABCDFGHIJK|	cli
	incq	mine(%rip)
#F|	or	$0x200, %rdx
	push	%rdx
	popfq
	cli
#abcdefghjklmnopqrstuvwxyzABCDEFHIJK|	sti
	cli
	stac
	incq	mine(%rip)
#abcdefghjklmnopqrstuvwxyzABCDEFGIJK|	clac
#abcdefghjklmnopqrstuvwxyzABCDEFGIJK|	stac
	incq	mine(%rip)
	clac
#abcdefghjklmnopqrstuvwxyzABCDEFGHJK|	verw	selector(%rip)
#abcdefghjklmnopqrstuvwxyzABCDEFGHIK|	clflush	mine(%rip)
#J|	clflush	yours(%rip)
	mov	%rsp, %rcx
	mov	%ss, %eax
	push	%rax
	push	%rcx
	pushfq
#K|	orq	$0x200, (%rsp)
	mov	%cs, %eax
	push	%rax
	lea	1f(%rip), %rax
	push	%rax
	iretq
1:	cli
	xor	%eax, %eax
	xor	%edx, %edx
	ret
	.size	mask, .-mask

	.type	last, @function
last:	ret
	.size	last, .-last
_etext:	int3

	.data
	.p2align 6
#b|	.quad	0, 0, 0, 0, 0, 0, 0, 0
	.type	state, @object
state:	.skip	512
	.size	state, 512
	.type	other, @object
other:	.skip	512
	.size	other, 512
	.type	area, @object
area:	.skip	1024
	.size	area, 1024
	.type	context, @object
context: .quad	0, 0
	.size	context, 16
	.type	selector, @object
selector: .quad	0x18
	.size	selector, 8
	.type	mine, @object
mine:	.quad	0
	.size	mine, 8
	.type	yours, @object
yours:	.quad	0
	.size	yours, 8
	.p2align 4
	.type	copy, @object
copy:	.skip	4096
	.size	copy, 4096
