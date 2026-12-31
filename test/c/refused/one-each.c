/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* silent-left-1224: twenty rules the checker lacked, found by asking it and gcc 15.2 of one program for each limit our documents name
   as silent; every rule beside its neighbours, those without a dg-error taken by gcc.  */
struct X; extern int gi; typedef const int CI; typedef int CA[3];
void a1(int a[*]) { (void)a; } /* { dg-error "..... not allowed in other than function prototype scope" } */
void a2(int a[*]);
void a3(int (*a)[*]) { (void)a; } /* { dg-error "..... not allowed in other than function prototype scope" } */
void a4(int a[*][3]) { (void)a; } /* { dg-error "..... not allowed in other than function prototype scope" } */
void a5(int f(int b[*])) { (void)f; }
int a6(int n, int a[n]) { return a[0]; }
void a7(void (*p)(int [*])) { (void)p; }
void a8(int n, int a[n][*]) { (void)a; } /* { dg-error "..... not allowed in other than function prototype scope" } */
extern void (*a9)(int [*]);
int a10;
int b1(const void) { return 0; } /* { dg-error ".void. as only parameter may not be qualified" } */
int b2(const void); /* { dg-error ".void. as only parameter may not be qualified" } */
int b3(volatile void); /* { dg-error ".void. as only parameter may not be qualified" } */
typedef const void CV; int b4(CV); /* { dg-error ".void. as only parameter may not be qualified" } */
typedef void VV; int b5(VV);
int (*b6)(const void); /* { dg-error ".void. as only parameter may not be qualified" } */
int c1(int n) { return _Generic(1, int[n]: 1, default: 2); } /* { dg-error "._Generic. association has variable length type" } */
int c2(int n) { return _Generic(1, int (*)[n]: 1, default: 2); } /* { dg-error "._Generic. association has variable length type" } */
int c3(int n) { return _Generic(1, default: 2, int (*)[3]: 1); }
int c4(int n) { typedef int T[n]; return _Generic(1, T *: 1, default: 2); } /* { dg-error "._Generic. association has variable length type" } */
int c5(int n) { typedef int T[n]; return _Generic(1, T: 1, default: 2); } /* { dg-error "._Generic. association has variable length type" } */
_Atomic(const int *) d6;
_Atomic CI d7;
_Atomic const int d8;
int e1(void) { _Alignas(struct X) int a = 0; return a; } /* { dg-error "invalid application of .__alignof__. to incomplete type .struct X." } */
int e2(void) { _Alignas(void) int a = 0; return a; } /* { dg-error "._Alignas. specifiers cannot reduce alignment of .a." } */
int e3(void) { _Alignas(int(void)) int a = 0; return a; } /* { dg-error "._Alignas. specifiers cannot reduce alignment of .a." } */
int e4(void) { _Alignas(int[]) int a = 0; return a; } /* { dg-error "invalid application of .__alignof__. to incomplete type" } */
enum { G1 = (1, 2) }; /* { dg-error "enumerator value for .G1. is not an integer constant" } */
enum { G2 = (0 ? (1, 2) : 3) };
enum { G3 = 1 ? 2 : (gi, 3) };
enum { G4 = ((void)0, 2) }; /* { dg-error "enumerator value for .G4. is not an integer constant" } */
enum { G5 = sizeof(1, 2) };
enum { G6 = (gi, 2) }; /* { dg-error "enumerator value for .G6. is not an integer constant" } */
int g7[(1, 2)]; /* { dg-error "variably modified .g7. at file scope" } */
struct G8 { int b : (1, 2); }; /* { dg-error "bit.field .b. width not an integer constant" } */
_Static_assert((1, 2), ""); /* { dg-error "expression in static assertion is not constant" } */
constexpr int g9 = (1, 2); /* { dg-error "initializer element is not constant" } */
static int g10 = (1, 2); /* { dg-error "initializer element is not constant" } */
enum { G11 = 1 + (1, 2) }; /* { dg-error "enumerator value for .G11. is not an integer constant" } */
enum { G12 = (1, 2) || 1 }; /* { dg-error "enumerator value for .G12. is not an integer constant" } */
enum { G13 = 1 || (1, 2) };
int g14(int x) { switch (x) { case (1, 2): return 1; } return 0; } /* { dg-error "case label does not reduce to an integer constant" } */
enum { G15 = (int)(1, 2) }; /* { dg-error "enumerator value for .G15. is not an integer constant" } */
int h1(long x) { switch (x) { case (long)&gi: return 1; } return 0; } /* { dg-error "case label does not reduce to an integer constant" } */
int h2(long x) { switch (x) { case (long)"a": return 1; } return 0; } /* { dg-error "case label does not reduce to an integer constant" } */
int h3(long x) { switch (x) { case (long)h2: return 1; } return 0; } /* { dg-error "case label does not reduce to an integer constant" } */
int h4(long x) { switch (x) { case (long)(char *)8: return 1; } return 0; }
int h6(long x) { switch (x) { case (long)&gi - (long)&gi: return 1; } return 0; }
int h7(long x) { static int s[3]; switch (x) { case &s[2] - &s[0]: return 1; } return 0; }
int h8(long x) { switch (x) { case !&gi: return 1; } return 0; }
int h9(long x) { static int s[3]; switch (x) { case (long)s: return 1; } return 0; } /* { dg-error "case label does not reduce to an integer constant" } */
int h10(int x) { switch (x) { case (int)(long)&gi: return 1; } return 0; } /* { dg-error "case label does not reduce to an integer constant" } */
int h11(long x) { switch (x) { case (long)&gi + 1: return 1; } return 0; } /* { dg-error "case label does not reduce to an integer constant" } */
int h12(long x) { switch (x) { case (long)&((struct { int a, b; } *)0)->b: return 1; } return 0; }
static_assert("a"); /* { dg-error "expression in static assertion is not an integer" } */
static_assert(&gi); /* { dg-error "expression in static assertion is not an integer" } */
static_assert(1.0); /* { dg-error "expression in static assertion is not an integer" } */
static_assert(h1); /* { dg-error "expression in static assertion is not an integer" } */
static_assert((_Bool)"a");
static_assert("a", "b"); /* { dg-error "expression in static assertion is not an integer" } */
static_assert(!"a", "b"); /* { dg-error "static assertion failed" } */
static_assert("a" && 1, "b");
static_assert("a" != 0);
static_assert((int *)8); /* { dg-error "expression in static assertion is not an integer" } */
struct X; extern int gi; typedef __WCHAR_TYPE__ wc; typedef __CHAR16_TYPE__ c16; typedef __CHAR32_TYPE__ c32;
char i1[] = {"ab", "c"}; /* { dg-error "excess elements in" } */
char i2[4] = {"ab", 'c'}; /* { dg-error "excess elements in" } */
char i3[] = {"ab"};
char i4[3] = {"ab", };
wc i5[] = {L"ab", L'c'}; /* { dg-error "excess elements in" } */
char i6[2][3] = {"ab", "c"};
struct I8 { char a[3]; int b; } i8 = { "ab", 1 };
struct I8 i9 = { {"ab", 'c'}, 1 }; /* { dg-error "excess elements in" } */
char i10[] = {("ab"), 'c'}; /* { dg-error "excess elements in" } */
char *i12[] = {"ab", "c"};
wc *i15 = (wc [5]){ (L"p") };
wc i16[5] = { L"p" };
struct { wc a[3]; } i17 = { (L"p") }, i18 = { { L"p" } };
char i13[4] = {"ab", [3] = 'c'}; /* { dg-error "excess elements in" } */
char i14[2][3] = { {"ab", "c"}, {"d"} }; /* { dg-error "excess elements in" } */
int j2[] = "ab"; /* { dg-error "cannot initialize array of .int. from a string literal with type array of .char." } */
short j3[] = "ab"; /* { dg-error "array of inappropriate type initialized from string constant" } */
char j4[] = L"ab"; /* { dg-error "cannot initialize array of .char. from a string literal with type array of .int." } */
wc j5[] = "ab"; /* { dg-error "cannot initialize array of .int. from a string literal with type array of .char." } */
unsigned char j6[] = "ab";
_Bool j7[3] = {"ab"}; /* { dg-error "array of inappropriate type initialized from string constant" } */
enum J { JA } j8[] = "ab"; /* { dg-error "cannot initialize array of .enum J. from a string literal with type array of .char." } */
float j9[] = "ab"; /* { dg-error "invalid initializer" } */
char *j10[] = "ab"; /* { dg-error "invalid initializer" } */
signed char j12[] = u8"ab";
struct { _Bool b[3]; } j13 = { "ab" }; /* { dg-error "array of inappropriate type initialized from string constant" } */
const _Bool j14[] = "ab"; /* { dg-error "array of inappropriate type initialized from string constant" } */
int j15[3] = L"ab";
unsigned short j16[] = u"ab";
unsigned int j17[] = U"ab";
short j18[] = u"ab"; /* { dg-error "array of inappropriate type initialized from string constant" } */
double j19[2] = {"ab"}; /* { dg-error "incompatible types when initializing type .double. using type" } */
long j20[] = L"ab"; /* { dg-error "array of inappropriate type initialized from string constant" } */
unsigned j21[] = L"ab"; /* { dg-error "cannot initialize array of" } */
int j23[2] = {"ab"}; /* { dg-error "cannot initialize array of .int. from a string literal with type array of .char." } */
struct K1 { int a; struct { int c; } d; int e[3]; } k1 = { .a.b = 1 }; /* { dg-error "field name not in record or union initializer" } */
struct K1 k2 = { .d.c = 1 };
struct K1 k3 = { .a[0] = 1 }; /* { dg-error "array index in non.array initializer" } */
struct K1 k4 = { .e.x = 1 }; /* { dg-error "field name not in record or union initializer" } */
struct K1 k5 = { .d[0] = 1 }; /* { dg-error "array index in non.array initializer" } */
struct K1 k6 = { .d.z = 1 }; /* { dg-error "has no member named .z." } */
struct K1 k7 = { .e[1] = 1 };
struct K1 k8[2] = { [0].a = 1, [1].a.b = 2 }; /* { dg-error "field name not in record or union initializer" } */
int k9[2] = { [0].a = 1 }; /* { dg-error "field name not in record or union initializer" } */
struct K1 k10 = { .d = { .q = 1 } }; /* { dg-error "has no member named .q." } */
struct K1 k11 = { .a = { .q = 1 } }; /* { dg-error "field name not in record or union initializer" } */
struct K1 k12 = { 1, { [0] = 1 } }; /* { dg-error "array index in non.array initializer" } */
struct K1 k13 = { .e = { .q = 1 } }; /* { dg-error "field name not in record or union initializer" } */
void *l1(void) { return &(struct X){}; } /* { dg-error "invalid use of undefined type .struct X." } */
void *l2(void) { return &(struct X){1}; } /* { dg-error "invalid use of undefined type .struct X." } */
int l3(void) { (struct X){}; return 0; } /* { dg-error "invalid use of undefined type .struct X." } */
int l4 = sizeof((union Y){0}); /* { dg-error "invalid use of undefined type .union Y." } */
void *l5(void) { return &(enum Z){0}; } /* { dg-error "conversion to incomplete type" } */
long m1(int (*a)[0], int (*b)[0]) { return a - b; } /* { dg-error "arithmetic on pointer to an empty aggregate" } */
struct E0 {}; long m2(struct E0 *a, struct E0 *b) { return a - b; } /* { dg-error "arithmetic on pointer to an empty aggregate" } */
long m3(int (*a)[], int (*b)[]) { return a - b; } /* { dg-error "arithmetic on pointer to an incomplete type" } */
long m4(int n, int (*a)[n], int (*b)[n]) { return a - b; }
long m5(void *a, void *b) { return a - b; }
long m6(struct E0 (*a)[3], struct E0 (*b)[3]) { return a - b; } /* { dg-error "arithmetic on pointer to an empty aggregate" } */
long m7(int (*a)[0]) { return (long)(a - 1) + (long)(a + 1); }
long m8(int (*a)(void), int (*b)(void)) { return a - b; }
struct F0 { int a[0]; }; long m9(struct F0 *a, struct F0 *b) { return a - b; } /* { dg-error "arithmetic on pointer to an empty aggregate" } */
long m10(struct F0 *a, struct F0 *b) { return a == b; }
extern int gi;
int n1(void) { int x; asm("" : "r"(x)); return x; } /* { dg-error "output operand constraint lacks ..." } */
int n2(void) { int x; asm("" : "=r"(x)); return x; }
int n3(void) { int x = 1; asm("" : "+r"(x)); return x; }
int n4(void) { int x = 1; asm("" : "&=r"(x)); return x; }
int n5(void) { int x = 1; asm("" :: "=r"(x)); return x; } /* { dg-error "input operand constraint contains ..." } */
int n6(void) { int x = 1; asm("" :: "+r"(x)); return x; } /* { dg-error "input operand constraint contains ..." } */
int n7(void) { int x = 1; asm("" :: "&r"(x)); return x; } /* { dg-error "input operand constraint contains ..." } */
int n8(void) { int x = 1; asm("" : [q] "m"(x)); return x; } /* { dg-error "output operand constraint lacks ..." } */
int n9(void) { int x = 1; asm("" : ""(x)); return x; } /* { dg-error "output operand constraint lacks ..." } */
int n10(void) { int x = 1; asm("" : "r=&"(x)); return x; }
int n11(void) { int x = 1; asm("" :: ""(x)); return x; }
int n12(void) { int x = 1; asm("" : "=0"(x)); return x; } /* { dg-error "matching constraint not valid in output operand" } */
int n13(void) { int x = 1; asm("" :: "1"(x)); return x; } /* { dg-error "matching constraint references invalid operand number" } */
int n14(void) { int x = 1; asm("nop" : "r"(x)); return x; } /* { dg-error "output operand constraint lacks ..." } */
__attribute__((visibility("foo"))) int o1; /* { dg-error "attribute .visibility. argument must be one of .default., .hidden., .protected., or .internal." } */
__attribute__((visibility(3))) int o2; /* { dg-error "visibility argument not a string" } */
__attribute__((visibility("hidden"))) int o3;
__attribute__((visibility)) int o4; /* { dg-error "wrong number of arguments specified for .visibility. attribute" } */
__attribute__((visibility("hidden", 1))) int o5; /* { dg-error "wrong number of arguments specified for .visibility. attribute" } */
[[gnu::visibility("foo")]] int o6; /* { dg-error "attribute .visibility. argument must be one of .default., .hidden., .protected., or .internal." } */
struct __attribute__((visibility("foo"))) O7 { int a; };
__attribute__((visibility("foo"))) int o8(void); /* { dg-error "attribute .visibility. argument must be one of .default., .hidden., .protected., or .internal." } */
__attribute__((section(3))) int o9; /* { dg-error "section attribute argument not a string constant" } */
__attribute__((section)) int o10; /* { dg-error "wrong number of arguments specified for .section. attribute" } */
__attribute__((section(L"a"))) int o11;
__attribute__((section(".data.x"))) int o12;
[[gnu::section(3)]] int o13; /* { dg-error "section attribute argument not a string constant" } */
int o14(void) { __attribute__((section(".q"))) int a = 0; return a; } /* { dg-error "section attribute cannot be specified for local variables" } */
__attribute__((alias(3))) void o16(void); /* { dg-error "attribute .alias. argument not a string" } */
__attribute__((alias)) void o17(void); /* { dg-error "wrong number of arguments specified for .alias. attribute" } */
int o19(void) { __attribute__((alias("gi"))) int a; return 0; }
__attribute__((weakref(3))) static int o20(void); /* { dg-error "attribute .alias. argument not a string" } */
__attribute__((alias("gi"))) int o21 = 3; /* { dg-error ".o21. defined both normally and as .alias. attribute" } */
__attribute__((alias("o3"))) extern int o22;
__attribute__((alias("o3"))) int o23(void) { return 1; }
static int p1; int p2(void) { int p1 = 1; { extern int p1; return p1; } } /* { dg-error "variable previously declared .static. redeclared .extern." } */
static int p3; int p4(void) { { extern int p3; return p3; } }
static int p5; int p6(int p5) { { extern int p5; return p5; } } /* { dg-error "variable previously declared .static. redeclared .extern." } */
int p7; int p8(void) { int p7 = 1; { extern int p7; return p7; } }
static int p9(void); int p10(void) { int p9 = 1; { extern int p9(void); return p9(); } } /* { dg-error "function previously declared .static. redeclared .extern." } */
static int p11; int p12(void) { typedef int p11; { extern int p11; return p11; } } /* { dg-error "variable previously declared .static. redeclared .extern." } */
static int p13; int p14(void) { static int p13; { extern int p13; return p13; } } /* { dg-error "variable previously declared .static. redeclared .extern." } */
static int p15; int p16(void) { int p15 = 1; { { extern int p15; } return p15; } } /* { dg-error "variable previously declared .static. redeclared .extern." } */
static int p17(void) { return 1; } int p18(void) { int p17 = 1; { int p17(void); return p17(); } } /* { dg-error "function previously declared .static. redeclared .extern." } */
extern inline int q1(void) { return 1; } int q1(void) { return 2; } /* { dg-error "redefinition of .q1." } */
inline int q2(void) { return 1; } int q2(void) { return 2; } /* { dg-error "redefinition of .q2." } */
extern inline int q3(void) { return 1; } extern inline int q3(void) { return 2; } /* { dg-error "redefinition of .q3." } */
extern inline __attribute__((gnu_inline)) int q4(void) { return 1; } int q4(void) { return 2; }
extern inline __attribute__((gnu_inline)) int q5(void) { return 1; } extern inline __attribute__((gnu_inline)) int q5(void) { return 2; } /* { dg-error "redefinition of .q5." } */
static inline int q7(void) { return 1; } static int q7(void) { return 2; } /* { dg-error "redefinition of .q7." } */
extern inline int q8(void); inline int q8(void) { return 1; } int q8(void) { return 1; } /* { dg-error "redefinition of .q8." } */
int q10(void); extern inline __attribute__((gnu_inline)) int q10(void) { return 1; } int q10(void) { return 2; }
void r1(void) { int a[*]; } /* { dg-error "..... not allowed in other than function prototype scope" } */
void r2(void) { int (*a)[*]; } /* { dg-error "..... not allowed in other than function prototype scope" } */
void r3(void) { typedef int t[*]; } /* { dg-error "..... not allowed in other than function prototype scope" } */
int r4(int, int (*)[*]); int r5(int (*(*)[*])[2], int[*][*]); int r6(int n, int (*a)[sizeof(int (*)[*])]);
enum { s1 = _Generic(1, int: (1, 2), default: 3) }; /* { dg-error "enumerator value for .s1. is not an integer constant" } */
enum { s2 = _Generic(1, int: 3, default: (1, 2)), s3 = __builtin_choose_expr(0, (1, 2), 3) };
enum { s4 = __builtin_choose_expr(1, (1, 2), 3) }; /* { dg-error "enumerator value for .s4. is not an integer constant" } */
enum { s5 = sizeof(int[(1, 2)]) }; /* { dg-error "enumerator value for .s5. is not an integer constant" } */
_Alignas((1, 8)) int s6; /* { dg-error "requested alignment is not an integer constant" } */
int s7[4] = { [(1, 2)] = 3 }; /* { dg-error "nonconstant array index in initializer" } */
void s8(void) { static int c[(1, 2)]; } /* { dg-error "storage size of .c. isn.t constant" } */
void s9(int i) { static int x; switch (i) { case -(long)&x:; } } /* { dg-error "case label does not reduce to an integer constant" } */
static_assert((void *)0); /* { dg-error "expression in static assertion is not an integer" } */
int t1 __attribute__((alias("gi"))); /* { dg-error ".t1. defined both normally and as .alias. attribute" } */
void t2(int z __attribute__((section(".q")))); /* { dg-error "section attribute not allowed for .z." } */
void t3(void) { extern int w __attribute__((section(".q"))); } /* { dg-error "section attribute cannot be specified for local variables" } */
void t4(int x) { asm("" :: "[zz]"(x)); } /* { dg-error "undefined named operand .zz." } */
void t5(int x) { asm("" : [a] "=r"(x) : [a] "0"(x)); } /* { dg-error "duplicate .asm. operand name .a." } */
void t6(int x) { asm("" : [zz] "=r"(x) : "[zz]"(x)); }
int t7(register void); /* { dg-error ".void. as only parameter may not be qualified" } */
extern inline __attribute__((gnu_inline)) int t8(void); inline int t8(void); /* { dg-error ".gnu_inline. attribute present on .t8." } */
extern inline __attribute__((gnu_inline)) int t9(void); int t9(void);
char u1[2][2][3] = { "a", "b", "c" }; struct { char q[2][2][3]; int z; } u2 = { "a", "b", "c", "d", 3 };
struct { const struct { int deep; }; int o; } u3 = { .deep = 1 }; int u4(void) { return u3.deep; }
int u5(void) { return sizeof(int[*]); } /* { dg-error "..... not allowed in other than function prototype scope" } */
void u6(int g(int, int[*]), int (*h)(int (*)[*])); void u7(int g(int, int[*])) { typedef int t(int[*]); extern t w7; }
int u8(void) { return sizeof(int (*)[*]); } /* { dg-error "..... not allowed in other than function prototype scope" } */
struct u9 { const long; const struct { int y; }; volatile union { int a; float b; }; char c; const enum { v9 }; }; int v1(struct u9 *m) { m->a = 1; return m->y + v9; }
int v2(struct u9 *m) { return m->y = 1; } /* { dg-error "assignment of (member .y. in )?read-only" } */
/* not refused: a string for an array of anything but integers is its first element's */
char w1[2][2][3] = {"a", "b", "c"}; const char *w2[][2] = {"a", "b", "c", "d"}; struct { const char *n[2]; int v; } w3[] = {"a", "b", 1, "c", "d", 2}; void *w4[2][2] = {"a", 0, "b"};
struct { char *p[2]; char c[3]; } w5 = {"a", "b", "cd"}; union { const char *p[2]; int i; } w6 = {"a", "b"}; const char *w7b[2][2] = {[0] = {"a"}, [1][1] = "b"};
int w8(void) { static char *m[1][2] = {"a", "b"}; return m[0][1][0] + ((const char *[2][2]) {"a", "b", "c"})[1][0][0]; }
int w9[2][2] = {"abc"}; /* { dg-error "from a string literal|inappropriate type" } */
typedef int LN4 __attribute__((vector_size(16))); struct TRAY { LN4 cup; int lid; }; /* small-check-1230: a vector is no array to a designator */
LN4 cup_1 = { [0] = 1 }; /* { dg-error "array index in non-array initializer" } */
LN4 cup_2 = { 1, [1] = 2, 3 }; /* { dg-error "array index in non-array initializer" } */
LN4 cup_3 = { [0 ... 3] = 7 }; /* { dg-error "array index in non-array initializer" } */
LN4 cup_4 = { .x = 1 }; /* { dg-error "field name not in record or union initializer" } */
struct TRAY cup_5 = { .cup = { [2] = 1 }, 3 }; /* { dg-error "array index in non-array initializer" } */
struct TRAY cup_6 = { .cup[2] = 1 }; /* { dg-error "array index in non-array initializer" } */
LN4 cup_7[2] = { [1][2] = 5 }; /* { dg-error "array index in non-array initializer" } */
LN4 cup_8[2] = { { 1 }, { [2] = 5 } }; /* { dg-error "array index in non-array initializer" } */
void cup_9(int q) { LN4 v = { [1] = q }; (void)v; } /* { dg-error "array index in non-array initializer" } */
void cup_10(int q) { LN4 v; v = (LN4){ q, [2] = q }; (void)v; } /* { dg-error "array index in non-array initializer" } */
LN4 cup_11 = { [1.5] = 1 }; /* { dg-error "array index in initializer not of integer type" } */
LN4 cup_12[2] = { [1] = { 1, 2 } }, cup_13 = { 1, 2 }, cup_14[] = { [2] = {} }; struct TRAY cup_15 = { .cup = { 1, 2 }, .lid = 3 }, cup_16 = { 1, 2, 3, 4, .lid = 5 };
