/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-front-silent-1224: the arguments of builtins, labels, asm operands and selections. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
typedef int V4 __attribute__((vector_size(16))); typedef long long V2 __attribute__((vector_size(16))); typedef float F4 __attribute__((vector_size(16)));
enum E { A, B }; struct X; struct S { int a; char *p; unsigned bf : 5; long lb : 40; }; union U { int a; float f; }; void vf(void); int fn(int); int nf(); struct S sf(void); extern struct X xo; extern int xa[];
void t3858(void) { *&1; } /* { dg-error "lvalue required as unary .&. operand" } */
void t3859(void) { *&0; } /* { dg-error "lvalue required as unary .&. operand" } */
void t3855(void) { *&xo; } /* { dg-error ".xo. has an incomplete type .struct X." } */
void t3955(void) { &vf[1]; } /* { dg-error "subscripted value is neither array nor pointer nor vector" } */
void t3956(void) { &fn[1]; } /* { dg-error "subscripted value is neither array nor pointer nor vector" } */
void t3434(void) { goto *1; } /* { dg-error "computed goto must be pointer type" } */
void t3381(void) { return 1; } /* { dg-error ".return. with a value, in function returning void" } */
void t3382(void) { return 0; } /* { dg-error ".return. with a value, in function returning void" } */
void t3425(void) { goto *vf; } /* { dg-error "computed goto must be pointer type" } */
void t3431(void) { goto *xo; } /* { dg-error ".xo. has an incomplete type .struct X." } */
void t4007(void) { sizeof(vf() + 1); } /* { dg-error "void value not ignored as it ought to be" } */
void t3222(void) { __builtin_clzg(1); } /* { dg-error "argument 1 in call to function .__builtin_clzg. has signed type" } */
void t3223(void) { __builtin_clzg(0); } /* { dg-error "argument 1 in call to function .__builtin_clzg. has signed type" } */
void t4590(void) { do ; while (vf()); } /* { dg-error "void value not ignored as it ought to be" } */
void t4593(void) { do ; while (sf()); } /* { dg-error "used struct type value where scalar is required" } */
void t4226(void) { asm("" : "=r"(xo)); } /* { dg-error "impossible constraint in .asm." } */
void t3698(void) { static int y = "ab"; } /* { dg-error "initialization of .int. from .char .. makes integer from pointer without a cast" } */
void t3708(void) { static int y = L"a"; } /* { dg-error "initialization of .int. from .int .. makes integer from pointer without a cast" } */
void t4496(void) { _Static_assert(1.5); } /* { dg-error "expression in static assertion is not an integer" } */
void t4540(void) { for (; sf();) break; } /* { dg-error "used struct type value where scalar is required" } */
void t3212(void) { __builtin_clzg(vf()); } /* { dg-error "invalid use of void expression" } */
void t3636(void) { __auto_type y = vf(); } /* { dg-error "variable or field .y. declared void" } */
void t4228(void) { asm("" : "=r"("ab")); } /* { dg-error "read-only location ..ab.. used as .asm. output" } */
void t4238(void) { asm("" : "=r"(L"a")); } /* { dg-error "read-only location ..a.000.000.000.000.000.000.. used as .asm. output" } */
void t2692(void) { __atomic_load_n(1, 0); } /* { dg-error "operand type .int. is incompatible with argument 1 of .__atomic_load_n." } */
void t2693(void) { __atomic_load_n(0, 0); } /* { dg-error "operand type .int. is incompatible with argument 1 of .__atomic_load_n." } */
void t4166(void) { asm("" : : "r"(vf())); } /* { dg-error "invalid use of void expression" } */
void t3274(void) { __builtin_alloca("ab"); } /* { dg-error "passing argument 1 of .__builtin_alloca. makes integer from pointer without a cast" } */
void t3284(void) { __builtin_alloca(L"a"); } /* { dg-error "passing argument 1 of .__builtin_alloca. makes integer from pointer without a cast" } */
void t3649(void) { __auto_type y = (void)0; } /* { dg-error "variable or field .y. declared void" } */
void t3865(void) { struct X *ip = 0; *&*ip; } /* { dg-error "invalid use of undefined type .struct X." } */
void t3943(void) { struct X *ip = 0; &ip[1]; } /* { dg-error "invalid use of undefined type .struct X." } */
void t4335(void) { __builtin_va_arg(1, int); } /* { dg-error "first argument to .va_arg. not of type .va_list." } */
void t4336(void) { __builtin_va_arg(0, int); } /* { dg-error "first argument to .va_arg. not of type .va_list." } */
void t3010(void) { __builtin_isgreater(1, 1); } /* { dg-error "non-floating-point arguments in call to function .__builtin_isgreater." } */
void t3011(void) { __builtin_isgreater(0, 1); } /* { dg-error "non-floating-point arguments in call to function .__builtin_isgreater." } */
void t3169(void) { __builtin_complex(1, 1.0); } /* { dg-error ".__builtin_complex. operand not of real binary floating-point type" } */
void t3170(void) { __builtin_complex(0, 1.0); } /* { dg-error ".__builtin_complex. operand not of real binary floating-point type" } */
void t4582(void) { V4 v4 = {}; do ; while (v4); } /* { dg-error "used vector type where scalar is required" } */
void t4583(void) { V2 v2 = {}; do ; while (v2); } /* { dg-error "used vector type where scalar is required" } */
void t4114(void) { _Generic(vf, int: 1, long: 2); } /* { dg-error "._Generic. selector of type .void ....void.. is not compatible with any association" } */
void t4115(void) { _Generic(fn, int: 1, long: 2); } /* { dg-error "._Generic. selector of type .int ....int.. is not compatible with any association" } */
void t2939(void) { V4 v4 = {}; __builtin_fabs(v4); } /* { dg-error "incompatible type for argument 1 of .__builtin_fabs." } */
void t2940(void) { V2 v2 = {}; __builtin_fabs(v2); } /* { dg-error "incompatible type for argument 1 of .__builtin_fabs." } */
void t4581(void) { union U un = {}; do ; while (un); } /* { dg-error "used union type value where scalar is required" } */
void t2674(void) { V4 v4 = {}; __atomic_load_n(v4, 0); } /* { dg-error "operand type .V4. .aka .__vector.4. int.. is incompatible with argument 1 of .__atomic_load_n." } */
void t2675(void) { V2 v2 = {}; __atomic_load_n(v2, 0); } /* { dg-error "operand type .V2. .aka .__vector.2. long long int.. is incompatible with argument 1 of .__atomic_load_n." } */
void t4528(void) { union U un = {}; for (; un;) break; } /* { dg-error "used union type value where scalar is required" } */
void t4389(void) { int i = 1; __builtin_va_start(0, i); } /* { dg-error ".va_start. used in function with fixed arguments" } */
void t4393(void) { int i = 1; __builtin_va_start(A, i); } /* { dg-error ".va_start. used in function with fixed arguments" } */
void t3063(void) { V4 v4 = {}; __builtin_shuffle(v4, 1); } /* { dg-error ".__builtin_shuffle. last argument must be an integer vector" } */
void t3064(void) { V4 v4 = {}; __builtin_shuffle(v4, 0); } /* { dg-error ".__builtin_shuffle. last argument must be an integer vector" } */
void t4236(void) { struct X *ip = 0; asm("" : "=r"(*ip)); } /* { dg-error "impossible constraint in .asm." } */
void t3133(void) { float f = 1; __builtin_complex(f, 1.0); } /* { dg-error ".__builtin_complex. operands of different types" } */
void t3135(void) { long double ld = 1; __builtin_complex(ld, 1.0); } /* { dg-error ".__builtin_complex. operands of different types" } */
void t3046(void) { V4 v4 = {}; V2 v2 = {}; __builtin_shuffle(v4, v2); } /* { dg-error ".__builtin_shuffle. number of elements of the argument vector.s. and the mask vector should be the same" } */
void t3694(void) { struct S s = {}; struct S *sp = &s; static int y = sp->bf; } /* { dg-error "initializer element is not constant" } */
void t3695(void) { struct S s = {}; struct S *sp = &s; static int y = sp->lb; } /* { dg-error "initializer element is not constant" } */
void t3641(void) { struct S s = {}; struct S *sp = &s; __auto_type y = sp->bf; } /* { dg-error ".__auto_type. used with a bit-field initializer" } */
void t3642(void) { struct S s = {}; struct S *sp = &s; __auto_type y = sp->lb; } /* { dg-error ".__auto_type. used with a bit-field initializer" } */
/* an enumerated bit-field narrower than its type is an integer to them */
struct eb { enum E x : 3; enum E w : 32; } eb;
int eb1(void) { return __builtin_add_overflow_p(3, 3, eb.x) + __builtin_clzg(eb.x); }
int eb2(void) { return __builtin_add_overflow_p(3, 3, eb.w); } /* { dg-error "argument 3 in call to function .__builtin_add_overflow_p. has enumerated type" } */
