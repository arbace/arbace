/* The caller of hosted-leaves.c, our own writing; its setjmp and longjmp are musl 1.2.6's (src/setjmp/ISA; LICENSE.md), by their instructions. */
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
int parted(int, int, int); long back(long, long, long);
long jump[25];
int waits(int pid) { int st; waitpid(pid, &st, 0); return WEXITSTATUS(st); }
#ifdef __aarch64__
__asm__(".text\n.globl mark, back_to\n"
        "mark:\n stp x19, x20, [x0]\n stp x21, x22, [x0, #16]\n stp x23, x24, [x0, #32]\n stp x25, x26, [x0, #48]\n stp x27, x28, [x0, #64]\n stp x29, x30, [x0, #80]\n"
        " mov x2, sp\n str x2, [x0, #96]\n mov w0, #0\n ret\n"
        "back_to:\n ldp x19, x20, [x0]\n ldp x21, x22, [x0, #16]\n ldp x23, x24, [x0, #32]\n ldp x25, x26, [x0, #48]\n ldp x27, x28, [x0, #64]\n ldp x29, x30, [x0, #80]\n"
        " ldr x2, [x0, #96]\n mov sp, x2\n mov w0, w1\n ret\n");
#else
__asm__(".text\n.globl mark, back_to\n"
        "mark:\n movq %rbx, (%rdi)\n movq %rbp, 8(%rdi)\n movq %r12, 16(%rdi)\n movq %r13, 24(%rdi)\n movq %r14, 32(%rdi)\n movq %r15, 40(%rdi)\n"
        " leaq 8(%rsp), %rdx\n movq %rdx, 48(%rdi)\n movq (%rsp), %rdx\n movq %rdx, 56(%rdi)\n xorl %eax, %eax\n ret\n"
        "back_to:\n movl %esi, %eax\n movq (%rdi), %rbx\n movq 8(%rdi), %rbp\n movq 16(%rdi), %r12\n movq 24(%rdi), %r13\n movq 32(%rdi), %r14\n movq 40(%rdi), %r15\n"
        " movq 48(%rdi), %rsp\n jmpq *56(%rdi)\n");
#endif
int main(void) { printf("%d %d\n", parted(1, 2, 3), parted(9, 8, 7)); printf("%ld %ld\n", back(1, 2, 3), back(9, 8, 7)); printf("%d\n", jump[8] != 0); return 0; }
