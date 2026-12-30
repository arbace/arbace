/* Our own writing (khost-1226): objects of blocks that are never open together in one place of the frame, and those that keep a place of their own: a compound
 * literal lives as long as the block around its statement, and what an address kept outside, or an asm statement, may still name is left alone (C ends its life
 * with the block; -fstack-reuse=none holds gcc to the same). Without --small-frames the frames pass the limit asked below: refused.
 * nobj-opts: -ftrivial-auto-var-init=zero -fstack-reuse=none
 * nobj-opts-arm64: -ftrivial-auto-var-init=zero -O0
 * nobj-with: --small-frames --place --frame-max 480
 * nobj-mutant: share-any
 * nobj-mutant: once-frame
 */
struct s { int f, g[14]; struct s *n; };
int fill(struct s *p, int v);
int sum(const struct s *p);
/* six blocks, one after another, of 72 bytes each, and one in another */
int blocks(int v) {
  int r = 0;
  { struct s a; r += fill(&a, v); r += sum(&a); }
  if (v & 1) { struct s b = { 3, { 1, 2 } }; r += sum(&b) * 2; fill(&b, 9); { struct s c; fill(&c, v + 1); r += sum(&c) - sum(&b); } } else { struct s d; r -= fill(&d, 5) + sum(&d); }
  for (int i = 0; i < 3; i++) { struct s e; e.f = i; fill(&e, i); if (i == 1) continue; r = r * 3 + sum(&e); }
  switch (v & 3) { case 0: { struct s f; r ^= fill(&f, 77); break; } case 2: { struct s g; g.g[3] = v; fill(&g, 1); r += sum(&g); } }
  return r;
}
/* what no declaration writes: zeros where a block is entered again after another used its bytes */
int zeros(int v) { int r = 0; for (int i = 0; i < 3; i++) { { struct s a; fill(&a, v + i); r += sum(&a); } { struct s z; r = r * 5 + z.f + z.g[13]; z.f = 8; r += sum(&z); } } return r; }
/* a literal of the enclosing block's */
int literal(int v) { struct s *p; int r; p = &(struct s){ v, { 4, 5, 6 } }; { struct s a; r = fill(&a, 1000); } return r + sum(p); }
int literals(int v) { struct s *p = 0; int r = 0; if (v) { p = &(struct s){ v, { 1 } }; fill(&(struct s){ 2 }, 50); { struct s b; r = fill(&b, 60); } r += sum(p); } return r; }
/* a value of a statement expression that is an object of its block */
int value(int v) { struct s a = ({ struct s t; fill(&t, v); t; }); int r = sum(&a); r += ({ struct s u; fill(&u, v + 9); u; }).g[2]; { struct s b; r += fill(&b, 2); } return r + sum(&a); }
/* an address kept past its block, in a loop; one an asm statement hands on; one in an object of the block, copied out */
int kept(int v) { struct s *p = 0; int r = 0; for (int i = 0; i < 3; i++) { if (p) r = r * 7 + sum(p); { struct s a; fill(&a, v + i); p = &a; } { struct s b; r += fill(&b, 50); } } return r; }
int handed(int v) { struct s *p; int r; { struct s a; fill(&a, v); __asm__("" : "=r"(p) : "0"(&a)); } { struct s b; r = fill(&b, 51); } return r + sum(p); }
int copied(int v) { struct s o; int r; { struct s a, t = { 1 }; fill(&a, v); t.n = &a; o = t; } { struct s b, c; r = fill(&b, 52) + fill(&c, 53); } return r + sum(o.n); }
/* static functions put in place of their one calls, one after another, one in another, in a loop beside the caller's own: their memory in one place */
static int once_a(int v) { struct s a; fill(&a, v); return sum(&a); }
static int once_b(int v) { struct s z = { 0 }, b; int r = z.f + z.g[7]; z.f = 9; fill(&b, v); { struct s c = b; c.g[2] ^= 5; r += once_a(sum(&c)); } return r + sum(&b) + z.f; }
static int once_c(int v) { struct s d = { 6 }, e; fill(&e, v); if (v > 3) return sum(&d); d.g[13] = v; return sum(&d) - sum(&e); }
static int once_d(int v) { struct s d[2]; fill(d, v); fill(d + 1, 3); return sum(d) + sum(d + 1); }
int placed(int v) { struct s o; int r = 0; fill(&o, v); for (int i = 0; i < 3; i++) { r = r * 3 + once_b(v + i); r ^= once_c(once_d(i) & 7) + sum(&o); } return r + sum(&o); }
