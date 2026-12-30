# (kobjtool-1226) an object without a static call, or that has the table, stays as it is: groups, merged strings, commons, weak names
# objtool: --static-call
	.file "a.c"
	.text
	.weak w
w:	call x@PLT
	jmp __SCT
	.section .grp,"axG",@progbits,sig,comdat
sig:	ret
	call y
	.section .rodata.str1.1,"aMS",@progbits,1
	.string "one"
	.comm c,16,16
	.section .o,"ao",@progbits,.text
	.quad w
	.bss
	.skip 100
	.section .static_call_sites,"aw"
	.long 1
	.section .init.text,"ax"
	call __SCT__a
	.section .discard.addressable,"aw"
	.quad __SCK__a
	.section .note.GNU-stack,"",@progbits
