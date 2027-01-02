# Two builds of one program, of our own writing, for `a64m compare` (doc/asm/KERNEL-EMU-SURVEY.md §8): the arm64 side of the comparison that x86m has too
# (go/arbace/twin; test/asm/x86m-pair has a build for each of its rules). A line that begins with #LETTERS| is in the builds these letters name:
#   a  the one; b  the other, as another compiler would have it: longer code, a function made part of its caller, a table that is sorted at the start in
#      another order before it, a register that is no argument with another number in it. The two are the same
#   p  b, but a path is not taken that a takes: its call stands in the code
#   v  b, but a function returns one too many, which its caller only stores
#   s  b, but a function writes another value into one field of what it is given, which nothing reads
#   t  b, but of three calls, two of them part of their caller there, the one that is left is given another object
#   A  b, but the table is not sorted
#   d  b, but a constant that is filled into the code gets another number
#   f  b, but one of the two places of it is left as it was
#   r  b, but the function reads the register
#   c  b, but a function counts in another of a processor's own variables, which stand in another order there
#   g  b, but beside the registers that a task keeps while another runs, and which hold what the compiler put there, a function stores another number
#   h  b, but a function leaves a place where another function was called from than its own, which is part of its caller in a
#   j  b, but the second of two calls of a function is given an object's middle: the first is part of its caller, which stands a caller higher there
#   k  b, but a function leaves the place of another string
#   m  b, but the pointer by which choose calls leads to another function, which does the same
#   n  b, where search asks for the name's length at each of its four turns, but at the third it asks for another name's
#   o  b, but the name is a shorter one when search asks the third time
#   q  b, where insert asks for a length before it looks whether it needs it, but in the end it asks for the first name's again, not for the longer one's
#   S  b, where strcmp's result is eight times a's, but it is of the other sign
#   B  b, but the function that says which of two entries is the later one says it of two of them wrongly
#   D  b, but an entry of the table leads to the first thing, not the third
# And one variable, noise, is mixed with a number in a alone, as by a compiler's plugin, and begins as another: the two are the same only where it is held (--hold noise)
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
_stext:
_start:	adr	x9, stack		// a stack with nothing else in its 16 KiB, as a kernel's: what lies there is a frame
	mov	sp, x9
#bpvstAdfrcghjkmnoqSBD|	.rept 40
#bpvstAdfrcghjkmnoqSBD|	nop
#bpvstAdfrcghjkmnoqSBD|	.endr
	mrs	x0, cntvct_el0		// the time: the same however many instructions came before
	bl	hex
	bl	nl
	bl	work
	bl	thrice
	adr	x0, __start___jump_table
	mov	x1, #4
	mov	x2, #16
	bl	arrange
	bl	fit
	bl	bearer
	bl	other
	adr	x0, record
#a|	mov	w1, #1
#bpvstAdfrcghjkmnoqSBD|	mov	w1, #2
	bl	mixed
	mov	x0, #0x43000000			// a processor's own variables, behind the image: as far as they lie from the image's
	adr	x1, __per_cpu_start
	sub	x0, x0, x1
	adr	x1, __per_cpu_offset
	str	x0, [x1]
	bl	tick
	adr	x0, task
	bl	leave
	adr	x0, record
	bl	grow
#a|	bl	stir
	bl	draw
	adr	x0, record+80
	bl	make
	adr	x0, record+80
	adr	x1, aim
	bl	attach
	bl	aims
	bl	choose
	bl	search
	bl	insert
	bl	weigh
	bl	finish

	.type	strlen, @function
strlen:	mov	x1, x0
	mov	x0, #0
1:	ldrb	w2, [x1, x0]
	cbz	w2, 2f
	add	x0, x0, #1
	b	1b
2:	ret
	.size	strlen, .-strlen

	.type	strcmp, @function
strcmp:	mov	x4, x0
2:	ldrb	w2, [x4], #1
	ldrb	w3, [x1], #1
	cbz	w2, 1f
	cmp	w2, w3
	b.eq	2b
1:
#S|	sub	w0, w3, w2
#abpvstAdfrcghjkmnoqBD|	sub	w0, w2, w3
#bpvstAdfrcghjkmnoqSBD|	lsl	w0, w0, #3		// how large it is is each one's own
	ret
	.size	strcmp, .-strcmp

	.type	mark, @function
