/* One number, asked twice, has two answers in the Rust's text (doc/core/LIMITS.md, K3-D4 (a), doc/core/SPEC.md §15.56): 0 where the function asks it of its own local, 1 in the always_inline function it is handed to. gcc -O2 says 1 both times and `by_way` gives 11; the Rust's gives 12, a way through the two
   functions that gcc never goes, and the place is named, a line of ID.twice.tsv: `by_way`'s question and what its call hands `slow`. No assertion is near. The harness takes either, so the runs agree, and the text shows which is printed. Under cp-locals the local's answer is 1; under twice-silent the line is lost. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-text: slow(k, true) */
/* c2r-no-text: 11 */
/* c2r-twice: by_way slow 0 1 */
/* c2r-mutant: cp-locals */
/* c2r-mutant: twice-silent */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
ALWAYS int slow(long n) { return KNOWN(n) ? 12 : 13; }
int by_way(void) { long k = 3; if (KNOWN(k)) return 11; return slow(k); }
