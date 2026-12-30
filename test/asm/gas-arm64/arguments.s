// What a macro's call gives to each parameter: a comma ends an argument outside a string, in brackets too; a blank does where it stands between
// two names, and not within ( ) or [ ]; a string at an argument's start is all of it. Arbace's own, EPL-1.0.
	.macro show one, two, three, four
	.ascii "<\one|\two|\three|\four>"
	.endm
	.macro rest one, more:vararg
	.ascii "<\one:\more>"
	.endm
	.data
	show [x9, #16]!, w3
	show (red, green) blue
	show (red green) blue, 2
	show [sp x1] lr
	show {v2.8h, v3.8h}, x4
	show {v2.8h - v3.8h} x4
	show 7 -3
	show 7 - 3 5
	show 7 (3) 5
	show left : right
	show #:lo12: name , #  12
	show x7, lsl #3
	show %up %down
	show up . down
	show ',' , ' ' 'z'
	show '\n' ')', 'k'
	show "a b"c "d, e"
	show pin /* one */ /* , */ -1, /**/
	show , , 3
	show three = 7, one=(4 5)6
	show two="p, q" four=8 -1
	rest pin, 1  2 , 3 -4 , (5 , 6)  7
	rest pin -1 : 2, x : y
	.macro given one=[2 3]4 -1, two = 5
	.ascii "<\one|\two>"
	.endm
	given
	given , 9
	.irp each, p -1, (q, r) s
	.ascii "<\each>"
	.endr
	.irpc each, d -"f g"
	.ascii "<\each>"
	.endr
	.ifc x -1 : y,x-1:y
	.byte 1
	.endif
	.ifc 'A',65
	.byte 2
	.endif
	.ifc p q,pq
	.byte 3
	.endif
	.altmacro
	show <1, 2> 3
	show 6 -1, %4 + 1 9
	show up<a -1>(b c)d
	.noaltmacro
