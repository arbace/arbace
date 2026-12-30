// What stands between pieces of code and at an output section's end: zeros. And the fields a branch and a load keep their distance in.
	.text
	.globl	begin
begin:	b	middle
	bl	middle
	cbz	x0, begin
	tbz	x0, #33, begin
	b.eq	begin
	.byte	1
