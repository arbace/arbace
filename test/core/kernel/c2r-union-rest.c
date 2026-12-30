/* A union's bytes past the member its value is made from (c2r-union-empty-1226, SPEC §15.3): C's are zero for empty braces (C23 6.7.11), for a member
   an initializer leaves out and for a static, unspecified for a member named; Rust's were uninitialized, their read undefined, which LLVM
   makes a trap at opt-level 2 (gcc's pr19687). Printed zero for each. Arbace's own, EPL-1.0.
   c2r-run: equal
   c2r-text: let t: wide = wide { all: [0; 4] };
   c2r-text: c2r_u.c = v as i8;
   c2r-text: c2r_all_0: [0; 12] */
#include <stdio.h>
union wide { char c; int all[4]; };
struct gap { char c; int i; };
union holes { struct gap g; short s[5]; };
struct box { int before; union wide w; union holes h; };
static union wide first = { .c = 7 };
static const union wide fixed = { .c = 9 };
static struct box part = { 3 };
static int sum (const union wide *w) { int s = 0; for (int i = 0; i < 4; i++) s += w->all[i]; return s; }
static int count (const void *p, int n) { const unsigned char *b = p; int s = 0; while (n--) s += b[n] != 0; return s; }
static int empty (void) { union wide t = {}; return 4 * t.all[3] + 2 * t.all[1] + t.all[2]; }
static int named (int v) { union wide t = { .c = v }; return t.all[0] & 0xff; }
static int inside (int v) { struct box b = { v }; return b.before + sum (&b.w) + count (&b.h, sizeof b.h); }
static int none (void) { struct box b = {}; return sum (&b.w) + count (&b.h, sizeof b.h); }
static int rest (int v) { union wide a[3] = { [1] = { .all = { v, v, v, v } } }; return sum (&a[0]) + sum (&a[1]) + sum (&a[2]); }
static int literal (void) { const union wide *p = &(union wide) {}; return sum (p); }
static int holes (void) { union holes h = {}; return count (&h, sizeof h); }
int main (void)
{
  printf ("%d %d %d %d\n", empty (), named (5), inside (4), none ());
  printf ("%d %d %d\n", rest (2), literal (), holes ());
  printf ("%d %d %d %d\n", sum (&first), sum (&fixed), sum (&part.w), count (&part.h, sizeof part.h));
  return 0;
}
