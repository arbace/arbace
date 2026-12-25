/* c-snan-conv.c with no flag read, since C to Rust refuses a program that reads the floating exceptions (SPEC §12): the values of
   the conversions alone, 0 or the number of the first that differs (c-ordinary-1224).
   c2r-run: equal */
#define EXE
#include "../../c/run/snan-convert.c"
