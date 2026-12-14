#include "textflag.h"

TEXT ·f(SB), NOSPLIT, $0-8
	MOV	X10
	ADD	$1, X11, X12, X13
	NOSUCH	X11, X12
	RET
