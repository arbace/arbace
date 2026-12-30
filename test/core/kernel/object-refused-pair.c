/* kabi-1226 (doc/core/SPEC.md §15.45): a structure of two scalars over 16 bytes, given by value through memory: rustc copies the two and leaves its padding,
   so C would read there what the stack had: refused by name. Two that fill it, three scalars and one of 16 bytes stay. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-refused: a structure of 32 bytes by value, two scalars to rustc, whose padding is not copied */
/* c2r-mutant: pair-wide */
/* c2r-printed: full_back three_sum small_sum */
struct tail { __int128 v; long a; };
struct front { int a; __int128 v; };
struct full { __int128 v, u; };
struct three { __int128 v; int a, b; };
struct small { long a; int b; };
long take(struct tail);
struct tail tail_back(struct tail *p) { return *p; }
long front_sum(struct front f) { return f.a + (long)f.v; }
long tail_given(struct tail *p) { return take(*p); }
long tail_by(long (*f)(struct tail), struct tail *p) { return f(*p); }
struct full full_back(struct full *p) { return *p; }
long three_sum(struct three t) { return (long)t.v + t.a + t.b; }
long small_sum(struct small s) { return s.a + s.b; }
