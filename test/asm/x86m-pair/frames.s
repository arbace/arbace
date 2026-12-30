# Two builds of one program (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing, whose frames lie otherwise. Which of a caller's variables a pointer means can't be seen in the memory: each
# is told, and what the calls did there says by which sort of row. frames.sig says what is compared. bin/repr-asm x86m-check makes the builds:
#   a  fills: make stores into a variable of its caller's, which the caller reads then
#      asks: look reads a variable that its caller has set
#      hands: pass reads one, too, and gives it on to deep, which does nothing with it: the one place told by a name
#      keeps: idle is given one and does nothing with it
#      twice: mid, a function that it calls, gives one of its variables to begin and to tend
#      parks: park puts its stack pointer away
#      picks: name reads the address of a thing of the image in a variable of its caller's
#      marks: mark is given the first place of a static call, a place in one of two functions of a name, one of two things of a name and a string
#      tails, overs: tail reads 0xa0 bytes behind the place that it is given, over 0x180, farther than is looked at
#      joins: join reads there by two loads that overlap
#      links, rings: link reads an address of the image there, ring one of another variable of the caller's
#      shares: first reads a variable, then fills another, which lies in the same place
#      pairs: both is given two variables
#      gives: give is given two, side by side, and gives the second one on
#      agains: same is given one variable twice
#      besides: past reads 8 bytes behind the thing of 8 that it is given, back 8 before: that can be another's
#      stows: outer is given one variable, and hands on to leaf the address of another, which stows has put into the memory
#   b  every frame lies otherwise; shares' two variables have a place each
#   c  b, but make is given another variable of the same type, and the caller reads the one it meant
#   d  b, but look is given another variable of the same type, which holds something else
#   e  b, but one byte of what look is to read is another
#   f  b, but look is given a place behind the caller's frame
#   g  b, but look is given another variable that holds the same
#   h  b, but pass gives deep a variable of its own
#   i  b, but mid is part of twice
#   j  i, but tend is given another variable than begin
#   k  b, but make is given a place behind the caller's frame
#   l  b, but make stores nothing at all, and the caller reads what stood there
#   m  b, but park puts another address of the stack away
#   n  b, but name is given another variable, which holds another thing's address
#   o  b, but the table of static calls isn't sorted, and mark is given another first place of the same
#   p  b, but mark is given the place in the other function of the name
#   q  b, but mark is given the other thing of the name
#   r  b, but the string stands in what can be written to
#   s  b, but tail reads another byte
#   t  b, but the last byte but one of what join reads first is another, which only its second load reaches
#   u  b, but link reads 0 for the address
#   v  b, but ring reads the address of a third variable
#   w  b, but then is given first's variable
#   x  b, but both is given two others, as far from each other as the two of a
#   y  b, but give gives on what lies behind its first one, as far as the second does in a
#   z  b, but same is given another variable the second time
#   A  b, but stows puts away another variable, as far behind the first as the right one is in a
#   B  b, but outer hands on what lies there, without looking into the memory
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:
	call	pc_init
	sub	$0x400, %rsp			# a frame behind that of each caller
	call	fills
	call	asks
	call	hands
	call	keeps
	call	twice
	call	parks
	call	picks
	call	marks
	call	tails
	call	overs
	call	joins
	call	links
	call	rings
	call	shares
	call	pairs
	call	gives
	call	agains
	call	besides
	call	stows
	call	finish
	.size	_start, .-_start

	.type	fills, @function
#a|fills:	sub	$0x78, %rsp
#a|	movq	$0, 0x10(%rsp)
#a|	movq	$0, 0x30(%rsp)
#a|	lea	0x10(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|fills:	sub	$0x98, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	movq	$0, 0x40(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	movq	$0, 0x20(%rsp)
#bdefghijlmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#c|	lea	0x20(%rsp), %rdi
#k|	lea	0xa8(%rsp), %rdi
	call	make
