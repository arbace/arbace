# (kasm-1226) a call to a symbol made global or weak after it: what the symbol was where the call stands says the relocation; a jump's says
# what it is in the end
	.data
d:	.long 0
	.text
loc:	ret
	.set assigned,loc
	.set to_data,d
	.set to_later,later
	.set beyond,loc+1
	.type function,@function
function: ret
	call assigned
	call to_data
	call to_later
	call beyond
	call function
	call d
	call ahead
	call hid
	.hidden hid
hid:	call hid
	.section .o,"ax"
o:	ret
	call assigned
	jmp assigned
	call to_later
	.set of_o,o
	call of_o
	.subsection 1
	call of_o
	.text
later:	ret
	call to_later
	call of_o
	call ahead
ahead:	call ahead
	.globl assigned,to_data,to_later,beyond,of_o,function,d,hid
	.weak ahead
	call assigned
	call ahead
