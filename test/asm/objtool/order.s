# (kobjtool-1226) in which order the passes are made, whatever the options' order: a marked jump is a no-op first and in no table, its relocation
# of type NONE; the sections' new symbols stand in the order the tables name them
# objtool: --ibt --link --hacks=skylake --rethunk --retpoline --static-call --hacks=noinstr --hacks=jump_label
	.section .discard.addressable,"aw"
	.quad __SCK__a
	.section .z,"ax"
	.type z,@function
z:	endbr64
	call f
	.size z,.-z
	.text
	.type f,@function
f:	jmp __SCT__a
	jmp __x86_return_thunk
	jmp __x86_indirect_thunk_rax
	jmp 1f
1:	call f
	jmp __x86_return_thunk
	.size f,.-f
	.section .y,"ax"
	.type y,@function
y:	jmp __x86_return_thunk
	.size y,.-y
	.section .x,"ax"
	.type x,@function
x:	jmp __x86_indirect_thunk_rax
	.size x,.-x
	.section .w,"ax"
	.type w,@function
w:	jmp __SCT__a
	.size w,.-w
	.section __jump_table,"aw"
	.long f-., 1b-.
	.quad key+2-.
	.long f+5-., 1b-.
	.quad key+2-.
	.long f+10-., 1b-.
	.quad key+2-.
	.long f+15-., 1b-.
	.quad key+2-.
