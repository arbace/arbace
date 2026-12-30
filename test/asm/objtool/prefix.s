# (korc-1226) the symbols for the bytes before a function, and their rows: a function gets one when a row of the table names the place 16 bytes before it, whatever
# stands there; the symbols come in the order of the table's rows
# objtool: --prefix=16 --orc
	.macro ROOM at		# a row of the table: \at begins the room before a function
	.section __patchable_function_entries,"awo",@progbits,.text
	.quad \at
	.text
	.endm
	.macro FUN name		# a function of the size of its `ret`, plus what `len` says
	.type \name,@function
\name:
	.endm
	.text
	.balign 16
	# nothing says there is room
	.skip 16,0x90
	FUN unsaid
	ret
	.size unsaid,1
	# room, of bytes that are no no-ops
	.balign 16
r1:	.skip 16,0xcc
	FUN filled
	push %rbx
	pop %rbx
	ret
	.size filled,3
	# 8 and 32 bytes before
	.balign 16
r2:	.skip 8,0x90
	FUN near8
	ret
	.size near8,1
	.balign 16
r3:	.skip 32,0x90
	FUN far32
	ret
	.size far32,1
	# several names: the last of those as long as the first
	.balign 16
r4:	.skip 16,0x90
	FUN same1
	FUN same2
	FUN same3
	ret
	.size same1,1
	.size same2,1
	.size same3,1
	# a global one, a weak one, a hidden one
	.globl global
	.weak weak
	.globl hidden
	.hidden hidden
	.balign 16
r5:	.skip 16,0x90
	FUN global
	ret
	.size global,1
	.balign 16
r6:	.skip 16,0x90
	FUN weak
	ret
	.size weak,1
	.balign 16
r7:	.skip 16,0x90
	FUN hidden
	ret
	.size hidden,1
	# the room is the end of another function, where its own frame is larger
	.balign 16
	FUN before
	push %rbx
r8:	pop %rbx
	ret
	.skip 14,0x90
	.size before,.-before
	FUN after
	sub $8,%rsp
	add $8,%rsp
	ret
	.size after,.-after
	# a function that is not judged: no rows for its room either
	.balign 16
r9:	.skip 16,0x90
	FUN unjudged
	ret
	.size unjudged,1
	.section .discard.func_stack_frame_non_standard,"aw"
	.quad unjudged
	# the same where the room is another function's end: that one's rows stay
	.text
	.balign 16
	FUN before2
	nop
r10:	nop
	ret
	.skip 14,0x90
	.size before2,.-before2
	FUN unjudged2
	ret
	.size unjudged2,1
	.section .discard.func_stack_frame_non_standard,"aw"
	.quad unjudged2
	# the table's rows, not in the order of the places
	ROOM r9
	ROOM r10
	ROOM r8
	ROOM r1
	ROOM r2
	ROOM r3
	ROOM r4
	ROOM r7
	ROOM r6
	ROOM r5
	ROOM r1
