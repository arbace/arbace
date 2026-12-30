/* kernel-random-1226: object-auto-outer.c's functions, a program: cgo and ci on the outer object of an __auto_type object's name
   (doc/core/SPEC.md §15.66). Arbace's own, EPL-1.0. */
#include <stdio.h>
static void out(long v) { printf(" %ld", v); }
int kept = 40; static long moves = 9; struct pt { int x; long y; }; static struct pt here = { 3, 4 };
static int file(int n) { __auto_type kept = kept; kept += n; return kept; }
static long bump(int n) { __auto_type moves = moves++; return moves + n; }
static long whole(int n) { __auto_type here = here; here.x += n; { __auto_type here = &here; here->y = 8; } return here.x * here.y; }
static long param(int n) { { __auto_type n = n * 2L; out(n); n = 3; } return n; }
static int local(int n) { int v = n; { __auto_type v = v + 1; v++; out(v); { __auto_type v = &v; *v += 4; } out(v); } return v; }
static int place(int n) { int v = n; { __auto_type v = &v; *v += 5; { __auto_type v = *v; v++; out(v); } } return v; }
static int inner(int n) { int v = n; { __auto_type v = ({ v++; if (v > 1) goto l; v += 5; l: ; v * 2; }); v += 100; out(v); } return v; }
static int loop(int n) { int v = n; for (__auto_type v = v + 1; v < 4; v++) out(v); return v; }
static int again(int n) { int v = n; top: ; { __auto_type v = v + 1; __auto_type p = &v; ++*p; out(v); if (v > 40) return 1; } if ((v += 20) < 60) goto top; return v; }
static int held(int n) { int v = n; { const __auto_type v = v; out(v); { const __auto_type v = v + 1; out(v); } } return v; }
static int arm(int n) { int v = n; switch (n) { case 0: { __auto_type v = v + 3; out(v); if (v) goto m; } case 1: { __auto_type v = v - 3; out(v); } m: ; } return v; }
static int row(int n) { int v[3] = { n, 2, 3 }; { __auto_type v = v; v[1] = 9; v++; out(*v); } return v[1]; }
static int size(int n) { long v = n; { __auto_type v = (int)sizeof(v); v += n; out(sizeof(v)); return v; } }
int main(void) {
  for (int i = 0; i < 3; i++) {
    printf("%d %ld %ld", file(i), bump(i), whole(i)); printf(" = %ld", param(i)); printf(" = %d", local(i)); printf(" = %d", place(i));
    printf(" = %d", inner(i)); printf(" = %d", loop(i)); printf(" = %d", again(i)); printf(" = %d", held(i)); printf(" = %d", arm(i));
    printf(" = %d", row(i)); printf(" = %d\n", size(i));
  }
  return 0;
}