mark:	ret
	.size	mark, .-mark

	.type	search, @function
search:	stp	x19, x30, [sp, #-16]!
#a|	adr	x0, name
#a|	bl	strlen
	mov	x19, #4
1:
#bpvstAdfrcghjkmnoqSBD|	adr	x0, name
#n|	adr	x1, longer
#n|	cmp	x19, #2
#n|	csel	x0, x1, x0, eq
#o|	cmp	x19, #2
#o|	b.ne	3f
#o|	strb	wzr, [x0, #2]
#o|3:
#bpvstAdfrcghjkmnoqSBD|	bl	strlen
	subs	x19, x19, #1
	b.ne	1b
	bl	mark
	ldp	x19, x30, [sp], #16
	ret
	.size	search, .-search

	.type	insert, @function
insert:	stp	x29, x30, [sp, #-16]!	// the call stands in both
#bpvstAdfrcghjkmnoqSBD|	adr	x0, name
#bpvstAdfrcghjkmnoqSBD|	bl	strlen
	adr	x1, tree
	ldr	x1, [x1]
	cbz	x1, 1f
	adr	x0, name
	bl	strlen
1:	bl	mark
	adr	x0, name
	bl	strlen
	bl	mark
#abpvstAdfrcghjkmnoSBD|	adr	x0, longer
#q|	adr	x0, name
	bl	strlen
	ldp	x29, x30, [sp], #16
	ret
	.size	insert, .-insert

	.type	weigh, @function
weigh:	stp	x29, x30, [sp, #-16]!
	adr	x0, order
	adr	x1, longer
	bl	strcmp
	ldp	x29, x30, [sp], #16
	ret
	.size	weigh, .-weigh

	.type	choose, @function
choose:	stp	x29, x30, [sp, #-16]!
	adr	x0, chosen
	ldr	x0, [x0]
	blr	x0
	ldp	x29, x30, [sp], #16
	ret
	.size	choose, .-choose

	.type	plain, @function
plain:	mov	w0, #1
	ret
	.size	plain, .-plain

	.type	other_plain, @function
other_plain:	mov	w0, #1
	ret
	.size	other_plain, .-other_plain

	.type	attach, @function
attach:	stp	x19, x30, [sp, #-16]!
	mov	x19, x1
#a|	bl	make
#bpvstAdfrcghjkmnoqSBD|	bl	begin		// make, part of its caller here alone
	mov	x0, x19
#j|	add	x0, x0, #16
	bl	grab
	ldp	x19, x30, [sp], #16
	ret
	.size	attach, .-attach

	.type	make, @function
make:	stp	x29, x30, [sp, #-16]!
	bl	begin
	ldp	x29, x30, [sp], #16
	ret
	.size	make, .-make

	.type	begin, @function
begin:	stp	x19, x30, [sp, #-16]!
	mov	x19, x0
#a|	bl	grab
#bpvstAdfrcghjkmnoqSBD|	ldr	w1, [x0, #28]		// grab, part of its caller
#bpvstAdfrcghjkmnoqSBD|	add	w1, w1, #1
#bpvstAdfrcghjkmnoqSBD|	str	w1, [x0, #28]
	mov	x0, x19
	bl	secure
	ldp	x19, x30, [sp], #16
	ret
	.size	begin, .-begin

	.type	grab, @function
grab:	ldr	w1, [x0, #28]
	add	w1, w1, #1
	str	w1, [x0, #28]
	ret
	.size	grab, .-grab

	.type	secure, @function
secure:	mov	w1, #9
	str	w1, [x0, #20]
	ret
	.size	secure, .-secure

	.type	aims, @function
aims:	adr	x0, aim
	adr	x1, aimed			// in b its last byte and the three before it are a call's
	stp	xzr, x1, [x0, #32]
	adr	x1, .Lempty			// an empty string, which is the end of another in b
	adr	x2, .Lend			// and one that is printed, but for its first byte
	stp	x1, x2, [x0, #48]
	ret
	.size	aims, .-aims

	.type	tick, @function
tick:	adr	x0, __per_cpu_offset
	ldr	x0, [x0]
#abpvstAdfrghjkmnoqSBD|	adr	x1, ticks
#c|	adr	x1, other_ticks
	add	x0, x0, x1
	ldr	x1, [x0]
	add	x1, x1, #1
	str	x1, [x0]
	ret
	.size	tick, .-tick

	.type	leave, @function
leave:	stp	x19, x30, [sp, #-16]!
#a|	mov	x19, #1
#bpvstAdfrcghjkmnoqSBD|	mov	x19, x0
	mov	x2, #7
#g|	mov	x2, #8
	str	x2, [x0, #8]
	bl	cpu_switch_to
	ldp	x19, x30, [sp], #16
	ret
	.size	leave, .-leave

	.type	cpu_switch_to, @function
cpu_switch_to:				// four registers of the one who asks, kept in the task that x0 is; there is no other to go on with
	stp	x19, x20, [x0, #32]
	stp	x29, x30, [x0, #48]
	ret
	.size	cpu_switch_to, .-cpu_switch_to

	.type	grow, @function
grow:					// who asked for it
#a|	str	x30, [x0, #24]
#bpvstAdfrcghjkmnoqSBD|	stp	x29, x30, [sp, #-16]!
#bpvstAdfrcghjkmnoqSBD|	bl	take
#bpvstAdfrcghjkmnoqSBD|	ldp	x29, x30, [sp], #16
	ret
	.size	grow, .-grow

	.type	take, @function
take:
#h|	adr	x30, .Lrare
	str	x30, [x0, #24]
#h|	adr	x30, grow + 8
	ret
	.size	take, .-take

	.type	stir, @function
stir:	adr	x0, noise
	mov	x1, #99
	str	x1, [x0]
	ret
	.size	stir, .-stir

	.type	draw, @function
draw:	adr	x0, noise
	ldr	x0, [x0]
	ret
	.size	draw, .-draw

	.type	work, @function
work:	stp	x19, x30, [sp, #-16]!
#a|	bl	step
#bpvstAdfrcghjkmnoqSBD|	adr	x0, count		// step, part of its caller
#bpvstAdfrcghjkmnoqSBD|	ldr	x1, [x0]
#bpvstAdfrcghjkmnoqSBD|	add	x1, x1, #1
#bpvstAdfrcghjkmnoqSBD|	str	x1, [x0]
	adr	x0, table
	mov	w1, #5
	bl	scale
	adr	x19, record
	str	w0, [x19, #64]		// stored, and nothing looks at it
	mov	x0, x19
	mov	w1, #3
	bl	fill
	adr	x0, count
	ldr	x0, [x0]
#abvstAdfrcghjkmnoqSBD|	cbz	x0, 1f
#p|	cbnz	x0, 1f
	bl	rare
.Lrare:
1:	ldp	x19, x30, [sp], #16
	ret
	.size	work, .-work

	.type	step, @function
step:	adr	x0, count
	ldr	x1, [x0]
	add	x1, x1, #1
	str	x1, [x0]
	ret
	.size	step, .-step

	.type	rare, @function
rare:	ret
	.size	rare, .-rare

	.type	scale, @function
scale:	ldr	w2, [x0]
	mul	w0, w2, w1
#v|	add	w0, w0, #1
	ret
	.size	scale, .-scale

	.type	fill, @function
fill:	str	w1, [x0]
#s|	mov	w1, #4
	str	w1, [x0, #4]
	adr	x1, scale		// an address, which differs
	str	x1, [x0, #8]
	ret
	.size	fill, .-fill

	.type	thrice, @function
thrice:	stp	x29, x30, [sp, #-16]!
	adr	x0, record
#a|	bl	hold
#bpvstAdfrcghjkmnoqSBD|	ldr	w1, [x0, #12]		// hold, part of its caller at two of its three places
#bpvstAdfrcghjkmnoqSBD|	add	w1, w1, #1
#bpvstAdfrcghjkmnoqSBD|	str	w1, [x0, #12]
	adr	x0, record+16
#a|	bl	hold
#bpvstAdfrcghjkmnoqSBD|	ldr	w1, [x0, #12]
#bpvstAdfrcghjkmnoqSBD|	add	w1, w1, #1
#bpvstAdfrcghjkmnoqSBD|	str	w1, [x0, #12]
#abpvsAdfrcghjkmnoqSBD|	adr	x0, record+32
#t|	adr	x0, record+48
	bl	hold
	ldp	x29, x30, [sp], #16
	ret
	.size	thrice, .-thrice

	.type	hold, @function
hold:	ldr	w1, [x0, #12]
	add	w1, w1, #1
	str	w1, [x0, #12]
	ret
	.size	hold, .-hold

	.type	mixed, @function
mixed:	str	wzr, [x0, #16]
#r|	add	w2, w1, w1
	ret
	.size	mixed, .-mixed

	.type	arrange, @function
arrange:				// the entries (x0, x1 of them, x2 bytes each) put in order by the address of their thing: each in turn is taken out and
	stp	x19, x30, [sp, #-48]!	// carried back, past those that belong behind it, which move up by one
	stp	x20, x21, [sp, #16]
	str	x22, [sp, #32]
	mov	x19, x0
	add	x21, x0, x1, lsl #4
#A|	mov	x21, x0
	add	x20, x0, #16
1:	cmp	x20, x21
	b.hs	4f
	ldpsw	x9, x10, [x20]		// what it leads to, not how far: that is from where it stands
	ldr	x11, [x20, #8]
	add	x9, x9, x20
	add	x10, x10, x20
	add	x11, x11, x20
	mov	x22, x20
2:	cmp	x22, x19
	b.eq	3f
	mov	x0, x22
	add	x1, x11, #8
	bl	later
	cbz	w0, 3f
	mov	x0, x22
	bl	lift
	mov	x22, x0
	b	2b
3:	sub	x9, x9, x22
	sub	x10, x10, x22
	sub	x11, x11, x22
	stp	w9, w10, [x22]
	str	x11, [x22, #8]
	add	x20, x20, #16
	b	1b
4:	ldr	x22, [sp, #32]
	ldp	x20, x21, [sp, #16]
	ldp	x19, x30, [sp], #48
	ret
	.size	arrange, .-arrange

	.type	later, @function
later:	ldr	x2, [x0, #-8]!		// whether the thing of the entry before the gap at x0 lies behind the one at x1
	add	x2, x2, x0
#B|	adr	x3, third
#B|	cmp	x2, x3
#B|	b.eq	1f
	cmp	x1, x2
	cset	w0, lo
	ret
#B|1:	mov	w0, #0
#B|	ret
	.size	later, .-later

	.type	lift, @function
lift:	ldr	x4, [x0, #-8]		// the entry before the gap moved up into it, so 16 bytes less far from all it leads to; x0 the gap then
	sub	x4, x4, #16
	str	x4, [x0, #8]
	ldp	w2, w3, [x0, #-16]
	sub	w2, w2, #16
	sub	w3, w3, #16
	stp	w2, w3, [x0], #-16
	ret
	.size	lift, .-lift

	.type	fit, @function
fit:					// a number of 32 bits into the two instructions at each place of the table, from the last place to the first
	movz	w6, #0x1033, lsl #16
#abpvstAfrcghjkmnoqSBD|	movk	w6, #0xc4d6
#d|	movk	w6, #0xc4d9
	lsr	w7, w6, #16
	adr	x4, __start_runtime_ptr_number
	adr	x5, __stop_runtime_ptr_number
1:	ldrsw	x9, [x5, #-4]!
	add	x9, x9, x5
	ldp	w10, w11, [x9]
	bfi	w10, w7, #5, #16		// the upper half stands in the first
	bfi	w11, w6, #5, #16
	stp	w10, w11, [x9]
#f|	sub	x5, x5, #4
	cmp	x5, x4
	b.hi	1b
	dsb	ish
	ic	iallu
	dsb	ish
	isb
	ret
	.size	fit, .-fit

	.type	bearer, @function
bearer:					// the number, as its caller's w0; before fit another stands here than in the other place
.Lborne:	movz	w0, #0x0bad, lsl #16
	movk	w0, #0x0001
	ret
	.size	bearer, .-bearer

	.type	other, @function
other:	mov	w2, w0			// how far the number that w0 is lies from the one that stands here: 0 when both places are filled
.Lsecond:	movz	w1, #0x0bad, lsl #16
	movk	w1, #0x0002
	sub	w0, w2, w1
	ret
	.size	other, .-other

	.balign	256
#a|	.fill	12, 4, 0xd503201f
#bpvstAdfrcghjkmnoqSBD|	.fill	37, 4, 0xd503201f
	.type	aimed, @function
aimed:	ret
	.size	aimed, .-aimed
_etext:

	.section percpu, "aw"
	.balign	8
	.globl	__per_cpu_start, __per_cpu_end, ticks, other_ticks
	.type	ticks, @object
	.size	ticks, 8
	.type	other_ticks, @object
	.size	other_ticks, 8
__per_cpu_start:
#a|ticks:	.quad	0
other_ticks:	.quad	0
#bpvstAdfrcghjkmnoqSBD|ticks:	.quad	0
__per_cpu_end:

	.section strings, "a"
#a|.Lempty:	.byte	0
#a|	.ascii	"iNoN"
#a|.Lend:	.asciz	"\r\n"
#a|	.fill	16, 1, 0
#bpvstAdfrcghjkmnoqSBD|	.ascii	"found"
#bpvstAdfrcghjkmnoqSBD|.Lempty:	.asciz	""
#bpvstAdfrcghjkmnoqSBD|	.ascii	"what follows is another"
#bpvstAdfrcghjmnoqSBD|.Lend:	.asciz	"\r\n"
#k|.Lend:	.asciz	"\n\r"
#bpvstAdfrcghjkmnoqSBD|	.asciz	"scheduling"

	.section places, "a"
	.balign	4
	.globl	__start_runtime_ptr_number, __stop_runtime_ptr_number
__start_runtime_ptr_number:
#a|	.word	.Lborne-.
	.word	.Lsecond-.
#bpvstAdfrcghjkmnoqSBD|	.word	.Lborne-.
__stop_runtime_ptr_number:

	.data
	.balign	16
	.globl	__start___jump_table, __stop___jump_table
	.macro	entry thing
	.word	rare-.
	.word	step-.
	.quad	\thing-.
	.endm
__start___jump_table:
#a|	entry	second
#a|	entry	fourth
#a|	entry	first
#a|	entry	third
#bpvstAdfrcghjkmnoqSBD|	entry	first
#bpvstAdfrcghjkmnoqSB|	entry	third
#D|	entry	first
#bpvstAdfrcghjkmnoqSBD|	entry	second
#bpvstAdfrcghjkmnoqSBD|	entry	fourth
__stop___jump_table:
	.globl	first, second, third, fourth, count, table, record, __per_cpu_offset, noise, task, aim, name, longer, order
	.type	name, @object
	.size	name, 8
	.type	longer, @object
	.size	longer, 12
	.type	order, @object
	.size	order, 9
	.type	aim, @object
	.size	aim, 128
	.type	__per_cpu_offset, @object
	.size	__per_cpu_offset, 8
	.type	noise, @object
	.size	noise, 8
	.type	task, @object
	.size	task, 128
	.type	first, @object
	.size	first, 8
	.type	second, @object
	.size	second, 8
	.type	third, @object
	.size	third, 8
	.type	fourth, @object
	.size	fourth, 8
	.type	count, @object
	.size	count, 8
	.type	table, @object
	.size	table, 8
	.type	record, @object
	.size	record, 128
first:	.quad	0
second:	.quad	0
third:	.quad	0
fourth:	.quad	0
count:	.quad	0
#abpvstAdfrcghjknoqSBD|chosen:	.quad	plain
#m|chosen:	.quad	other_plain
table:	.quad	7
tree:	.quad	0
record:	.fill	16, 8, 0
__per_cpu_offset:	.quad	0
#a|noise:	.quad	5
#bpvstAdfrcghjkmnoqSBD|noise:	.quad	6
task:	.fill	16, 8, 0
aim:	.fill	16, 8, 0
name:	.asciz	"measure"
longer:	.asciz	"measurement"
order:	.asciz	"measured"
	.balign	16384
	.fill	2048, 8, 0
stack:
