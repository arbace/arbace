# Translation (doc/asm/KERNEL-EMU-SURVEY.md, KE1): page tables of its own beside the loader's; each line of an access the exception (0xffff:
# none), its error code and address; then the accessed and dirty bits the accesses left.
# with: lib/pc.s
# stdout: "absent 000000000000000e 0000000000000000 00007f0000000000\n"
# stdout: "absent, written 000000000000000e 0000000000000002 00007f0000000123\n"
# stdout: "read-only 000000000000ffff\n"
# stdout: "read-only, written, WP off 000000000000ffff\n"
# stdout: "read-only, written 000000000000000e 0000000000000003 00007f0000000008\n"
# stdout: "read-only, incremented 000000000000000e 0000000000000003 00007f0000000008\n"
# stdout: "no execute 000000000000000e 0000000000000011 00007f0000001000\n"
# stdout: "executed 000000000000ffff\n"
# stdout: "reserved bit 000000000000000e 0000000000000009 00007f0000003000\n"
# stdout: "across 000000000000000e 0000000000000000 00007f0000003000\n"
# stdout: "across, written 0000000000000000 000000000000000e 0000000000000002 00007f0000003000\n"
# stdout: "user's 000000000000ffff\n"
# stdout: "user's, SMAP 000000000000000e 0000000000000001 00007f0000004000\n"
# stdout: "user's, stac 000000000000ffff\n"
# stdout: "user's, clac 000000000000000e 0000000000000001 00007f0000004000\n"
# stdout: "user's, executed 000000000000000e 0000000000000011 00007f0000004000\n"
# stdout: "accessed, dirty 0000000000000023 0000000000000063 0000000000000003 0000000000000063 0000000000000027\n"
# stdout: "refused 0000000000000003 0000000000000001 0000000000000003 0000000000000001 0000000000000003 0000000000000001 0000000000000011 0000000000000003\n"
# stdout: "2 MiB 0000000000000001 1122334455667788\n"
# stdout: "code 0000000000000001 0000000000000002\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	try text, at
	lea	\at(%rip), %rax
	mov	%rax, resume(%rip)
	lea	\text(%rip), %rdi
	call	say
	.endm
	.set	V, 0x7f0000000000		# the tried pages: one directory entry of the loader's PML4 that is free
	# pte N BITS: page N of V is `page` with these bits
	.macro	pte n, bits
	lea	page(%rip), %rax
	movabs	$\bits, %rdx
	or	%rdx, %rax
	mov	%rax, pt+8*\n(%rip)
	invlpg	(%r12)
	invlpg	4096*\n(%r12)
	.endm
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
	mov	$0xc0000080, %ecx		# no-execute on
	rdmsr
	or	$0x800, %eax
	wrmsr

	try	p_none, 1f
	mov	(%r12), %al
1:	call	note
	try	p_nonew, 1f
	movb	$1, 0x123(%r12)
1:	call	note
	pte	0, 1				# read-only
	try	p_ro, 1f
	mov	(%r12), %al
1:	call	note
	try	p_rowp0, 1f			# written, CR0.WP off: allowed to the supervisor
	mov	%cr0, %rax
	and	$~0x10000, %rax
	mov	%rax, %cr0
	movb	$2, 8(%r12)
1:	call	note
	try	p_rowp1, 1f
	mov	%cr0, %rax
	or	$0x10000, %rax
	mov	%rax, %cr0
	movb	$3, 8(%r12)
1:	call	note
	try	p_rmw, 1f			# a read and write of a page that can only be read: a write's fault
	lock incl 8(%r12)
1:	call	note
	pte	1, 0x8000000000000003		# no execute
	try	p_nx, 1f
	movb	$0xc3, 4096(%r12)
	lea	4096(%r12), %rax
	call	*%rax
1:	mov	$0x7000, %esp
	call	note
	pte	2, 3
	try	p_x, 1f
	lea	8192(%r12), %rax
	call	*%rax
1:	call	note
	pte	3, 0x0008000000000003		# a reserved bit
	try	p_rsv, 1f
	mov	0x3000(%r12), %al
1:	call	note
	# an access across two pages, the second absent: the fault at the second's first byte
	try	p_cross, 1f
	movq	$0, pt+8*3(%rip)
	invlpg	0x3000(%r12)
	mov	0x2ffc(%r12), %rax
1:	call	note
	try	p_crossw, 1f			# nothing of it written
	movl	$0, 0x2ffc(%r12)
	movq	$-1, 0x2ffc(%r12)
1:	mov	0x2ffc(%r12), %edi
	call	hex
	call	note

	# the user's page, as the supervisor meets it
	pte	4, 7
	try	p_user, 1f
	mov	0x4000(%r12), %al
