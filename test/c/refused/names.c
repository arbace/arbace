/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-constraints-1224: names declared twice, a tag of two kinds, incomplete parameters and results, declarations without a type (C23 6.7.1 to 6.7.3, 6.9.2). */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
struct T { int a; double d; }; struct T1 { int a; }; struct T2 { int a; }; struct T3 { int a; }; struct X; extern struct X xo; void g0(struct X);
struct A1 { int a; int a; }; /* { dg-error "duplicate member .a." } */
struct A2 { int a; struct { int a; }; }; /* { dg-error "duplicate member .a." } */
struct A3 { int a; struct { int b; union { int c; float d; }; }; int e : 2, : 3, : 0; struct { int a; } f; };
void b1(int a, int a) { } /* { dg-error "redefinition of parameter .a." } */
void b2(int a, int a); /* { dg-error "redefinition of parameter .a." } */
int b3(int a, int (*g)(int a), int b) { int c = a; { int a = 2; c += a; } return c; }
union T1 *c1; /* { dg-error ".T1. defined as wrong kind of tag" } */
union T2 { int a; }; /* { dg-error ".T2. defined as wrong kind of tag" } */
void c2(void) { union T3 *p; } /* { dg-error ".T3. defined as wrong kind of tag" } */
void c3(void) { union T; union T *p; }
void c4(void) { union T { int a; } x; enum X { x1 }; }
void c5(void) { struct T x; x.a = 1; struct T { long q; } r; r.q = 2; }
void d1(struct X x) { } /* { dg-error "parameter 1 ..x.. has incomplete type" } */
struct X d2(void) { } /* { dg-error "return type is an incomplete type" } */
void d3(void) { g0(xo); } /* { dg-error "undefined type .struct X.|incomplete" } */
struct Y; struct Y d4(void); void d5(struct Y); struct Y { int a; }; struct Y d4(void) { return (struct Y){1}; }
int d6(int a[], int b(void), int c[2][3]) { return a[0] + b() + c[1][2]; }
const e1; /* { dg-error "type defaults to .int. in declaration of .e1." } */
static e2 = 1; /* { dg-error "type defaults to .int. in declaration of .e2." } */
e3(void) { return 1; } /* { dg-error "return type defaults to .int." } */
int e4(const x) { return x; } /* { dg-error "type defaults to .int. in declaration of .x." } */
int e5(void) { static x = 1; return x; } /* { dg-error "type defaults to .int. in declaration of .x." } */
int e6(a, b); /* { dg-error "parameter names .without types. in function declaration" } */
int e7(void) { auto x = 1; const auto y = 2; static auto z = 3; return x + y + z; }
typedef int I; int e8(I); int e9(I, I x); const int f1, *f2; unsigned f3; long f4; signed f5;