#a|	mov	0x10(%rsp), %rax
#bcdefghijklmnopqrstuvwxyzAB|	mov	0x40(%rsp), %rax
	mov	%al, last(%rip)
	movb	$0, last(%rip)
#a|	add	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x98, %rsp
	ret
	.size	fills, .-fills

	.type	make, @function
make:
#abcdefghijkmnopqrstuvwxyzAB|	movq	$0x51, (%rdi)
	ret
	.size	make, .-make

	.type	asks, @function
#a|asks:	sub	$0x78, %rsp
#a|	movq	$0x1234567, 0x10(%rsp)
#a|	movq	$0x7654321, 0x30(%rsp)
#a|	lea	0x10(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|asks:	sub	$0x98, %rsp
#bcdfghijklmnopqrstuvwxyzAB|	movq	$0x1234567, 0x40(%rsp)
#e|	movq	$0x1234568, 0x40(%rsp)
#bcdefhijklmnopqrstuvwxyzAB|	movq	$0x7654321, 0x20(%rsp)
#g|	movq	$0x1234567, 0x20(%rsp)
#bcehijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#dg|	lea	0x20(%rsp), %rdi
#f|	lea	0xa8(%rsp), %rdi
	call	look
#a|	add	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x98, %rsp
	ret
	.size	asks, .-asks

	.type	look, @function
look:	mov	(%rdi), %rax
	mov	%al, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	look, .-look

	.type	hands, @function
#a|hands:	sub	$0x78, %rsp
#a|	movq	$0x2345678, 0x18(%rsp)
#a|	lea	0x18(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|hands:	sub	$0x98, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	movq	$0x2345678, 0x40(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
	call	pass
#a|	add	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x98, %rsp
	ret
	.size	hands, .-hands

	.type	pass, @function
pass:	sub	$0x18, %rsp
	mov	(%rdi), %rax
	mov	%al, last(%rip)
	movb	$0, last(%rip)
#h|	lea	8(%rsp), %rdi
	call	deep
	add	$0x18, %rsp
	ret
	.size	pass, .-pass

	.type	deep, @function
deep:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	deep, .-deep

	.type	keeps, @function
#a|keeps:	sub	$0x78, %rsp
#a|	lea	0x10(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|keeps:	sub	$0x98, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
	call	idle
#a|	add	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x98, %rsp
	ret
	.size	keeps, .-keeps

	.type	idle, @function
idle:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	idle, .-idle

	.type	twice, @function
#a|twice:	sub	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|twice:	sub	$0x98, %rsp
#abcdefghklmnopqrstuvwxyzAB|	call	mid
#ij|	call	.Lmid
#a|	add	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x98, %rsp
	ret
	.size	twice, .-twice

#abcdefghklmnopqrstuvwxyzAB|	.type	mid, @function
#abcdefghklmnopqrstuvwxyzAB|mid:
#ij|.Lmid:
#a|	sub	$0x38, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x58, %rsp
#a|	lea	0x10(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x30(%rsp), %rdi
	call	begin
#a|	lea	0x10(%rsp), %rdi
#bcdefghiklmnopqrstuvwxyzAB|	lea	0x30(%rsp), %rdi
#j|	lea	0x20(%rsp), %rdi
	call	tend
#a|	add	$0x38, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x58, %rsp
	ret
#abcdefghklmnopqrstuvwxyzAB|	.size	mid, .-mid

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

	.type	parks, @function
#a|parks:	sub	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|parks:	sub	$0x98, %rsp
	call	park
	movq	$0, kept(%rip)
#a|	add	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x98, %rsp
	ret
	.size	parks, .-parks

	.type	park, @function
park:	mov	%rsp, %rax
#m|	add	$0x10, %rax
	mov	%rax, kept(%rip)
	xor	%eax, %eax
	ret
	.size	park, .-park

	.type	picks, @function
