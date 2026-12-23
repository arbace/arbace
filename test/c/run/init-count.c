/* ci-run verdict: exit 0. An unsized array's element count from its initializer (queue 830, after-tags 49 and 50): the
   checker counted with a walk of its own (check.ae's init-count and its `per`), apart from the builder's, and the two
   disagreed: a GNU vector member counted as one scalar (49: 3 elements where gcc gives 2), a union counted as one scalar
   (50: `union U c[] = { [0].s.a = 1, 2, 3 }` 3 where gcc gives 2). Now one walker serves both, so the count is the builder's
   highest index plus one. Expected values: C23 6.7.11 (C11 6.7.9) p17 (the elements after a designator go on after the
   subobject it names), p20 (brace elision: an aggregate's member takes as many values as it has scalars), p22 (an array of
   unknown size has as many elements as its largest indexed element plus one) and p17 again (a union's initializer without a
   designator is its first named member's); a vector takes brace elision lane by lane (gcc 15.2's c-typeck.cc,
   process_init_element pushing into a vector, as 826's review p9 read it). Each case a positional and a designated variant.
   gcc's run is owed to the oracle tier (bin/ci record-ref --corpus ci-run --only init-count.c). The program checks itself
   (abort on a difference), its output flushed first. */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
typedef int v4si __attribute__((vector_size(16)));
struct SV { int k; v4si v; int z; };
union U { struct { int a, b; } s; int c; };
struct V { union U u; int z; };
struct UV { union { v4si v; int c; } u; int z; };
/* queue 830's review: H1 (a string starting a structure's brace elision), H2 (a statement expression's own name), M1 (casts
   to qualified, enumerated and typeof types, offsetof, a builtin): each a scalar for the element's first member */
