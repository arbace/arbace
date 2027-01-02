# Two builds of one program (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing, in which the same things have other names or other distances;
# named.sig says what is compared. bin/repr-asm x86m-check makes the builds:
#   a  queue: stores into a frame of its caller's, which only a word outside the stacks leads to, beside the thing that it is given
#      hang: hangs a thing into the slot of a table that a hash chooses; the thing leads back to its slot
#      next: gives the place on the stack that a word leads to which it was given
#      tell: is given one of two things that a compiler numbers
#      lock: is given a variable without a size, which stands before another
#      early: is given a place of the image by its address in a row of all memory, which isn't there yet
#      fill: fills a variable by the program's own layout
#      mask: sets bits of a word in the second of two things on its caller's stack, the whole word of it or the one byte that changes
#      poke: writes a byte into each place of a static call, by another address of the code
#   b  each lies elsewhere, the things have other numbers, the variable has a byte, and one more place calls by the same pointer. The same
#   c  b, but queue stores another number
#   d  b, but queue stores nothing
#   e  b, but queue stores behind the place
#   f  b, but the thing leads back to the slot behind its own
#   g  b, but next gives the place behind
#   h  b, but the thing that tell is given holds another number
#   i  b, but lock is given another variable
#   j  b, but early is given the place behind
#   k  b, but mask sets one more bit
#   l  b, but the time is asked for once more, and nothing made of it: what the machine was asked says where
#   m  b, but pick is given another function that begins alike
#   n  b, but pick is given another table, of the same first bytes
#   o  b, but pick is given another text, which is the same for 80 letters
#   p  b, but pick is given a table that has no name, though the one it is to have is there
#   q  b, but pick is given the end of a text for an empty one
#   r  b, but pick is given the other of two things of one name: told, no difference
#   s  b, but pick is given the other of two functions of one name: the same
#   t  b, but both gives the second call another of its variables: told, no difference
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:
	call	pc_init
	lea	thing(%rip), %rdi
#j|	add	$8, %rdi
	movabs	$0xffff888000000000, %rax
	add	%rax, %rdi
	lea	1f(%rip), %rcx			# it is missed there first, as a kernel does that puts it in then
	mov	%rcx, resume(%rip)
	mov	(%rdi), %cl
1:	call	early
	mov	%cr3, %rax			# now all memory in a row stands there, too
	mov	(%rax), %rcx
	mov	%rcx, 0x888(%rax)
	call	outer
	call	hang
	call	words
	call	tells
	lea	__key.3(%rip), %rdi
#i|	lea	other.3(%rip), %rdi
	call	lock
	call	picks
	call	both
	call	stats
	call	fill
	call	put
	rdtsc
#l|	call	idle
	call	finish
	.size	_start, .-_start

	.type	idle, @function
idle:	rdtsc
	ret
	.size	idle, .-idle

	.type	early, @function
early:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	early, .-early

	.type	outer, @function
#a|outer:	sub	$0xa8, %rsp
#a|	lea	0x60(%rsp), %rax
#a|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrst|outer:	sub	$0x88, %rsp
#bcdefghijklmnopqrst|	lea	0x58(%rsp), %rax
#bcdefghijklmnopqrst|	lea	0x10(%rsp), %rdi
	movq	$0, (%rax)
	movq	$0, 8(%rax)
	movq	$0, 16(%rax)
	movq	$0, (%rdi)
	mov	%rax, 0x900000			# the word that leads there
	call	queue
	movq	$0, 0x900000
#a|	add	$0xa8, %rsp
#bcdefghijklmnopqrst|	add	$0x88, %rsp
	ret
	.size	outer, .-outer

	.type	queue, @function
queue:	mov	0x900000, %rax
	mov	(%rdi), %rcx
#abfghijklmnopqrst|	movq	$7, 8(%rax)
#c|	movq	$8, 8(%rax)
#e|	movq	$7, 16(%rax)
	ret
	.size	queue, .-queue

	.type	hang, @function
