/* What c2r refuses by name of calls, function pointers and builtins, a line a reason: each stays met (doc/core/SPEC.md §15.63). Arbace's own, EPL-1.0. */
/* c2r-refused: a call through a pointer with another number of arguments */
/* c2r-refused: main called */
/* c2r-refused: a structure assigned at a computed place, a held call's argument */
/* c2r-refused: an array value */
/* c2r-refused: __builtin_classify_type of an operand with an effect */
/* c2r-refused: __builtin_mul_overflow of other than integers of 64 bits or less */
/* c2r-refused: __builtin_dwarf_cfa */
/* c2r-refused: the nested function outer named as a library function */
/* c2r-refused: the nested function other's name defined twice */
/* c2r-refused: a goto to the label out of an enclosing function, a jump out of a frame */
/* c2r-printed: declared twice thrice jumps */
struct row { int a[3]; };
extern int main(int), outer(int);
extern struct row row(void), both(struct row *, struct row);
int unprototyped(int (*f)()) { return f(1, 2.0); }
int calls_main(void) { return main(1); }
int held(struct row *p, struct row q) { return both(p++, (*p = q)).a[0]; }
int *decays(void) { return row().a; }
int classed(int x) { return __builtin_classify_type(x++); }
int over(__int128 a, long b) { __int128 r; return __builtin_mul_overflow(a, b, &r); }
void *frame(void) { return __builtin_dwarf_cfa(); }
int declared(int x) { int outer(int y) { return y + x; } return outer(1); }
int twice(int x) { int other(int y) { return y + x; } return other(1); }
int thrice(int x) { int other(int y) { return y - x; } return other(1); }
int jumps(int x) { __label__ out; int leave(int y) { if (y) goto out; return y; } leave(x); return 1; out: return 2; }
