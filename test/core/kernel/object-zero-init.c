/* kernel-1226 (doc/core/SPEC.md §15.33): -ftrivial-auto-var-init=zero and -fzero-init-padding-bits=all, which the Linux kernel gives every
   unit: an automatic object declared without an initializer is zero each time its declaration is reached, the bytes an initializer
   leaves (a structure's padding, a union's past the member it names) are zero. The harness fills the stack with other bytes before each
   call; look gives the nonzero bytes of an object it is handed the address of.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: zero-init */
/* c2r-mutant: zero-pad */
int look(const void *p, unsigned long n);
int again(int v);
struct gap { char a; long b; };
struct tail { long a; char b; };
struct deep { char a; struct gap g[2]; struct tail t; short c; };
union un { char c; int i; long l[3]; };
struct with { char a; union un u; };
struct bits { char a; unsigned x : 3; unsigned y : 9; long z; };
int none_scalar(void) { int x; return look(&x, sizeof x); }
int none_gap(void) { struct gap v; return look(&v, sizeof v); }
int none_deep(void) { struct deep v; return look(&v, sizeof v); }
int none_union(void) { union un v; return look(&v, sizeof v); }
int none_array(void) { struct tail v[4]; char b[40]; return look(v, sizeof v) * 100 + look(b, sizeof b); }
int some_gap(void) { struct gap v = { 1, 2 }; return look(&v, sizeof v); }
int some_run(int k) { struct gap v = { .b = k, .a = again(1) }; return look(&v, sizeof v); }
int some_deep(void) { struct deep v = { .g[1].a = 1, .t = { 3, 4 }, .c = 5 }; return look(&v, sizeof v); }
int some_union(void) { union un v = { 1 }; return look(&v, sizeof v); }
int some_named(void) { union un v = { .i = 0x01010101 }; return look(&v, sizeof v); }
int some_with(void) { struct with v = { 1, { .c = 2 } }; return look(&v, sizeof v); }
int some_bits(void) { struct bits v = { 1, 2, 3, 4 }; return look(&v, sizeof v); }
int some_array(void) { struct gap v[3] = { [1] = { 1, 1 } }; return look(v, sizeof v); }
int literal(void) { return look(&(struct gap){ 1, 1 }, sizeof(struct gap)) * 100 + look(&(union un){ .c = 1 }, sizeof(union un)); }
/* a jump back over the declaration, a loop's body */
int jump(int k) { int r = 0, i = 0; back: { int x; r = r * 10 + x; x = k; } if (++i < 3) goto back; return r; }
int loop(int k) { int r = 0, i; for (i = 0; i < 3; i++) { int x; r = r * 10 + x; x = k; } return r; }
/* a jump past it: what is assigned there alone is read */
/* (the object is seen through look: gcc from -O1 on takes a plain read of x, met by a known value, for undefined all the same) */
int over(int k) { int r = 0; if (k) goto in; r = 5; { int x; r += look(&x, sizeof x) * 10; in: x = k; r += look(&x, sizeof x); } return r; }
