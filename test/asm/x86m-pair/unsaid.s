# Two builds of one program, of our own writing, that differ where a function's result and the bytes it left in the memory don't say it (doc/asm/KERNEL-EMU-SURVEY.md
# §8, "What a judge does not see"). A line that begins with #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a, b  the same: another register, a frame of another size
#   c     a function that goes round for good, where a's goes on
#   d     another value sent to a port
#   e     another value in a model register
#   f     another value in a device's memory
#   g     a lock that is not taken: 1 and then 0 stored in a, nothing here
#   h     a store behind the first thing given, as far as a's behind the second
#   i     the end: no handler for an exception, where a's halts
#   j     the address of another thing of the frame, given and stored (told, not judged)
#   k     the lock is the variable's other half
#   l     the physical address of a processor's variable, sent to a model register: the variable stands elsewhere there. The same
#   m     another variable's
#   n     the same one's, with another bit below
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
	.set	APIC, 0xfee00000
	.set	ROOM, 0x900000			# where the first processor's variables are, in the row of all memory
_stext:
	.type	_start, @function
_start:	call	pc_init
	movabs	$0xffff888000000000 + ROOM, %rax
	lea	__per_cpu_start(%rip), %rdx
	sub	%rdx, %rax
	mov	%rax, __per_cpu_offset(%rip)
	call	work
	call	mask
	call	raise
	call	outer
	call	last
#abcdefghjklmn|	cli
#abcdefghjklmn|	hlt
#i|	lidt	none(%rip)
#i|	ud2
	nop
	.size	_start, .-_start

	.type	work, @function
work:	movl	$1, done(%rip)
#c|1:	pause
#c|	jmp	1b
	ret
	.size	work, .-work

	.type	mask, @function
mask:
#abcefghijklmn|	mov	$0xfb, %al
#d|	mov	$0xff, %al
	out	%al, $0x21
#abcdfghijklmn|	mov	$0x5000, %eax
#e|	mov	$0x6000, %eax
	xor	%edx, %edx
	mov	$0xc0000102, %ecx
	wrmsr
#abcdefghijkln|	lea	mine(%rip), %rax
#m|	lea	yours(%rip), %rax
	lea	__per_cpu_start(%rip), %rdx
	sub	%rdx, %rax
#abcdefghijklm|	add	$ROOM + 1, %rax
#n|	add	$ROOM, %rax
	xor	%edx, %edx
	wrmsr
#acdefghijklmn|	mov	$APIC, %edx
#acdeghijklmn|	movl	$0x10000, 0x350(%rdx)
#f|	movl	$0x10001, 0x350(%rdx)
#b|	mov	$APIC + 0x350, %ecx
#b|	movl	$0x10000, (%rcx)
	xor	%eax, %eax
	ret
	.size	mask, .-mask

	.type	raise, @function
raise:
#abcdefhijlmn|	movl	$1, lock(%rip)
#k|	movl	$1, lock+4(%rip)
	addl	$1, number(%rip)
#abcdefhijlmn|	movl	$0, lock(%rip)
#k|	movl	$0, lock+4(%rip)
	ret
	.size	raise, .-raise

# a thing of 8 bytes and one of 16, which in the builds but h lies right behind it
	.type	outer, @function
outer:
#acdefghijklmn|	sub	$0x88, %rsp
#b|	sub	$0xa8, %rsp
	movq	$0, 0x28(%rsp)
	movq	$0, 0x30(%rsp)
	movq	$0, 0x48(%rsp)
	movq	$1, 0x50(%rsp)
	movq	$2, 0x60(%rsp)
	lea	0x20(%rsp), %rdi
#abcdefgijklmn|	lea	0x28(%rsp), %rsi
#h|	lea	0x40(%rsp), %rsi
	call	fill
#abcdefghiklmn|	lea	0x50(%rsp), %rdi
#j|	lea	0x60(%rsp), %rdi
	call	hang
#acdefghijklmn|	add	$0x88, %rsp
#b|	add	$0xa8, %rsp
	ret
	.size	outer, .-outer
	.type	fill, @function
fill:
#abcdefgijklmn|	movq	$7, 8(%rsi)
#h|	movq	$7, 16(%rdi)
	ret
	.size	fill, .-fill
	.type	hang, @function
hang:	mov	%rdi, waiter(%rip)
	ret
	.size	hang, .-hang

	.type	last, @function
last:	ret
	.size	last, .-last
_etext:	int3

	.data
	.p2align 3
	.type	done, @object
done:	.quad	0
	.size	done, 8
	.type	lock, @object
lock:	.quad	0
	.size	lock, 8
	.type	number, @object
number:	.quad	0
	.size	number, 8
	.type	waiter, @object
waiter:	.quad	0
	.size	waiter, 8
none:	.word	0
	.quad	0

	.data
	.globl	__per_cpu_start, __per_cpu_end, __per_cpu_offset, mine, yours
	.balign	64
__per_cpu_start:
#l|	.type	yours, @object
#l|yours:	.quad	0, 0
#l|	.size	yours, 16
	.type	mine, @object
mine:	.quad	0, 0
	.size	mine, 16
#abcdefghijkmn|	.type	yours, @object
#abcdefghijkmn|yours:	.quad	0, 0
#abcdefghijkmn|	.size	yours, 16
__per_cpu_end:
	.type	__per_cpu_offset, @object
__per_cpu_offset: .quad	0, 0
	.size	__per_cpu_offset, 16
