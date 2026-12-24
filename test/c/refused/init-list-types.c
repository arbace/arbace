/* { dg-do compile } */
/* { dg-options "-std=gnu23" } */
/* A value that no conversion as by assignment takes to what it initializes, is assigned to, returned as or passed for (C23 6.5.17.2,
   6.7.11p13 and p23), gcc 15.2's errors: `struct T v = { u };` of a struct T u gives v.x the whole u, no int. The checker took each in
   silence and v.x was u's address (the Mac's llvm-diff; c-static-init-1223). The right ones beside them: test/c/run/init-list-values.c.
   Arbace's own, EPL-1.0. */
struct T { int x, y, z; }; struct S { struct T t; }; struct O { long a; char c; }; union V { int i; double d; };
struct P { int *p; int n; }; struct F { double d; _Bool b; }; struct N { struct T t; int k; }; struct A { int a[3]; }; enum E { e0 };
struct T u; union V uv; int arr[3]; int *ip; _Complex double cz; struct O o; double dd; void fn (void);
struct T v1 = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct S v2 = { (struct S) { { 1, 2, 3 } } }; /* { dg-error "incompatible types when initializing type.*struct S" } */
struct T v3 = { 1, u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct T v4 = { .y = u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
int a5[3] = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
int a6[3] = { [1] = u, 2 }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct T v7 = { uv }; /* { dg-error "incompatible types when initializing type.*union V" } */
union V v8 = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
union V v9 = { uv }; /* { dg-error "incompatible types when initializing type.*union V" } */
struct P v10 = { u, 1 }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct F v12 = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct F v13 = { 1.0, u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct F v14 = { ip }; /* { dg-error "incompatible types when initializing type" } */
struct N v15 = { 1, 2, u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct N v17 = { o }; /* { dg-error "incompatible types when initializing type.*struct O" } */
struct A v18 = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct A v19 = { (struct A) { { 1 } } }; /* { dg-error "incompatible types when initializing type.*struct A" } */
int a20[2][2] = { { u } }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct T a21[2] = { { u } }; /* { dg-error "incompatible types when initializing type.*struct T" } */
int s23 = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
int s24 = u; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct T s25 = 3; /* { dg-error "invalid initializer" } */
struct T s26 = o; /* { dg-error "invalid initializer" } */
int *p27 = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
int *p28[2] = { &u }; /* { dg-error "incompatible pointer type" } */
struct P v29 = { &dd }; /* { dg-error "incompatible pointer type" } */
struct P v30 = { 5 }; /* { dg-error "makes pointer from integer" } */
enum E e32[1] = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct F v35 = { fn }; /* { dg-error "incompatible types when initializing type" } */
double a36[2] = { ip }; /* { dg-error "incompatible types when initializing type" } */
float f39[1] = { uv }; /* { dg-error "incompatible types when initializing type.*union V" } */
_Complex double c40[1] = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct P v41 = { dd }; /* { dg-error "incompatible types when initializing type" } */
void (*fp42[1]) (void) = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct P v44 = { cz }; /* { dg-error "incompatible types when initializing type" } */
char s45[2][3] = { "ab", u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
struct T a48[] = { o }; /* { dg-error "incompatible types when initializing type.*struct O" } */
int g (void) {
  struct T w = u; struct O oo = o; double _Complex z = 0; struct P pp = { 0 };
  struct T l1 = { w }; /* { dg-error "incompatible types when initializing type.*struct T" } */
  int l2[2] = { 1, w }; /* { dg-error "incompatible types when initializing type.*struct T" } */
  struct T l3 = { .z = oo }; /* { dg-error "incompatible types when initializing type.*struct O" } */
  static struct T l4 = { u }; /* { dg-error "incompatible types when initializing type.*struct T" } */
  int l5 = (struct T) { u }.x; /* { dg-error "incompatible types when initializing type.*struct T" } */
  int l6 = ((int[2]) { w })[0]; /* { dg-error "incompatible types when initializing type.*struct T" } */
  struct N l7 = { w, w }; /* { dg-error "incompatible types when initializing type.*struct T" } */
  union V l8 = { w }; /* { dg-error "incompatible types when initializing type.*struct T" } */
  int l9 = { w }; /* { dg-error "incompatible types when initializing type.*struct T" } */
  int l10 = w; /* { dg-error "incompatible types when initializing type.*struct T" } */
  struct T l11 = 3; /* { dg-error "invalid initializer" } */
  struct T l12 = oo; /* { dg-error "invalid initializer" } */
  int l13[2] = { fn () }; /* { dg-error "void value not ignored" } */
  struct P l14 = { pp }; /* { dg-error "incompatible types when initializing type.*struct P" } */
  l9 = w; /* { dg-error "incompatible types when assigning to type.*struct T" } */
  w = oo; /* { dg-error "incompatible types when assigning to type.*struct O" } */
  w = 3; /* { dg-error "incompatible types when assigning to type" } */
  pp.p = w; /* { dg-error "incompatible types when assigning to type.*struct T" } */
  return w; /* { dg-error "incompatible types when returning type" } */
}
int h (int); int hh (void) { return h (u); } /* { dg-error "incompatible type for argument 1" } */
struct G { unsigned e[3]; } __attribute__ ((aligned (16))); void *memcpy (void *, const void *, unsigned long);
void al (void *out) {
  struct G a = { { 1, 2, 3 } }; struct { struct G g; int k; } in = { a, 4 };
  memcpy (out, &(struct G) { a }, 12); /* { dg-error "incompatible types when initializing type.*struct G" } */
  memcpy (out, &in, 12);
}
