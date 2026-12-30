# groups: a signature both files have, one of its own, a function group with data; debugging information that points into them
.file "c.c"
.text
.globl _start
_start: nop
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
.section .debug_macro,"G",@progbits,sig.two,comdat
.byte 4
.section .text.g,"axG",@progbits,gfun,comdat
.weak gfun
gfun: ret
.section .rodata.g,"aG",@progbits,gfun,comdat
.quad gfun
.section o2,"",@progbits
.byte 1
.text
call gfun
.section dup,"a"
.byte 1
.section dat0,"aw"
.byte 1
.section bz,"aw",@nobits
.zero 3
.section bzp,"aw"
.byte 1
.section ros,"aMS",@progbits,1
.asciz "x"
.section .init,"ax"
nop
.section .init_array,"aw",@init_array
.quad _start
.section .text.hot,"ax"
.byte 0xc3
# (global, as the objects these records were made of had them)
.globl sig.two
