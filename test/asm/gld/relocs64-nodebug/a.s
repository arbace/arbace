# our own: an x86-64 link that keeps its relocations (--emit-relocs), against sections, names, strings put together, and one that does nothing
	.text
	.globl _start
_start:	movq $spot, %rax
	leaq .Lstr(%rip), %rdi
	movq $.Lstr+1, %rdi
	call far
	call near
	leaq .Lone(%rip), %rsi
	leaq .Ltwo(%rip), %rsi
	movq $_start+4, %rcx
	movl $small, %edx
	jmp .Lend
	.reloc .-1, R_X86_64_NONE, near+3
near:	ret
.Lend:	ret
	.section .rodata.str1.1,"aMS",@progbits,1
.Lstr:	.string "word"
said:	.string "another word"
.Ltwo:	.string "two"
.Lone:	.string "one"
	.data
	.globl spot
spot:	.quad near
	.long near - .
	.long 0
	.quad said
	.quad _start
	.quad maybe
	.quad far - .
	.section .debug_ours,"",@progbits
	.quad near
	.weak maybe
	.quad .Lstr
	.section .plain,"",@progbits
	.quad .Lend
	.bss
	.zero 24
