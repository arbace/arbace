.file "c.c"
.text
.byte 0x90
fc: .cfi_startproc
 nop
 .cfi_def_cfa_offset 16
 nop
 .cfi_endproc
