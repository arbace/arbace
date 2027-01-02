# Two builds of one program, of our own writing, for `x86m compare` (doc/asm/KERNEL-EMU-SURVEY.md, KE4): what compilers do differently and
# mean the same, and faults that must be found. A line that begins with #LETTERS| is in the builds these letters name (bin/repr-asm x86m-check):
#   a  the one; b  the other, as another compiler would have it: longer code, a function made part of its caller, an allocation by its
#      general entry, a longer table, everything at other addresses. The two are the same
#   p  b, but a path is not taken that a takes: its call stands in the code
#   v  b, but a function returns one too many, which its caller only stores: no path and no byte sent tells
#   s  b, but a function writes another value into one field of what it is given, which nothing reads
#   t  b, but of three calls, two of them part of their caller there, the one that is left is given another object
#   n  b, but the place it notes is the call of another function
#   q  b, but of a table of distances, which has neither a name nor the same bytes, a function returns the entry before
#   l  b, but a loop over the program's own code, whose size differs, makes one call too many
#   k  b, but the size of the code that it prints is one too great
#   o  b, but the walk of a table with the same bytes makes a call besides
#   e  b, but the length that it asks for besides is that of data that is written
#   r  b, but a function given a place in its caller's frame returns the place one further
#   c  b, but a function that asks besides where a page ends behind a place asks without such an end
#   m  b, but of two calls, which stand in functions in another order there, one is given for the other
#   x  b, but the table whose entries stand in another order has one that is not among the other's
#   y  b, but of the jumps put in one is handled as a long one that is short in both
#   z  b, but its longer table has not all that the shorter one has
#   u  b, but a function is given the place one further in a table whose entries stand in another order
#   w  b, but of two calls of one function, one after another from two callers, the one part of its caller there, the other is not made
#   d  b, but of two places in the code that a number is filled in at, which a table names, one gets another number
#   f  b, but one of these two places is left as it was
#   g  b, but a number is also left in a variable that both have
#   h  b, but of a function that is part of its caller there, and so is what it calls, the inner one's call stands in the caller and is not made
#   i  b, but one of the places that call by a pointer, which a table names, is left out when they are written
#   j  b, but one of these places gets another function
#   A  b, but the table of these places is not sorted
#   E  b, but the one of these places that is a jump on a condition, in another function there, gets another function
#   B  b, but a function is given the number of the next page
#   C  b, but its table of jumps has one more, and it is long. The two are the same
#   D  C, but of the jumps put in one is handled as a long one that is short in both
#   F  b, but a function leaves another number in what it is given, where a word of the frame leads besides
#   H  b, but of the calls for these places, which come in another order there, one raises a number by more
#   I  b, but a call put together in data leads a byte further than the one put into the code
#   J  b, but of calls made by what is part of its caller there, one more in a, the last is given another object
#   K  b, but a place that both have is written once more by a function that has one of its own to write there, of a kind that a has not
#   L  b, but a function that another caller enters there does not make its call
#   M  b, but of a table's jumps, of which one has a prefix there alone, one without is handled as if it had one
#   N  b, but of the entries of a table that a function sorts and then marks, those of the other pointer are marked
#   O  b, but where a call and a jump are put together one after another, for two places that come in another order there, what is left leads a byte further
#   Q  C, but of its table's jumps two more are for another time, short and done as a long one is, and so it has more short ones than a. The two are the same
#   R  Q, but of the jumps put in one is handled as a long one that is short in both
#   S  b, but of a variable whose fields are variables of their own there, one gets another number
#   T  b, but from the second call on these two get each other's number
#   U  b, but one of these fields is never written
#   V  b, but an entry of a table of pages leads to the next page
#   W  b, but a function's third argument, which none reads otherwise and which its callers leave as it comes, is read there
#   X  b, but a gate for an interrupt leads to another function
#   Y  b, but of two variables of one name, one of which has another name there, that one gets one too many
#   G  b, but a variable's second address leads to the next place in it
#   Z  b, but of two functions that each have a variable of the same name the second leaves one too many
#   0  b, but the byte before a call put together elsewhere is another
#   1  b, but a number as far from a place as in the other is one greater
#   2  b, but the flag that stands for a number is set where the number is not
#   3  b, but another address is put into the slot of the table
#   4  b, but where a function calls another twice, behind one that is part of it there, the second call is given what the first is
#   5  b, but the pointer back to the slot of a table leads to the next one
#   6  b, but the rest of a jump that is written into the code, by an address of a program's, leads a byte further
#   7  b, but the distance noted for a jump, on a condition there alone, leads a byte further
#   8  b, but the length noted for it is one too great
#   9  b, but the distance that a function reads out of a call kept as data is one too great
#   _  b, but it says it read a byte further
#   %  b, but the end of a stack, one place in both, is told a byte further
#   @  b, but of a variable without a size, which stands before another there, a function leaves the address of a third
#   =  b, but a function is given another slot of a table, and with it no address that could say which
#   :  b, but into the start's memory, after it was given back, a function writes one word further
#   ,  b, but of that memory a function leaves the address of the next word
#   !  b, but behind the last variable a function writes one word further
#   ~  b, but five things that a function does otherwise: what it gives the first of two calls that its caller there makes itself; what it writes into a
#      stack's memory after the stack is gone; which entry of a table it leaves; a constant it does not write; a byte of what only looks like a call
#   P  b, but of these entries the second is noted as the first of its pointer
# with: lib/pc.s
	.globl	_start, _stext, _etext
	.text
_stext:
_start:
	call	pc_init
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.rept 40
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	nop
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.endr
	lea	s_time(%rip), %rdi
	call	say
	rdtsc
	shl	$32, %rdx
	lea	(%rax,%rdx), %rdi
	call	hex			# the time: the same however many instructions came before
	call	nl
	lea	s_at(%rip), %rdi
	call	say
	lea	work+4(%rip), %rdi
	call	hex			# an address of the image
	call	nl
	call	work
	call	other
	call	thrice
	lea	__table_start(%rip), %rdi
	lea	__table_end(%rip), %rsi
	call	walk
	call	pick
	call	blocks
	call	size
	lea	__kinds_start(%rip), %rdi
	lea	__kinds_end(%rip), %rsi
	call	kinds
	lea	__alike_start(%rip), %rdi
	lea	__alike_end(%rip), %rsi
	call	alike
#abpvstnqlkcoermxyzwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	__kinds_start+8(%rip), %rdi
#u|	lea	__kinds_start+16(%rip), %rdi
	call	middle
	call	twice
	call	fit
	call	outer
	call	twin
	call	prepare
	call	begin
	call	settle
	call	nearby
	call	via
	lea	_stext(%rip), %rdi		# the number of a page, in which each has something else
	and	$-4096, %rdi
	add	$4096, %rdi
