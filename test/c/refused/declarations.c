/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-front-silent-1224: declarations of types that cannot be. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
#include <stddef.h>
#include <stdarg.h>
typedef int V4 __attribute__((vector_size(16))); enum E { A, B }; struct X; union UX; struct S { int a; char *p; unsigned bf : 5; long lb : 40; int arr[3]; struct { int in; }; }; struct F { int n; int fa[]; }; union U { int a; float f; }; typedef int I; typedef int FT(int); typedef int AT[3]; typedef void VT; int fn(int); int gi; extern int xa[]; extern struct X xo; static int sf1(void); typedef struct S TS; int f0() { return 1; }
FT x_29[3]; /* { dg-error "declaration of .x_29. as array of functions" } */
VT x_31[3]; /* { dg-error "declaration of .x_31. as array of voids" } */
FT x_117[]; /* { dg-error "declaration of .x_117. as array of functions" } */
VT x_119[]; /* { dg-error "declaration of .x_119. as array of voids" } */
I x_170[-1]; /* { dg-error "size of array .x_170. is negative" } */
AT x_162[-1]; /* { dg-error "size of array .x_162. is negative" } */
I x_236[3][]; /* { dg-error "array type has incomplete element type .I... .aka .int...." } */
AT x_690 = 0; /* { dg-error "invalid initializer" } */
VT x_691 = 0; /* { dg-error "variable .x_691. has initializer but incomplete type" } */
V4 x_692 = 0; /* { dg-error "incompatible types when initializing type .V4. .aka .__vector.4. int.. using type .int." } */
FT x_73(void); /* { dg-error ".x_73. declared as function returning a function" } */
AT x_74(void); /* { dg-error ".x_74. declared as function returning an array" } */
AT x_228[3][]; /* { dg-error "array type has incomplete element type .int...3.." } */
VT x_713 = {}; /* { dg-error "variable .x_713. has initializer but incomplete type" } */
FT (*x_95)(int); /* { dg-error ".x_95. declared as function returning a function" } */
AT (*x_96)(int); /* { dg-error ".x_96. declared as function returning an array" } */
static VT x_845; /* { dg-error "variable or field .x_845. declared void" } */
static void x_837; /* { dg-error "variable or field .x_837. declared void" } */
int x_383(VT, ...); /* { dg-error ".void. must be the only parameter" } */
I x_808 = {.a = 1}; /* { dg-error "field name not in record or union initializer" } */
nullptr_t x_172[-1]; /* { dg-error "unknown type name .nullptr_t." } */
int x_339(VT y_339); /* { dg-error ".void. must be the only parameter and unnamed" } */
AT x_800 = {.a = 1}; /* { dg-error "field name not in record or union initializer" } */
I x_830 = {[1] = 1}; /* { dg-error "array index in non-array initializer" } */
extern AT x_888 = 0; /* { dg-error "invalid initializer" } */
extern V4 x_890 = 0; /* { dg-error "incompatible types when initializing type .V4. .aka .__vector.4. int.. using type .int." } */
nullptr_t x_238[3][]; /* { dg-error "unknown type name .nullptr_t." } */
int x_814 = {[1] = 1}; /* { dg-error "array index in non-array initializer" } */
thread_local VT x_1395; /* { dg-error "storage size of .x_1395. isn.t known" } */
struct X restrict x_970; /* { dg-error "invalid use of .restrict." } */
union UX restrict x_985; /* { dg-error "invalid use of .restrict." } */
unsigned struct X x_1080; /* { dg-error "two or more data types in declaration specifiers" } */
unsigned union UX x_1095; /* { dg-error "two or more data types in declaration specifiers" } */
thread_local void x_1387; /* { dg-error "storage size of .x_1387. isn.t known" } */
struct F x_796 = {.a = 1}; /* { dg-error ".struct F. has no member named .a." } */
I x_1886(void) { return; } /* { dg-error ".return. with no value, in function returning non-void" } */
V4 x_1880(void) { return; } /* { dg-error ".return. with no value, in function returning non-void" } */
union T_623 { FT m; } x_623; /* { dg-error "field .m. declared as a function" } */
void x_1635(FT *a) { a[1]; } /* { dg-error "subscripted value is pointer to function" } */
struct T_403 { FT m; } x_403; /* { dg-error "field .m. declared as a function" } */
int x_640 = sizeof(struct X); /* { dg-error "invalid application of .sizeof. to incomplete type .struct X." } */
int x_655 = sizeof(union UX); /* { dg-error "invalid application of .sizeof. to incomplete type .union UX." } */
void x_1745(void) { ((FT)1); } /* { dg-error "cast specifies function type" } */
void x_1746(void) { ((AT)1); } /* { dg-error "cast specifies array type" } */
void x_1748(void) { ((V4)1); } /* { dg-error "cannot convert a value of type .int. to vector type .__vector.4. int. which has different size" } */
struct T_447 { FT : 0; } x_447; /* { dg-error "bit-field .<anonymous>. has invalid type" } */
struct T_448 { AT : 0; } x_448; /* { dg-error "bit-field .<anonymous>. has invalid type" } */
void x_1723(FT *a) { *a = *a; } /* { dg-error "lvalue required as left operand of assignment" } */
void x_1724(AT *a) { *a = *a; } /* { dg-error "assignment to expression with array type" } */
struct T_500 { I m : 0; } x_500; /* { dg-error "zero width for bit-field .m." } */
struct T_491 { FT m : 0; } x_491; /* { dg-error "zero width for bit-field .m." } */
struct T_522 { I m : 65; } x_522; /* { dg-error "width of .m. exceeds its type" } */
struct T_506 { int m : 65; } x_506; /* { dg-error "width of .m. exceeds its type" } */
void x_1696(struct X *a) { a - a; } /* { dg-error "arithmetic on pointer to an incomplete type" } */
void x_1711(union UX *a) { a - a; } /* { dg-error "arithmetic on pointer to an incomplete type" } */
void x_1740(void) { ((struct X)1); } /* { dg-error "conversion to non-scalar type requested" } */
void x_1741(void) { ((struct S)1); } /* { dg-error "conversion to non-scalar type requested" } */
void x_1755(void) { ((union UX)1); } /* { dg-error "cast to union type from type not present in union" } */
int x_1138 = __builtin_offsetof(I, a); /* { dg-error "request for member .a. in something not a structure or union" } */
int x_1129 = __builtin_offsetof(FT, a); /* { dg-error "request for member .a. in something not a structure or union" } */
void x_1789(va_list l) { va_arg(l, FT); } /* { dg-error "second argument to .va_arg. is a function type .FT. .aka .int.int..." } */
void x_1791(va_list l) { va_arg(l, VT); } /* { dg-error "second argument to .va_arg. is of incomplete type .VT. .aka .void.." } */
VT x_1307 __attribute__((vector_size(8))); /* { dg-error "invalid vector type for attribute .vector_size." } */
V4 x_1308 __attribute__((vector_size(8))); /* { dg-error "invalid vector type for attribute .vector_size." } */
struct T_588 { int a; I m[]; int b; } x_588; /* { dg-error "flexible array member not at end of struct" } */
struct T_580 { int a; AT m[]; int b; } x_580; /* { dg-error "flexible array member not at end of struct" } */
int x_1124 = __builtin_offsetof(struct X, a); /* { dg-error "invalid use of undefined type .struct X." } */
int x_1126 = __builtin_offsetof(struct F, a); /* { dg-error ".struct F. has no member named .a." } */
int x_1139 = __builtin_offsetof(union UX, a); /* { dg-error "invalid use of undefined type .union UX." } */
int x_1147 = __builtin_offsetof(struct S, bf); /* { dg-error "attempt to take address of bit-field structure member .bf." } */
void x_1813(void) { switch ((VT)1) case 1: ; } /* { dg-error "switch quantity not an integer" } */
void x_1814(void) { switch ((V4)1) case 1: ; } /* { dg-error "cannot convert a value of type .int. to vector type .__vector.4. int. which has different size" } */
void x_1805(void) { switch ((void)1) case 1: ; } /* { dg-error "switch quantity not an integer" } */
int x_1270 = _Generic(1, I: 1, I: 2, default: 2); /* { dg-error "._Generic. specifies two compatible types" } */
int x_1261 = _Generic(1, FT: 1, FT: 2, default: 2); /* { dg-error "._Generic. specifies two compatible types" } */
long double x_1309 __attribute__((vector_size(8))); /* { dg-error "vector size not an integral multiple of component size" } */
void t3709(void) { &1; } /* { dg-error "lvalue required as unary .&. operand" } */
void t3702(void) { xa = 0; } /* { dg-error ".xa. has an incomplete type .int..." } */
void t3689(void) { fn("a"); } /* { dg-error "passing argument 1 of .fn. makes integer from pointer without a cast" } */
void t3753(void) { "a" * 2; } /* { dg-error "invalid operands to binary . .have .char .. and .int.." } */
void t3651(void) { return 1; } /* { dg-error ".return. with a value, in function returning void" } */
void t3729(void) { sizeof xa; } /* { dg-error "invalid application of .sizeof. to incomplete type .int..." } */
void t3724(void) { int y; y->a; } /* { dg-error "invalid type argument of .->. .have .int.." } */
void t3764(void) { while (xo) ; } /* { dg-error ".xo. has an incomplete type .struct X." } */
void t3755(void) { gi ? 1 : "a"; } /* { dg-error "pointer/integer type mismatch in conditional expression" } */
void t3837(void) { __func__ = 0; } /* { dg-error "assignment to expression with array type" } */
void t3981(void) { int y[1 - 2]; } /* { dg-error "size of array .y. is negative" } */
void t3763(void) { if ((void)0) ; } /* { dg-error "void value not ignored as it ought to be" } */
void t3765(void) { !(struct S){}; } /* { dg-error "wrong type argument to unary exclamation mark" } */
void t3759(void) { gi ? &gi : 1.0; } /* { dg-error "type mismatch in conditional expression" } */
void t3988(void) { typeof(void) y; } /* { dg-error "variable or field .y. declared void" } */
void t3662(void) { char y[] = L"a"; } /* { dg-error "cannot initialize array of .char. from a string literal with type array of .int." } */
void t3859(void) { enum { q1 = gi }; } /* { dg-error "enumerator value for .q1. is not an integer constant" } */
__attribute__((mode(DI))) float x_2887; /* { dg-error "mode .DI. applied to inappropriate type" } */
void t3830(void) { __builtin_clzg(1); } /* { dg-error "argument 1 in call to function .__builtin_clzg. has signed type" } */
void t3827(void) { __builtin_isnan(1); } /* { dg-error "non-floating-point argument in call to function .__builtin_isnan." } */
void t3845(void) { static auto y = gi; } /* { dg-error "initializer element is not constant" } */
void t3883(void) { struct S y; (int)y; } /* { dg-error "aggregate value used where an integer was expected" } */
void t3782(void) { _Static_assert(1.0); } /* { dg-error "expression in static assertion is not an integer" } */
void t3878(void) { struct Zz;struct Zz y; } /* { dg-error "storage size of .y. isn.t known" } */
__attribute__((vector_size(12))) int x_2830; /* { dg-error "number of vector components 3 not a power of two" } */
void t3664(void) { struct S y = {.zz = 1}; } /* { dg-error ".struct S. has no member named .zz." } */
void t3799(void) { __atomic_load_n(gi, 0); } /* { dg-error "operand type .int. is incompatible with argument 1 of .__atomic_load_n." } */
void t3816(void) { __builtin_complex(1, 2); } /* { dg-error ".__builtin_complex. operand not of real binary floating-point type" } */
void t3873(void) { struct Zz { int a() ; }; } /* { dg-error "field .a. declared as a function" } */
void t3872(void) { struct Zz { int a : 0; }; } /* { dg-error "zero width for bit-field .a." } */
__attribute__((vector_size(12))) double x_2858; /* { dg-error "vector size not an integral multiple of component size" } */
void t3869(void) { struct Zz { int a : gi; }; } /* { dg-error "bit-field .a. width not an integer constant" } */
void t3870(void) { struct Zz { int a : -1; }; } /* { dg-error "negative width in bit-field .a." } */
void t3871(void) { struct Zz { int a : 33; }; } /* { dg-error "width of .a. exceeds its type" } */
__attribute__((vector_size(16))) int x_2800 = 1; /* { dg-error "incompatible types when initializing type .__vector.4. int. using type .int." } */
__attribute__((vector_size(16))) struct S x_2804; /* { dg-error "invalid vector type for attribute .vector_size." } */
void t3812(void) { __builtin_shuffle((V4){}, 1); } /* { dg-error ".__builtin_shuffle. last argument must be an integer vector" } */
void t3817(void) { __builtin_complex(1.0, 2.0f); } /* { dg-error ".__builtin_complex. operands of different types" } */
void t3793(void) { __builtin_choose_expr(gi, 1, 2); } /* { dg-error "first argument to .__builtin_choose_expr. not a constant" } */
void t3675(void) { struct { const int c; } y, z; y = z; } /* { dg-error "assignment of read-only variable .y." } */
void x_2817(void) { (__attribute__((vector_size(16))) int)1; } /* { dg-error "cannot convert a value of type .int. to vector type .__vector.4. int. which has different size" } */
