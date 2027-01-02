# Two builds of one program, of our own writing, for `x86m compare --units` (doc/asm/KERNEL-EMU-SURVEY.md, KE4): of one compiler that makes small
# functions part of their callers within a unit, and of one that makes none so. nest.units says which function is of which unit. A line that begins with
# #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a  the one; b  the other: every function of the source called, a number of bits counted by a function, not in line, a walk of a table that has other
#      entries there, one place of a static call where a has two, one place more of a jump label, and the others in another order; strstr for a string of one character where a calls strchr. The two are the same
#   c  b, but a function that is part of its caller in a gives another number to one of another unit
#   d  b, but one of its calls, which two levels are part of in a, is not made
#   f  b, but a function of the same unit, which both have, leaves another number
#   g  b, but a call is made by that function's caller, behind it, not by itself
#   h  b, but the count of bits is one too great
#   i  b, but a function is told a place one byte behind the one it returns to
#   j  b, but the walk is not made
#   k  b, but a function that both have returns another number
#   l  b, but the place of the static call is given another function
#   m  b, but the jump of one of the places that a key is for is taken out
#   o  b, but a number begins at another one, which both raise by one
#   p  b, but a function that is given one which begins with the place of a jump returns another number
#   q  b, but a function that is told where its caller returns to, the place of a jump, returns another number
#   r  b, but another byte is left at the places of the jump label
#   s  b, and the jump that is put in at the places of the jump label is of the short kind, as where the two goals lie nearer: the same
#   n  b, but the character it looks for is another one
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
_start:
	call	pc_init
	call	top
	lea	s_done(%rip), %rdi
	call	say
	call	nl
	call	finish
# unit one
top:	push	%rbx
#a|	mov	$6, %edi			# small(5)
#a|	call	far
#bcdfghijklmnopqrs|	mov	$5, %edi
#bcdfghijklmnopqrs|	call	small
	lea	thing(%rip), %rdi
	call	gather
#g|	mov	$7, %edi
#g|	call	far
	mov	%eax, %edi
	call	far
#a|	mov	$9, %edi			# middle: small(8), small(10)
#a|	call	far
#a|	mov	$11, %edi
#a|	call	far
#bcdfghijklmnopqrs|	call	middle
	mov	$0x70, %edi
#a|	popcnt	%edi, %eax
#bcdfghijklmnopqrs|	call	weigh
	mov	%eax, %edi
	call	far
	call	tell
	lea	blob+8(%rip), %rdi
	lea	blob_end(%rip), %rsi
#abcdfghiklmnopqrs|	call	patch
	call	mend
	mov	$99, %edi
	call	far
	call	ring				# in b the place of a jump lies where it returns to, and it tells that place on
.Lback:	.byte	0x0f, 0x1f, 0x44, 0, 0
	call	flip
	call	bump				# behind calls passed over, where one run's number may be behind the other's
	lea	knot(%rip), %rdi		# a function that begins with the place of a jump: this is no call for a jump label
	call	look
	lea	s_text(%rip), %rdi
#a|	mov	$0x28, %esi
#a|	call	strchr
#bcdfghijklmnopqrs|	lea	s_needle(%rip), %rsi
#bcdfghijklmnopqrs|	call	strstr
	lea	s_text(%rip), %rdi		# two characters: strstr in both
	lea	s_two(%rip), %rsi
	call	strstr
.Lplace:	.byte	0x0f, 0x1f, 0x44, 0, 0
#a|.Lagain:	.byte	0x0f, 0x1f, 0x44, 0, 0
	pop	%rbx
	ret
#bcdfghijklmnopqrs|small:	inc	%edi
#c|	inc	%edi
#bcdfghijklmnopqrs|	call	far
#bcdfghijklmnopqrs|	ret
#bcdfghijklmnopqrs|middle:	mov	$8, %edi
#bcdfghijklmnopqrs|	call	small
#bcdfghijklmnopqrs|	mov	$10, %edi
#bcfghijklmnopqrs|	call	small
#bcdfghijklmnopqrs|	ret
gather:	push	%rdi
#abcdghijklmnopqrs|	movl	$7, 4(%rdi)
#f|	movl	$8, 4(%rdi)
	mov	$7, %edi
#abcdfhijklmnopqrs|	call	far
	pop	%rdi
	mov	$3, %eax
#k|	inc	%eax
	ret
#a|tell:	jmp	tale
#bcdfghijklmnopqrs|tell:	call	tale
#bcdfghijklmnopqrs|	ret
tale:	mov	(%rsp), %rdi
#i|	inc	%rdi
	lea	key(%rip), %rsi
	call	who
	ret
# unit two
far:	mov	%edi, seen_far(%rip)
	ret
weigh:	popcnt	%edi, %eax
#h|	inc	%eax
	ret
who:	mov	%rdi, seen_who(%rip)
	ret
patch:	push	%rbx
	push	%r12
	mov	%rdi, %rbx
	mov	%rsi, %r12
1:	cmp	%r12, %rbx
	jae	2f
	mov	(%rbx), %edi
	call	far
	addl	$1, blob(%rip)
	add	$8, %rbx
	jmp	1b
2:	pop	%r12
	pop	%rbx
	ret
ring:	mov	(%rsp), %rdi
tone:	mov	$1, %eax
#q|	inc	%eax
	ret
