# the second file: more of the same names, new ones, code after code with a gap
.file "b.c"
.data
.globl bdat
bdat: .long 3
.text
nop
.globl bf
bf: call af
 leaq .Ls(%rip),%rax
 leaq .text(%rip),%rax
loc: jmp und
.section .rodata.str1.1,"aMS",@progbits,1
.Ls: .string "lo"
.string "hello"
.section foo,"a"
.balign 8
.quad 1
.section foo2,"a"
.quad 1
.section wdat2,"aw"
.byte 1
.section .bss2,"aw",@nobits
.zero 9
.section .comment,"MS",@progbits,1
.string "gcc"
.section extra,"",@progbits
.quad bf
.weak wk
wk: .long 2
.section .note.GNU-stack,"",@progbits
