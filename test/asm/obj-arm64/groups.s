// groups' signatures: a name nothing defines or uses is the object's own symbol in the group's section, with what a directive said of it; one a
// relocation names is another object's. Arbace's own, EPL-1.0.
	.section .rodata.sized, "aG", @progbits, only_a_name, comdat
	.quad 4
	.section .rodata.again, "aG", @progbits, only_a_name, comdat
	.byte 5
	.section .rodata.used, "aG", @progbits, asked_for, comdat
	.quad asked_for
	.section .rodata.own, "aG", @progbits, table, comdat
	.globl table
	.type table, @object
table:	.quad table
	.size table, 8
	.globl shown
	.section .rodata.shown, "aG", @progbits, shown, comdat
	.byte 1
	.section .rodata.maybe, "aG", @progbits, maybe, comdat
	.byte 1
	.section .rodata.plain, "aG", @progbits, no_comdat
	.byte 1
	.section .rodata.kept, "aG", @progbits, kept, comdat
	.byte 1
	.weak maybe
	.hidden kept
	.data
last:	.quad last
