/* bin/core-kernel c2r-judge (doc/core/SPEC.md §15.55): calls of `past` that c2r leaves out as made by nobody, though the text it prints, whose __builtin_constant_p of a local is 0, comes to their place. gcc 15.2 takes the unit: the
   number is known, `straight` gives 11 there. Without the call the Rust would give 12. Each line below is one: function, callee, the asking function; `stored` is one whose own condition stores by the answer. No line: `flagged`, whose call c2r prints (it hangs on a local, no question), so the link says it, `plain` and `own`, where nothing hangs on
   the call but its own condition, `known`, whose question the text answers 1, and `passed`, which hands a bool on. Arbace's own, EPL-1.0. */
/* c2r-finds: straight past straight */
/* c2r-finds: either past either */
/* c2r-finds: chosen past chosen */
/* c2r-finds: broken past broken */
/* c2r-finds: slow past by_way */
/* c2r-finds: stored past stored */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
void past(void) __attribute__((__error__("past the end")));
int ask(int);
int straight(void) { long k = 3; if (KNOWN(k)) return 11; past(); return 12; }
int either(int n) { long k = 3; if (KNOWN(k)) n = 11; else past(); return n; }
int flagged(void) { long k = 3; int known = KNOWN(k); if (known) return 11; past(); return 12; }
int chosen(int n) { long k = 3; return KNOWN(k) ? 11 : (past(), n); }
int broken(int n) { long k = 3; do { if (KNOWN(k)) { n = 11; break; } past(); } while (0); return n; }
ALWAYS int slow(long n) { if (!KNOWN(n)) past(); return 12; }
int by_way(void) { long k = 3; if (KNOWN(k)) return 11; return slow(k); }
int stored(int v) { long k = 3; if (!KNOWN(k) && (v = 7) > 9) past(); return v; }
int plain(int n) { if (KNOWN(n) && n > 3) past(); return n; }
int own(void) { long k = 3; if (!KNOWN(k)) past(); return 11; }
int known(void) { if (KNOWN(3)) return 11; past(); return 12; }
ALWAYS int hands(int n) { if (KNOWN(n)) return 11; past(); return 12; }
int passed(void) { return hands(3); }