struct T { const char *name; int v; };
struct H { char I[6]; int J; };
struct P { int a, b; };
struct Q4 { int a, b, c, d; };
enum E { E0, E1 };
struct P gq;
static int fails;
#define EQ(x, v) do { long long g_ = (long long)(x), w_ = (long long)(v); \
    printf("%s: %lld\n", #x, g_); if (g_ != w_) { printf("FAIL %s: %lld, want %lld\n", #x, g_, w_); fails++; } } while (0)
#define N(a) (sizeof a / sizeof *a)
int main(void) {
  /* 49: a vector member takes its four lanes (p20): k, v[0..3], z, then the next element's k */
  static struct SV v1[] = { 0, 1, 2, 3, 4, 5, 6 };
  EQ(N(v1), 2); EQ(v1[0].v[3], 4); EQ(v1[0].z, 5); EQ(v1[1].k, 6);
  static struct SV v2[] = { [0].v = 1, 2, 3, 4, 5, 6 };
  EQ(N(v2), 2); EQ(v2[0].v[0], 1); EQ(v2[0].z, 5); EQ(v2[1].k, 6);
  struct SV v3[] = { [0].k = 9, 1, 2, 3, 4, 5 };
  EQ(N(v3), 1); EQ(v3[0].v[3], 4); EQ(v3[0].z, 5);
  /* 50: a union takes its first named member (p17), a structure of two: s.a, s.b, then the next element */
  static union U u1[] = { 1, 2, 3 };
  EQ(N(u1), 2); EQ(u1[0].s.b, 2); EQ(u1[1].s.a, 3);
  static union U u2[] = { [0].s.a = 1, 2, 3 };
  EQ(N(u2), 2); EQ(u2[0].s.b, 2); EQ(u2[1].s.a, 3);
  /* another member by a designator: the union is done after it (p17), the next value is the next element's */
  static union U u3[] = { [0].c = 7, 8 };
  EQ(N(u3), 2); EQ(u3[0].c, 7); EQ(u3[1].s.a, 8);
  /* a structure holding a union: u.s.a, u.s.b, z, all in one element */
  static struct V s1[] = { 1, 2, 3 };
  EQ(N(s1), 1); EQ(s1[0].u.s.b, 2); EQ(s1[0].z, 3);
  static struct V s2[] = { [0].u.s.a = 1, 2, 3 };
  EQ(N(s2), 1); EQ(s2[0].u.s.b, 2); EQ(s2[0].z, 3);
  static struct V s3[] = { [0].u.s.b = 1, 2, 3 };
  EQ(N(s3), 2); EQ(s3[0].z, 2); EQ(s3[1].u.s.a, 3);
  /* a union whose first member is a vector: its lanes, then z */
  static struct UV w1[] = { 1, 2, 3, 4, 5, 6 };
  EQ(N(w1), 2); EQ(w1[0].u.v[3], 4); EQ(w1[0].z, 5); EQ(w1[1].u.v[0], 6);
  static struct UV w2[] = { [0].u.c = 1, 2, 3 };
  EQ(N(w2), 2); EQ(w2[0].z, 2); EQ(w2[1].u.v[0], 3);
  /* H1: "a" is the pointer member name, "ab" the array I (6.7.9p14 under p20): one element per two values */
  static struct T t1[] = { "a", 1, "b", 2 };
  EQ(N(t1), 2); EQ(t1[1].v, 2); EQ(t1[1].name[0], 'b');
  struct T t2[] = { "a", 1, "b", 2 };
  EQ(N(t2), 2); EQ(t2[1].v, 2);
  static struct T t3[] = { [0].name = "a", 1, "b", 2 };
  EQ(N(t3), 2); EQ(t3[1].v, 2);
  static struct H h1[] = { "ab", 1 };
  EQ(N(h1), 1); EQ(h1[0].J, 1); EQ(h1[0].I[1], 'b');
  static struct H h2[] = { "ab", 1, "cd", 2, "ef", 3 };
  EQ(N(h2), 3); EQ(h2[2].J, 3); EQ(h2[2].I[0], 'e');
  static struct H h3[] = { [0].I = "ab", 1, "cd", 2 };
  EQ(N(h3), 2); EQ(h3[1].J, 2);
  /* H2: the statement expression's gq is its own int, not the file's struct P */
  struct P c5[] = { ({ int gq = 5; gq; }), 6 };
  EQ(N(c5), 1); EQ(c5[0].a, 5); EQ(c5[0].b, 6);
  /* M1: scalars by their casts' types */
  static struct P c1[] = { (enum E)1, 2 };
  EQ(N(c1), 1); EQ(c1[0].b, 2);
  static struct P c3[] = { (const int)1, 2 };
  EQ(N(c3), 1); EQ(c3[0].b, 2);
  static struct P c4[] = { offsetof(struct P, b), 2 };
  EQ(N(c4), 1); EQ(c4[0].a, 4);
  struct P c7[] = { __builtin_expect(1, 1), 2 };
  EQ(N(c7), 1); EQ(c7[0].b, 2);
  struct P c9[] = { (typeof(1))1, 2 };
  EQ(N(c9), 1); EQ(c9[0].b, 2);
  static struct Q4 c14[] = { (const int)1, (const int)2, (const int)3, (const int)4 };
  EQ(N(c14), 1); EQ(c14[0].d, 4);
  /* a member's designator ends an array whose braces are elided, short of its last element (core-diff-1223, doc/core/SPEC.md §50) */
  struct D { int m0, a[4]; long b[3]; int c; } d1 = { .c = 1, .b[1] = fails + 2, .a = { 7 }, .m0 = 5 };
  EQ(d1.m0, 5); EQ(d1.a[0], 7); EQ(d1.a[3], 0); EQ(d1.b[0], 0); EQ(d1.b[1], 2); EQ(d1.b[2], 0); EQ(d1.c, 1);
  static struct D d2[] = { [1].b[0] = 3, 4, [1].a[2] = 5, 6, 8, [0].c = 9 };
  EQ(N(d2), 2); EQ(d2[1].b[1], 4); EQ(d2[1].a[3], 6); EQ(d2[1].b[0], 8); EQ(d2[0].c, 9);
  printf("init-count: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
