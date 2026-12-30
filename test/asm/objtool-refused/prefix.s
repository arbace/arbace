# (kernel-objtool-read-1226) the kernel would write five bytes over a call of six
# objtool: --static-call
# rule: prefix
# refused: a static call to __SCT__a of 6 bytes
	.section .discard.addressable,"aw"
	.quad __SCK__a
	.text
	.byte 0x2e
	call __SCT__a
