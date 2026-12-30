# an entry's size where nothing is merged, tables of functions, relocations not in the order of their places, a symbol bound weakly and strongly, one hidden here only
.file "a.c"
.text
.globl fa
.hidden fa
fa: ret
.section es1,"aM",@progbits,8
.quad 1
.section tab,"aw",@init_array
.quad fa
.section .fini_array,"aw",@fini_array
.quad fa
.data
.reloc .+8, R_X86_64_64, wa
.reloc ., R_X86_64_64, fa+1
.quad 0, 0
.weak wa, wd
.globl abs
.set abs, 77
.section late,"a"
.balign 64
.byte 1
.section .note.GNU-stack,"",@progbits
