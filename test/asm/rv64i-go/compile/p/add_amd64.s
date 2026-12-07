#include "textflag.h"

// func Add(a, b int64) int64: the amd64 build of the same package, the reference the linked program's run is held to
// (a riscv64 executable cannot run on this host)
TEXT ·Add(SB), NOSPLIT, $0-24
	MOVQ	a+0(FP), AX
	ADDQ	b+8(FP), AX
	MOVQ	AX, ret+16(FP)
	RET
