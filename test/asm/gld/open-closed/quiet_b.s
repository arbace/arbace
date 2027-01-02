# thread-locals of every way a library has, and addresses in its data
	.text
	.globl inside
	.hidden inside
	.type inside, @function
inside:
	.cfi_startproc
	pushq %rax
	.cfi_def_cfa_offset 16
	.byte 0x66
	leaq each_thread@TLSGD(%rip), %rdi
	.value 0x6666
	rex64
	call __tls_get_addr@PLT
	.byte 0x66
	leaq own_thread@TLSGD(%rip), %rdi
	.value 0x6666
	rex64
	call __tls_get_addr@PLT
	leaq near_thread@TLSLD(%rip), %rdi
	call __tls_get_addr@PLT
	leaq near_thread@DTPOFF(%rax), %rcx
	movq early_thread@GOTTPOFF(%rip), %rdx
	addq hidden_early@GOTTPOFF(%rip), %rsi
	popq %rax
	ret
	.cfi_endproc
	.size inside, .-inside
	.globl guarded
	.protected guarded
	.type guarded, @function
guarded:
	ret
	.size guarded, .-guarded
	.weak perhaps
	.data
	.globl shared_word
	.type shared_word, @object
	.p2align 3
shared_word: .quad shared_word + 8, hidden_word + 16, first, inside, other_word + 4, perhaps, guarded_word, guarded
	.size shared_word, .-shared_word
	.globl guarded_word
	.protected guarded_word
	.type guarded_word, @object
guarded_word: .quad 5
	.size guarded_word, 8
	.globl hidden_word
	.hidden hidden_word
	.type hidden_word, @object
hidden_word: .quad 6
	.size hidden_word, 8
	.section .data.rel.ro, "aw"
	.p2align 3
	.type list, @object
list: .quad list, second, 0
	.size list, 24
	.section .tdata, "awT", @progbits
	.p2align 4
	.globl each_thread
	.type each_thread, @object
each_thread: .quad 11
	.size each_thread, 8
	.type near_thread, @object
near_thread: .quad 12
	.size near_thread, 8
	.section .tbss, "awT", @nobits
	.p2align 3
	.globl own_thread
	.hidden own_thread
	.type own_thread, @object
own_thread: .zero 8
	.size own_thread, 8
	.globl early_thread
	.type early_thread, @object
early_thread: .zero 8
	.size early_thread, 8
	.globl hidden_early
	.hidden hidden_early
	.type hidden_early, @object
hidden_early: .zero 8
	.size hidden_early, 8
	.section .rodata, "a"
	.long hidden_word - ., 7
	.bss
	.zero 4			# before the common symbol of a.s
