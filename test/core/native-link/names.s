# Our own writing: the names a program of the check asks of the C library, for the link alone: the loader, which has that library in it, puts its own there.
	.text
	.irp name, printf, __libc_start_main, __tls_get_addr
	.globl	\name
	.type	\name, @function
\name:	ret
	.size	\name, .-\name
	.endr
