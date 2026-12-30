/* kernel-random-2-1226 (doc/core/SPEC.md §15.3): a structure Rust cannot lay out as C does (a member aligned to 16 in one that is
   packed) refuses each function that reads it, one whose first form is refused and whose second (D, §15.2) is tried too: the unit is
   printed without it. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an alignment of 16 inside a packed struct */
/* c2r-left: twice again */
/* c2r-statics: odd */
/* c2r-mutant: layout-memo */
extern void out(long);
struct odd { char a; struct { unsigned b; } __attribute__((aligned(16))); long c; } __attribute__((packed, aligned(8)));
struct odd odd = { 1, 2, 3 };
int twice(int n) { int x = ({ switch (n) { default: if (odd.a) return 2; out(1); break; case 1: ; } n; }); return x; }
int again(int n) { return odd.c + n; }
int plain(int n) { out(n); return n + 1; }
