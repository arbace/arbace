	.text
	.globl last
	.type last, @function
last:
	.cfi_startproc
	call here.bx
	call here.si
	ret
	.cfi_endproc
	.size last, .-last
	.globl back
	.type back, @function
back:
	.cfi_startproc simple
	.cfi_signal_frame
	.cfi_def_cfa 4, 8
	.cfi_offset 8, -4
	nop
	nop
	.cfi_endproc
	.size back, .-back
	.section .text.here.bx, "axG", @progbits, here.bx, comdat
	.globl here.bx
	.hidden here.bx
	.type here.bx, @function
here.bx:
	.cfi_startproc
inside:	movl (%esp), %ebx
	ret
	.cfi_endproc
	.section .text.here.si, "axG", @progbits, here.si, comdat
	.globl here.si
	.hidden here.si
	.type here.si, @function
here.si:
	.cfi_startproc
	movl (%esp), %esi
	ret
	.cfi_endproc
	.section .debug_ours, "", @progbits
	.long here.bx, here.si, inside + 1, inside
