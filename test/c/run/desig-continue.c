/* ci-run verdict: exit 0. The positional initializers after a designator (queue 826, after-tag 40): they go on with the
   next subobject after the one the designator names, at its innermost level (C11 6.7.9p17: "Initialization then continues
   forward in order, beginning with the next subobject after that described by the designator"), a designator's value for
   an aggregate starting its brace elision (6.7.9p20), a later designator starting again at the braces' level, a value
   given to an element already written writing only the subobject it reaches (6.7.9p19). ci went on at the outer level:
   `struct Q arr[2] = { [0].x = 1, 5 }` gave arr[1].x 5, where gcc gives arr[0].y 5.
   Expected values: C11 6.7.9's EXAMPLE 3, 5, 6, 9, 10, 11 and 12; and gcc 15.2's c-typeck.cc read for the rest
   (set_designator pushes an implicit level for each component of a path but the last and pops them at the next designator;
   push_init_level's find_init_member keeps a subobject's earlier value for an implicit level; process_init_element keeps
   the levels of a range's last index, so a GNU range `[0 ... 3].x = 7, 8` goes on in element 3). gcc's run is owed to the
   oracle tier (bin/ci record-ref --corpus ci-run --only desig-continue.c). Each case is checked twice, static and
   automatic, against a fully braced initializer of the same values; the program checks itself (abort on a difference), its
   output flushed before abort keeps every FAIL line. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
static int fails;
static void same(const char *what, const void *got, const void *want, size_t n, size_t ngot, size_t nwant) {
  if (ngot != nwant) { printf("FAIL %s: sizeof %zu, want %zu\n", what, ngot, nwant); fails++; return; }
  if (memcmp(got, want, n)) {
    const unsigned char *g = got, *w = want;
    size_t i = 0;
    while (g[i] == w[i]) i++;
    printf("FAIL %s: byte %zu is %u, want %u\n", what, i, g[i], w[i]);
    fails++;
  }
}
/* a case: its type, the initializer under test and the fully braced one, checked static and automatic */
#define CASE(name, T, dims, init, want) do { \
    static T s_##name dims = init; T a_##name dims = init; static T w_##name dims = want; \
    same(#name " (static)", s_##name, w_##name, sizeof w_##name, sizeof s_##name, sizeof w_##name); \
    same(#name " (automatic)", a_##name, w_##name, sizeof w_##name, sizeof a_##name, sizeof w_##name); \
  } while (0)
#define L(...) { __VA_ARGS__ }
#define EQ(x, v) do { if ((long long)(x) != (long long)(v)) { printf("FAIL %s: %lld, want %lld\n", #x, (long long)(x), (long long)(v)); fails++; } } while (0)

struct Q { int x, y, z; };
struct SA { int a[3]; int b; };
struct O { struct I { int b, c; } a; int d; };
struct AI { int B; int C[2]; };
struct P { struct { int x; int y; }; int z; };
struct R { struct P p; int w; };
struct BF { struct { int a : 3, b : 5; } p; int c; };
struct W { int a[3], b; };
/* a car of a train, what a load may be, and a tool's tag */
struct Car { short doors[4]; int wheels; };
union Load { double tons; struct Car car; char text[8]; };
struct Tag { char name[8]; int no; };
union U { struct { int a, b; } s; int c; };
struct UW { union U u; int z, z2; };
struct Q2 { int x, y; };
struct P2 { int a; struct Q2 p; };
struct K2 { int z; wchar_t L[4]; };
struct AI2 { int a; struct Q2 in; };
static struct Q2 mk(void) { struct Q2 q = { 3, 4 }; return q; }
enum { member_one, member_two };

int main(void) {
  /* arrays of structs: the value after [0].x is [0].y's (the reported case), and past the element the next one's */
  CASE(q1, struct Q, [2], L([0].x = 1, 5), L({ 1, 5, 0 }, { 0, 0, 0 }));
  CASE(q2, struct Q, [3], L([0].z = 1, 2, 3), L({ 0, 0, 1 }, { 2, 3, 0 }, { 0, 0, 0 }));
  /* structs of arrays */
  CASE(sa1, struct SA, [1], L([0].a[1] = 7, 8, 9), L({ { 0, 7, 8 }, 9 }));
  CASE(sa2, struct SA, [2], L([0].a = 4, 5, 6, 7, 8), L({ { 4, 5, 6 }, 7 }, { { 8, 0, 0 }, 0 }));
  /* nested member designators */
  CASE(o1, struct O, [1], L([0].a.b = 1, 2, 3), L({ { 1, 2 }, 3 }));
  CASE(o2, struct O, [2], L([0].a.c = 4, 5, 6), L({ { 0, 4 }, 5 }, { { 6, 0 }, 0 }));
  /* nested index designators */
  CASE(m1, int, [3][4], L([1][2] = 3, 4, 5), L({ 0 }, { 0, 0, 3, 4 }, { 5 }));
  /* a designator, then braces: they initialize the next subobject; a designator's own braces a whole subobject */
  CASE(b1, struct AI, [3], L([1].C = { 5 }, 6), L({ 0, { 0, 0 } }, { 0, { 5, 0 } }, { 6, { 0, 0 } }));
  CASE(b2, struct AI, [2], L([0] = { 1, { 2, 3 } }, 4), L({ 1, { 2, 3 } }, { 4, { 0, 0 } }));
  CASE(b3, struct AI, [2], L([0].B = 1, { 2, 3 }, 4), L({ 1, { 2, 3 } }, { 4, { 0, 0 } }));
  /* GNU's range designators: the value to each element, the elements after going on in the range's last */
  CASE(r1, int, [6], L([0 ... 3] = 1, 2), L(1, 1, 1, 1, 2, 0));
  CASE(r2, struct Q, [4], L([0 ... 2].x = 7, 8), L({ 7, 0, 0 }, { 7, 0, 0 }, { 7, 8, 0 }, { 0, 0, 0 }));
  CASE(r3, int, [3][3], L([0 ... 1][1] = 9, 10), L({ 0, 9, 0 }, { 0, 9, 10 }, { 0 }));
  CASE(r4, struct Q, [3], L([0 ... 1] = 4, 5), L({ 4, 0, 0 }, { 4, 5, 0 }, { 0, 0, 0 }));
  /* an anonymous structure's members (review 816's q3 and q4) */
  CASE(an1, struct P, [2], L([0].x = 1, 5), L({ { 1, 5 }, 0 }, { { 0, 0 }, 0 }));
  CASE(an2, struct R, [1], L([0].p.x = 1, 5, 6), L({ { { 1, 5 }, 6 }, 0 }));
  /* bit-fields */
  CASE(bf1, struct BF, [1], L([0].p.a = 1, 2, 3), L({ { 1, 2 }, 3 }));
  /* a later designator starts again at the braces' level */
  CASE(d1, struct Q, [3], L([0].y = 1, 2, [2].x = 3, 4), L({ 0, 1, 2 }, { 0, 0, 0 }, { 3, 4, 0 }));
  /* a value given to an element written before writes only what it reaches (6.7.9p19; gcc's find_init_member) */
  CASE(w1, struct Q, [1], L({ 1, 2, 3 }, [0].y = 9), L({ 1, 9, 3 }));
  CASE(w2, struct AI, [1], L({ 1, { 2, 3 } }, [0] = 9), L({ 9, { 2, 3 } }));
  CASE(w3, struct AI, [1], L({ 1, { 2, 3 } }, [0] = { 9 }), L({ 9, { 0, 0 } }));
  /* explicit braces take no earlier value (gcc's push_init_level calls find_init_member for an implicit level only,
     c-typeck.cc; 6.7.9p19): queue 826's review, w2, w5 and w6 */
  CASE(rw2, struct Q, [1], L([0].y = 9, [0] = { 1 }), L({ 1, 0, 0 }));
  CASE(rw5, struct Q, [2], L([0] = 9, 8, [0] = { 1 }), L({ 1, 0, 0 }, { 0 }));
  CASE(rw6, struct Q, [1], L({ 1, 2, 3 }, [0].y = 9, [0] = { 4 }), L({ 4, 0, 0 }));
  /* a union's other member: the earlier one not kept (find_init_member keeps a union's earlier value for the same member
     only): the review's w7 and w8; the same member kept */
  CASE(rw7, union U, [1], L([0].c = 5, [0].s.b = 7), L({ .s = { 0, 7 } }));
  CASE(rw8, struct UW, [1], L([0].u.c = 5, [0].u.s.b = 7), L({ { .s = { 0, 7 } }, 0, 0 }));
  CASE(rw9, union U, [1], L([0].s.a = 1, [0].s.b = 7), L({ .s = { 1, 7 } }));
  /* returning by position to a subobject written by brace elision writes a part: the implicit level keeps the earlier values
     (push_init_level's find_init_member; 6.7.9p19): queue 830's review, M2 */
  CASE(re1, struct AI2, [1], L({ .a = 1, 7, 8, .a = 2, 9 }), L({ 2, { 9, 8 } }));
  CASE(re2, int, [2][2], L(1, 2, 7, 8, [0] = 0, 9, 5), L({ 0, 9 }, { 5, 8 }));
  /* incomplete arrays: their size from where the elements end */
  { static struct Q t1[] = { [0].x = 1, 5 }; EQ(sizeof t1 / sizeof *t1, 1); EQ(t1[0].y, 5);
    static struct Q t2[] = { [1].y = 1, 2, 3 }; EQ(sizeof t2 / sizeof *t2, 3); EQ(t2[1].z, 2); EQ(t2[2].x, 3);
    static struct Q t3[] = { [1].z = 1 }; EQ(sizeof t3 / sizeof *t3, 2);
    struct AI t4[] = { [1].C = { 5 }, 6 }; EQ(sizeof t4 / sizeof *t4, 3); EQ(t4[2].B, 6);
    struct AI t5[] = { [1].C[0] = 5, 6, 7 }; EQ(sizeof t5 / sizeof *t5, 3); EQ(t5[1].C[1], 6); EQ(t5[2].B, 7);
    int t6[][3] = { [1][1] = 1, 2, 3 }; EQ(sizeof t6 / sizeof *t6, 3); EQ(t6[1][2], 2); EQ(t6[2][0], 3); }
  /* incomplete arrays given whole values for aggregates: an expression of the member's struct type, a compound literal, a
     prefixed string write the whole member (6.7.9p13, p14), and the elements after go on after it (p17): the review's F1,
     where ci counted one element and dropped the 5 */
  { static const struct Q2 q0 = { 1, 2 };
    struct P2 c1[] = { [0].p = q0, 5 }; EQ(sizeof c1 / sizeof *c1, 2); EQ(c1[0].p.y, 2); EQ(c1[1].a, 5);
    static struct P2 c1c[] = { [0].p = (struct Q2){ 1, 2 }, 5 }; EQ(sizeof c1c / sizeof *c1c, 2); EQ(c1c[0].p.y, 2); EQ(c1c[1].a, 5);
    struct P2 c1a[] = { [0].p = (struct Q2){ 1, 2 }, 5 }; EQ(sizeof c1a / sizeof *c1a, 2); EQ(c1a[1].a, 5);
    static struct K2 c2[] = { [0].L = L"ab", 5 }; EQ(sizeof c2 / sizeof *c2, 2); EQ(c2[0].L[1], L'b'); EQ(c2[1].z, 5);
    struct P2 c3[] = { 1, q0, 2, q0, 3, q0 }; EQ(sizeof c3 / sizeof *c3, 3); EQ(c3[2].a, 3); EQ(c3[2].p.y, 2);
    static struct Tag c4[] = { "ab", 1, "cd", 2 }; EQ(sizeof c4 / sizeof *c4, 2); EQ(c4[1].name[1], 'd'); EQ(c4[1].no, 2);
    struct P2 c5[] = { [0].p = mk(), 5, 6 }; EQ(sizeof c5 / sizeof *c5, 2); EQ(c5[1].a, 5); EQ(c5[1].p.x, 6);
    EQ(c5[1].p.y, 0); struct P2 c6[] = { [1].p = mk(), 7 }; EQ(sizeof c6 / sizeof *c6, 3); EQ(c6[2].a, 7); }

  /* C11 6.7.9, EXAMPLE 3: elided braces */
  CASE(ex3, int, [4][3], L(1, 3, 5, 2, 4, 6, 3, 5, 7), L({ 1, 3, 5 }, { 2, 4, 6 }, { 3, 5, 7 }));
  /* EXAMPLE 5 and EXAMPLE 11: the same array, by braces and by designators */
  { static struct W w5[] = { { 1 }, 2 }; static struct W w11[] = { [0].a = { 1 }, [1].a[0] = 2 };
    static struct W ww[] = { { { 1, 0, 0 }, 0 }, { { 2, 0, 0 }, 0 } };
    same("EXAMPLE 5", w5, ww, sizeof ww, sizeof w5, sizeof ww);
    same("EXAMPLE 11", w11, ww, sizeof ww, sizeof w11, sizeof ww); }
  /* EXAMPLE 6: three forms of one array */
  { static short q1[4][3][2] = { { 1 }, { 2, 3 }, { 4, 5, 6 } };
    static short q2[4][3][2] = { 1, 0, 0, 0, 0, 0, 2, 3, 0, 0, 0, 0, 4, 5, 6 };
    static short q3[4][3][2] = { { { 1 } }, { { 2, 3 } }, { { 4, 5 }, { 6 } } };
    same("EXAMPLE 6 (flat)", q2, q1, sizeof q1, sizeof q2, sizeof q1);
    same("EXAMPLE 6 (braced)", q3, q1, sizeof q1, sizeof q3, sizeof q1); }
  /* EXAMPLE 9 and EXAMPLE 10 */
  { const char *nm[] = { [member_two] = "member two", [member_one] = "member one" };
    EQ(sizeof nm / sizeof *nm, 2); EQ(strcmp(nm[0], "member one"), 0); EQ(strcmp(nm[1], "member two"), 0);
    struct { int quot, rem; } answer = { .quot = 2, .rem = -1 }; EQ(answer.quot, 2); EQ(answer.rem, -1); }
  /* EXAMPLE 12, MAX 10 and MAX 7 (the later values overriding) */
  CASE(ex12a, int, [10], L(1, 3, 5, 7, 9, [10 - 5] = 8, 6, 4, 2, 0), L(1, 3, 5, 7, 9, 8, 6, 4, 2, 0));
  CASE(ex12b, int, [7], L(1, 3, 5, 7, 9, [7 - 5] = 8, 6, 4, 2, 0), L(1, 3, 8, 6, 4, 2, 0));

  /* designators that go back and over what stands: each starts again at the array's level, the last value counts */
  CASE(back1, int, [8], L(7, [5] = 1, 2, [3] = 4, 6, 8, [0] = 9), L(9, 0, 0, 4, 6, 8, 2, 0));
  CASE(back2, int, [8], L([1 ... 6] = 5, 3, [3 ... 4] = 2, 1), L(0, 5, 5, 2, 2, 1, 5, 3));
  CASE(back3, struct SA, [3], L([0 ... 2].b = 6, [1].a = 1, 2, [2].a[1] = 3, 4, 5), L({ { 0 }, 6 }, { { 1, 2, 0 }, 6 }, { { 0, 3, 4 }, 5 }));
  /* a train's cars, each a load of one of three kinds: on inside a car's array, out of it into the car, and on to the next load's first member */
  { static union Load t1[3] = { [0].car.doors[2] = 5, 6, 7, 8.5, [2].text = "salt" };
    static union Load v1[3] = { { .car = { { 0, 0, 5, 6 }, 7 } }, { .tons = 8.5 }, { .text = { 's', 'a', 'l', 't' } } };
    static union Load t2[] = { [1 ... 2].car = { { 1, 2 }, 3 }, 4.25, [1].car.wheels = 9 };
    static union Load v2[4] = { { 0 }, { .car = { { 1, 2, 0, 0 }, 9 } }, { .car = { { 1, 2, 0, 0 }, 3 } }, { .tons = 4.25 } };
    static union Load t3[2] = { [0 ... 1].car.wheels = 4, [0].tons = 1.5 };
    static union Load v3[2] = { { .tons = 1.5 }, { .car = { { 0 }, 4 } } };
    same("loads, on inside a car", t1, v1, sizeof v1, sizeof t1, sizeof v1);
    same("loads, a range of cars", t2, v2, sizeof v2, sizeof t2, sizeof v2);
    same("loads, another kind", t3, v3, sizeof v3, sizeof t3, sizeof v3); }
  /* strings for a designated array, plain and wide: the string is the whole array's value, what follows goes on behind it, and one
     letter written later leaves the others; braces around a string write the whole array, its rest zero over a longer one */
  { static struct Tag g1[2] = { [0 ... 1].name = "kiln", 3, [0].name[1] = 'a', 'r', [0].no = 8 };
    static struct Tag h1[2] = { { { 'k', 'a', 'r', 'n' }, 8 }, { { 'k', 'i', 'l', 'n' }, 3 } };
    static struct Tag g2[2] = { [1] = { "oven", 5 }, [1].name = { "ax" }, [0].name = { "saw" }, 2 };
    static struct Tag h2[2] = { { { 's', 'a', 'w' }, 2 }, { { 'a', 'x' }, 5 } };
    static struct K2 g3[3] = { [0 ... 2].L = L"sun", [1].L[0] = L'r', [2] = { 6, { L"up" } }, [0].L = { L"o" } };
    static struct K2 h3[3] = { { 0, { L'o' } }, { 0, { L'r', L'u', L'n' } }, { 6, { L'u', L'p' } } };
    same("tags, a letter later", g1, h1, sizeof h1, sizeof g1, sizeof h1);
    same("tags, a string in braces", g2, h2, sizeof h2, sizeof g2, sizeof h2);
    same("wide letters", g3, h3, sizeof h3, sizeof g3, sizeof h3); }
  /* an overwritten element is dropped with its side effects (gcc's output_init_element, -Woverride-init-side-effects; C23
     6.7.11p20 leaves it unspecified): queue 830's review, L2 */
  { int rung = 0; int bells[4] = { [2] = ++rung, 40, [1 ... 2] = 6 };
    EQ(rung, 0); EQ(bells[0], 0); EQ(bells[1], 6); EQ(bells[2], 6); EQ(bells[3], 40); }

  printf("desig-continue: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
