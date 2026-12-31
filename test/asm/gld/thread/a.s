# Our own, for gld-check: thread-local objects, reached by local-exec and by initial-exec in each of its instructions.
	.text
	.globl _start
_start:
	movq %fs:0, %rax
	leaq i@tpoff(%rax), %rcx
	movl %fs:z@tpoff, %edx
	movq loc@gottpoff(%rip), %rax
	movq e@gottpoff(%rip), %r12
	addq e@gottpoff(%rip), %rax
	addq e@gottpoff(%rip), %r12
	addq e@gottpoff(%rip), %rsp
	addq e+8@gottpoff(%rip), %r9
	movabsq $e@tpoff, %rax
	ret
	.section .tdata,"awT",@progbits
	.globl i
	.type i,@object
i:	.long 5
	.size i,4
	.balign 64
loc:	.quad 7
	.quad _start
	.section .tbss,"awT",@nobits
	.globl z
	.type z,@object
z:	.zero 20
	.size z,20
	.data
	.quad 9
	.section .debug_info,"",@progbits
	.quad loc@dtpoff
	.long z@dtpoff
