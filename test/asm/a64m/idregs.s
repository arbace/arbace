# The registers that say what the processor is (doc/asm/KERNEL-EMU-SURVEY.md §8), as the table of this machine gives them.
# with: lib/virt.s
# section-start: .text=0x40200000
# stdout: "midr_el1 00000000410fd034\n"
# stdout: "mpidr_el1 0000000080000000\n"
# stdout: "revidr_el1 0000000000000100\n"
# stdout: "id_aa64pfr0_el1 0000000000000011\n"
# stdout: "id_aa64pfr1_el1 0000000000000000\n"
# stdout: "id_aa64zfr0_el1 0000000000000000\n"
# stdout: "id_aa64dfr0_el1 0000000010305006\n"
# stdout: "id_aa64dfr1_el1 0000000000000000\n"
# stdout: "id_aa64afr0_el1 0000000000000000\n"
# stdout: "id_aa64afr1_el1 0000000000000000\n"
# stdout: "id_aa64isar0_el1 0000000000011120\n"
# stdout: "id_aa64isar1_el1 0000000000000000\n"
# stdout: "id_aa64isar2_el1 0000000000000000\n"
# stdout: "id_aa64mmfr0_el1 000000000f001022\n"
# stdout: "id_aa64mmfr1_el1 0000000000000000\n"
# stdout: "id_aa64mmfr2_el1 0000000000000000\n"
# stdout: "clidr_el1 000000000a200023\n"
# stdout: "ctr_el0 0000000084448004\n"
# stdout: "dczid_el0 0000000000000004\n"
# stdout: "cntfrq_el0 0000000003b9aca0\n"
# stdout: "end\n"
	.globl	_start
	.text
_start:	bl	v_init
	adr	x0, n0
	bl	say
	mrs	x0, midr_el1
	bl	hex
	bl	nl
	adr	x0, n1
	bl	say
	mrs	x0, mpidr_el1
	bl	hex
	bl	nl
	adr	x0, n2
	bl	say
	mrs	x0, revidr_el1
	bl	hex
	bl	nl
	adr	x0, n3
	bl	say
	mrs	x0, id_aa64pfr0_el1
	bl	hex
	bl	nl
	adr	x0, n4
	bl	say
	mrs	x0, id_aa64pfr1_el1
	bl	hex
	bl	nl
	adr	x0, n5
	bl	say
	mrs	x0, id_aa64zfr0_el1
	bl	hex
	bl	nl
	adr	x0, n6
	bl	say
	mrs	x0, id_aa64dfr0_el1
	bl	hex
	bl	nl
	adr	x0, n7
	bl	say
	mrs	x0, id_aa64dfr1_el1
	bl	hex
	bl	nl
	adr	x0, n8
	bl	say
	mrs	x0, id_aa64afr0_el1
	bl	hex
	bl	nl
	adr	x0, n9
	bl	say
	mrs	x0, id_aa64afr1_el1
	bl	hex
	bl	nl
	adr	x0, n10
	bl	say
	mrs	x0, id_aa64isar0_el1
	bl	hex
	bl	nl
	adr	x0, n11
	bl	say
	mrs	x0, id_aa64isar1_el1
	bl	hex
	bl	nl
	adr	x0, n12
	bl	say
	mrs	x0, id_aa64isar2_el1
	bl	hex
	bl	nl
	adr	x0, n13
	bl	say
	mrs	x0, id_aa64mmfr0_el1
	bl	hex
	bl	nl
	adr	x0, n14
	bl	say
	mrs	x0, id_aa64mmfr1_el1
	bl	hex
	bl	nl
	adr	x0, n15
	bl	say
	mrs	x0, id_aa64mmfr2_el1
	bl	hex
	bl	nl
	adr	x0, n16
	bl	say
	mrs	x0, clidr_el1
	bl	hex
	bl	nl
	adr	x0, n17
	bl	say
	mrs	x0, ctr_el0
	bl	hex
	bl	nl
	adr	x0, n18
	bl	say
	mrs	x0, dczid_el0
	bl	hex
	bl	nl
	adr	x0, n19
	bl	say
	mrs	x0, cntfrq_el0
	bl	hex
	bl	nl
	b	finish
n0:	.asciz	"midr_el1"
n1:	.asciz	"mpidr_el1"
n2:	.asciz	"revidr_el1"
n3:	.asciz	"id_aa64pfr0_el1"
n4:	.asciz	"id_aa64pfr1_el1"
n5:	.asciz	"id_aa64zfr0_el1"
n6:	.asciz	"id_aa64dfr0_el1"
n7:	.asciz	"id_aa64dfr1_el1"
n8:	.asciz	"id_aa64afr0_el1"
n9:	.asciz	"id_aa64afr1_el1"
n10:	.asciz	"id_aa64isar0_el1"
n11:	.asciz	"id_aa64isar1_el1"
n12:	.asciz	"id_aa64isar2_el1"
n13:	.asciz	"id_aa64mmfr0_el1"
n14:	.asciz	"id_aa64mmfr1_el1"
n15:	.asciz	"id_aa64mmfr2_el1"
n16:	.asciz	"clidr_el1"
n17:	.asciz	"ctr_el0"
n18:	.asciz	"dczid_el0"
n19:	.asciz	"cntfrq_el0"
