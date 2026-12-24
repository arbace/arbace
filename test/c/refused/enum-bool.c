/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* enum-bool-1224: what C23's enumeration over bool takes and refuses as a _Bool does (6.7.3.3, 6.7.2p5, 6.6). */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
enum eb : _Bool { F, T };
typedef enum eb eb;
enum other { O };
extern int xs[];
extern int wk __attribute__((weak));
int fn(void);
struct z { int a; } zz;
enum e1 : _Bool { A = 2 }; /* { dg-error "enumerator value outside the range of underlying type" } */
enum e2 : _Bool { B = 1, C }; /* { dg-error "overflow in enumeration values" } */
constexpr eb c1 = 2; /* { dg-error "not representable in type of object" } */
constexpr eb c2 = 1.0; /* { dg-error "not an integer constant expression" } */
constexpr eb c3 = nullptr; /* { dg-error "not an integer constant expression" } */
constexpr eb c4 = 1;
constexpr _Bool c5 = (void *)0; /* { dg-error "not an integer constant expression" } */
_Static_assert((eb)2 == 1); _Static_assert((eb)256 + (eb)0.5 == 2);
int arr[(eb)4 + 1]; _Static_assert(sizeof arr == 2 * sizeof (int));
enum q { Q = (eb)6 }; _Static_assert(Q == 1);
static eb s1 = xs;
static eb s2 = fn;
static eb s3 = (eb)xs;
static eb s4 = &wk; /* { dg-error "initializer element is not computable at load time" } */
static eb s5 = "a"; /* { dg-error "initializer element is not computable at load time" } */
static eb s6 = 1e400;
struct w { eb b : 2; }; /* { dg-error "width of .b. exceeds its type" } */
int f1(eb x) { return x; }
int f2(int *p) { return f1(p); }
int f3(enum other x) { return x; }
int f4(int *p) { return f3(p); } /* { dg-error "incompatible type for argument 1" } */
int f5(void) { return (eb)zz; } /* { dg-error "used struct type value where scalar is required" } */
int f6(void) { eb e = zz; return e; } /* { dg-error "incompatible types when initializing type .*eb. using type .struct z." } */
int f7(void) { eb x; __builtin_add_overflow(1, 1, &x); return x; } /* { dg-error "has pointer to enumerated type" } */
