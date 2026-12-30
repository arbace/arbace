/* An assertion of a function reached through a pointer gcc may know (doc/core/SPEC.md §15.55): a constant table's element, which gcc 15.2
   follows; its relatives, not measured: a structure's member, one of two, a function's result, a parameter's. c2r refuses by name each function
   that calls so with a number too large. The mutant drops the assertion, as c2r did. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that may fail where gcc inlines fits through a pointer: the call of too_large */
/* c2r-no-undef: too_large */
/* c2r-mutant: sites-pointer */
/* c2r-gcc-refuses: declared with attribute error: larger than its place */
typedef unsigned long size;
typedef size sized(size);
void too_large(void) __attribute__((__error__("larger than its place")));
static inline size fits(size n) { if (__builtin_constant_p(n) && n > 8) too_large(); return n; }
static inline size more(size n) { return n + 1; }
static sized *const table[] = { more, fits };
static const struct ops { int kind; sized *check; } ops = { 1, fits };
static inline __attribute__((__always_inline__)) size apply(sized *f, size n) { return f(n); }
static inline __attribute__((__always_inline__)) sized *which(int c) { return c ? fits : more; }
size right(size n) { return table[1](8) + ops.check(n); }
size elsewhere(const struct ops *o) { return o->check(9); }
size tabled(void) { return table[1](9); }
size any_of(int i) { return table[i](10); }
size member(void) { const struct ops *o = &ops; return o->check(11); }
size either(int c) { return (c ? fits : more)(12); }
size given(void) { return apply(fits, 13); }
size result(void) { return which(1)(14); }
