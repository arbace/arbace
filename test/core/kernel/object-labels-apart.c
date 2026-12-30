/* The addresses of labels of several functions: no two are one (doc/core/SPEC.md §15.3). gcc 15.2 has the places of the code, c2r numbers of its own.
   Two mazes, whose doors a visitor writes down. Written from that idea alone, judged with object-labels-apart.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: label-alike */
extern void note(int);
/* each writes its doors down when asked, else walks through one */
int hedge(void **doors, void *through, int n) {
  if (doors) { doors[0] = &&left; doors[1] = &&right; doors[2] = &&out; return 0; }
  goto *through;
left: note(1); n += 10; goto out;
right: note(2); n += 20;
out: return n;
}
int mirrors(void **doors, void *through, int n) {
  if (doors) { doors[0] = &&glass; doors[1] = &&smoke; return 0; }
  if (n > 90) goto smoke;
  goto *through;
glass: note(3); return n * 2;
smoke: note(4); return n * 3;
}
/* a table of a function's own beside them, a switch among the labels */
int stairs(int n, int steps, void **doors) {
  void *floor[] = { &&cellar, &&hall, &&roof };
  int seen = 0;
  if (doors) { doors[0] = floor[0]; doors[1] = floor[1]; doors[2] = floor[2]; }
  while (steps-- > 0) {
    goto *floor[n];
cellar: seen = seen * 10 + 1; n = 2; continue;
hall: switch (seen % 3) { case 0: seen++; n = 0; break; default: seen += 2; n = 2; } continue;
roof: seen = seen * 10 + 3; n = 1;
  }
  return seen;
}
