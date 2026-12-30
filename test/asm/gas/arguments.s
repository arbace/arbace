# what a macro's call gives to each parameter: a comma ends an argument outside a string, in brackets too; a blank does where it stands between
# two names or signs that x86 counts with them (% ( * - [), and not within ( ) or [ ]
	.macro show one, two, three, four
	.ascii "<\one|\two|\three|\four>"
	.endm
	.macro rest one, more:vararg
	.ascii "<\one:\more>"
	.endm
	.data
	show 16(%rsp,%rcx,8), %rdx
	show (red, green) blue
	show (red green) blue, 2
	show %rdi %rsi %rdx
	show $7 -3
	show 7 - 3 5
	show 7 + -3 5
	show 7 (3) 5
	show (%rax) (%rbx)
	show *%rax *(%rbx)
	show left : right
	show {%k1} {z} %zmm3
	show up . down
	show ',' , ' ' 'z'
	show '\n' ')', 'k'
	show "a b"c "d, e"
	show pin /* one */ /* , */ -1, /**/
	show , , 3
	show three = 7, one=(4 5)6
	show two="p, q" four=8
	rest pin, 1  2 , 3 -4 , (5 , 6)  7
	rest pin -1 : 2, x : y
	rest pin, %rax * 4 , [%rbx - 8]
	.macro given one=[2 3]4, two = 5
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
	.ifc x - 1,x -  1
	.byte 2
	.endif
	.ifc 'A',65
	.byte 3
	.endif
	.altmacro
	show <1, 2> 3
	show 6 -1, %4 + 1 9
	show up<a -1>(b c)d
	.noaltmacro
