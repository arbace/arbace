# x86i's hand-written program (emu-signals-1224; the lockstep's own judge): the process ends by a signal it sends itself, unblocked and at its
# default action. The lockstep dropped that end: "equal, status 0" of a program that dies by 143; its control drops it again (signal:end).
# exit: 143
# judge: cpu
# with: lib/hex.s
	.globl	_start
	.text
_start:
	mov	$1, %edi
	mov	$1, %esi
	call	put_hex2
	mov	$39, %eax
	syscall
	mov	%eax, %edi
	mov	$15, %esi
	mov	$62, %eax
	syscall
	mov	$2, %edi
	mov	%rax, %rsi
	call	put_hex2
	mov	$3, %edi
	call	sys_exit
