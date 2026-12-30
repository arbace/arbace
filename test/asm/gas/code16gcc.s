# gas: --32
# .code16gcc: what GNU as gives 32-bit operands and addresses in 16-bit code, and what it leaves alone; our own text.
# The string instructions without operands address by %si and %di; a jump through memory, a far jump, iret and the
# descriptor tables' instructions keep 16 bits unless a suffix says otherwise. data32 is a prefix of any instruction.
	.code16gcc
	.text
begin:	rep; stosl
	repe cmpsb
	rep movsb
	stosw
	rep; insw
	rep; outsl
	lodsl
	repne scasb
	stosb %al,(%edi)
	movsl (%esi),(%edi)
	jmp *slot
	jmp *table(,%ecx,4)
	jmp *%eax
	jmpl *slot
	call *slot
	call *%edx
	ljmp *slot
	ljmpl *slot
	ljmp $8,$begin
	lgdt slot
	lidtl slot
	sgdt slot
	sidt slot
	iret
	iretl
	ret
	push $4
	pushw $4
	pop slot
	data32 stosw
	data32 jmp *slot
	data32 lgdt slot
	jmp begin
	call begin
	.data
slot:	.long begin
table:	.long begin, slot
	.code16
	.section .init.text,"ax"
	stosl
	data32 stosb
	data32 leave
	jmp *slot
	lgdtl slot
