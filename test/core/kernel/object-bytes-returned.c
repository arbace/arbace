/* A pointer that one step led out in front of its part and another moves on: gcc 15.2 reckons the second's bytes of the first's, which were none, `q = &rung[i]; q[-3]` has 3 of them wherever `i` led in front (doc/core/SPEC.md §15.83). c2r knows the place
   alone, so where a step may go back among several it says the unknown there, with a row `wide`; a single one, the sum of one expression and steps that only go forward have gcc's own number. A ladder climbed up and down, written from that idea alone; judged
   with object-bytes-returned.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: wide by_rung down_again on_the_way perhaps */
/* c2r-mutant: run-second-step */
#define LEFT(p) (long)__builtin_dynamic_object_size(p, 1)
struct ladder { int feet; char rung[12]; int top; };
int slipped(char *);
/* one step */
long at_rung(struct ladder *l, int i) { return LEFT(&l->rung[i]); }
long summed(struct ladder *l, int i, int k) { return LEFT(l->rung + i - k); }
/* a second, that only goes on */
long climbed(struct ladder *l, int i, unsigned k) { char *foot = &l->rung[i & 3]; foot += k; return LEFT(foot); }
long climbed_twice(struct ladder *l, unsigned i, unsigned char k) { char *foot = l->rung; foot += i; slipped(foot); foot += k; return LEFT(foot); }
/* one that may go back: more than nothing, where it leads in front */
long by_rung(struct ladder *l, int i) { return LEFT(&l->rung[i] - 3) != 0; }
long down_again(struct ladder *l, int i, int k) { char *foot = l->rung; foot += i; slipped(foot); foot -= k; return LEFT(foot) != 0; }
long on_the_way(struct ladder *l, int i, int k) { char *foot = l->rung + i; long before = LEFT(foot); foot += k; return (before << 8) + (LEFT(foot) != 0); }
long perhaps(struct ladder *l, int i, int k) { char *foot = l->rung; foot += i; if (k) foot += k; return LEFT(foot) != 0; }
