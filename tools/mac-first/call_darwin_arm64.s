#include "textflag.h"

// Three functions of libSystem, by the way of golang.org/x/sys/unix: a jump, and the jump's address as data.

TEXT libc_dlopen_trampoline<>(SB),NOSPLIT,$0-0
	JMP	libc_dlopen(SB)
GLOBL	·dlopenAddr(SB), RODATA, $8
DATA	·dlopenAddr(SB)/8, $libc_dlopen_trampoline<>(SB)

TEXT libc_dlsym_trampoline<>(SB),NOSPLIT,$0-0
	JMP	libc_dlsym(SB)
GLOBL	·dlsymAddr(SB), RODATA, $8
DATA	·dlsymAddr(SB)/8, $libc_dlsym_trampoline<>(SB)

TEXT libc_dlerror_trampoline<>(SB),NOSPLIT,$0-0
	JMP	libc_dlerror(SB)
GLOBL	·dlerrorAddr(SB), RODATA, $8
DATA	·dlerrorAddr(SB)/8, $libc_dlerror_trampoline<>(SB)
