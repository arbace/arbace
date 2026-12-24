/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-front-silent-1224: the arguments of builtins, labels, asm operands and selections. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
typedef int V4 __attribute__((vector_size(16))); typedef long long V2 __attribute__((vector_size(16))); typedef float F4 __attribute__((vector_size(16)));
enum E { A, B }; struct X; struct S { int a; char *p; unsigned bf : 5; long lb : 40; }; union U { int a; float f; }; void vf(void); int fn(int); int nf(); struct S sf(void); extern struct X xo; extern int xa[];
void f7(void) { *&1; } /* { dg-error "lvalue required as unary .&. operand" } */
void f8(void) { *&0; } /* { dg-error "lvalue required as unary .&. operand" } */
void f9(void) { *&xo; } /* { dg-error ".xo. has an incomplete type .struct X.|invalid use of undefined type .struct X." } */
void f10(void) { &vf[1]; } /* { dg-error "subscripted value is" } */
void f11(void) { &fn[1]; } /* { dg-error "subscripted value is" } */
void f12(void) { goto *1; } /* { dg-error "computed goto must be pointer type" } */
void f13(void) { return 1; } /* { dg-error ".return. with a value, in function returning void" } */
void f14(void) { return 0; } /* { dg-error ".return. with a value, in function returning void" } */
void f15(void) { goto *vf; } /* { dg-error "computed goto must be pointer type" } */
void f16(void) { goto *xo; } /* { dg-error ".xo. has an incomplete type .struct X.|computed goto must be pointer type" } */
void f17(void) { sizeof(vf() + 1); } /* { dg-error "void value not ignored as it ought to be" } */
void f18(void) { __builtin_clzg(1); } /* { dg-error "argument 1 in call to function .__builtin_clzg. has signed type" } */
void f19(void) { __builtin_clzg(0); } /* { dg-error "argument 1 in call to function .__builtin_clzg. has signed type" } */
void f20(void) { do ; while (vf()); } /* { dg-error "void value not ignored as it ought to be" } */
void f21(void) { do ; while (sf()); } /* { dg-error "used struct type value where scalar is required" } */
void f22(void) { asm("" : "=r"(xo)); } /* { dg-error "impossible constraint in .asm.|invalid use of undefined type .struct X." } */
void f23(void) { static int y = "ab"; } /* { dg-error "makes integer from pointer without a cast" } */
void f24(void) { static int y = L"a"; } /* { dg-error "makes integer from pointer without a cast" } */
void f25(void) { _Static_assert(1.5); } /* { dg-error "expression in static assertion is not an integer" } */
void f26(void) { for (; sf();) break; } /* { dg-error "used struct type value where scalar is required" } */
void f27(void) { __builtin_clzg(vf()); } /* { dg-error "invalid use of void expression" } */
void f28(void) { __auto_type y = vf(); } /* { dg-error "variable or field .y. declared void" } */
void f29(void) { asm("" : "=r"("ab")); } /* { dg-error "read-only location ..ab.. used as .asm. output|lvalue required in .asm. statement" } */
void f30(void) { asm("" : "=r"(L"a")); } /* { dg-error "read-only location ..a.000.000.000.000.000.000.. used as .asm. output|lvalue required in .asm. statement" } */
void f31(void) { __atomic_load_n(1, 0); } /* { dg-error "operand type .int. is incompatible with argument 1 of .__atomic_load_n." } */
void f32(void) { __atomic_load_n(0, 0); } /* { dg-error "operand type .int. is incompatible with argument 1 of .__atomic_load_n." } */
void f33(void) { asm("" : : "r"(vf())); } /* { dg-error "invalid use of void expression" } */
void f34(void) { __builtin_alloca("ab"); } /* { dg-error "makes integer from pointer without a cast" } */
void f35(void) { __builtin_alloca(L"a"); } /* { dg-error "makes integer from pointer without a cast" } */
void f36(void) { __auto_type y = (void)0; } /* { dg-error "variable or field .y. declared void" } */
void f37(void) { struct X *ip = 0; *&*ip; } /* { dg-error "invalid use of undefined type .struct X." } */
void f38(void) { struct X *ip = 0; &ip[1]; } /* { dg-error "invalid use of undefined type .struct X." } */
void f39(void) { __builtin_va_arg(1, int); } /* { dg-error "first argument to .va_arg. not of type .va_list." } */
void f40(void) { __builtin_va_arg(0, int); } /* { dg-error "first argument to .va_arg. not of type .va_list." } */
void f41(void) { __builtin_isgreater(1, 1); } /* { dg-error "non-floating-point arguments in call to function .__builtin_isgreater." } */
void f42(void) { __builtin_isgreater(0, 1); } /* { dg-error "non-floating-point arguments in call to function .__builtin_isgreater." } */
void f43(void) { __builtin_complex(1, 1.0); } /* { dg-error ".__builtin_complex. operand not of real binary floating-point type" } */
void f44(void) { __builtin_complex(0, 1.0); } /* { dg-error ".__builtin_complex. operand not of real binary floating-point type" } */
void f45(void) { V4 v4 = {}; do ; while (v4); } /* { dg-error "used vector type where scalar is required" } */
void f46(void) { V2 v2 = {}; do ; while (v2); } /* { dg-error "used vector type where scalar is required" } */
void f47(void) { _Generic(vf, int: 1, long: 2); } /* { dg-error "selector of type .* is not compatible with any association" } */
void f48(void) { _Generic(fn, int: 1, long: 2); } /* { dg-error "selector of type .* is not compatible with any association" } */
void f49(void) { V4 v4 = {}; __builtin_fabs(v4); } /* { dg-error "incompatible type for argument 1" } */
void f50(void) { V2 v2 = {}; __builtin_fabs(v2); } /* { dg-error "incompatible type for argument 1" } */
void f51(void) { union U un = {}; do ; while (un); } /* { dg-error "used union type value where scalar is required" } */
void f52(void) { V4 v4 = {}; __atomic_load_n(v4, 0); } /* { dg-error "is incompatible with argument 1" } */
void f53(void) { V2 v2 = {}; __atomic_load_n(v2, 0); } /* { dg-error "is incompatible with argument 1" } */
void f54(void) { union U un = {}; for (; un;) break; } /* { dg-error "used union type value where scalar is required" } */
void f55(void) { int i = 1; __builtin_va_start(0, i); } /* { dg-error ".va_start. used in function with fixed arguments|passing argument 1 of .__builtin_va_start. makes pointer from integer without a cast" } */
void f56(void) { int i = 1; __builtin_va_start(A, i); } /* { dg-error ".va_start. used in function with fixed arguments|passing argument 1 of .__builtin_va_start. makes pointer from integer without a cast" } */
void f57(void) { V4 v4 = {}; __builtin_shuffle(v4, 1); } /* { dg-error ".__builtin_shuffle. last argument must be an integer vector" } */
void f58(void) { V4 v4 = {}; __builtin_shuffle(v4, 0); } /* { dg-error ".__builtin_shuffle. last argument must be an integer vector" } */
void f59(void) { struct X *ip = 0; asm("" : "=r"(*ip)); } /* { dg-error "impossible constraint in .asm.|invalid use of undefined type .struct X." } */
void f60(void) { float f = 1; __builtin_complex(f, 1.0); } /* { dg-error ".__builtin_complex. operands of different types" } */
void f61(void) { long double ld = 1; __builtin_complex(ld, 1.0); } /* { dg-error ".__builtin_complex. operands of different types" } */
void f62(void) { V4 v4 = {}; V2 v2 = {}; __builtin_shuffle(v4, v2); } /* { dg-error ".__builtin_shuffle. number of elements of the argument vector.s. and the mask vector should be the same" } */
void f63(void) { struct S s = {}; struct S *sp = &s; static int y = sp->bf; } /* { dg-error "initializer element is not constant" } */
void f64(void) { struct S s = {}; struct S *sp = &s; static int y = sp->lb; } /* { dg-error "initializer element is not constant" } */
void f65(void) { struct S s = {}; struct S *sp = &s; __auto_type y = sp->bf; } /* { dg-error ".__auto_type. used with a bit-field initializer" } */
void f66(void) { struct S s = {}; struct S *sp = &s; __auto_type y = sp->lb; } /* { dg-error ".__auto_type. used with a bit-field initializer" } */
/* an enumerated bit-field narrower than its type is an integer to them */
struct eb { enum E x : 3; enum E w : 32; } eb;
int eb1(void) { return __builtin_add_overflow_p(3, 3, eb.x) + __builtin_clzg(eb.x); }
int eb2(void) { return __builtin_add_overflow_p(3, 3, eb.w); } /* { dg-error "argument 3 in call to function .__builtin_add_overflow_p. has enumerated type" } */
/* __builtin_choose_expr's operand not chosen may be of type void or incomplete; its condition may not */
extern struct eu eu;
int ec1(int x) { return __builtin_choose_expr(1, x, (void)0) + __builtin_choose_expr(1, x, eu); }
void ec2(int x) { return __builtin_choose_expr(0, x, (void)0); }
void ec3(int x) { __builtin_choose_expr((void)0, x, x); } /* { dg-error "invalid use of void expression|not a constant" } */
int ec4(void) { return *__builtin_FILE() + *__builtin_FUNCTION(); }
typedef int w2 __attribute__((vector_size(8))); typedef int w8 __attribute__((vector_size(32))); _BitInt(607) wide;
w2 f300(w2 a, w8 b) { __builtin_shufflevector(a, b, 0, 9); return __builtin_shufflevector(a, b, 0, 10); } /* { dg-error "invalid element index .10. to .__builtin_shufflevector." } */
void f301(void) { __atomic_fetch_or(&wide, 1, 0); __atomic_load_n(&wide, 0); } /* { dg-error "is incompatible with argument 1 of .__atomic_load_n." } */