hang:	movabs	$0xffff888000900100, %rax
#a|	lea	table+0x28(%rip), %rcx
#bcdefghijklmnopqrst|	lea	table+0x1d00(%rip), %rcx
	mov	%rax, (%rcx)
#f|	add	$8, %rcx
	mov	%rcx, 8(%rax)
	ret
	.size	hang, .-hang

	.type	words, @function
#a|words:	sub	$0x48, %rsp
#a|	lea	0x30(%rsp), %rax
#bcdefghijklmnopqrst|words:	sub	$0x88, %rsp
#bcdefghijklmnopqrst|	lea	0x60(%rsp), %rax
	movq	$0x6261, (%rax)
	lea	0x10(%rsp), %rdi
	mov	%rax, (%rdi)
	call	next
#a|	add	$0x48, %rsp
#bcdefghijklmnopqrst|	add	$0x88, %rsp
	ret
	.size	words, .-words

	.type	next, @function
next:	mov	(%rdi), %rax
	movq	$0, (%rdi)
#g|	inc	%rax
	ret
	.size	next, .-next

	.type	tells, @function
tells:
#a|	lea	__UNIQUE_ID_note.8(%rip), %rdi
#bcdefghijklmnopqrst|	lea	__UNIQUE_ID_note.1(%rip), %rdi
	call	tell
	ret
	.size	tells, .-tells

	.type	tell, @function
tell:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	tell, .-tell

	.type	lock, @function
lock:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	lock, .-lock

	.type	both, @function			# one of its own variables for two calls
#a|both:	sub	$0x248, %rsp
#bcdefghijklmnopqrst|both:	sub	$0x268, %rsp
#a|	lea	8(%rsp), %rdi
#bcdefghijklmnopqrst|	lea	0x28(%rsp), %rdi
	call	begin
#a|	lea	8(%rsp), %rdi
#bcdefghijklmnopqrs|	lea	0x28(%rsp), %rdi
#t|	lea	0x30(%rsp), %rdi
	call	tend
#a|	add	$0x248, %rsp
#bcdefghijklmnopqrst|	add	$0x268, %rsp
	ret
	.size	both, .-both

	.type	begin, @function
begin:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	begin, .-begin
	.type	tend, @function
tend:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	tend, .-tend

	.type	picks, @function
picks:
#abcdefghijklnopqrst|	lea	onread(%rip), %rdi
#m|	lea	onwrite(%rip), %rdi
	call	pick
#abcdefghijklmoqrst|	lea	rows(%rip), %rdi
#n|	lea	lines(%rip), %rdi
#p|	lea	.Lrows(%rip), %rdi
	call	pick
#a|	lea	.Llong(%rip), %rdi
#bcdefghijklmnpqrst|	lea	c2r_str_1(%rip), %rdi
#o|	lea	c2r_str_2(%rip), %rdi
	call	pick
#a|	lea	.Lnone(%rip), %rdi
#bcdefghijklmnoprst|	lea	c2r_str_3(%rip), %rdi
#q|	lea	c2r_str_1+84(%rip), %rdi
	call	pick
#a|	lea	attr.3(%rip), %rdi
#bcdefghijklmnopqst|	lea	attr.9(%rip), %rdi
#r|	lea	attr.4(%rip), %rdi
	call	pick
#abcdefghijklmnopqrt|	lea	once.1(%rip), %rdi
#s|	lea	once.2(%rip), %rdi
	call	pick
	ret
	.size	picks, .-picks

	.type	once.1, @function
once.1:	lea	last(%rip), %rax
	mov	%rdi, (%rax)
	xor	%eax, %eax
	ret
	nop
	nop
	nop
	.size	once.1, .-once.1
	.type	once.2, @function
