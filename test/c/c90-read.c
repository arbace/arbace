/* A right strict C90 file (c-pp-dg-1224): every one was refused by a // comment of the reader's own prelude; and a system header in it,
   test/c/c90-read.h, whose // are comments on a directive's line and before a * too. Read and printed by test/c/float-huge-read.bash. */
#include "c90-read.h"
int one = SYS;
int four = 8 //* a comment */ 2
;
int five = SYT(5) + HDR;
