# (kobjtool-1226) static call sites beside groups, merged strings, commons, weak names and a file's name, all kept
# objtool: --static-call
	.file "a.c"
	.text
	.weak w
w:	call x@PLT
	jmp __SCT
	.section .grp,"axG",@progbits,sig,comdat
sig:	ret
	call __SCT__a
	.section .rodata.str1.1,"aMS",@progbits,1
	.string "one"
	.comm c,16,16
	.section .o,"ao",@progbits,.text
	.quad w
	.section .grp2,"aG",@progbits,sig,comdat
	.quad w
	.bss
	.skip 100
	.section .discard.addressable,"aw"
	.quad __SCK__a
	.section .note.GNU-stack,"",@progbits