once.2:	lea	thing(%rip), %rax
	mov	%rdi, (%rax)
	xor	%eax, %eax
	ret
	nop
	nop
	nop
	.size	once.2, .-once.2

	.type	pick, @function
pick:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	pick, .-pick

	.type	onread, @function
onread:	push	%rbx
	mov	%rdi, %rbx
	mov	%rsi, %rax
	mov	%rdx, %rcx
	mov	%rcx, %r8
	xor	%edx, %edx
	xor	%esi, %esi
	pop	%rbx
	ret
	.size	onread, .-onread

	.type	onwrite, @function
onwrite: push	%rbx
	mov	%rdi, %rbx
	mov	%rsi, %rax
	mov	%rdx, %rcx
	mov	%rcx, %r8
	xor	%edx, %edx
	xor	%esi, %esi
	inc	%eax
	pop	%rbx
	ret
	.size	onwrite, .-onwrite

	.type	stats, @function
stats:	sub	$0xb8, %rsp			# the second thing further behind the first in one
	lea	0x10(%rsp), %rdi
#a|	lea	0x40(%rdi), %rsi
#bcdefghijklmnopqrst|	lea	0x30(%rdi), %rsi
	movq	$0x301000, 0x18(%rsi)
	movq	$0, 0x28(%rsi)
	call	mask
	add	$0xb8, %rsp
	ret
	.size	stats, .-stats

	.type	mask, @function
mask:
#a|	orq	$0x70, 0x18(%rsi)
#bcdefghijlmnopqrst|	orb	$0x70, 0x18(%rsi)
#k|	orw	$0x170, 0x18(%rsi)
	movl	$3, 0x28(%rsi)
	ret
	.size	mask, .-mask

	.type	fill, @function
fill:
#a|	movq	$0x110, laid(%rip)
#bcdefghijklmnopqrst|	movq	$0x140, laid(%rip)
	ret
	.size	fill, .-fill

	.type	put, @function
put:	push	%rbx				# how many places are left; the last one has its turn first
	mov	$(__stop_static_call_sites-__start_static_call_sites)/8, %ebx
	jmp	2f
1:	lea	__start_static_call_sites(%rip), %rcx
	movslq	(%rcx,%rbx,8), %rdi
	lea	(%rcx,%rbx,8), %rcx
	add	%rcx, %rdi
	call	site
2:	sub	$1, %ebx
	jnc	1b
	pop	%rbx
	ret
	.size	put, .-put

	.type	site, @function
site:	mov	%rdi, %rax			# by its address in a row of all memory
	mov	$0xffff8880, %edi
	shl	$32, %rdi
	or	%rdi, %rax
	xor	%edi, %edi
	call	poke
	ret
	.size	site, .-site

	.type	poke, @function
poke:	movb	$0xcc, (%rax)
	ret
	.size	poke, .-poke

	.type	theirs, @function
theirs:
.Lone:	.byte	0x0f, 0x1f, 0x44, 0, 0
	ret
	.size	theirs, .-theirs
	.type	mine, @function
mine:
.Ltwo:	.byte	0x0f, 0x1f, 0x44, 0, 0
#bcdefghijklmnopqrst|.Lthree:	.byte	0x0f, 0x1f, 0x44, 0, 0
	ret
	.size	mine, .-mine
_etext:	int3

	.section .rodata
#bcdefghijklmnopqrst|	.skip	24
.Lmod:	.string	"module"
.Lfun:	.string	"function"
.Lsay:	.string	"say %d"
#a|.Llong:	.string	"xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx one"
#a|.Lnone:	.string	""
#bcdefghijklmnopqrst|	.type	c2r_str_1, @object
#bcdefghijklmnopqrst|c2r_str_1: .string	"xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx one"
#bcdefghijklmnopqrst|	.size	c2r_str_1, .-c2r_str_1
#bcdefghijklmnopqrst|	.type	c2r_str_2, @object
#bcdefghijklmnopqrst|c2r_str_2: .string	"xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx two"
#bcdefghijklmnopqrst|	.size	c2r_str_2, .-c2r_str_2
#bcdefghijklmnopqrst|	.type	c2r_str_3, @object
#bcdefghijklmnopqrst|c2r_str_3: .string	""
#bcdefghijklmnopqrst|	.size	c2r_str_3, .-c2r_str_3
	.p2align 3
	.type	rows, @object
