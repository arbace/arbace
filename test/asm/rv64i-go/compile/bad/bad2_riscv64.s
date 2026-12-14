#include "textflag.h"

TEXT ·g(SB), NOSPLIT, $0-8
	MOV	X10
	ADD	$1, X11, X12, X13
	MOV	$1, X0, X1
	RET