look:	mov	$1, %eax
#p|	inc	%eax
	ret
bump:	addl	$1, users(%rip)
	ret
mend:	push	%rbx				# each place of a static call is given its function, the last one first
	mov	$(__stop_static_call_sites-__start_static_call_sites)/8, %ebx
	jmp	2f
1:	lea	__start_static_call_sites(%rip), %rdi
	lea	(%rdi,%rbx,8), %rdi
	movslq	(%rdi), %rax
	add	%rax, %rdi
#abcdfghijkmnopqrs|	lea	far(%rip), %rsi
#l|	lea	who(%rip), %rsi
	call	put
2:	dec	%ebx
	jns	1b
	pop	%rbx
	ret
	.globl	strchr, strstr
strchr:	cmpb	%sil, (%rdi)
	je	1f
	cmpb	$0, (%rdi)
	je	2f
	inc	%rdi
	jmp	strchr
1:	mov	%rdi, %rax
	ret
2:	xor	%eax, %eax
	ret
strstr:	push	%rdi
	xor	%ecx, %ecx
1:	mov	(%rsi,%rcx), %al
	test	%al, %al
	je	2f
	cmp	%al, (%rdi,%rcx)
	jne	3f
	inc	%rcx
	jmp	1b
2:	mov	%rdi, %rax
	pop	%rdi
	ret
3:	xor	%ecx, %ecx
	inc	%rdi
	cmpb	$0, (%rdi)
	jne	1b
	xor	%eax, %eax
	pop	%rdi
	ret
put:	addl	$1, given(%rip)
	ret
flip:	push	%rbx				# the jump at each place of the key's is put in, from the table's end
	lea	__stop___jump_table(%rip), %rbx
	jmp	2f
1:	mov	%rbx, %rdi
	mov	$1, %esi
#m|	lea	.Ltied(%rip), %rax
#m|	sub	%rbx, %rax
#m|	cmp	%eax, (%rbx)
#m|	jne	3f
#m|	dec	%esi
#m|3:
	call	turn
2:	sub	$16, %rbx
	lea	__start___jump_table(%rip), %rax
	cmp	%rax, %rbx
	jae	1b
	pop	%rbx
	ret
turn:	movslq	(%rdi), %rax
#abcdfghijklmnopq|	movb	$0xe9, (%rdi,%rax)
#r|	movb	$0xcc, (%rdi,%rax)
#s|	movb	$0xeb, (%rdi,%rax)
	ret
#a|knot:
#a|.Lknot:	.byte	0x0f, 0x1f, 0x44, 0, 0
#a|	ret
tie:	nop
#bcdfghijklmnopqrs|	nop
.Ltied:	.byte	0x0f, 0x1f, 0x44, 0, 0
	ret
#bcdfghijklmnopqrs|knot:
#bcdfghijklmnopqrs|.Lknot:	.byte	0x0f, 0x1f, 0x44, 0, 0
#bcdfghijklmnopqrs|.Lmore:	.byte	0x0f, 0x1f, 0x44, 0, 0
#bcdfghijklmnopqrs|	ret
_etext:	int3				# or what is linked behind would begin there
	.data
s_done:	.asciz	"done"
s_text:	.asciz	"REC->nr (%d)"
s_two:	.asciz	"->"
#abcdfghijklmopqrs|s_needle: .asciz "("
#n|s_needle: .asciz ")"
	.p2align 3
	.type	blob, @object
blob:	.quad	0
#a|	.quad	1, 2, 3
#bcdfghijklmnopqrs|	.quad	4, 5
blob_end:
	.size	blob, .-blob
	.type	thing, @object
thing:	.quad	0, 0
	.size	thing, .-thing
	.globl	__start_static_call_sites, __stop_static_call_sites
__start_static_call_sites:			# the place, its pointer
	.long	.Lplace-., pointer-.
#a|	.long	.Lagain-., pointer-.
__stop_static_call_sites:
	.quad	0
	.type	pointer, @object
pointer: .quad	far
	.size	pointer, .-pointer
	.globl	__start___jump_table, __stop___jump_table
	.p2align 3
__start___jump_table:				# the place, where it jumps, its key
	.long	.Lknot-., tie-.
	.quad	switch-.
#bcdfghijklmnopqrs|	.long	.Lmore-., tie-.
#bcdfghijklmnopqrs|	.quad	switch-.
#bcdfghijklmnopqrs|	.long	.Lback-., tie-.
#bcdfghijklmnopqrs|	.quad	switch-.
	.long	.Ltied-., knot-.
	.quad	switch-.
__stop___jump_table:
	.type	switch, @object
switch:	.quad	0
	.size	switch, .-switch
	.type	users, @object
#abcdfghijklmnpqrs|users:	.quad	5
#o|users:	.quad	6
	.size	users, .-users
	.type	given, @object
given:	.quad	0
	.size	given, .-given
	.type	seen_far, @object
seen_far: .quad	0
	.size	seen_far, .-seen_far
	.type	seen_who, @object
seen_who: .quad	0
	.size	seen_who, .-seen_who
	.type	key, @object			# of no size: another variable stands at its place in each
key:
	.size	key, 0
#a|	.type	left, @object
#a|left:	.quad	0
#a|	.size	left, .-left
	.type	right, @object
right:	.quad	0
	.size	right, .-right
