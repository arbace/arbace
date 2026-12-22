/* CR4b's lvalue statements on Go values, and volatile objects held as Go values (doc/core/SPEC.md §14.4, CR4b-Q16; queue task
   822, review 803's L1, its fixtures rv-lv.c and rv-sw.c), a program of bin/core-kernel cgo-sample: each run must equal ci's.
   An lvalue as a statement reads its object once after its indices' effects (C 6.3.2.1, ci's builder's effect evaluation):
   a member or an element of a Go value is read into _ (Go refuses a variable declared and never used, and an index's i++
   under a member had been dropped), as crt memory's was (queue 803). A volatile object of the function whose address never
   leaves it stays a Go value, every access of the C text a Go access (CR4b-Q16 (a)). Before 822: goi's "declared and not
   used" for member, elem, grid and vstruct, and member_index's i++ lost. */
#include <stdio.h>

struct S { int f; int a[4]; };

/* a member of a struct held as a Go value */
static int member(void) { struct S u = { 1, { 0 } }; u.f; return 2; }

/* an element of a member, its index's effect kept */
static int member_index(void) { int i = 0; struct S u = { 0, { 0 } }; u.a[i++]; return i; }

/* an element of a two-dimensional array */
static int grid(void) { int i = 0; int m[2][3] = { { 0 } }; m[i++][0]; m[1][i++]; return i; }

/* an element of an array of structs, through two indices */
static int elem(int k) { struct S v[3] = { { 1, { 2 } } }; int i = k; v[i++].a[2]; v[1].a[i++]; return i; }

/* volatile objects held as Go values: a struct, a scalar, an array; each access kept */
static int vstruct(void) {
  volatile struct S s = { 1, { 2, 3, 4, 5 } };
  volatile int x = 7;
  volatile int va[3] = { 1, 2, 3 };
  int i = 0;
  s.f;
  s.a[i++];
  va[i++];
  x;
  x = x + s.f;
  return x * 10 + i;
}

/* the same lvalue statements through crt memory (an address taken): read once, as before */
static int through_memory(void) {
  int arr[5] = { 1, 2, 3, 4, 5 };
  int *p = arr;
  int i = 0;
  struct S t = { 1, { 2, 3, 4, 5 } };
  struct S *ps = &t;
  *p++;
  arr[i++];
  t.a[i++];
  ps->a[i++];
  return (int)(p - arr) * 100 + i;
}

int main(void) {
  printf("member %d member_index %d grid %d elem %d\n", member(), member_index(), grid(), elem(0));
  printf("vstruct %d through_memory %d\n", vstruct(), through_memory());
  return 0;
}
