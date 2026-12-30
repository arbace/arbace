# (korc-1226) .nops N, SIZE: the odd length first, then as's longest no-op or those of SIZE bytes; a jump over 88 bytes and more; no other bytes after data
# (not here: as gives a long jump the form of the code size that holds at the file's end, so a last .code16 changes the 64-bit code before it; ours takes the
# size where the .nops stands)
# gas:
	.text
	.nops 1
	ret
	.nops 11
	ret
	.nops 12
	ret
	.nops 27
	ret
	.nops 87
	ret
	.nops 88
	ret
	.nops 200
	ret
	.nops 20,1
	.nops 20,4
	.nops 20,8
	.nops 20,11
	.nops 7,3
	.nops 33,0
	.byte 1
	.nops 12
	.nops 0
	ret
	.data
	.nops 27
