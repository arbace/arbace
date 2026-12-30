/* What c2r refuses by name of objects with a cleanup, of gotos and of a switch, a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: a goto to in into the scope of an object with a cleanup */
/* c2r-refused: a goto past the declaration of an object with a cleanup, into its scope */
/* c2r-refused: statements before a switch's first label */
#define HELD __attribute__((__cleanup__(let_go)))
void let_go(int *h);
extern int ext(int);
int enters(int x) { if (x) goto in; { int h HELD = 1; ext(h); in: ext(2); } return 0; }
int case_enters(int x) { switch (x) { case 0:; int h HELD = 1; ext(h); break; case 1: ext(2); break; default: ext(3); } return 0; }
int falls(int x) { switch (x) { case 0:; int h HELD = 1; ext(h); case 1: ext(2); } return 0; }
int past(int x) { if (x) goto after; int h HELD = 1; ext(h); after: ext(2); return 0; }
int before(int x) { switch (x) { ext(9); case 0: ext(1); } return 0; }
