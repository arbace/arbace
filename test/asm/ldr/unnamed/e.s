# a file whose symbols begin with no file name, groups whose sections have the names of the script's, sections it doesn't name
.section .debug_macro,"G",@progbits,s1,comdat
.byte 1
.section .debug_rnglists,"",@progbits
.byte 2
.section .debug_macro,"",@progbits
.byte 3
.section .comment,"MS",@progbits,1
.asciz "x"
.section .text,"axG",@progbits,s3,comdat
nop
.section .data,"awG",@progbits,s4,comdat
.byte 1
.section .debug_info,"G",@progbits,s4,comdat
.byte 1
.section own,"G",@progbits,s2,comdat
.byte 4
.section .debug_zzz,"",@progbits
.byte 4
.data
mine: .byte 3
.section own2,"",@progbits
.byte 4
.text
nop
.section .debug_macro,"G",@progbits,s5,comdat
.byte 7
# (global, as the objects these records were made of had them)
.globl s1
.globl s3
.globl s4
.globl s2
.globl s5
