# Two builds of one program, of our own writing, for `x86m compare` (doc/asm/KERNEL-EMU-SURVEY.md, KE4): what one of them alone has, a variable by its name, a function that is
# called, a question asked of a helper. lone.units says which function is of which unit. A line that begins with #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a  the one; b  the other, whose variable has another name and holds the same
#   c  b, but it holds another number: told, for no name says that the two are one variable
#   d  a, but the function of another unit isn't called, a barrier, which leaves nothing: no compiler makes that part of the caller; the missing barrier differs without the units, too
#   e  a, but how long the name is is never asked: this name is short, so nothing else shows it
#   f  a, but a search is done in its caller, which calls one function more before: the questions stand for each other all the same, those with constants, too
#   g  f, but the search asks how long another string is, which gives the same number
#   h  a, but rest is done in its caller: what it called, of another unit, is called from there
#   i  h, but glow isn't called there; that night calls it itself, too, doesn't make up for it
#   j  a, but dusk is done in night, and called from elsewhere all the same
#   k  j, but lamp isn't called there
#   l  h, but glow is called a call later there
#   m  h, but glow is called twice the first time, and not the second
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	call	pc_init
	call	tune
	call	stay
	lea	name(%rip), %rdi
	call	open
	call	walk
	call	dusk
	call	night
	call	finish
	.size	_start, .-_start
	.type	tune, @function
#adefghijklm|tune:	movl	$5, limit(%rip)
#b|tune:	movl	$5, bound(%rip)
#c|tune:	movl	$6, bound(%rip)
	ret
	.size	tune, .-tune
	.type	stay, @function
stay:
#abcefghijklm|	call	attach
	ret
	.size	stay, .-stay
	.type	attach, @function
attach:	mfence
	ret
	.size	attach, .-attach
	.type	open, @function
open:	push	%rdi
#abcdfghijklm|	mov	$1, %eax
#e|	mov	$0, %eax
	test	%eax, %eax
	je	2f
	mov	$8, %esi
	call	strnlen
	cmp	$8, %rax
	je	1f
2:	pop	%rdi
	mov	%rdi, opened(%rip)
	xor	%eax, %eax
	ret
1:	pop	%rdi
	mov	$-36, %eax
	ret
	.size	open, .-open
	.type	walk, @function
walk:	push	%rbx
#fg|	call	note
	lea	c_first(%rip), %rdi
	mov	$'/', %esi
	call	strchr
#abcdehijklm|	call	seek
#f|	lea	held(%rip), %rdi
#g|	lea	other(%rip), %rdi
#fg|	call	strlen
	lea	c_second(%rip), %rdi
	mov	$'/', %esi
	call	strchr
	pop	%rbx
	ret
	.size	walk, .-walk
#abcdehijklm|	.type	seek, @function
#abcdehijklm|seek:	lea	held(%rip), %rdi
#abcdehijklm|	call	strlen
#abcdehijklm|	ret
#abcdehijklm|	.size	seek, .-seek
#fg|	.type	note, @function
#fg|note:	ret
#fg|	.size	note, .-note
	.type	night, @function
night:	push	%rbx
	mov	$2, %ebx
1:	call	pause
#abcdefgjk|	call	rest
#hilm|	call	pause
#h|	call	glow
#m|	cmp	$2, %ebx
#m|	jne	3f
#m|	call	glow
#m|	call	glow
#m|3:
	call	pause
#l|	call	glow
	call	glow
#abcdefghilm|	call	dusk
#jk|	call	pause
#j|	call	lamp
	dec	%ebx
	jnz	1b
	pop	%rbx
	ret
	.size	night, .-night
#abcdefgjk|	.type	rest, @function
#abcdefgjk|rest:	call	pause
#abcdefgjk|	call	glow
#abcdefgjk|	ret
#abcdefgjk|	.size	rest, .-rest
	.type	dusk, @function
dusk:	call	pause
	call	lamp
	ret
	.size	dusk, .-dusk
	.type	lamp, @function
lamp:	mfence
	ret
	.size	lamp, .-lamp
	.type	glow, @function
glow:	mfence
	ret
	.size	glow, .-glow
	.type	pause, @function
pause:	mfence
	ret
	.size	pause, .-pause
	.type	strchr, @function
strchr:	movzbl	(%rdi), %eax
	cmp	%sil, %al
	je	1f
	inc	%rdi
	test	%al, %al
	jne	strchr
	xor	%eax, %eax
	ret
1:	mov	%rdi, %rax
	ret
	.size	strchr, .-strchr
	.type	strlen, @function
strlen:	xor	%eax, %eax
1:	cmpb	$0, (%rdi,%rax)
	je	2f
	inc	%rax
	jmp	1b
2:	ret
	.size	strlen, .-strlen
	.type	strnlen, @function
strnlen:
	xor	%eax, %eax
1:	cmp	%rsi, %rax
	je	2f
	cmpb	$0, (%rdi,%rax)
	je	2f
	inc	%rax
	jmp	1b
2:	ret
	.size	strnlen, .-strnlen
_etext:	int3
	.section .rodata, "a"
c_first: .asciz	"net/core"
c_second: .asciz "core"
	.data
	.p2align 3
	.type	name, @object
name:	.asciz	"desk"
	.size	name, 5
	.p2align 3
#adefghijklm|	.type	limit, @object
#adefghijklm|limit:	.quad	0
#adefghijklm|	.size	limit, 8
#bc|	.type	bound, @object
#bc|bound:	.quad	0
#bc|	.size	bound, 8
	.type	opened, @object
opened:	.quad	0
	.size	opened, 8
	.type	held, @object
held:	.asciz	"lamp"
	.size	held, 5
	.type	other, @object
other:	.asciz	"pump"
	.size	other, 5
