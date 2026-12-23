/* test/c/run/snan-convert.c in cgo's Go and c2r's Rust, whose own conversions quiet a signaling NaN (op-fcv-1223): the same
   answers as ci's, without _Float16, which c2r refuses.
   c2r-run: equal */
#define EXE
#include "../../c/run/snan-convert.c"
