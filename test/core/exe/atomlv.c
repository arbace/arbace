/* Every way C writes and reads an _Atomic object (the review of c-atomics-1222, F1: a store by subscript was a plain one): each
   function at_NAME makes the accesses of its object atomic, those of plain NAME none. The status is 0 when every value is right.
   native-exe-sample builds the nodes again from this file: at_'s functions have atomic nodes for the objects alone, as recorded. */
typedef _Atomic int ai;
struct s { char c; ai m; ai a[3]; struct { ai in[2]; } n; int plain; };
union u { ai a[2]; long l; };
struct pair { int x, y; };
static ai g, arr[4], two[2][3];
static _Atomic long big[2];
static _Atomic double d[2];
static _Atomic float f[2];
static _Atomic _Bool b[2];
static _Atomic unsigned char uc[4];
static _Atomic short sh[2];
static int *_Atomic pp[2];
static struct { char c; _Atomic(struct pair) ps[2]; } hold;
static _Atomic _BitInt(13) bi[2];
static int plain[4];
static struct s ss, sa[2];
static union u uu;

int at_subscript(int i, int v) { arr[0] = v; arr[i] = v + 1; i[arr] = v + 2; two[1][i] = v; return arr[0] + arr[1] + two[1][1]; }
int at_pointer(ai *p, int i, int v) { p[i] = v; *(p + i + 1) = v; *p = v; return p[i] + p[i + 1] + *p; }
int at_row(ai (*p)[3], int i, int v) { p[1][i] = v; (*p)[i] = v; return p[1][i] + (*p)[i]; }
int at_member(struct s *p, int i, int v) { p->m = v; p->a[i] = v; p->n.in[i] = v; (*p).a[2] = v; ss.a[i] = v; ss.m = v; sa[i].a[1] = v; return p->m + p->a[i] + p->n.in[i] + p->a[2] + ss.a[i] + ss.m + sa[i].a[1]; }
int at_union(union u *p, int i, int v) { p->a[i] = v; uu.a[0] = v; return p->a[i] + uu.a[0]; }
int at_compound(int i, int v) { arr[i] += v; arr[i] -= 1; arr[i] *= 2; arr[i] <<= 1; arr[i]++; --arr[i]; ss.a[i] |= 1; ss.n.in[i] ^= 3; return arr[i]; }
int at_chain(int i, int v) { int x = arr[0] = arr[i] = v; return x + (arr[2] = v); }
int at_choice(int c, int v) { *(c ? &arr[0] : &g) = v; (c ? arr : ss.a)[1] = v; (0, arr)[2] = v; return *(c ? &arr[0] : &g) + (0, arr[1]) + arr[2]; }
int at_types(int i) {
  int *q = &plain[1]; struct pair z = { 3, 4 };
  big[i] = 1L << 40; d[i] = 2.5; f[i] = 1.5f; b[i] = 7; uc[i] = 300; sh[i] = -2; pp[i] = q; pp[i]++; hold.ps[i] = z; bi[i] = 100; d[i] += 1; b[i] = b[i]; uc[i]++;
  struct pair w = hold.ps[i];
  return (_Alignof(_Atomic(struct pair)) == 8) + (big[i] == 1L << 40) + (d[i] == 3.5) + (f[i] == 1.5f) + (b[i] == 1) + (uc[i] == 45) + (sh[i] == -2) + (pp[i] == q + 1) + (w.x + w.y) + (bi[i] == 100);
}
int at_local(int i, int v) { ai l[3] = { 1, 2, 3 }; ai *p = l; l[i] = v; p[2] = v; l[0] += l[i]; return l[0] + l[1] + l[2]; }
int at_vla(int n, int v) { ai l[n]; l[0] = v; l[n - 1] = v; return l[0] + l[n - 1]; }
int at_literal(int i, int v) { ai *p = (ai[2]) { 1, 2 }; p[i] = v; ((ai[2]) { 1, 2 })[i] = v; return p[0] + p[1]; }
int at_typeof(int i, int v) { __typeof__(arr[0]) l[2] = { 0 }; l[i] = v; __auto_type p = &arr[i]; *p = v; p[1] = v; return l[i] + *p + p[1]; }
int plain_elements(int i, int v) { plain[i] = v; plain[0] += v; sa[i].plain = v; (&sa[i])->plain++; return plain[i] + sa[i].plain; }

int main(void) {
  int e = 0;
  e |= at_subscript(1, 5) != 5 + 7 + 5;
  e |= at_pointer(arr, 1, 6) != 18;
  e |= at_row(two, 2, 4) != 8;
  e |= (at_member(&sa[1], 1, 3) != 21) << 1;
  e |= (at_union(&uu, 1, 3) != 6) << 1;
  arr[1] = 10;
  e |= (at_compound(1, 5) != 56) << 2;
  e |= (at_chain(1, 5) != 10) << 2;
  e |= (at_choice(1, 5) != 15) << 3;
  e |= (at_types(1) != 16) << 4;
  e |= (at_local(1, 5) != 16) << 5;
  e |= (at_vla(3, 5) != 10) << 5;
  e |= (at_literal(1, 5) != 6) << 5;
  e |= (at_typeof(1, 5) != 15) << 6;
  e |= (plain_elements(1, 5) != 11) << 6;
  return e;
}
