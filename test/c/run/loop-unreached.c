/* ci-run verdict: exit 0. What no way comes to in a function with a loop is no part of the program, so what it names is never asked of the linker: nobody defines cellar or well here.
   gcc 15.2 drops each of these at -O0 too. ci kept them from 2026-12-31 on, and the link failed (doc/c/SPEC.md §7.8; the shapes are s16 to s18, u07 to u12 and u21 of
   test/c/judge/dead-code and e6 of 884-run). */
extern int cellar (int);
extern int well;

static int while_never (int n) { while (0) n += cellar (1); return n; }
static int for_never (int n) { for (; 0; cellar (2)) n++; return n; }
static int behind_forever (int n) { for (;;) { if (++n > 9) return n; } return cellar (3); }
static int behind_break (int n) { for (;;) { n += 2; break; cellar (4); } return n; }
static int behind_continue (int n) { int s = 0; for (int i = 0; i < n; i++) { s += i; continue; s += cellar (5); } return s; }
static int behind_do (int n) { do { if (n-- == 3) return n; } while (1); return cellar (6); }
static int behind_return (int n) { return n + 1; while (n) n = cellar (7); return 0; }
static int comma_zero (void) { while ((well, 0.0)) return 1; return 7; }

/* and a loop that is come to goes on as it did */
static int counted (int n) { int s = 0, k = n; while (k) { if (k == 2) { k--; continue; } s += k--; } do s++; while (s < 0); return s; }

int main (void)
{
  return !(while_never (5) == 5 && for_never (6) == 6 && behind_forever (0) == 10 && behind_break (1) == 3 && behind_continue (4) == 6 && behind_do (8) == 2
	   && behind_return (1) == 2 && comma_zero () == 7 && counted (4) == 9);
}
