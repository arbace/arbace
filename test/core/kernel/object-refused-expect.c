/* __builtin_expect's other operand has an effect, and gcc may fold the first one, dropping it: a const object (from -O1 on), a remainder no value
   changes, another __builtin_expect. c2r cannot tell and says so by name; where gcc surely folds the first (`n * 0`, `n - n`, `(unsigned) n >= 0`) the other is dropped (doc/core/SPEC.md §15.55). Arbace's own, EPL-1.0. */
/* c2r-refused: __builtin_expect of an operand gcc may fold, dropping what its other operand does */
/* c2r-refused: __builtin_expect_with_probability of an operand gcc may fold, dropping what its other operand does */
/* c2r-printed: times always likely given called place doubled there truth */
struct part { const int size; int left; };
int seen(int);
int times(int n) { return (int) __builtin_expect(n * 0, seen(n)); }
int fixed(int n) { const int none = 0; return (int) __builtin_expect(none, seen(n)); }
int member(struct part *p) { return (int) __builtin_expect(p->size, seen(1)); }
int always(int n) { return (int) __builtin_expect((unsigned) n >= 0, seen(n)); }
int likely(int n) { return (int) __builtin_expect_with_probability(n - n, seen(n), 0.5); }
int least(struct part *p) { return (int) __builtin_expect_with_probability(p->size, seen(1), 0.5); }
int rest(int n) { return (int) __builtin_expect(n % 1, seen(n)); }
int within(int n) { return (int) __builtin_expect(__builtin_expect(n, 1), seen(n)); }
int given(struct part *p) { return (int) __builtin_expect(p->left, seen(1)); }
int called(int n) { return (int) __builtin_expect(seen(n), seen(n + 1)); }
/* expect-1228: an automatic object's address is the running program's, and so is what two values of n give two answers */
int place(int n) { return __builtin_expect((long) &n, seen(n)) != 0; }
int doubled(int n) { return (int) __builtin_expect(n * 2 == 6, seen(n)); }
int there(struct part *p) { return (int) __builtin_expect(p != 0 && (p->left & 3) == 2, seen(4)); }
int truth(int n) { return (int) __builtin_expect(!!n, seen(n)); }