1:	call	note
	mov	%cr4, %rax			# SMEP and SMAP
	or	$0x300000, %rax
	mov	%rax, %cr4
	try	p_smap, 1f
	mov	0x4000(%r12), %al
1:	call	note
	try	p_stac, 1f
	stac
	mov	0x4000(%r12), %al
	clac
1:	call	note
	try	p_clac, 1f			# and refused again
	mov	0x4000(%r12), %al
1:	call	note
	try	p_smep, 1f
	stac
	lea	0x4000(%r12), %rax
	call	*%rax
1:	clac
	mov	$0x7000, %esp
	call	note

	# the accessed and dirty bits: page 5 only read, page 6 written, page 7 not touched; the tables above them
	pte	5, 3
	pte	6, 3
	pte	7, 3
	lea	p_ad(%rip), %rdi
	call	say
	mov	0x5000(%r12), %al
	mov	%al, 0x6000(%r12)
	mov	pt+8*5(%rip), %rdi
	and	$0xfff, %edi
	call	hex
	mov	pt+8*6(%rip), %rdi
	and	$0xfff, %edi
	call	hex
	mov	pt+8*7(%rip), %rdi
	and	$0xfff, %edi
	call	hex
	movb	$1, 0x5000(%r12)		# read before, written now
	mov	pt+8*5(%rip), %rdi
	and	$0xfff, %edi
	call	hex
	mov	pd(%rip), %rdi
	and	$0xfff, %edi
	call	hex
	call	nl

	# a refused access leaves no accessed bit: a write, a read and write, a fetch, of pages not used before
	.macro	refused n, bits, insn:vararg
	pte	\n, \bits
	lea	1f(%rip), %rax
	mov	%rax, resume(%rip)
	lea	4096*\n(%r12), %rcx
	mov	$1, %eax
	\insn
1:	mov	$0x7000, %esp
	mov	seen+8(%rip), %rdi
	call	hex
	mov	pt+8*\n(%rip), %rdi
	and	$0xfff, %edi
	call	hex
	.endm
	lea	p_refused(%rip), %rdi
	call	say
	refused	8, 1, mov %eax, (%rcx)
	refused	9, 1, add %eax, (%rcx)
	refused	10, 1, xchg %eax, (%rcx)
	refused	11, 0x8000000000000003, call *%rcx
	call	nl
	movq	$0xffff, seen(%rip)

	# a page of 2 MiB: its offset, and invlpg of one address in it dropping it whole
	lea	p_large(%rip), %rdi
	call	say
	movq	$0x200000+0x83, pd+8(%rip)
	mov	$_start-0x200000, %eax
	mov	0x200000(%r12,%rax), %rdi
	cmp	_start(%rip), %rdi
	sete	%al
	movzbl	%al, %edi
	call	hex
	movq	$0x800000+0x83, pd+8(%rip)
	invlpg	0x200000+0x1000(%r12)
	movabs	$0x1122334455667788, %rax
	mov	%rax, 0x800000+_start-0x200000
	mov	$_start-0x200000, %eax
	mov	0x200000(%r12,%rax), %rdi
	call	hex
	call	nl

	# the instruction bytes changed through another mapping of their page
	lea	p_code(%rip), %rdi
	call	say
	pte	2, 3
	movl	$0x00c301b0, page(%rip)		# mov $1, %al; ret
	xor	%eax, %eax
	lea	8192(%r12), %rcx
	call	*%rcx
	movzbl	%al, %edi
	call	hex
	movb	$2, page+1(%rip)
	call	*%rcx
	movzbl	%al, %edi
	call	hex
	call	nl
	call	finish

	.section .rodata
p_none:	.asciz "absent"
p_nonew: .asciz "absent, written"
p_ro:	.asciz "read-only"
p_rowp0: .asciz "read-only, written, WP off"
p_rowp1: .asciz "read-only, written"
p_rmw:	.asciz "read-only, incremented"
p_nx:	.asciz "no execute"
p_x:	.asciz "executed"
p_rsv:	.asciz "reserved bit"
p_cross: .asciz "across"
p_crossw: .asciz "across, written"
p_user:	.asciz "user's"
p_smap:	.asciz "user's, SMAP"
p_stac:	.asciz "user's, stac"
p_clac:	.asciz "user's, clac"
p_smep:	.asciz "user's, executed"
p_ad:	.asciz "accessed, dirty"
p_refused: .asciz "refused"
p_large: .asciz "2 MiB"
p_code:	.asciz "code"

	.data
	.p2align 12
page:	.byte	0xc3
	.skip	4095
	.bss
	.p2align 12
pdpt:	.skip	4096
pd:	.skip	4096
pt:	.skip	4096
