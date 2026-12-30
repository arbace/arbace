/* choose-void: object-choose.c and its harness as one hosted program: __builtin_choose_expr through cgo and c2r, against ci's run.
   Checks itself; control choose-arm (cgo_faults, c2r_faults), the operands not chosen, for which gone and never are defined here.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include "object-choose.c"
#include "object-choose.main.c"
int never = 1;
int gone(int x) { return x; }
