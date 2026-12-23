/* Item 481's last commit (the re-check's finding 1, HIGH, main's code: update-place, update-place* and store): a compound
   assignment whose value calls a function that changes the left operand, as gcc 15.2 at -O0 and -O2 and ci evaluate it:
   the value first, then the place, then its read (g += f() 103, not 10); an element whose index a call gives updated where
   the value's call left it (a[ix()] += f(): a[2]); a plain store's index taken before the value's call (a[n] = f(): a[1]);
   a bit-field's store reading its unit after the value's call, so the call's write to the unit's other field is kept
   (bf=fb, c-volatile's author's case). The re-check's r7-compound.c and two bit-field lines; its 25 lines are gcc's (the
   re-check's r7-compound.gcc) but g+=g+f: ci 110, gcc 203 (gcc reads the inner g after f, ci a scalar operand left to
   right: doc/c/SPEC.md §11.2's known choice, which c2r follows). Controls update-late (an update's value after its place
   and read: every += line), store-late (a store's place after the value, a bit-field's unit before it: a[n] = f(),
   a[ix()] = f(), bf=fb).
   c2r-run: equal */
#include <stdio.h>
static int g, a[3], n; static unsigned char gc; static double gd; static float fl; static long long ll; static char *gp, buf[64]; static struct { int x : 9; int y; } s; static volatile int gv; static _Bool gb;
static void in(void) { g = gv = s.x = s.y = a[1] = 7; a[2] = 70; gc = 7; gd = 7; fl = 7; ll = 7; gp = buf + 7; n = 1; gb = 0; }
static int f(void) { g = gv = s.x = s.y = a[1] = 100; gc = 100; gd = 100; fl = 100; ll = 100; gp = buf + 40; n = 2; gb = 1; return 3; }
static struct { unsigned a : 4, b : 4; } bf;
static int fb(void) { bf.b = 9; return 5; }
static int pset(int *q) { *q = 100; return 3; }
static int ix(void) { return n; }
static void vla(int k) { int w[k]; w[1] = 7; w[1] += pset(&w[1]); printf("vla %d\n", w[1]); }
#define R(EX) in(); EX; printf("%-14s %d %d %d %d %d %d %d %g %g %lld %d %d\n", #EX, g, gv, s.x, s.y, a[1], a[2], gc, gd, (double)fl, ll, (int)(gp - buf), gb);
int main(void) {
  R(g += f()) R(g -= f()) R(g *= f()) R(g /= f()) R(g <<= f()) R(g |= f()) R(gv += f()) R(s.x += f()) R(s.y += f()) R(a[1] += f()) R(a[ix()] += f()) R(gc += f()) R(gd += f()) R(fl *= f()) R(ll += f()) R(gp += f()) R(gb ^= f()) R(a[n] = f()) R(a[ix()] = f())
  int l = 7; l += pset(&l); printf("l %d\n", l); l = 7; int k = (l *= pset(&l)); printf("l %d %d\n", l, k); l = 7; printf("se %d\n", ({ int t = l; t += pset(&t); t; })); vla(3);
  bf.a = 1; bf.b = 2; bf.a = fb(); printf("bf=fb %d %d\n", bf.a, bf.b);
  bf.a = 1; bf.b = 2; bf.a += fb(); printf("bf+=fb %d %d\n", bf.a, bf.b);
  in(); int *q = &g; *q += f(); printf("*q %d\n", g); in(); g += g + f(); printf("g+=g+f %d\n", g);
  return 0;
}
