// a macro's arguments as LLVM parts them: a comma ends one, in [ ] and { } too, not in ( ); a blank does outside ( ), but beside an operator (`5 -2` is
// one), a dot that stands alone counted with them. Arbace's own, EPL-1.0.
	.macro show one, two, three, four
	.ascii "<\one|\two|\three|\four>"
	.endm
	.data
	show [sp, 24], up
	show {red, green} blue
	show (red, green) blue
	show (red green)blue 2
	show [red blue] 2
	show 5 -2
	show 5 - 2 3
	show -1 up
	show up -1, up +down ~left
	show up %down
	show up :down
	show up . down
	show up .down
	show up. down
	show !up !down
	show up == down, up && down
	show "a b"c "d, e"
	show (one "two, three" four) five
	show '(' ',' ' '
	show three = 7, one=-4 two = 5
	show , , 3
	.macro given one=[2, two = 5 -1
	.ascii "<\one|\two>"
	.endm
	given
	.irp each, up -1, (one, two) three [four, five]
	.ascii "<\each>"
	.endr
