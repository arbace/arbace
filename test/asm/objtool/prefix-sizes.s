# (korc-1226) several functions of different sizes at one place: the room before them goes to the last of those as long as the first
# objtool: --prefix=5 --static-call
	.text
	.irpc a,123
	.irpc b,123
	.irpc c,123
	.balign 16
room\a\b\c:
	.skip 5,0x90
	.irp name,x\a\b\c,y\a\b\c,z\a\b\c
	.type \name,@function
\name:
	.endr
	nop
	nop
	ret
	.size x\a\b\c,\a
	.size y\a\b\c,\b
	.size z\a\b\c,\c
	.section __patchable_function_entries,"awo",@progbits,.text
	.quad room\a\b\c
	.text
	.endr
	.endr
	.endr
