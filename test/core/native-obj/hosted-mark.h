/* Our own writing: the place to come back to that the callers of hosted-again.c and hosted-leaves.c have, in a buffer of 25 words (200 bytes).
 * mark (mark2 is its other name) answers 0 and keeps what a function must leave as it found it, the stack pointer and the way back; back_to(buffer, n)
 * makes that call of mark return once more, with n. The buffer is a small stack that is filled from its end:
 *   x86-64   the stack pointer after the return, the return address, r15 to r12, rbp, rbx: words 24 down to 17. rsp itself walks through the buffer
 *            meanwhile, so no handler of a signal may run then: neither program sets one.
 *   arm64    sp and x30, x29 down to x19: words 24 down to 12; and at the buffer's beginning, words 0 to 7, d8 to d15: a function keeps
 *            the lower 64 bits of v8 to v15 too.
 * Words 8 to 11 are free on both machines: hosted-leaves.c writes word 8 between the two. */
#ifdef __aarch64__
__asm__(".text\n.globl mark, mark2, back_to\n"
        "mark:\nmark2:\n add x9, x0, #200\n mov x10, sp\n stp x30, x10, [x9, #-16]!\n stp x28, x29, [x9, #-16]!\n stp x26, x27, [x9, #-16]!\n"
        " stp x24, x25, [x9, #-16]!\n stp x22, x23, [x9, #-16]!\n stp x20, x21, [x9, #-16]!\n str x19, [x9, #-8]!\n stp d14, d15, [x0, #48]\n"
        " stp d12, d13, [x0, #32]\n stp d10, d11, [x0, #16]\n stp d8, d9, [x0]\n mov w0, wzr\n ret\n"
        "back_to:\n ldp d8, d9, [x0]\n ldp d10, d11, [x0, #16]\n ldp d12, d13, [x0, #32]\n ldp d14, d15, [x0, #48]\n add x9, x0, #96\n"
        " ldr x19, [x9], #8\n ldp x20, x21, [x9], #16\n ldp x22, x23, [x9], #16\n ldp x24, x25, [x9], #16\n ldp x26, x27, [x9], #16\n"
        " ldp x28, x29, [x9], #16\n ldp x30, x10, [x9]\n mov sp, x10\n mov w0, w1\n ret\n");
#else
__asm__(".text\n.globl mark, mark2, back_to\n"
        "mark:\nmark2:\n popq %rcx\n movq %rsp, %rax\n leaq 200(%rdi), %rsp\n pushq %rax\n pushq %rcx\n pushq %r15\n pushq %r14\n pushq %r13\n"
        " pushq %r12\n pushq %rbp\n pushq %rbx\n movq %rax, %rsp\n xorl %eax, %eax\n jmpq *%rcx\n"
        "back_to:\n movl %esi, %eax\n leaq 136(%rdi), %rsp\n popq %rbx\n popq %rbp\n popq %r12\n popq %r13\n popq %r14\n popq %r15\n popq %rcx\n"
        " popq %rsp\n jmpq *%rcx\n");
#endif
