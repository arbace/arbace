# (kbtf-1226) a module's static calls: one whose key it does not see is listed by its trampoline, one whose key it has by the key; its calls in .init.text are listed too
# objtool: --static-call --rethunk --hacks=skylake --module --link
	.data
	.globl __SCK__own
	.type __SCK__own,@object
__SCK__own:	.quad 0
	.size __SCK__own,.-__SCK__own
	.text
	.globl f
	.type f,@function
f:	call __SCT__out
	call __SCT__own
	je __SCT__out
	call __SCT__other
	jmp __SCT__own
	.size f,.-f
	.section .init.text,"ax"
	.type begin,@function
begin:	call register
	call f
	ret
	.size begin,.-begin
	.section .exit.text,"ax"
	.type end,@function
end:	call unregister
	ret
	.size end,.-end
