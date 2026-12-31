/* Our own writing: names hidden and shown by pragmas, a macro's _Pragma, a header's, in a body and by attributes: the first word said of a name holds.
 * nobj-shown: every name as gcc shows it
 * nobj-mutant: pragma-none
 */
#include "shown.h"
extern int seen_first(int); extern int plain_far; int here_first(int);
HIDE
extern int seen_first(int);
extern int far_hidden; int help_hidden(int); __attribute__((visibility("default"))) extern int far_open;
int mine_hidden = 4;
int here_first(int x) { return x + 1; }
#pragma GCC visibility push(default)
extern int far_shown; int open_here(int x) { return x + far_shown; }
#pragma GCC visibility pop
extern int far_shown; extern int plain_far; static int quiet = 3;
int inside(int x) { return help_hidden(x) + far_hidden + far_open + mine_hidden + seen_first(x) + plain_far + quiet++; }
SHOW
extern int far_hidden; int help_hidden(int); int mine_hidden;
int outside(int x) { return before_header(x) + from_header(x) + counter_header + kept_header(x) + far_hidden; }
int block(int x) {
#pragma GCC visibility push(hidden)
	extern int in_block(int); return in_block(x); }
int after_body(int x) { extern int blocked(int) __attribute__((visibility("hidden"))); extern int open_block(int); return blocked(x) + open_block(x); }
#pragma GCC visibility pop
int blocked(int); int last(int x) { extern int very_last(int); return very_last(x) + blocked(x); }
extern __attribute__((visibility("protected"))) int attr_first; 
#pragma GCC visibility push(hidden)
extern int attr_first; int read_first(void) { return attr_first; } int common_hidden; const int table_hidden[3] = { 1, 2, 3 };
