/* test/c/run/snan-convert.c with its flags checked, in c2r's Rust, whose own conversions quiet a signaling NaN and raise
   (op-fcv-1223): the same answers as ci's, without _Float16 and _Float128, which c2r refuses. cgo's Go runs the program itself,
   without the flags. C2R leaves out the signaling NaN constants, a static's and a function's: c2r does not print
   __builtin_nans, nansf or nansl yet (core.builtin), and says so by name. Take it away when it does.
   c2r-run: equal */
#define EXE
#define FLAGS
#define C2R
#include "../../c/run/snan-convert.c"
