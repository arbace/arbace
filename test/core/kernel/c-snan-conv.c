/* test/c/run/snan-convert.c with its flags checked, in c2r's Rust, whose own conversions quiet a signaling NaN and raise
   (op-fcv-1223): the same answers as ci's, without _Float16 and _Float128, which c2r refuses. cgo's Go runs the program itself,
   without the flags.
   C to Rust refuses it by name since fp-flags-1224: it reads the flags; c-snan-conv-c2r.c is it without them.
   c2r-expect: main c2r-symbol fetestexcept, which asks for the floating exceptions */
#define EXE
#define FLAGS
#include "../../c/run/snan-convert.c"
