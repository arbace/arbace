/* A right strict C90 file (c-pp-dg-1224): every one was refused by a // comment of the reader's own prelude; and a system header in it,
   test/c/c90-read.h, whose // are comments on a directive's line and before a * too; and the file's own
   directives, whose // are two / there, kept with all their words; and a directive over a trigraph's line end. Read and printed by test/c/float-huge-read.bash. */
#include "c90-read.h"
int one = SYS;
int four = 8 //* a comment */ 2
;
int five = SYT(5) + HDR;
#define HALF 8 //* a comment */ 2
int half = HALF;
#if 8 //* a comment */ 2
int kept;
#endif
#define SPLIT ??/
 3
#define MARK "??="
int split = SPLIT; const char *mark = MARK;
