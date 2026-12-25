/* c-nan-payload.c without its last line, the flag's: C to Rust refuses a program that reads the floating exceptions (SPEC §12's
   fp-flags), so the payloads are judged here, and the fault nan-payload of bin/core-kernel c2r-controls breaks this one
   (c-ordinary-1224). gcc 15.2.0, -O0 and -O2: the same lines but the last.
   c2r-run: equal */
#define NO_FLAGS
#include "c-nan-payload.c"
