#include "textflag.h"
#include "go_asm.h"

// func Add(a, b int64) int64
TEXT ·Add(SB), NOSPLIT, $0-24
	MOV	a+0(FP), X10
	MOV	b+8(FP), X11
	ADD	X11, X10, X10
	MOV	X10, ret+16(FP)
	RET
