# weak-alias.s's strong definition of wk (mallocng's __libc_malloc_impl against lite_malloc.c's weak alias)
	.text
	.globl	wk
	.type	wk,@function
wk:	li	a0, 0
	ret
