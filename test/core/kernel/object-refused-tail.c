/* kflex-1226 (doc/core/SPEC.md §15.45): a structure whose flexible array begins inside its size, where a Rust value would carry it without the array's
   bytes, which gcc hands on: refused by name, each stays met. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-refused: a value passed or returned of a structure whose flexible array begins inside its size */
/* c2r-refused: a value from no memory of a structure whose flexible array begins inside its size */
/* c2r-refused: a declaration's value from no memory of a structure whose flexible array begins inside its size */
/* c2r-refused: a member's or an element's value of a structure whose flexible array begins inside its size */
/* c2r-printed: three_back */
struct two { long a; int n; char data[]; };
struct three { long a, b; int n; char data[]; };
struct outer { int x; struct two in; };
void see(void *);
struct two made(int);
struct two two_back(struct two *p) { return *p; }
struct three three_back(struct three *p) { return *p; }
void called(struct two *d, int i) { *d = made(i); }
void declared(struct two *s, struct two *o, int c) { struct two t = c ? *s : *o; see(&t); }
void member(struct two *s) { struct outer t = { .x = 1, .in = *s }; see(&t); }
