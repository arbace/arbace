/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-constraints-1224: designators outside their arrays, constexpr's values, arrays too large, static assertions (C23 6.7.2, 6.7.7.3, 6.7.11, 6.7.12). */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
extern int gi; struct T { int a[2]; struct { int v[2]; int w[4]; } b[2]; }; enum { I0, I1, IN }; struct F { bool b; unsigned c : 3; int d : 3; }; struct P { int *r; };
int a1[2] = {[2] = 1}; /* { dg-error "array index in initializer exceeds array bounds" } */
int a2[2] = {[-1] = 1}; /* { dg-error "array index in initializer exceeds array bounds" } */
int a3[3] = {[2 ... 0] = 1}; /* { dg-error "empty index range in initializer" } */
int a4[2][3] = {{1}, {[3] = 1}}; /* { dg-error "array index in initializer exceeds array bounds" } */
struct T a5 = {.a[2] = 3}; /* { dg-error "array index in initializer exceeds array bounds" } */
struct T a6 = {.b[1].w[4] = 3}; /* { dg-error "array index in initializer exceeds array bounds" } */
void a7(void) { int *p = (int[2]){[2] = 1}; } /* { dg-error "array index in initializer exceeds array bounds" } */
const char *b1[IN] = {[I0] = "a", [I1] = "b"}; int b2[] = {[IN] = 1, [I0 ... I1] = 3};
int b3[2][3] = {[1][2] = 4, [0] = {[2] = 1}, [0 ... 1] = {1}, {2}}; int b4[2][3] = {1, 2, 3, {[2] = 1}};
struct T b5 = {.b[1].v[1] = 3, .b[1].w[3] = 2, .b[0] = {.v = {1}}}; struct { int n; int a[]; } b6 = {1, {[3] = 1}};
struct { int v[2]; int w[4]; } b7 = {1, 2, {[3] = 1}}; struct { struct { int a; int v[2]; }; int w; } b8 = {.v[1] = 1, .w = 2};
struct { int v[2]; int w[2]; int u[4]; } c9 = {.w = {1}, {[3] = 1}};
int b9[] = {}; int c0(void) { int y[] = {}; return sizeof b9 + sizeof y; } static_assert(sizeof ((int[]){}) == 0);
constexpr int *c1 = &gi; /* { dg-error ".constexpr. pointer initializer is not null" } */
constexpr const char *c2 = "abc"; /* { dg-error ".constexpr. pointer initializer is not null" } */
constexpr struct F c3 = {1, 8}; /* { dg-error ".constexpr. initializer not representable in type of object" } */
constexpr bool c4 = 2; /* { dg-error ".constexpr. initializer not representable in type of object" } */
constexpr int *d1 = 0; constexpr void *d2 = nullptr; constexpr struct P d3 = {0}; constexpr struct F d4 = {1, 7, -4};
int e1[0x7fffffffffffffff]; /* { dg-error "size of array .e1. exceeds maximum object size" } */
char e2[9223372036854775807];
static_assert(gi); /* { dg-error "expression in static assertion is not constant" } */
constexpr int f1 = 1; static_assert(f1); static_assert(__builtin_constant_p(gi) == 0); static_assert(((char *)&((struct T *)0)->b - (char *)0) == 8);
