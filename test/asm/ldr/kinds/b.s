.file "b.c"
.data
.quad wa, fa, .bss+4, lb
.weak wd
wd: .byte 1
.bss
.balign 16
.zero 7
lb: .zero 1
.section es1,"aM",@progbits,8
.quad 1
.section late,"a"
.balign 32
.byte 2
