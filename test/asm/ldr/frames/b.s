.file "b.c"
.section .eh_frame,"a",@progbits
.balign 4
.Lc: .long 20, 0
.byte 1
.asciz "zR"
.byte 1, 0x78, 16, 1, 0x1b, 12, 7, 8, 0x90, 1, 0, 0
.Lf: .long 16, .Lf+4-.Lc
.long .text-., 1
.byte 0, 0, 0, 0
