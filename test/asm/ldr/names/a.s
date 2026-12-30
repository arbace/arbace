# two files: what stands where, local names of the same spelling, a table pointing into strings and sections, notes
.file "a.c"
.text
.globl af
af: call bf
 leaq .Lstr(%rip),%rax
 leaq loc(%rip),%rax
 movl $loc,%eax
.Lx: call *.Ltab(%rip)
 leaq strn(%rip),%rbx
.section .rodata
.Ltab: .quad af, .text+4, loc, .Lstr+2
.section .rodata.str1.1,"aMS",@progbits,1
.Lstr: .string "hello"
strn: .string "world"
.string "lo"
.data
loc: .long 1
.weak wk
wk: .long 2
.bss
.zero 5
.section foo,"a"
.long 1
.section .fini_x,"ax"
nop
.section .comment,"MS",@progbits,1
.string "gcc"
.section extra,"",@progbits
.quad af
.section wdat,"aw"
.byte 1
.section .note.GNU-stack,"",@progbits
