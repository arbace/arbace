/* kernel-random-1226 (doc/core/SPEC.md §15.66): an __auto_type object's initializer means the outer object of its name, a file's, a
   parameter, a local, a static one: Rust's let has it so too, a declared zero that is then assigned has not. Arbace's own, EPL-1.0. */
/* c2r-mutant: auto-outer */
/* c2r-mutant: auto-own */
extern void out(long);
int kept = 40; static long moves = 9; struct pt { int x; long y; }; static struct pt here = { 3, 4 };
int file(int n) { __auto_type kept = kept; kept += n; return kept; }
long bump(int n) { __auto_type moves = moves++; return moves + n; }
long whole(int n) { __auto_type here = here; here.x += n; { __auto_type here = &here; here->y = 8; } return here.x * here.y; }
long param(int n) { { __auto_type n = n * 2L; out(n); n = 3; } return n; }
int local(int n) { int v = n; { __auto_type v = v + 1; v++; out(v); { __auto_type v = &v; *v += 4; } out(v); } return v; }
int place(int n) { int v = n; { __auto_type v = &v; *v += 5; { __auto_type v = *v; v++; out(v); } } return v; }
int inner(int n) { int v = n; { __auto_type v = ({ v++; if (v > 1) goto l; v += 5; l: ; v * 2; }); v += 100; out(v); } return v; }
int loop(int n) { int v = n; for (__auto_type v = v + 1; v < 4; v++) out(v); return v; }
int again(int n) { int v = n; top: ; { __auto_type v = v + 1; __auto_type p = &v; ++*p; out(v); if (v > 40) return 1; } if ((v += 20) < 60) goto top; return v; }
int held(int n) { int v = n; { const __auto_type v = v; out(v); { const __auto_type v = v + 1; out(v); } } return v; }
int arm(int n) { int v = n; switch (n) { case 0: { __auto_type v = v + 3; out(v); if (v) goto m; } case 1: { __auto_type v = v - 3; out(v); } m: ; } return v; }
int row(int n) { int v[3] = { n, 2, 3 }; { __auto_type v = v; v[1] = 9; v++; out(*v); } return v[1]; }
int size(int n) { long v = n; { __auto_type v = (int)sizeof(v); v += n; out(sizeof(v)); return v; } }