#B|	add	$4096, %rdi
	call	lies
	call	stale
	call	names
	call	frame
	lea	brink(%rip), %rdi
	call	edge
	lea	rare(%rip), %rdi
	call	edge
	call	sites
	lea	table(%rip), %rsi
	call	mixed.constprop.0
	lea	__alt_instructions(%rip), %rdi
	lea	__alt_instructions_end(%rip), %rsi
	call	alts
	lea	__ends_start(%rip), %rdi
	lea	__ends_end(%rip), %rsi
	call	ends
	call	relay
	lea	posting(%rip), %rdi
	lea	five(%rip), %rsi
	call	noting
	mov	$7, %edi
	mov	$9, %esi
	call	fields
	mov	$8, %edi
	mov	$5, %esi
	call	fields
	mov	%cr3, %rax			# all of memory in a row a second time, where a kernel has it
	mov	(%rax), %rcx
	mov	%rcx, 273*8(%rax)
	movabs	$0xffff888000000000, %rdi
	lea	mirror(%rip), %rax
	add	%rax, %rdi
	call	mirrored
	mov	$3, %edi
	call	onces
	mov	$4, %edi
	call	again
	lea	spot(%rip), %rdi
	lea	bud(%rip), %rsi
	call	sprout
	lea	mirror(%rip), %rdi
	call	bodily
	mov	$1, %edi
	call	switches
	xor	%edi, %edi
	call	switches
	call	hashes
	mov	%cr3, %rax			# the image a third time, among a program's addresses, as a kernel has the code that it writes
	mov	(%rax), %rcx
	mov	%rcx, 85*8(%rax)
	movabs	$0x2a8000000000, %rdi
	lea	graft+1(%rip), %rax
	add	%rax, %rdi
	call	grafts
	lea	noted_wary(%rip), %rdi
	call	noting_wary
	lea	read_of(%rip), %rdi
	lea	piece(%rip), %rsi
	call	reading
	call	resting
	lea	mirror(%rip), %rsi
#a|	lea	buckets+0x40(%rip), %rdi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	buckets+0x90(%rip), %rdi
	call	waking
	xor	%esi, %esi
	lea	buckets+0x40(%rip), %rdi
#=|	lea	buckets+0x90(%rip), %rdi
	call	waking
	call	priming
	call	free_initmem
	call	reusing
	call	portal
	call	passing
	call	entered
	call	shifting
	lea	spread(%rip), %rdi
	lea	aim(%rip), %rsi
	call	strewing
	mov	%rsp, %rbx
	mov	$0x700000, %esp			# a stack whose end is one place in both
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	sub	$64, %rsp
	mov	%rsp, %rdi
	call	ending
	mov	%rbx, %rsp
	lea	posted(%rip), %rdi
	call	paged
	lea	posted+8(%rip), %rdi
	mov	$4, %esi
	mov	$1, %r9d
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	$2, %r9d
	call	clear
	call	finish

	.type	portal, @function
portal:						# three calls by a pointer, the middle one by another, which is part of it there, and so its own
	mov	$3, %edi
	mov	$3, %esi
	call	*port_of(%rip)
#a|	call	ported
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	$4, %edi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!|	mov	$9, %esi
#~|	mov	$8, %esi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	*port_of(%rip)
	mov	$1, %edi
	mov	$2, %esi
	call	*port_of(%rip)
	ret
	.size	portal, .-portal
	.type	ported, @function
ported:	mov	$4, %edi
	mov	$9, %esi
	jmp	port
	.size	ported, .-ported
	.type	port, @function
port:	add	%edi, eased(%rip)
	add	%esi, eased(%rip)
	ret
	.size	port, .-port

	.type	passing, @function
passing:					# memory cleared, a stack by another address, and given back: what its frames left there is each compiler's
	movq	$0, 0x70bff8
	movq	$0, 0x70bff0
	mov	%cr3, %rax
	mov	(%rax), %rcx
	mov	%rcx, 274*8(%rax)
	mov	%rsp, %rdx
	movabs	$0xffff89000070c000, %rsp
#a|	push	$1
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	push	$2
	push	$3
	mov	%rdx, %rsp
	movq	$0, 274*8(%rax)
	mov	%rax, %cr3
	movq	$5, 0x70bff0			# and one word of it another's now
#~|	incb	0x70bff0
	ret
	.size	passing, .-passing

	.type	entered, @function
entered:					# the address of the second entry of a table, of which each has another there
#a|	lea	__UNIQUE_ID_slot.2(%rip), %rax
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!|	lea	__UNIQUE_ID_slot(%rip), %rax
#~|	lea	__UNIQUE_ID_slot.3(%rip), %rax
	mov	%rax, entry_of(%rip)
	ret
	.size	entered, .-entered

	.type	shifting, @function
