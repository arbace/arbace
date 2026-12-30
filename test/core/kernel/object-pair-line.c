/* kabi-1226 (doc/core/SPEC.md §15.45): two scalars in a structure aligned otherwise than they are: no pair to rustc, which copies its memory whole, so it is
   given by value where object-refused-pair.c's is refused. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: pair-line */
/* c2r-mutant-refused: two scalars to rustc, whose padding is not copied */
struct line { long a; char b; } __attribute__((aligned(64)));
long take_line(struct line);
struct line line_back(struct line *p) { return *p; }
long line_given(struct line *p) { return take_line(*p); }
long line_made(int c) { return take_line(c ? (struct line){ .a = 1, .b = 2 } : (struct line){ .a = 3, .b = 4 }); }
