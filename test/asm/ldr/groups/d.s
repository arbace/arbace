# the second file: the shared groups go, a gap in code, sections of one name with other flags, entries of another size
.file "d.c"
.text
.globl _other
_other: nop
.section o1,"",@progbits
.byte 1
.section .debug_info,"",@progbits
.long .debug_macro
.long .Lm
.section .debug_macro,"",@progbits
.byte 2
.long .Lm
.section .debug_macro,"G",@progbits,sig.one,comdat
.Lm: .byte 3
.long sig.one
.section .debug_macro,"G",@progbits,sig.three,comdat
.byte 5
.section .text.g,"axG",@progbits,gfun,comdat
.weak gfun
gfun: ret
.section .rodata.g,"aG",@progbits,gfun,comdat
.quad gfun
.section o2,"",@progbits
.byte 1
.text
call gfun
.section dupd,"a"
.byte 1
.section dat0,"aw"
.byte 1
.section bzd,"aw",@nobits
.zero 3
.section bzp,"aw"
.byte 1
.section rosd,"aMS",@progbits,1
.asciz "x"
.section .init,"ax"
nop
.section .init_array,"aw",@init_array
.quad _other
.section .text.hot,"ax"
.byte 0xc3
.section dup,"aw"
.byte 9
.section bzx,"aw"
.byte 9
.section rosx,"aMS",@progbits,2
.short 1,0
.text
.balign 16
nop
.section dat0
.balign 32
.byte 7
# (global, as the objects these records were made of had them)
.globl sig.three
