/* kernel-bodies-read-1226 (doc/core/SPEC.md §12.11, §15.68): a typedef whose `aligned` lowers its type's alignment, in an object: what a
   pointer to it leads to is read and written through c2r_rt::Unaligned, for the plain `*p` tells rustc that p is a multiple of the type's own
   alignment. A record of a file, its numbers wherever the text before them ends on an even place. A pointer to the type itself stays
   plain. */
/* c2r-mutant: una-plain */
/* c2r-text: (*(at as *const c2r_rt::Unaligned<i64>)).0 */
/* c2r-text: (*(at as *mut c2r_rt::Unaligned<i64>)).0 = sum */
/* c2r-text: read_volatile(seen as *const c2r_rt::Unaligned<i64>).0 */
/* c2r-text: (*(&raw const (*s).to as *const c2r_rt::Unaligned<i64>)).0 */
typedef long sum_even __attribute__((aligned(2)));
struct span { long from, to; };
typedef struct span span_even __attribute__((aligned(2)));
struct line { short kind; sum_even sum; };
long sum_at(sum_even *at) { return *at; }
void set_sum(sum_even *at, long sum) { *at = sum; }
long sum_once(sum_even *at) { volatile sum_even *seen = at; return *seen; }
long after(const char *text, int n) { return *(const sum_even *) (text + n); }
long doubled(struct line *l) { sum_even *s = &l->sum; *s *= 2; return l->sum - l->kind; }
long ends(span_even *s) { return s->to; }
long whole(long *at) { return *at; }
int place(sum_even *at) { long sum = *at; return (int) ((unsigned long) at % 8) * 100 + (int) sum; }
