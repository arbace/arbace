# Jumps through a table of label addresses in the section the kernel gives a C unit's own (.data.rel.ro.c_jump_table; `goto *`, label-address-1230): with 40 bytes on the stack three such
# jumps go to labels here, and none leaves the function. gcc 15.2.0's text (-O2 -fno-gcse -mcmodel=kernel) of our own C, which stands first. Arbace's own.
# objtool: --orc --hacks=noinstr --uaccess
#   /* a tide table's reader: a string of letters, each a step of its own, by a table of labels in the section the kernel gives such a one */
#   long tide(const unsigned char *step, long level, long (*ask)(long))
#   {
#   	static const void *const way[8] __attribute__((section(".data.rel.ro.c_jump_table"))) = { [0 ... 7] = &&lost, [1] = &&flood, [2] = &&ebb, [3] = &&slack };
#   	long sum = 0;
#   #define NEXT goto *way[*step++ & 7]
#   	NEXT;
#   flood:	level += ask(sum); NEXT;
#   ebb:	level -= 3; sum += level; NEXT;
#   slack:	return level ^ sum;
#   lost:	return -1;
#   }
# The second function (lm-goto-1231) names a string between the table's row and the jump: the table is the one before it. gcc's text too, of
#   /* a letter's way through a sorting office: each hall writes its name on the letter, then sends it on by the table */
#   long sorting(const unsigned char *mark, const char **said, long weight, long (*weigh)(long))
#   {
#   	static const void *const hall[4] __attribute__((section(".data.rel.ro.c_jump_table"))) = { &&lost, &&north, &&south, &&door };
#   #define ON(name) do { const void *to = hall[*mark++ & 3]; asm volatile("" : "+r"(to)); *said++ = name; asm volatile("" : : : "memory"); goto *to; } while (0)
#   	ON("begun");
#   north:	weight += weigh(weight); ON("north");
#   south:	weight -= 3; ON("south");
#   door:	return weight;
#   lost:	return -1;
#   }
	.text
	.p2align 4
	.globl	tide
	.type	tide, @function
tide:
	subq	$40, %rsp
	movzbl	(%rdi), %eax
	movq	%rsi, %rcx
	movq	%rdx, %r8
	xorl	%esi, %esi
	leaq	2(%rdi), %rdx
	andl	$7, %eax
	movq	way.0(,%rax,8), %rax
	jmp	*%rax
	.p2align 4,,10
	.p2align 3
.L8:
	movq	$-1, %rax
	addq	$40, %rsp
	ret
	.p2align 4,,10
	.p2align 3
.L6:
	movq	%rsi, %rax
	addq	$40, %rsp
	xorq	%rcx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L4:
	movzbl	-1(%rdx), %eax
	subq	$3, %rcx
	addq	$1, %rdx
	addq	%rcx, %rsi
	andl	$7, %eax
	movq	way.0(,%rax,8), %rax
	jmp	*%rax
	.p2align 4,,10
	.p2align 3
.L3:
	movq	%rcx, 24(%rsp)
	movq	%rsi, %rdi
	movq	%rdx, 16(%rsp)
	movq	%rsi, 8(%rsp)
	movq	%r8, (%rsp)
	call	*%r8
	movq	16(%rsp), %rdx
	movq	24(%rsp), %rcx
	movq	8(%rsp), %rsi
	movq	(%rsp), %r8
	addq	%rax, %rcx
	movzbl	-1(%rdx), %eax
	addq	$1, %rdx
	andl	$7, %eax
	movq	way.0(,%rax,8), %rax
	jmp	*%rax
	.size	tide, .-tide
	.section	.data.rel.ro.c_jump_table,"a"
	.align 32
	.type	way.0, @object
	.size	way.0, 64
way.0:
	.quad	.L8
	.quad	.L3
	.quad	.L4
	.quad	.L6
	.quad	.L8
	.quad	.L8
	.quad	.L8
	.quad	.L8
	.section	.rodata.str1.1,"aMS",@progbits,1
.LK0:
	.string	"begun"
.LK1:
	.string	"north"
.LK2:
	.string	"south"
	.text
	.p2align 4
	.globl	sorting
	.type	sorting, @function
sorting:
	movq	%rdi, %r8
	subq	$40, %rsp
	movq	%rdx, %rdi
	movzbl	(%r8), %eax
	andl	$3, %eax
	movq	hall.0(,%rax,8), %rdx
	movq	$.LK0, (%rsi)
	addq	$2, %r8
	addq	$16, %rsi
	jmp	*%rdx
	.p2align 4,,10
	.p2align 3
.LH8:
	movq	$-1, %rax
	addq	$40, %rsp
	ret
	.p2align 4,,10
	.p2align 3
.LH6:
	movq	%rdi, %rax
	addq	$40, %rsp
	ret
	.p2align 4,,10
	.p2align 3
.LH4:
	movzbl	-1(%r8), %eax
	subq	$3, %rdi
	andl	$3, %eax
	movq	hall.0(,%rax,8), %rdx
	movq	$.LK2, -8(%rsi)
	addq	$1, %r8
	addq	$8, %rsi
	jmp	*%rdx
	.p2align 4,,10
	.p2align 3
.LH3:
	movq	%r8, 16(%rsp)
	movq	%rdi, 8(%rsp)
	movq	%rsi, 24(%rsp)
	movq	%rcx, (%rsp)
	call	*%rcx
	movq	8(%rsp), %rdi
	movq	16(%rsp), %r8
	addq	%rax, %rdi
	movzbl	-1(%r8), %eax
	andl	$3, %eax
	movq	hall.0(,%rax,8), %rdx
	movq	24(%rsp), %rsi
	movq	$.LK1, -8(%rsi)
	movq	(%rsp), %rcx
	addq	$1, %r8
	addq	$8, %rsi
	jmp	*%rdx
	.size	sorting, .-sorting
	.section	.data.rel.ro.c_jump_table,"a"
	.align 32
	.type	hall.0, @object
	.size	hall.0, 32
hall.0:
	.quad	.LH8
	.quad	.LH3
	.quad	.LH4
	.quad	.LH6
	.section	.note.GNU-stack,"",@progbits
