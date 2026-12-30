# our own: sections in the order of others ("o"), debugging sections, joined into one object
	.section .init,"ax",@progbits
begin:	ret
	.section .places,"awo",@progbits,.init
	.quad begin
	.text
	.globl work
work:	call done
	ret
	.section .places,"awo",@progbits,.text
	.quad work
	.section .debug_ours,"",@progbits
.Lseen:	.quad work
	.long .Lseen
	.section .debug_line_ours,"",@progbits
	.long 7
