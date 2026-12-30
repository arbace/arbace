# gas: --64
# Commons that are local, by .local and by .lcomm, between what .bss holds itself and its other subsections.
	.bss
	.globl a
a:	.zero 1
	.local l1
	.comm l1,8,8
	.zero 2
b:	.zero 1
	.subsection 1
in1:	.zero 1
	.subsection 2
in2:	.zero 1
	.lcomm l2,4
	.text
	.local l3
	.comm l3,1,1
	.bss
c:	.zero 1
	.local l4
	.comm l4,3,2
	.local l5
	.comm l5,64,32