rows:	.quad	5, 0, onread
	.size	rows, .-rows
	.type	lines, @object
lines:	.quad	5, 0, onwrite
	.size	lines, .-lines
.Lrows:	.quad	5, 0, onread
	.data
	.p2align 3
	.globl	__start_static_call_sites, __stop_static_call_sites
__start_static_call_sites:			# the place, its pointer
	.long	.Lone-., pointer-.
	.long	.Ltwo-., pointer-.
#bcdefghijklmnopqrst|	.long	.Lthree-., pointer-.
__stop_static_call_sites:
	.quad	0
	.type	pointer, @object
pointer: .quad	theirs
	.size	pointer, .-pointer
#bcdefghijklmnopqrst|	.skip	0x1020
	.type	last, @object
last:	.quad	0
	.size	last, .-last
	.type	thing, @object
thing:	.quad	0, 0
	.size	thing, .-thing
#a|	.type	__UNIQUE_ID_note.7, @object
#a|__UNIQUE_ID_note.7: .quad	.Lmod, .Lfun, .Lsay, 11
#a|	.size	__UNIQUE_ID_note.7, 32
#a|	.type	__UNIQUE_ID_note.8, @object
#a|__UNIQUE_ID_note.8: .quad	.Lmod, .Lfun, .Lsay, 12
#a|	.size	__UNIQUE_ID_note.8, 32
#bcdefghijklmnopqrst|	.type	__UNIQUE_ID_note.1, @object
#bcdefgijklmnopqrst|__UNIQUE_ID_note.1: .quad	.Lmod, .Lfun, .Lsay, 12
#h|__UNIQUE_ID_note.1: .quad	.Lmod, .Lfun, .Lsay, 13
#bcdefghijklmnopqrst|	.size	__UNIQUE_ID_note.1, 32
#bcdefghijklmnopqrst|	.type	__UNIQUE_ID_note.2, @object
#bcdefghijklmnopqrst|__UNIQUE_ID_note.2: .quad	.Lmod, .Lfun, .Lsay, 11
#bcdefghijklmnopqrst|	.size	__UNIQUE_ID_note.2, 32
#a|	.type	attr.3, @object			# two of one name
#a|attr.3:	.quad	.Lsay, 21, onread
#a|	.size	attr.3, 24
#a|	.type	attr.8, @object
#a|attr.8:	.quad	.Lsay, 22, onread
#a|	.size	attr.8, 24
#bcdefghijklmnopqrst|	.type	attr.4, @object
#bcdefghijklmnopqrst|attr.4:	.quad	.Lsay, 22, onread
#bcdefghijklmnopqrst|	.size	attr.4, 24
#bcdefghijklmnopqrst|	.type	attr.9, @object
#bcdefghijklmnopqrst|attr.9:	.quad	.Lsay, 21, onread
#bcdefghijklmnopqrst|	.size	attr.9, 24
	.type	__key.3, @object
__key.3:
#bcdefghijklmnopqrst|	.byte	0
	.size	__key.3, .-__key.3
	.type	depth, @object
depth:	.long	0x5050505
	.size	depth, .-depth
	.type	__key.5, @object			# another's
__key.5: .quad	7
	.size	__key.5, 0
	.type	other.3, @object
other.3: .byte	0
	.size	other.3, .-other.3
	.bss
	.p2align 4
	.type	table, @object
table:	.skip	8192
	.size	table, .-table
	.type	laid, @object
laid:	.skip	8
	.size	laid, .-laid