shifting:					# two constants into the code, one of which only the other has a place for
	movb	$8, .Lshift1+3(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	movb	$8, .Lshift2+3(%rip)
	ret
.Lshift1: shr	$5, %rax
.Lshift2: shr	$5, %rax
	.size	shifting, .-shifting

	.type	strewing, @function
strewing:					# five bytes, in the one a call of what it was given
	movb	$0xe8, strewn(%rip)
	movl	$3, strewn+1(%rip)
#~|	incb	strewn+1(%rip)
	ret
	.size	strewing, .-strewing
	.type	spread, @function
spread:	ret
	.size	spread, .-spread
	.skip	7, 0x90
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.skip	16, 0x90
	.type	aim, @function
aim:	ret
	.size	aim, .-aim

	.type	fields, @function
fields:						# into the first and the third of a variable's four, and the last, which nothing reads
	mov	%rsi, %rax			# and at the end into two of one name, of which the other compiler has one whole
#a|	mov	%rdi, split(%rip)
#a|	mov	%rsi, split+16(%rip)
#a|	mov	%rdi, split+24(%rip)
#S|	cmp	$8, %edi
#S|	jne	1f
#S|	inc	%rsi
#S|1:
#T|	cmp	$8, %edi
#T|	jne	1f
#T|	xchg	%rdi, %rsi
#T|1:
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%rdi, _RNvC4crat5split.0(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTVWXYGZ0123456789_%@=:,!~|	mov	%rsi, _RNvC4crat5split.1(%rip)
#a|	mov	%rax, seed(%rip)
#a|	mov	%al, seed.3(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%rax, _RNvC4crat4seed(%rip)
#Y|	inc	%eax
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%al, _RNvC4crat4seed.0(%rip)
	ret
	.size	fields, .-fields

	.type	sprout, @function
sprout:						# the call at a place, which a function is given with what it calls, put together elsewhere behind a byte that looks like one
	movb	$0xe8, sprouted(%rip)
#0|	incb	sprouted(%rip)
	mov	(%rdi), %eax
	mov	%eax, sprouted+1(%rip)
	mov	4(%rdi), %al
	mov	%al, sprouted+5(%rip)
	ret
	.size	sprout, .-sprout

	.type	spot, @function
spot:	call	bud
	ret
	.size	spot, .-spot
#a|	.skip	8, 0x90
	.type	bud, @function
bud:	ret
	.size	bud, .-bud
	.skip	492, 0x90
	.type	stray, @function
stray:	ret					# in the other, where a call at bud leads whose distance began with the byte before it
	.size	stray, .-stray

	.type	grafts, @function
grafts:						# all but the first byte of a jump, into the code
	lea	bud(%rip), %rax
	lea	graft+5(%rip), %rcx
#6|	lea	graft+4(%rip), %rcx
	sub	%rcx, %rax
	mov	%eax, (%rdi)
	ret
	.size	grafts, .-grafts

	.type	graft, @function
graft:	ret
	.byte	0xcc, 0xcc, 0xcc, 0xcc, 0x0f, 0xb9, 0xcc
	.size	graft, .-graft

	.type	wary, @function
wary:						# one compiler jumps on a condition where the other jumps around a jump
	test	%rdi, %rdi
#a|	jz	1f
#a|.Lwary: .byte	0xe9
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Lwary: .byte	0x0f, 0x85
	.long	five-.-4
1:	ret
	.size	wary, .-wary

	.type	noting_wary, @function
noting_wary:					# as noting, with the length, the kind and the rest of that jump, and what stood there
	lea	.Lwary(%rip), %rax
#a|	mov	1(%rax), %ecx
#a|	movw	$0xe905, 8(%rdi)
#a|	movb	$0xe9, 10(%rdi)
#a|	mov	%ecx, 11(%rdi)
#a|	movb	$0xc3, 15(%rdi)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	2(%rax), %ecx
#7|	inc	%ecx
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ012345679_%@=:,!~|	movw	$0x7506, 8(%rdi)
#8|	movw	$0x7507, 8(%rdi)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	movb	$0x85, 10(%rdi)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%ecx, 11(%rdi)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	movb	$0x0f, 15(%rdi)
	shl	$32, %rcx
	lea	s_time(%rip), %rdx
	sub	%rdx, %rax
	or	%rcx, %rax
	mov	%rax, (%rdi)
	ret
	.size	noting_wary, .-noting_wary

	.type	reading, @function
reading:					# the distance of a call given as data, and how far it was read: to the end of the data
	mov	1(%rsi), %eax
#9|	inc	%eax
	mov	%eax, (%rdi)
	lea	5(%rsi), %rax
#_|	inc	%rax
	mov	%rax, 8(%rdi)
	ret
	.size	reading, .-reading

	.type	ending, @function
ending:						# where the stack ends that a place lies in
	lea	-1(%rdi), %rax
	or	$16383, %rax
	inc	%rax
#%|	inc	%rax
	ret
	.size	ending, .-ending

	.type	bodily, @function
bodily:						# a place's address in the memory: a number, as far from it in both
	lea	0x40000000(%rdi), %rax
#1|	inc	%rax
	ret
	.size	bodily, .-bodily

	.type	switches, @function
switches:					# into a variable that is 12 or nothing, of which the other compiler made a flag
#a|	imul	$12, %edi, %eax
#a|	mov	%eax, switched(%rip)
#2|	or	$1, %edi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%dil, _RNvC4crat8switched.0(%rip)
	ret
	.size	switches, .-switches

	.type	hashes, @function
hashes:						# a place into the slot of a table that its address says
	lea	mirror(%rip), %rax
#3|	add	$8, %rax
#a|	mov	%rax, buckets+0x40(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%rax, buckets+0x88(%rip)
#a|	lea	buckets+0x40(%rip), %rcx	# and from the place back to the slot
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	buckets+0x88(%rip), %rcx
#5|	add	$8, %rcx
	mov	%rcx, mirror(%rip)
	ret
	.size	hashes, .-hashes

	.type	resting, @function
resting:					# the address of a variable without a size, which is that of whatever follows it
	lea	hollows(%rip), %rax
#@|	lea	rested(%rip), %rax
	mov	%rax, rested(%rip)
	ret
	.size	resting, .-resting

	.type	waking, @function
waking:						# given the slot of a table that the other address says, where that is the image's
	mov	(%rdi), %rax
	add	%rsi, %rax
	ret
	.size	waking, .-waking

	.type	priming, @function
priming:					# into a variable of the start, which stands elsewhere in each
	movq	$3, begun(%rip)
	ret
	.size	priming, .-priming

	.type	free_initmem, @function
free_initmem:					# when it returned the start's memory is memory like any other, and not before
	lea	begun(%rip), %rdi
	call	saving
	ret
	.size	free_initmem, .-free_initmem

	.type	saving, @function
saving:	mov	(%rdi), %rax
	ret
	.size	saving, .-saving

	.type	reusing, @function
reusing:					# into that memory, and its address into a variable
	lea	__init_begin(%rip), %rax
#:|	add	$8, %rax
	movq	$5, 16(%rax)
	lea	vast_end(%rip), %rax		# and behind the last variable, where nothing has a name
#!|	add	$8, %rax
	movq	$6, (%rax)
	lea	__init_begin(%rip), %rax
#,|	add	$8, %rax
	mov	%rax, reused(%rip)
	ret
	.size	reusing, .-reusing

	.type	helped, @function
helped:	movb	$1, (%rdi)
	ret
	.size	helped, .-helped

	.type	mirrored, @function
mirrored:					# into a variable by its other address, which it returns
	lea	8(%rdi), %rax
#G|	add	$8, %rax
	movq	$5, (%rax)
	ret
	.size	mirrored, .-mirrored

	.type	onces, @function
onces:						# two functions that each have a variable of the same name
#a|	mov	%dil, _mark.1(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%dil, _RNvC4crat26c2r_static_onces__5q__mark.0(%rip)
	ret
	.size	onces, .-onces

	.type	again, @function
again:
#Z|	inc	%edi
#a|	mov	%dil, _mark.2(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%dil, _RNvC4crat26c2r_static_again__5q__mark.0(%rip)
	ret
	.size	again, .-again

	.type	paged, @function
paged:						# a page of the image as a table of pages has it: not to be executed, written, present
	lea	heap(%rip), %rax
#V|	add	$4096, %rax
	or	$0x67, %rax
	bts	$63, %rax
	mov	%rax, 0(%rdi)
	lea	rare(%rip), %rax		# and a gate to a function, its place in two parts
#X|	lea	outer(%rip), %rax
	movzwl	%ax, %ecx
	shr	$16, %rax
	shl	$48, %rax
	or	%rcx, %rax
	mov	$0x8e0000100000, %rcx
	or	%rcx, %rax
	mov	%rax, 8(%rdi)
	ret
	.size	paged, .-paged

	.type	clear, @function
clear:						# so many bytes from there on; the third argument is not read
	mov	%esi, %ecx
	xor	%eax, %eax
	rep stosb
#W|	mov	%r9, %rax
	ret
	.size	clear, .-clear

	.type	turning, @function
turning: nop
#a|.Lcall8: call	rare
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Lcall8: .byte	0x0f, 0x84		# here a jump on a condition, by the same pointer
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.long	rare-.-4
	ret
	.size	turning, .-turning

	.type	work, @function
work:	push	%rbx
#a|	call	step
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	count(%rip), %rax	# step, part of its caller
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	1(%rax), %rax
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%rax, count(%rip)
	mov	$24, %edi
#a|	call	make_24
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	make_any
	mov	%rax, %rbx
	lea	table(%rip), %rdi
	mov	$5, %esi
	call	scale
	mov	%eax, (%rbx)		# stored, and nothing looks at it
	lea	record(%rip), %rdi
	mov	$3, %esi
	call	fill
	cmpq	$1, count(%rip)
#abvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	jne	1f
#p|	je	1f
	call	rare
1:	pop	%rbx
	ret
	.size	work, .-work

	.type	other, @function
other:	mov	$100, %edi
	call	make_any
	ret
	.size	other, .-other

	.type	thrice, @function
thrice:	lea	record(%rip), %rdi
#a|	call	hold
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	incl	12(%rdi)			# hold, part of its caller at two of its three places
	lea	record+16(%rip), %rdi
#a|	call	hold
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	incl	12(%rdi)
#abpvsnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	record+32(%rip), %rdi
#t|	lea	record+48(%rip), %rdi
.Llast:	call	hold
	lea	noted(%rip), %rdi
.Lnote:	call	note
	mov	%rsp, %rbx		# another stack for a while
	lea	beyond(%rip), %rsp
	call	rare
	mov	%rbx, %rsp
	lea	beyond(%rip), %rdi
	call	copy
	ret
	.size	thrice, .-thrice

	.type	hold, @function
hold:	incl	12(%rdi)
	ret
	.size	hold, .-hold

	.type	copy, @function
copy:						# to the first bytes behind that stack, which are no stack
	movabs	$0x1122334455667788, %rax
#a|	mov	%rax, (%rdi)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	$8, %ecx
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|1:	mov	%al, (%rdi)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	shr	$8, %rax
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	inc	%rdi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	dec	%ecx
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	jne	1b
	ret
	.size	copy, .-copy

	.type	note, @function
note:						# where a call of hold stands, from the image's start, and its distance
#a|	lea	thrice+7(%rip), %rax
#bpvstqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	.Llast(%rip), %rax
#n|	lea	.Lnote(%rip), %rax
	mov	(%rax), %ecx			# and the call itself, for that place
	mov	%ecx, 10(%rdi)
	mov	4(%rax), %cl
	mov	%cl, 14(%rdi)
	mov	1(%rax), %ecx
	shl	$32, %rcx
	lea	s_time(%rip), %rdx		# the image's first section begins with it
	sub	%rdx, %rax
	or	%rcx, %rax
	mov	%rax, (%rdi)
	ret
	.size	note, .-note

	.type	pick, @function
pick:	lea	.Lplaces+12(%rip), %rax
#q|	sub	$12, %rax
	ret
	.size	pick, .-pick

	.type	step, @function
step:	incq	count(%rip)
	ret
	.size	step, .-step

	.type	rare, @function
rare:	ret
	.size	rare, .-rare

	.type	make_24, @function
make_24:
	mov	$1, %esi
	call	make
	ret
	.size	make_24, .-make_24

	.type	make_any, @function
make_any:
	call	class
	mov	%eax, %esi
	call	make
	ret
	.size	make_any, .-make_any

	.type	class, @function
class:	lea	7(%rdi), %eax
	shr	$5, %eax
	inc	%eax
	ret
	.size	class, .-class

	.type	make, @function
make:	mov	next(%rip), %rax	# so many bytes of the heap, by its class
	shl	$5, %esi
	add	%rsi, next(%rip)
	ret
	.size	make, .-make

	.type	scale, @function
scale:	mov	(%rdi), %eax
	imul	%esi, %eax
#v|	inc	%eax
	ret
	.size	scale, .-scale

	.type	fill, @function
fill:	mov	%esi, (%rdi)
#abpvtnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%esi, 4(%rdi)
#s|	movl	$4, 4(%rdi)
	movq	$scale, 8(%rdi)		# an address, which differs
	ret
	.size	fill, .-fill

	.type	walk, @function
walk:	push	%rbx
	push	%rbp
	mov	%rdi, %rbx
	mov	%rsi, %rbp
1:	cmp	%rbp, %rbx
	jae	2f
	mov	(%rbx), %rdi
	call	entry
	add	$8, %rbx
	jmp	1b
2:	pop	%rbp
	pop	%rbx
	ret
	.size	walk, .-walk

	.type	entry, @function
entry:	add	%rdi, count(%rip)
	cmp	$3, %rdi
	jne	1f
	call	rare
1:	ret
	.size	entry, .-entry

	.type	blocks, @function
blocks:						# a call for each whole 256 bytes of the code
	push	%rbx
	lea	_etext(%rip), %rbx
	lea	_stext(%rip), %rax
	sub	%rax, %rbx
	shr	$8, %rbx
#l|	inc	%rbx
1:	call	block
	dec	%rbx
	jnz	1b
	pop	%rbx
	ret
	.size	blocks, .-blocks

	.type	block, @function
block:	ret
	.size	block, .-block

	.type	size, @function
size:						# the code's size in KiB, as a kernel tells it
	lea	_etext(%rip), %rax
	lea	_stext(%rip), %rcx
	sub	%rcx, %rax
	shr	$10, %eax
#k|	inc	%eax
	xor	%edx, %edx
	mov	$10, %ecx
	div	%ecx
	add	$48, %al
	add	$48, %dl
	mov	%al, amount(%rip)
	mov	%dl, amount+1(%rip)
	lea	amount(%rip), %rdi
	call	say
	call	nl
	ret
	.size	size, .-size

	.type	kinds, @function
kinds:						# calls by the entries, which stand in another order in the builds
	push	%rbx
	push	%rbp
	mov	%rdi, %rbx
	mov	%rsi, %rbp
1:	call	entry
	cmpq	$2, (%rbx)
	jne	2f
	call	rare
2:	add	$8, %rbx
	cmp	%rbp, %rbx
	jb	1b
	pop	%rbp
	pop	%rbx
	ret
	.size	kinds, .-kinds

	.type	fit, @function
fit:	movabs	$0x1122334455667788, %rax	# a number known only now, filled in where the code has it as its own
	mov	%rax, .Lfit1+2(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%rax, .Lfit3+2(%rip)
#d|	inc	%rax
#abpvstnqlkcoermxyzuwdghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%rax, .Lfit2+2(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%rax, spare(%rip)		# and in a variable that nothing reads: a leaves it out
#g|	mov	%rax, eased+8(%rip)
	ret
	.size	fit, .-fit

	.type	bearer, @function
bearer:						# the number three times, twice in a; each place holds this one until fit has been there
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Lfit3:	movabs	$0x5ca1ab1e0ddba115, %r10	# once more, as a function that is part of two
.Lfit2:	movabs	$0x5ca1ab1e0ddba115, %r8
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	xchg	%ax, %ax
.Lfit1:	movabs	$0x5ca1ab1e0ddba115, %r9
	ret
	.size	bearer, .-bearer

	.type	outer, @function
outer:	call	inner
	incl	eased(%rip)
	ret
	.size	outer, .-outer

	.type	inner, @function
inner:	incl	eased+8(%rip)
	ret
	.size	inner, .-inner

	.type	twin, @function
twin:
#a|	call	outer
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	incl	eased+8(%rip)		# outer, part of its caller, with inner in it
#h|	jmp	1f
#h|	call	inner
#h|1:
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	incl	eased(%rip)
	ret
	.size	twin, .-twin

	.type	arrange, @function
arrange:					# the %rsi entries at %rdi put in order, by the places their second words lead to: each in turn is taken out and carried
#A|	ret
	push	%rbx				# back, past those that belong behind it, which move up by one
	push	%r12
	push	%r13
	mov	%rdi, %r12
	lea	(%rdi,%rsi,8), %r13
	lea	8(%rdi), %rbx
1:	cmp	%r13, %rbx
	jae	5f
	movslq	(%rbx), %r8			# what it leads to, as addresses: the distances are from where they stand
	add	%rbx, %r8
	movslq	4(%rbx), %r9
	lea	4(%rbx,%r9), %r9
	mov	%rbx, %rdi
2:	cmp	%r12, %rdi
	je	4f
	call	later
	test	%eax, %eax
	je	4f
	call	lift
	jmp	2b
4:	sub	%rdi, %r8
	mov	%r8d, (%rdi)
	lea	4(%rdi), %rax
	sub	%rax, %r9
	mov	%r9d, 4(%rdi)
	add	$8, %rbx
	jmp	1b
5:	pop	%r13
	pop	%r12
	pop	%rbx
	ret
	.size	arrange, .-arrange

	.type	prepare, @function
prepare:					# such a table put in order, then gone through from its end: the entries of the second pointer are marked
	push	%rbx
	lea	__start_static_call_sites(%rip), %rbx
	mov	%rbx, %rdi
	mov	$(__stop_static_call_sites-__start_static_call_sites)/8, %esi
	mov	$8, %edx
	call	arrange
	lea	__stop_static_call_sites(%rip), %rcx
1:	sub	$8, %rcx
	lea	second_key-4(%rip), %rax	# as far as it would be from there
	sub	%rcx, %rax
	cmp	%eax, 4(%rcx)
#abpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMOPQRSTUVWXYGZ0123456789_%@=:,!~|	jne	2f
#N|	je	2f
	orl	$2, 4(%rcx)
	lea	1(%rcx), %rax			# and each noted in the place of the one behind it, with a mark of its own: the first of them stays
#P|	add	$8, %rax
	mov	%rax, leads(%rip)
2:	cmp	%rbx, %rcx
	ja	1b
	pop	%rbx
	ret
	.size	prepare, .-prepare

	.type	relay, @function
relay:						# two places get a call and a jump, in an order of each one's own
	push	%rbx
#a|	mov	$0xe9, %esi
#a|	lea	.Lspot2(%rip), %rdi
#a|	call	post
	mov	$0xe8, %esi
	lea	.Lspot1(%rip), %rdi
	call	post
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	$0xe9, %esi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	.Lspot2(%rip), %rdi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	post
#O|	incb	posted+1(%rip)
	pop	%rbx
	ret
	.size	relay, .-relay

	.type	post, @function
post:	lea	ease-5(%rip), %rdx
	sub	%rdi, %rdx
	mov	%sil, posted(%rip)
	mov	%edx, posted+1(%rip)
	mov	posted(%rip), %eax
	mov	%eax, (%rdi)
	mov	posted+4(%rip), %al
	mov	%al, 4(%rdi)
	ret
	.size	post, .-post

	.type	spots, @function
spots:	nop					# never entered
.Lspot1: call	rare
	nop
.Lspot2: call	rare
	nop
	ret
	.size	spots, .-spots

	.type	noting, @function
noting:						# as note, of a jump, and given a function besides
	lea	.Lahead(%rip), %rax
	mov	(%rax), %ecx
	mov	%ecx, 10(%rdi)
	mov	4(%rax), %cl
	mov	%cl, 14(%rdi)
	mov	1(%rax), %ecx
	shl	$32, %rcx
	lea	s_time(%rip), %rdx
	sub	%rdx, %rax
	or	%rcx, %rax
	mov	%rax, (%rdi)
	ret
	.size	noting, .-noting

	.type	five, @function
five:	ret					# five bytes, and another function
	.byte	0xcc, 0xcc, 0xcc, 0xcc
	.size	five, .-five
	.type	six, @function
six:	ret
	.size	six, .-six
	.type	ahead, @function
ahead:	nop
.Lahead: .byte	0xe9				# to the function right behind it, in one of the two
	.long	behind-.-4
#a|	.skip	8, 0xcc
	.size	ahead, .-ahead
	.type	behind, @function
behind:	ret
	.size	behind, .-behind

	.type	later, @function
later:	movslq	-4(%rdi), %rax			# whether the entry before the gap at %rdi leads further than to %r9, whatever their marks
	lea	-4(%rdi,%rax), %rax
	or	$3, %rax
	mov	%r9, %rcx
	or	$3, %rcx
	cmp	%rax, %rcx
	sbb	%eax, %eax
	ret
	.size	later, .-later

	.type	lift, @function
lift:	mov	-4(%rdi), %eax			# the entry before the gap moved up into it, so eight bytes less far from where it leads; the gap is where it was
	sub	$8, %eax
	mov	%eax, 4(%rdi)
	mov	-8(%rdi), %eax
	sub	$8, %eax
	mov	%eax, (%rdi)
	sub	$8, %rdi
	ret
	.size	lift, .-lift

	.type	settle, @function
settle:						# the table is a harbour's: a row is a berth, in the code, and the pointer whose function is to lie there
	push	%rbx				# the row whose pointer has its turn; from the last row to the first
	push	%rbp				# how far behind a call at the last berth the function lies
	push	%r12				# a row of the same pointer
	push	%r13				# the last berth
	push	%r14				# the table's end
	push	%r15				# the pointer
	lea	__stop_static_call_sites(%rip), %r14
#i|	sub	$8, %r14
	mov	%r14, %rbx
1:	sub	$8, %rbx
	lea	__start_static_call_sites(%rip), %rax
	cmp	%rax, %rbx
	jb	6f
	movslq	4(%rbx), %r15			# without the row's marks
	lea	4(%rbx,%r15), %r15
	and	$-4, %r15
	mov	%r14, %r12
2:	sub	$8, %r12			# a pointer that a row behind this one has too had its turn there
	cmp	%rbx, %r12
	je	3f
	movslq	4(%r12), %rax
	lea	4(%r12,%rax), %rax
	and	$-4, %rax
	cmp	%r15, %rax
	je	1b
	jmp	2b
3:	movslq	(%r12), %r13			# the call, worked out for the first of the pointer's berths
	add	%r12, %r13
	mov	(%r15), %rbp
	sub	%r13, %rbp
	sub	$5, %rbp
4:	movslq	(%r12), %rdi
	add	%r12, %rdi
	add	%r13, %rbp			# for any other it is the last one's and the way between the two
	sub	%rdi, %rbp
	mov	%rdi, %r13
	mov	%ebp, %esi
	mov	(%r15), %rdx
	call	change
	mov	%r13, %rdi
	call	within
	test	%eax, %eax
	jne	5f
	ud2					# neither a call nor a jump
5:	sub	$8, %r12
	lea	__start_static_call_sites(%rip), %rax
	cmp	%rax, %r12
	jb	1b
	movslq	4(%r12), %rax
	lea	4(%r12,%rax), %rax
	and	$-4, %rax
	cmp	%r15, %rax
	jne	5b
	jmp	4b
6:	pop	%r15
	pop	%r14
	pop	%r13
	pop	%r12
	pop	%rbp
	pop	%rbx
	ret
	.size	settle, .-settle

	.type	within, @function
within:						# whether a call or a jump stands at the berth %rdi now, asked when it is written
#a|	push	%rdi
#a|	call	step
#a|	pop	%rdi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	incq	count(%rip)
	mov	(%rdi), %cl
	xor	%eax, %eax
	cmp	$0xe8, %cl
	sete	%al
	cmp	$0x0f, %cl
	sete	%cl
	or	%cl, %al
	ret
	.size	within, .-within

	.type	change, @function
change:						# the berth %rdi gets the function %rdx, which lies %esi behind a call there
	push	%rbx
	push	%rbp
	mov	%rdi, %rbx
	mov	%esi, %ebp
#H|	cmpb	$0x0f, (%rbx)
#H|	jne	1f
#H|	incq	raised(%rip)
#H|1:
#j|	lea	.Lcall2(%rip), %rax
#E|	lea	.Lcall5(%rip), %rax
#Ej|	lea	inner(%rip), %rcx
#Ej|	sub	%rdx, %rcx
#Ej|	add	%ebp, %ecx
#Ej|	cmp	%rax, %rbx
#Ej|	cmove	%ecx, %ebp
	lea	posted(%rip), %rdi
#a|	call	helped				# part of this one in the other
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	movb	$1, (%rdi)
	lea	s_time(%rip), %rdi
	call	strlen
	lea	s_at(%rip), %rdi
#4|	lea	s_time(%rip), %rdi
	call	strlen
	addq	$3, raised(%rip)
	cmpb	$0x0f, (%rbx)			# how many bytes are written: as many as what stood there had
	jne	2f
	cmpb	$0x84, 1(%rbx)			# a step more on this condition
	jne	1f
	call	rare
1:	dec	%ebp				# a jump on a condition is six bytes long, a call five
	mov	%ebp, 2(%rbx)
	movw	$0x850f, (%rbx)
	jmp	3f
2:	mov	%ebp, built+1(%rip)		# the call for this berth, put together elsewhere
	movb	$0xe8, built(%rip)
	mov	built+1(%rip), %eax
	mov	%eax, 1(%rbx)
	mov	built(%rip), %al
	mov	%al, (%rbx)
3:	pop	%rbp
	pop	%rbx
	ret
	.size	change, .-change

	.type	begin, @function
begin:	lea	.Lcall6(%rip), %rdi		# a place that the table has not
	mov	$outer-.Lcall6-5, %esi
	lea	outer(%rip), %rdx
	call	change
#I|	incb	built+1(%rip)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	movw	$0x840f, .Lcall7(%rip)		# the one jump on a condition by the second pointer
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	movl	$ease-.Lcall7-6, .Lcall7+2(%rip)
#K|	movb	$0xe8, .Lcall3(%rip)
#K|	movl	$ease-.Lcall3-5, .Lcall3+1(%rip)
	ret
	.size	begin, .-begin

	.type	nearby, @function
nearby:
#a|	call	small				# all of these part of their caller in the other
	lea	table(%rip), %rdi
#a|	call	wrap
#a|	call	over
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	look
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	rare
	lea	record(%rip), %rdi
#a|	call	wrap
#a|	lea	noted(%rip), %rdi		# once more here
#a|	call	wrap
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	look
	lea	eased(%rip), %rdi
#J|	lea	table(%rip), %rdi
#a|	call	wrap
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	look
	call	done
	ret
	.size	nearby, .-nearby

	.type	via, @function
via:
#a|	call	deep				# the function between is part of this one
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	between
	ret
	.size	via, .-via

	.type	between, @function
between: call	deep
	ret
	.size	between, .-between

	.type	deep, @function
deep:
#L|	jmp	1f
	call	hollow
#L|1:
	ret
	.size	deep, .-deep

	.type	hollow, @function
hollow:	ret
	.size	hollow, .-hollow

	.type	small, @function
small:	call	rare
	ret
	.size	small, .-small

	.type	over, @function
over:	call	rare
	ret
	.size	over, .-over

	.type	wrap, @function
wrap:	call	look
	ret
	.size	wrap, .-wrap

	.type	look, @function
look:	mov	(%rdi), %al
	ret
	.size	look, .-look

	.type	done, @function
done:	ret
	.size	done, .-done

	.type	lies, @function
lies:	mov	(%rdi), %al
	ret
	.size	lies, .-lies

	.type	stale, @function
stale:	sub	$56, %rsp			# behind what it gives lies a word that one compiler's code left there, and it leads into it
	movq	$0, 24(%rsp)
	movq	$0, 40(%rsp)
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	24(%rsp), %rax
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	mov	%rax, 40(%rsp)
	mov	%rsp, %rdi
	call	mark
	add	$56, %rsp
	ret
	.size	stale, .-stale

	.type	mark, @function
mark:	movq	$5, 24(%rdi)
#F|	movq	$6, 24(%rdi)
	ret
	.size	mark, .-mark

	.type	pointing, @function
pointing:					# never entered: the places
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	nop
.Lcall1: call	rare
	nop
.Lcall2: call	rare
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Lcall4: call	rare
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Lcall7: .byte	0x0f, 0x84
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.long	rare-.-4
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Lcall5: .byte	0x0f, 0x85
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.long	rare-.-4
	ret
	.size	pointing, .-pointing

	.type	directing, @function
directing: nop
.Lcall3: call	rare
	nop
.Lcall6: call	rare
#a|.Lcall5: .byte	0x0f, 0x85
#a|	.long	rare-.-4
	ret
	.size	directing, .-directing

	.type	twice, @function
twice:	call	leave
#w|	jmp	1f
	call	ease
1:	ret
	.size	twice, .-twice

	.type	leave, @function
leave:
#a|	call	ease
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	incl	eased(%rip)			# ease, part of its caller
	ret
	.size	leave, .-leave

	.type	ease, @function
ease:	incl	eased(%rip)
	ret
	.size	ease, .-ease

	.type	middle, @function
middle:	mov	(%rdi), %rax			# as a search does, at a place of the table whatever stands there
	ret
	.size	middle, .-middle

	.type	alike, @function
alike:
#o|	call	rare
	call	entry
	ret
	call	rare			# never made: as many stand in both
#abpvstnqlkcermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	rare
	.size	alike, .-alike

	.type	names, @function
names:						# a constant's length, which one compiler works out itself
#bpvstnqlkcormxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	s_at(%rip), %rdi
#e|	lea	table(%rip), %rdi
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	strlen
	lea	amount(%rip), %rdi
	call	strlen
	ret
#a|	call	strlen			# never made: as many stand in both
	.size	names, .-names

	.type	strlen, @function
strlen:	xor	%eax, %eax
1:	cmpb	$0, (%rdi,%rax)
	je	2f
	inc	%rax
	jmp	1b
2:	ret
	.size	strlen, .-strlen

	.type	frame, @function
frame:
#a|	sub	$24, %rsp
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	sub	$60, %rsp
	mov	%rsp, %rdi
	call	further
#a|	add	$24, %rsp
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	add	$60, %rsp
	ret
	.size	frame, .-frame

	.type	further, @function
further:
	lea	3(%rdi), %rax
#r|	inc	%rax
	ret
	.size	further, .-further

	.type	edge, @function
edge:	lea	7(%rdi), %rax
	xor	%rdi, %rax
	shr	$12, %rax
#c|	inc	%rax
	jz	1f
	call	ask
1:	ret
	.size	edge, .-edge

	.type	sites, @function
sites:						# the calls of rare below, the lower one first, as a table sorted by address has them
	lea	.Llow(%rip), %rdi
	call	poke
	lea	.Lhigh(%rip), %rdi
	call	poke
#abpvstnqlkcoerxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	lea	.Llow+1(%rip), %rdi
#m|	lea	.Lhigh+1(%rip), %rdi
	call	poke
	ret
	.size	sites, .-sites

	.type	poke, @function
poke:	mov	(%rdi), %al
	ret
	.size	poke, .-poke

#a|	.type	early, @function
#a|early:	xor	%eax, %eax
#a|.Llow:	call	rare
#a|	ret
#a|	.size	early, .-early
	.type	late, @function
late:	xor	%ecx, %ecx
	inc	%ecx
#a|.Lhigh:	call	rare
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Llow:	call	rare
	inc	%ecx
#a|	call	rare
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Lhigh:	call	rare
	ret
	.size	late, .-late
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	early, @function
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|early:	xor	%eax, %eax
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	call	rare
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	ret
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	early, .-early

	.type	alts, @function
alts:						# the jumps of a table: one that reaches its goal by a byte is short
	push	%rbx
	push	%rbp
	mov	%rdi, %rbx
	mov	%rsi, %rbp
1:	movslq	4(%rbx), %rax
	lea	4(%rbx,%rax), %rax		# the jump
	movslq	1(%rax), %rcx
	lea	5(%rax,%rcx), %rcx		# its goal
	movslq	(%rbx), %rax
	lea	2(%rbx,%rax), %rax		# behind a short one at its place
	sub	%rax, %rcx
	movsbq	%cl, %rdi
	xor	%rcx, %rdi
#yDR|	cmpb	$9, 8(%rbx)
#yDR|	jne	2f
#yDR|	inc	%edi
#yDR|2:
#QR|	cmpb	$11, 8(%rbx)
#QR|	jne	3f
#QR|	inc	%edi
#QR|3:
	call	nops
	add	$14, %rbx
	cmp	%rbp, %rbx
	jb	1b
	pop	%rbp
	pop	%rbx
	ret
	.size	alts, .-alts

	.type	ends, @function
ends:						# the jumps that a table of distances names: one with a prefix takes a step more
	push	%rbx
	push	%rbp
	mov	%rdi, %rbx
	mov	%rsi, %rbp
1:	movslq	(%rbx), %rdi
	add	%rbx, %rdi
	call	decode
	add	$4, %rbx
	cmp	%rbp, %rbx
	jb	1b
	pop	%rbp
	pop	%rbx
	ret
	.size	ends, .-ends

	.type	idle, @function
idle:	ret
	.size	idle, .-idle

	.type	glance, @function
glance:	movzbl	(%rdi), %eax
	ret
	.size	glance, .-glance

	.type	decode, @function
decode:
#a|	call	glance				# part of this one in the other
	push	%rdi
1:	cmpb	$0x90, (%rdi)			# and for each byte that does nothing
	jne	2f
	call	idle
	inc	%rdi
	jmp	1b
2:	pop	%rdi
	cmpb	$0x2e, (%rdi)
	je	1f
#M|	lea	.Lend1(%rip), %rax
#M|	cmp	%rax, %rdi
#M|	je	1f
	ret
1:	call	rare
	ret
	.size	decode, .-decode

	.type	leaving, @function
leaving:
.Lend1:	nop					# as many as the other's registers leave room for
	nop
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	nop
	jmp	brink
#a|.Lend2:	jmp	brink
#a|.Lend3:	jmp	brink
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|.Lend2:	.byte	0x2e			# as one compiler writes a jump that is to be replaced
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	jmp	brink
	.size	leaving, .-leaving

	.type	nops, @function
nops:	test	%rdi, %rdi
	jnz	1f
	call	rare
1:	ret
	.size	nops, .-nops

.Lput1:	.byte	0xe9				# jumps, to be put at places of that function
	.long	.Lgoal-.-4
.Lput2:	.byte	0xe9
	.long	.Lnear-.-4
	.type	placed, @function
placed:	.skip	8, 0x90
.Lnear:	ret
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.skip	300, 0x90
.Lgoal:	ret
	.size	placed, .-placed

	.type	mixed.constprop.0, @function
mixed.constprop.0:				# a copy for one caller: what it is given stands elsewhere than the whole function's
	mov	%esi, %eax
	ret
	.size	mixed.constprop.0, .-mixed.constprop.0

	.type	ask, @function
ask:	call	rare
	ret
	.size	ask, .-ask
	.p2align 12
#a|	.type	here, @function		# at one place, a page's first, each has a function of its own
#a|here:	ret
#a|	.size	here, .-here
#a|	.skip	4091
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	there, @function
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|there:	ret
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	there, .-there
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.skip	9216
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.p2align 12
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.skip	64
brink:	ret
	.skip	64
_etext:

	.section .rodata
s_time:	.asciz	"time"
s_at:	.asciz	"at"
	.section places, "a"
	.p2align 2
	.globl	__start_runtime_ptr_number, __stop_runtime_ptr_number
__start_runtime_ptr_number:
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.long	.Lfit3+2-.
	.long	.Lfit1+2-.
	.long	.Lfit2+2-.
__stop_runtime_ptr_number:
	.long	0
	.globl	__start_runtime_shift_both, __stop_runtime_shift_both, __start_runtime_shift_only, __stop_runtime_shift_only
__start_runtime_shift_both:
#abpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!|	.long	.Lshift1+3-.
__stop_runtime_shift_both:
	.long	0
__start_runtime_shift_only:
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.long	.Lshift2+3-.
__stop_runtime_shift_only:
	.long	0
	.globl	__ends_start, __ends_end
__ends_start:
	.long	.Lend1-., .Lend2-.
#a|	.long	.Lend3-.
__ends_end:
	.long	0
.Lplaces:
	.long	work-., other-., 3
	.long	thrice-., copy-., 3
	.quad	0
	.data
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.skip	64
	.type	table, @object
table:	.long	7, 9
	.size	table, .-table
	.type	amount, @object
amount:	.asciz	"00K code"
	.size	amount, .-amount
	.p2align 3
	.type	record, @object
record:	.quad	0, 0, 0, 0, 0, 0, 0, 0
	.size	record, .-record
#a|	.long	0				# in one build it begins in the middle of eight bytes
	.type	noted, @object
noted:	.quad	0, 0
	.size	noted, .-noted
	.p2align 3
count:	.quad	0
	.type	eased, @object
eased:	.quad	0, 0
	.size	eased, .-eased
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	spare, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|spare:	.quad	0
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	spare, .-spare
	.type	raised, @object
raised:	.quad	0
	.size	raised, .-raised
	.type	built, @object
built:	.quad	0
	.size	built, .-built
	.type	leads, @object
leads:	.quad	0
	.size	leads, .-leads
	.type	posted, @object
posted:	.quad	0, 0
	.size	posted, .-posted
#a|	.type	seed, @object
#a|seed:	.quad	0
#a|	.size	seed, 8
#a|	.type	seed.3, @object
#a|seed.3:	.quad	0
#a|	.size	seed.3, 1
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	_RNvC4crat4seed, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|_RNvC4crat4seed:	.quad	0
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	_RNvC4crat4seed, 8
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	_RNvC4crat4seed.0, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|_RNvC4crat4seed.0:	.quad	0
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	_RNvC4crat4seed.0, 1
#a|	.type	_mark.1, @object
#a|_mark.1:	.quad	0
#a|	.size	_mark.1, 1
#a|	.type	_mark.2, @object
#a|_mark.2:	.quad	0
#a|	.size	_mark.2, 1
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	_RNvC4crat26c2r_static_onces__5q__mark.0, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|_RNvC4crat26c2r_static_onces__5q__mark.0:	.quad	0
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	_RNvC4crat26c2r_static_onces__5q__mark.0, 1
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	_RNvC4crat26c2r_static_again__5q__mark.0, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|_RNvC4crat26c2r_static_again__5q__mark.0:	.quad	0
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	_RNvC4crat26c2r_static_again__5q__mark.0, 1
	.type	mirror, @object
mirror:	.quad	0, 0, 0, 0
	.size	mirror, .-mirror
	.p2align 3
#a|	.type	switched, @object
#a|switched:	.quad	0
#a|	.size	switched, 4
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	_RNvC4crat8switched.0, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|_RNvC4crat8switched.0:	.quad	0
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	_RNvC4crat8switched.0, 1
	.type	hollows, @object
	.size	hollows, 0
#a|hollows:
	.type	before_it, @object
before_it: .quad	21
	.size	before_it, .-before_it
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|hollows:
	.type	behind_it, @object
behind_it: .quad	22
	.size	behind_it, .-behind_it
	.type	rested, @object
rested:	.quad	0
	.size	rested, .-rested
	.type	reused, @object
reused:	.quad	0
	.size	reused, .-reused
	.globl	__init_begin, __init_end
	.p2align 4
__init_begin:
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.skip	16
	.type	begun, @object
begun:	.quad	0
	.size	begun, .-begun
#a|	.skip	16
	.skip	40
__init_end:
	.type	sprouted, @object
sprouted: .quad	0
	.size	sprouted, .-sprouted
	.type	port_of, @object
port_of: .quad	port
	.size	port_of, .-port_of
	.type	entry_of, @object
entry_of: .quad	0
	.size	entry_of, .-entry_of
	.type	strewn, @object
strewn:	.quad	0
	.size	strewn, .-strewn
	.type	noted_wary, @object
noted_wary: .quad	0, 0
	.size	noted_wary, .-noted_wary
	.type	read_of, @object
read_of: .quad	0, 0
	.size	read_of, .-read_of
	.type	piece, @object
piece:	.byte	0xe8
	.long	heap-.-4
	.size	piece, .-piece
#a|	.type	piece_next, @object		# what lies behind it is no part of it
#a|piece_next: .byte	0, 0, 0
#a|	.size	piece_next, .-piece_next
	.p2align 3
	.type	buckets, @object
buckets: .skip	1024
	.size	buckets, .-buckets
#a|	.type	split, @object
#a|split:	.quad	0, 0, 0, 0
#a|	.size	split, .-split
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	_RNvC4crat5split.0, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|_RNvC4crat5split.0: .quad	0
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	_RNvC4crat5split.0, 8
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	_RNvC4crat5split.1, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|_RNvC4crat5split.1: .quad	0
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	_RNvC4crat5split.1, 8
	.type	posting, @object
posting: .quad	0, 0
	.size	posting, .-posting
next:	.quad	heap
#a|	.type	first_key, @object
#a|first_key: .quad	outer
#a|	.size	first_key, .-first_key
	.type	third_key, @object
third_key: .quad	outer
	.size	third_key, .-third_key
	.type	second_key, @object
second_key: .quad	ease
	.size	second_key, .-second_key
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	first_key, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|first_key: .quad	outer
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	first_key, .-first_key
	.globl	__start_static_call_sites, __stop_static_call_sites
	.p2align 3
__start_static_call_sites:
#a|	.long	.Lcall1-., first_key-., .Lcall5-., first_key-., .Lcall3-., second_key-., .Lcall2-., first_key-., .Lcall8-., third_key-.
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.long	.Lcall2-., first_key-., .Lcall3-., second_key-., .Lcall1-., first_key-., .Lcall4-., first_key-., .Lcall5-., first_key-., .Lcall7-., second_key-., .Lcall8-., third_key-.
__stop_static_call_sites:
	.quad	0
	.globl	__table_start, __table_end
	.globl	__before_end
#a|__before_end:					# the end of the table before, at the same place in one of the two
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|__before_end:	.quad	0
__table_start:
#abpvstnqlkcoermxyuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.quad	1, 2, 3
#z|	.quad	1, 2, 4
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.quad	0, 0
__table_end:
	.quad	0
	.globl	__slots_start, __slots_end
__slots_start:
#a|	.type	__UNIQUE_ID_slot.1, @object
#a|__UNIQUE_ID_slot.1:	.quad	1
#a|	.size	__UNIQUE_ID_slot.1, .-__UNIQUE_ID_slot.1
#a|	.type	__UNIQUE_ID_slot.2, @object
#a|__UNIQUE_ID_slot.2:	.quad	2
#a|	.size	__UNIQUE_ID_slot.2, .-__UNIQUE_ID_slot.2
#a|	.type	__UNIQUE_ID_slot.3, @object
#a|__UNIQUE_ID_slot.3:	.quad	3
#a|	.size	__UNIQUE_ID_slot.3, .-__UNIQUE_ID_slot.3
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	__UNIQUE_ID_slot.3, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|__UNIQUE_ID_slot.3:	.quad	1
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	__UNIQUE_ID_slot.3, .-__UNIQUE_ID_slot.3
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	__UNIQUE_ID_slot, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|__UNIQUE_ID_slot:	.quad	3
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	__UNIQUE_ID_slot, .-__UNIQUE_ID_slot
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.type	__UNIQUE_ID_slot.5, @object
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|__UNIQUE_ID_slot.5:	.quad	2
#bpvstnqlkcoermxyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.size	__UNIQUE_ID_slot.5, .-__UNIQUE_ID_slot.5
__slots_end:
	.quad	0
	.globl	__kinds_start, __kinds_end, __alike_start, __alike_end
__kinds_start:
#a|	.quad	1, 2, 3
#bpvstnqlkcoermyzuwdfghijABCDEFHIJKLMNOPQRSTUVWXYGZ0123456789_%@=:,!~|	.quad	2, 3, 1
#x|	.quad	2, 3, 2
__kinds_end:
	.quad	0
__alike_start:
	.quad	4, 5
__alike_end:
	.quad	0
	.globl	__alt_instructions, __alt_instructions_end
__alt_instructions:				# the place, the jump, when, the two lengths
	.long	placed-., .Lput1-., 8
	.byte	5, 5
	.long	placed+1-., .Lput2-., 9
	.byte	5, 5
#CDQR|	.long	placed+2-., .Lput1-., 10
#CDQR|	.byte	5, 5
#QR|	.long	placed+3-., .Lput2-., 11
#QR|	.byte	5, 5
#QR|	.long	placed+4-., .Lput2-., 11
#QR|	.byte	5, 5
__alt_instructions_end:
	.quad	0
	.bss
	.p2align 12
	.type	heap, @object
heap:	.skip	4096
	.size	heap, .-heap
	.type	heap_next, @object
heap_next: .skip	4096
	.size	heap_next, .-heap_next
	.p2align 14
	.skip	16384			# a stack
	.type	beyond, @object
beyond:	.skip	64
	.size	beyond, .-beyond
	.type	vast, @object			# so large that a gate's first half is also a distance from the image's start to a place in it
vast:	.skip	0x140000
	.size	vast, .-vast
vast_end: .skip	64