#a|picks:	sub	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|picks:	sub	$0x98, %rsp
	lea	thing(%rip), %rax
	lea	other(%rip), %rcx
#a|	mov	%rax, 0x10(%rsp)
#a|	mov	%rcx, 0x30(%rsp)
#a|	lea	0x10(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	mov	%rax, 0x40(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	mov	%rcx, 0x20(%rsp)
#bcdefghijklmopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#n|	lea	0x20(%rsp), %rdi
	call	name
#a|	add	$0x78, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x98, %rsp
	ret
	.size	picks, .-picks

	.type	name, @function
name:	mov	(%rdi), %rax
	mov	%al, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	name, .-name

	.type	marks, @function
marks:
#abcdefghijklmnpqrstuvwxyzAB|	lea	.Lfirst+1(%rip), %rdi
#o|	lea	.Lagain+1(%rip), %rdi
	call	mark
#abcdefghijklmnoqrstuvwxyzAB|	lea	once.1+3(%rip), %rdi
#p|	lea	once.2+3(%rip), %rdi
	call	mark
#a|	lea	param.0(%rip), %rdi
#bcdefghijklmnoprstuvwxyzAB|	lea	param.5(%rip), %rdi
#q|	lea	param.7(%rip), %rdi
	call	mark
#abcdefghijklmnopqstuvwxyzAB|	lea	.Lsay(%rip), %rdi
#r|	lea	.Lwords(%rip), %rdi
	call	mark
	ret
	.size	marks, .-marks

	.type	mark, @function
mark:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	mark, .-mark

	.type	tails, @function
tails:
#a|	sub	$0x238, %rsp
#a|	movq	$3, 0x10(%rsp)
#a|	movq	$0x31, 0xb0(%rsp)
#a|	movq	$0x33, 0x190(%rsp)
#a|	lea	0x10(%rsp), %rdi
#a|	call	tail
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	movq	$3, 0x40(%rsp)
#bcdefghijklmnopqrtuvwxyzAB|	movq	$0x31, 0xe0(%rsp)
#s|	movq	$0x32, 0xe0(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	movq	$0x33, 0x1c0(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	call	tail
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	tails, .-tails

	.type	tail, @function
tail:	mov	0xa0(%rdi), %rax
	mov	%al, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	tail, .-tail

	.type	overs, @function
