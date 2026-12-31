/* the end of a C program of its own (cnodes.ae --program, oi cmain): what __libc_start_main does with main's status. oi calls main
   itself, musl initialized by it (go/arbace/oicapi's RunMain), then this: the atexit functions run and stdio is flushed */
#include <stdlib.h>
void __oi_c_exit(int status) { exit(status); }
