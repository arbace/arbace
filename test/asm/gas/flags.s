# (khost-1226) a section whose name has flags of its own keeps them beside those written; .fill's value has four bytes
.section .data..own,"a",@progbits
	.quad 1
.section .text.own,"a"
	.byte 1
.section .bss..own,"a",@nobits
	.zero 4
.section .data..own
	.fill 1,8,-1
	.fill 1,6,0x1122334455667788
	.fill 2,3,0x11223344
.section .rodata.own,"aw",@progbits
	.byte 2