overs:
#a|	sub	$0x238, %rsp
#a|	movq	$0x33, 0x190(%rsp)
#a|	lea	0x10(%rsp), %rdi
#a|	call	over
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	movq	$0x33, 0x1c0(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	call	over
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	overs, .-overs

	.type	over, @function
over:	mov	0x180(%rdi), %rax
	mov	%al, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	over, .-over

	.type	joins, @function
joins:
#a|	sub	$0x238, %rsp
#a|	movabs	$0x0102030405060708, %rax
#a|	mov	%rax, 0x10(%rsp)
#a|	movq	$9, 0x18(%rsp)
#a|	lea	0x10(%rsp), %rdi
#a|	call	join
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrsuvwxyzAB|	movabs	$0x0102030405060708, %rax
#t|	movabs	$0x0103030405060708, %rax
#bcdefghijklmnopqrstuvwxyzAB|	mov	%rax, 0x40(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	movq	$9, 0x48(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	call	join
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	joins, .-joins

	.type	join, @function
join:	mov	(%rdi), %eax
	mov	2(%rdi), %rcx
	mov	%al, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	join, .-join

	.type	links, @function
links:
#a|	sub	$0x238, %rsp
#a|	lea	thing(%rip), %rax
#a|	mov	%rax, 0x10(%rsp)
#a|	lea	0x10(%rsp), %rdi
#a|	call	link
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstvwxyzAB|	lea	thing(%rip), %rax
#u|	xor	%eax, %eax
#bcdefghijklmnopqrstuvwxyzAB|	mov	%rax, 0x40(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	call	link
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	links, .-links

	.type	link, @function
link:	mov	(%rdi), %rax
	movb	$1, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	link, .-link

	.type	rings, @function
rings:
#a|	sub	$0x238, %rsp
#a|	lea	0x20(%rsp), %rax
#a|	mov	%rax, 0x10(%rsp)
#a|	lea	0x10(%rsp), %rdi
#a|	call	ring
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuwxyzAB|	lea	0x20(%rsp), %rax
#v|	lea	0x60(%rsp), %rax
#bcdefghijklmnopqrstuvwxyzAB|	mov	%rax, 0x40(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	call	ring
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	rings, .-rings

	.type	ring, @function
ring:	mov	(%rdi), %rax
	movb	$1, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	ring, .-ring

	.type	shares, @function
shares:
#a|	sub	$0x238, %rsp
#a|	movq	$4, 0x10(%rsp)
#a|	lea	0x10(%rsp), %rdi
#a|	call	first
#a|	lea	0x10(%rsp), %rdi
#a|	call	then
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	movq	$4, 0x40(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	call	first
#bcdefghijklmnopqrstuvxyzAB|	lea	0x20(%rsp), %rdi
#w|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	call	then
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	shares, .-shares

	.type	first, @function
first:	mov	(%rdi), %rax
	mov	%al, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	first, .-first

	.type	then, @function
then:	movq	$0x61, (%rdi)
	xor	%eax, %eax
	ret
	.size	then, .-then

	.type	pairs, @function
pairs:
#a|	sub	$0x238, %rsp
#a|	lea	0x10(%rsp), %rdi
#a|	lea	0x30(%rsp), %rsi
#a|	call	both
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuvwyzAB|	lea	0x40(%rsp), %rdi
#x|	lea	0x80(%rsp), %rdi
#bcdefghijklmnopqrstuvwyzAB|	lea	0x60(%rsp), %rsi
#x|	lea	0xa0(%rsp), %rsi
#bcdefghijklmnopqrstuvwxyzAB|	call	both
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	pairs, .-pairs

	.type	both, @function
both:	mov	%dil, last(%rip)
	mov	%sil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	both, .-both

	.type	gives, @function
gives:
#a|	sub	$0x238, %rsp
#a|	lea	0x10(%rsp), %rdi
#a|	lea	0x18(%rsp), %rsi
#a|	call	give
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x60(%rsp), %rsi
#bcdefghijklmnopqrstuvwxyzAB|	call	give
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	gives, .-gives

	.type	give, @function
give:	sub	$8, %rsp
#abcdefghijklmnopqrstuvwxzAB|	mov	%rsi, %rdi
#y|	add	$8, %rdi
	call	given
	add	$8, %rsp
	ret
	.size	give, .-give

	.type	given, @function
given:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	given, .-given

	.type	agains, @function
agains:
#a|	sub	$0x238, %rsp
#a|	lea	0x10(%rsp), %rdi
#a|	lea	0x10(%rsp), %rsi
#a|	call	same
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyAB|	lea	0x40(%rsp), %rsi
#z|	lea	0x60(%rsp), %rsi
#bcdefghijklmnopqrstuvwxyzAB|	call	same
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	agains, .-agains

	.type	same, @function
same:	mov	%dil, last(%rip)
	mov	%sil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	same, .-same

	.type	besides, @function
besides:
#a|	sub	$0x238, %rsp
#a|	movq	$5, 0x10(%rsp)
#a|	movq	$6, 0x18(%rsp)
#a|	lea	0x10(%rsp), %rdi
#a|	lea	0x18(%rsp), %rbx
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	movq	$5, 0x40(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	movq	$6, 0x48(%rsp)
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x48(%rsp), %rbx
	call	past
	mov	%rbx, %rdi
	call	back
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	besides, .-besides

	.type	past, @function
past:	mov	8(%rdi), %rax
	movb	$1, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	past, .-past

	.type	back, @function
back:	mov	-8(%rdi), %rax
	movb	$1, last(%rip)
	movb	$0, last(%rip)
	xor	%eax, %eax
	ret
	.size	back, .-back

	.type	stows, @function
stows:
#a|	sub	$0x238, %rsp
#a|	lea	0x20(%rsp), %rax
#a|	lea	0x10(%rsp), %rdi
#bcdefghijklmnopqrstuvwxyzAB|	sub	$0x278, %rsp
#bcdefghijklmnopqrstuvwxyzB|	lea	0x60(%rsp), %rax
#A|	lea	0x50(%rsp), %rax
#bcdefghijklmnopqrstuvwxyzAB|	lea	0x40(%rsp), %rdi
	mov	%rax, stow(%rip)
	call	outer
	movq	$0, stow(%rip)
	xor	%eax, %eax
#a|	add	$0x238, %rsp
#bcdefghijklmnopqrstuvwxyzAB|	add	$0x278, %rsp
	ret
	.size	stows, .-stows

	.type	outer, @function
outer:	sub	$8, %rsp
#abcdefghijklmnopqrstuvwxyzA|	mov	stow(%rip), %rdi
#B|	add	$0x10, %rdi
	call	leaf
	add	$8, %rsp
	ret
	.size	outer, .-outer

	.type	leaf, @function
leaf:	mov	%dil, last(%rip)
	movb	$0, last(%rip)
	ret
	.size	leaf, .-leaf

	.type	once.1, @function
once.1:	lea	last(%rip), %rax
	xor	%eax, %eax
	ret
	.size	once.1, .-once.1
	.type	once.2, @function
once.2:	lea	kept(%rip), %rax
	xor	%eax, %eax
	ret
	.size	once.2, .-once.2
_etext:	int3

	.section .rodata
#bcdefghijklmnopqrstuvwxyzAB|	.skip	24
.Lsay:	.string	"what mark is given"
	.p2align 3
#a|	.type	param.1, @object
#a|param.1: .quad	21, last
#a|	.size	param.1, 16
#bcdefghijklmnopqrstuvwxyzAB|	.type	param.7, @object
#bcdefghijklmnopqrstuvwxyzAB|param.7: .quad	21, last
#bcdefghijklmnopqrstuvwxyzAB|	.size	param.7, 16

	.data
	.p2align 3
	.globl	__start_static_call_sites, __stop_static_call_sites
__start_static_call_sites:			# the place, its pointer
#a|	.long	make-., one-.
#bcdefghijklmnpqrstuvwxyzAB|	.long	make-., one-.
#bcdefghijklmnpqrstuvwxyzAB|	.long	look-., one-.
.Lfirst:	.long	pass-., two-.
#o|	.long	make-., one-.
#o|.Lagain: .long	look-., two-.
__stop_static_call_sites:
	.quad	0
	.type	one, @object
one:	.quad	make
	.size	one, .-one
	.type	two, @object
two:	.quad	pass
	.size	two, .-two
#a|	.type	param.0, @object
#a|param.0: .quad	22, last
#a|	.size	param.0, 16
#bcdefghijklmnopqrstuvwxyzAB|	.type	param.5, @object
#bcdefghijklmnopqrstuvwxyzAB|param.5: .quad	22, last
#bcdefghijklmnopqrstuvwxyzAB|	.size	param.5, 16
#r|.Lwords: .string "what mark is given"
	.p2align 3
	.type	last, @object
last:	.quad	0
	.size	last, .-last
#bcdefghijklmnopqrstuvwxyzAB|	.skip	0x40
	.type	kept, @object
kept:	.quad	0
	.size	kept, .-kept
	.type	stow, @object
stow:	.quad	0
	.size	stow, .-stow
	.type	thing, @object
thing:	.quad	5, 6
	.size	thing, .-thing
	.type	other, @object
other:	.quad	7, 8
	.size	other, .-other
