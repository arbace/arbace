// rv64i's Go program smc (RV8; a64i's queue 303 the model): the calls into code written at run time

#include "textflag.h"

// func call(addr, a0, a1 uintptr) uint64
TEXT ·call(SB), NOSPLIT, $16-32
	MOV	addr+0(FP), X5
	MOV	a0+8(FP), X10
	MOV	a1+16(FP), X11
	JALR	X1, (X5)
	MOV	X10, ret+24(FP)
	RET

// func sync(addr, n uintptr): fence, then fence.i (the hart's instruction fetch after its stores: one hart, no range)
TEXT ·sync(SB), NOSPLIT, $0-16
	FENCE
	WORD	$0x0000100f // fence.i (Go's assembler has no mnemonic for Zifencei)
	RET
