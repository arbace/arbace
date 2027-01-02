# a library's thread-locals, asked of the loader by its functions: open, protected, weak and listed ones go by their names, whatever the command line binds; a hidden and an internal one don't
	.text
	.globl pairs, asks
	.type pairs, @function
pairs:
	.cfi_startproc
	.irp n, open_t, protected_t, weak_t, listed_t, hidden_t, internal_t
	.byte 0x66
	leaq \n@tlsgd(%rip), %rdi
	.value 0x6666
	rex64
	call __tls_get_addr@PLT
	.endr
	leaq hidden_t@tlsld(%rip), %rdi
	call __tls_get_addr@PLT
	movl protected_t@dtpoff(%rax), %ecx
	ret
	.cfi_endproc
	.size pairs, .-pairs
	.type asks, @function
asks:
	.irp n, open_x, protected_x, weak_x, listed_x, hidden_x, internal_x, other_x
	movq \n@gottpoff(%rip), %rax
	.endr
	movq open_word@GOTPCREL(%rip), %rax
	jmp pairs@PLT
	.size asks, .-asks
	.data
	.globl open_word
	.type open_word, @object
open_word: .quad open_word
	.size open_word, 8
	.section .tdata, "awT", @progbits
	.balign 4
	.irp n, open_t, protected_t, weak_t, listed_t, hidden_t, internal_t, open_x, protected_x, weak_x, listed_x, hidden_x, internal_x
	.type \n, @object
\n:	.long 4
	.size \n, 4
	.endr
	.byte 1
	.irp x, t, x
	.globl open_\x, protected_\x, listed_\x, hidden_\x, internal_\x
	.weak weak_\x
	.protected protected_\x
	.hidden hidden_\x
	.internal internal_\x
	.endr
