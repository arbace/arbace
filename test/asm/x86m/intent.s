# What a page fault says of an instruction that reads and writes a page that isn't there: that it was to be written (error code 2), though the
# read comes first (doc/asm/KERNEL-EMU-SURVEY.md). One that reads alone says 0. Each line the vector, the error code and the address.
# with: lib/pc.s
# stdout: "mov 000000000000000e 0000000000000000 0000000200000120\n"
# stdout: "store 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "add 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "adc 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "and 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "xor 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "cmp 000000000000000e 0000000000000000 0000000200000120\n"
# stdout: "test 000000000000000e 0000000000000000 0000000200000120\n"
# stdout: "from 000000000000000e 0000000000000000 0000000200000120\n"
# stdout: "inc 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "dec 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "neg 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "not 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "xchg 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "xadd 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "cmpxchg 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "bt 000000000000000e 0000000000000000 0000000200000120\n"
# stdout: "bts 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "btr 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "btc 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "shl 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "sar 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "rol 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "rcl 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "rcr 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "shl0 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "shr0 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "rol0 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "rcl0 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "shld 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "shrd 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "shld0 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "sete 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "pop 000000000000000e 0000000000000002 0000000200000120\n"
# stdout: "across 000000000000000e 0000000000000002 0000000100000000\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	try text, at
	lea	\at(%rip), %rax
	mov	%rax, resume(%rip)
	lea	\text(%rip), %rdi
	call	say
	mov	$1, %eax
	mov	$1, %ecx
	mov	%rsp, %r15
	.endm
_start:
	call	pc_init
	movabs	$0x200000120, %rbx		# beyond the 4 GiB that are mapped
	try	t_mov, 1f
	mov	(%rbx), %eax
1:	mov	%r15, %rsp
	call	note
	try	t_store, 1f
	mov	%eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_add, 1f
	add	%eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_adc, 1f
	adcl	$1, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_and, 1f
	lock andl	$1, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_xor, 1f
	xorb	$1, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_cmp, 1f
	cmp	%eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_test, 1f
	test	%eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_from, 1f
	add	(%rbx), %eax
1:	mov	%r15, %rsp
	call	note
	try	t_inc, 1f
	incl	(%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_dec, 1f
	decq	(%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_neg, 1f
	negl	(%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_not, 1f
	notw	(%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_xchg, 1f
	xchg	%eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_xadd, 1f
	xadd	%eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_cmpxchg, 1f
	cmpxchg	%ecx, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_bt, 1f
	bt	%eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_bts, 1f
	bts	%eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_btr, 1f
	btrl	$3, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_btc, 1f
	lock btcl	$3, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_shl, 1f
	shll	$1, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_sar, 1f
	sarq	$5, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_rol, 1f
	rolb	$3, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_rcl, 1f
	rcll	$2, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_rcr, 1f
	rcrl	$1, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_shl0, 1f
	shll	$0, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_shr0, 1f
	xor	%ecx, %ecx
	shrl	%cl, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_rol0, 1f
	mov	$32, %ecx
	roll	%cl, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_rcl0, 1f
	xor	%ecx, %ecx
	rcll	%cl, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_shld, 1f
	shld	$3, %eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_shrd, 1f
	mov	$3, %ecx
	shrd	%cl, %eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_shld0, 1f
	xor	%ecx, %ecx
	shld	%cl, %eax, (%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_sete, 1f
	sete	(%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_pop, 1f
	push	%rax
	popq	(%rbx)
1:	mov	%r15, %rsp
	call	note
	try	t_across, 1f			# four bytes of which two are there: the address is the first that isn't
	mov	$0xfffffffe, %ebx		# the last two bytes that are mapped
	addl	$1, (%rbx)
1:	call	note
	call	finish

	.section .rodata
t_mov: .asciz "mov"
t_store: .asciz "store"
t_add: .asciz "add"
t_adc: .asciz "adc"
t_and: .asciz "and"
t_xor: .asciz "xor"
t_cmp: .asciz "cmp"
t_test: .asciz "test"
t_from: .asciz "from"
t_inc: .asciz "inc"
t_dec: .asciz "dec"
t_neg: .asciz "neg"
t_not: .asciz "not"
t_xchg: .asciz "xchg"
t_xadd: .asciz "xadd"
t_cmpxchg: .asciz "cmpxchg"
t_bt: .asciz "bt"
t_bts: .asciz "bts"
t_btr: .asciz "btr"
t_btc: .asciz "btc"
t_shl: .asciz "shl"
t_sar: .asciz "sar"
t_rol: .asciz "rol"
t_rcl: .asciz "rcl"
t_rcr: .asciz "rcr"
t_shl0: .asciz "shl0"
t_shr0: .asciz "shr0"
t_rol0: .asciz "rol0"
t_rcl0: .asciz "rcl0"
t_shld: .asciz "shld"
t_shrd: .asciz "shrd"
t_shld0: .asciz "shld0"
t_sete: .asciz "sete"
t_pop: .asciz "pop"
t_across: .asciz "across"
