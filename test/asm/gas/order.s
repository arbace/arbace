# (khost-1226) in what order an instruction's names come into the table: as they are written, in either syntax
	.text
	movq $i1, m1(%rip)
	cmpl $i2, m2(,%rax,8)
	pushq m4
	movl $i5, %fs:m5@tpoff(%rcx)
	imulq $i6, m6(%rip), %rax
	jmp *m7(%rip)
	vpshufd $i10, m10(%rip), %xmm1
	shldl $i11, %eax, m11(%rip)
	.intel_syntax noprefix
	mov qword ptr m8[rip], offset i8
	imul rax, m9[rip], offset i9
	movabs rax, offset n3
	cmp dword ptr m12[rip], offset i12
