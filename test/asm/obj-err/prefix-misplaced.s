# dropped-words-2-1224: a prefix on an instruction that takes none, refused in gas's words (main's gas answers, 2026-12-24); the
# lockable and the string instructions, and a prefix of its own statement, taken. The expected diagnostics, prefix-misplaced.err,
# are gas's messages at llvm-mc's place, derived by hand, not recorded.
	.text
	lock addl %eax, (%rdi)
	lock xaddq %rax, (%rdi)
	lock cmpxchg8b (%rdi)
	rep movsb
	repne cmpsb
	rep ret
	notrack jmp *(%rax)
	rep; nop
	lock
	incl (%rdi)
	lock movl %edi, %ebx
	lock addl %edi, %ebx
	lock addl (%rdi), %eax
	rep addl %eax, %ebx
	repne addl %eax, %ebx
	notrack call foo
