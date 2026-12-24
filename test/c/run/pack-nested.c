/* ci-run verdict: exit 0. Records nested in packed ones: a record defined under no #pragma pack keeps its own size, padding and members' offsets where a packed one holds
   it, and lies there at the pack's alignment; one defined among the packed members takes the pack; a packed one keeps its layout in a record
   outside. Sizes, alignments and offsets are gcc 15.2's (cpp-pack-1223). */
#include <stdio.h>
#include <stddef.h>
typedef struct { char a; int b; } In; typedef struct { char a; long b; } __attribute__((aligned(16))) Al; typedef union { char c; double d; } Un; typedef int A8 __attribute__((aligned(8)));
#pragma pack(push, 1)
struct o1 { char c; In i; char d; }; struct o2 { char c; Al x; char d; }; struct o3 { char c; In i[3]; Un u; short s; }; struct o4 { char c; struct { char a; int b; } n; In m; };
union o5 { char c; In i; Al x; }; struct o6 { In i; char c; } __attribute__((aligned(4))); struct o7 { char c; union { In i; char q; }; char d; }; struct o8 { char c; A8 v; In *p; char d; };
#pragma pack(2)
struct p1 { char c; In i; char d; }; struct p2 { char c; Al x; char d; }; struct p3 { char c; struct o1 k; int e; }; struct p4 { char c; _Alignas(16) char v; In i; };
#pragma pack(pop)
struct q1 { char c; struct o1 k; int e; }; struct q2 { char c; struct p1 k; struct o4 n; In i; }; struct q3 { struct o6 k; char c; struct o6 l; };
struct __attribute__((packed)) r1 { char c; In i; Al x; }; struct r2 { char c; In i __attribute__((packed)); Al x __attribute__((packed)); char d; };
static int bad;
#define W(...) { __VA_ARGS__ }
#define S(T, w, ...) { size_t v[] = { sizeof(T), _Alignof(T), __VA_ARGS__ }, e[] = w; for (int k = 0; k < sizeof v / sizeof *v; k++) if (v[k] != e[k]) bad++, printf("BAD %s: number %d is %zu, gcc's %zu\n", #T, k, v[k], e[k]); }
#define O(T, m) offsetof(T, m)
int main(void) {
  S(struct o1, W(10, 1, 1, 5, 9), O(struct o1, i), O(struct o1, i.b), O(struct o1, d))
  S(struct o2, W(18, 1, 1, 9, 17), O(struct o2, x), O(struct o2, x.b), O(struct o2, d))
  S(struct o3, W(35, 1, 21, 25, 33), O(struct o3, i[2].b), O(struct o3, u), O(struct o3, s))
  S(struct o4, W(14, 1, 2, 10), O(struct o4, n.b), O(struct o4, m.b))
  S(union o5, W(16, 1, 8), O(union o5, x.b))
  S(struct o6, W(12, 4, 8), O(struct o6, c))
  S(struct o7, W(10, 1, 5, 9), O(struct o7, i.b), O(struct o7, d))
  S(struct o8, W(14, 1, 1, 5, 13), O(struct o8, v), O(struct o8, p), O(struct o8, d))
  S(struct p1, W(12, 2, 6, 10), O(struct p1, i.b), O(struct p1, d))
  S(struct p2, W(20, 2, 2, 18), O(struct p2, x), O(struct p2, d))
  S(struct p3, W(16, 2, 6, 12), O(struct p3, k.i.b), O(struct p3, e))
  S(struct p4, W(12, 2, 2, 4), O(struct p4, v), O(struct p4, i))
  S(struct q1, W(16, 4, 1, 12), O(struct q1, k), O(struct q1, e))
  S(struct q2, W(36, 4, 2, 14, 28), O(struct q2, k), O(struct q2, n), O(struct q2, i))
  S(struct q3, W(28, 4, 12, 16), O(struct q3, c), O(struct q3, l))
  S(struct r1, W(25, 1, 5, 17), O(struct r1, i.b), O(struct r1, x.b))
  S(struct r2, W(26, 1, 5, 9, 25), O(struct r2, i.b), O(struct r2, x), O(struct r2, d))
  struct o3 v = { 1, { { 2, 3 }, { 4, 5 }, { 6, 7 } }, { .d = 1.5 }, 9 }; struct q2 w = { 1, { 2, { 3, 4 }, 5 }, { 6, { 7, 8 }, { 9, 10 } }, { 11, 12 } }; In *p = &w.i; w.n.m = v.i[1]; v.i[0] = w.k.i; *p = v.i[2];
  if (v.i[0].a != 3 || v.i[0].b != 4 || v.i[2].b != 7 || v.u.d != 1.5 || v.s != 9 || w.k.i.b != 4 || w.k.d != 5 || w.n.m.a != 4 || w.n.m.b != 5 || w.i.b != 7) bad++, puts("BAD values");
  return bad != 0;
}
