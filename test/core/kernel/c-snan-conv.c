/* test/c/run/snan-convert.c with its flags checked, in c2r's Rust, whose own conversions quiet a signaling NaN and raise
   (op-fcv-1223): the same answers as ci's, without _Float16 and _Float128, which c2r refuses. cgo's Go runs the program itself,
   without the flags.
   c2r-run: equal */
#define EXE
#define FLAGS
#include "../../c/run/snan-convert.c"
