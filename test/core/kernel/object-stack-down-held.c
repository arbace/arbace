/* Memory of a length known only at run time in a block that still holds something: an object which only a pointer leads to, in its length or before it, a handler that runs where the block ends. Refused in an object by name (doc/core/SPEC.md §15.71): cut in two, the block would end for Rust at the cut.
   A cloakroom that keeps coats by their tickets. Arbace's own, EPL-1.0. */
/* c2r-refused: memory of a length known at run time in a block whose local coat is addressed before it */
/* c2r-refused: memory of a length known at run time in a block whose local pegs is addressed before it */
/* c2r-refused: memory of a length known at run time in a block whose local ticket is addressed before it */
/* c2r-refused: memory of a length known at run time in a block with an object of a cleanup before it */
/* c2r-mutant: down-held */
extern void hang(char *); extern int hand_in(int *); extern void shut(int *); extern int number(void);
int by_pointer(int open, int n) { int due = 0; if (open) { int coat = n; int *hook = &coat; char *row = __builtin_alloca(n); hang(row); *hook += 3; due = *hook; } return due; }
int by_array(int open, int n) { int due = 0; if (open) { int pegs[3] = { n, 1, 2 }; int *hook = pegs; char *row = __builtin_alloca(n); hang(row); due = hook[1]; } return due; }
int by_length(int open, int n) { int due = 0; if (open) { int ticket = n; char *row = __builtin_alloca(hand_in(&ticket)); hang(row); due = number(); } return due; }
void by_handler(int open, int n) { if (open) { int door __attribute__((cleanup(shut))) = n; char row[n]; hang(row); } number(); }
