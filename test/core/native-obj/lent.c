/* Our own writing (kadv2-1227): memory a statement gives back (--small-frames) while an object made later still stands: the conditions of a chain of else ifs,
 * whose literals live on in the ways after them; a jump back in a block, whose objects stay.
 * nobj-with: --small-frames
 * nobj-opts: -ftrivial-auto-var-init=zero
 * nobj-opts-arm64: -ftrivial-auto-var-init=zero -O0
 * nobj-mutant: cond-last
 * nobj-mutant: share-back
 */
struct crate { long eggs[6]; };
long weigh(long hand, const struct crate *c);
void pack(struct crate *c, long first);
/* a literal of a condition, read in the ways below it */
long chain(long n) {
  struct crate *p = 0, *q = 0; long r = 0;
  if ((p = &(struct crate){ { n, 1 } })->eggs[0] == 1) { struct crate a; pack(&a, 5); r = weigh(1, p); }
  else if ((q = &(struct crate){ { n * 2 } })->eggs[0] == 4) { struct crate a; pack(&a, 6); r = weigh(2, p) + weigh(3, q); }
  else if (n == 3) { struct crate a, b; pack(&a, 7); pack(&b, 8); r = weigh(4, p) + weigh(5, q); }
  else { struct crate a; pack(&a, 9); r = weigh(6, p); }
  return r;
}
/* back to a label of the same block: a literal and a declaration below a statement that is run again */
long back(long n) { struct crate *p = 0; long r = 0; int t = 0; again: { struct crate a; pack(&a, t); if (p) r = r * 3 + weigh(1, p); pack(&a, 1); } if (p) r += weigh(2, p); p = &(struct crate){ { n + t, t } }; if (t++ < 3) goto again; return r; }
long below(long n) { struct crate *p = 0; long r = 0; int t = 0; again: { struct crate a; pack(&a, t); if (p) r = r * 3 + weigh(1, p); pack(&a, 2); } struct crate b; if (t < 3) pack(&b, n + t); p = &b; if (t++ < 3) goto again; return r; }
