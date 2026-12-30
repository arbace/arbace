// Names that other objects may see. A name of .L that .globl or .weak names, or that nothing defines, is in the table as any other. A weak or
// global name that is assigned a number is a relocation's symbol where it stands before the assignment, alone or with a written number
// beside it; in any other sum, and in an instruction's immediate, it is its number. Arbace's own, EPL-1.0.
	.globl .Lunused, .Llate
	.weak .Lweak, .Lweakdef, plain
	.hidden .Lhidden, .Lasked
	.type .Ltyped, %object
	.text
.Lweakdef: nop
.Llate:	nop
	bl .Lother
	bl nine
	b local
	cbz x1, nine
	adrp x2, nine
	add x2, x2, :lo12:nine
	add x3, x3, nine
	ldr x4, =nine
	ldr x5, =nine + 1
	ldr x6, =local
	ldr w7, =nine
	.data
	.xword nine, local, second, held, alias
	.xword nine + 1, nine - local, 2 + nine - 1 - two
	.xword .Llate, .Lasked, .Lunknown - .
	.xword nine - two, nine + two, two - nine, local - nine
	.xword nine + local, nine + (local + 1), nine - (local + two), (nine + 1) + 2
	.xword -nine, ~nine, nine << 1, (nine), +nine
	.word nine - ., nine - here, 1 - nine + 2
here:	.hword nine
	.balign 8
	.xword nine + here, here + nine, nine + elsewhere
	.reloc 0, R_AARCH64_ABS32, nine
	.globl nine, two, alias
	.weak second
	.hidden held
	.globl held
	alias = two
nine = 9
two = 2
local = 7
	.set second, 5
held = 3
	.xword nine, second, nine + later, alias
	.uleb128 nine
	.size here, nine
	.globl later
later = 1
