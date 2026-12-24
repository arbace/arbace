/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-front-silent-1224: operands, conversions and conditions of types their operator does not take. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
typedef int V4 __attribute__((vector_size(16))); typedef long long V2 __attribute__((vector_size(16))); typedef float F4 __attribute__((vector_size(16)));
enum E { A, B }; struct X; struct S { int a; char *p; unsigned bf : 5; long lb : 40; }; union U { int a; float f; }; void vf(void); int fn(int); int nf(); struct S sf(void); extern struct X xo; extern int xa[];
void f7(void) { int *p = 0; (void)(p + p); } /* { dg-error "invalid operands to binary" } */
void f8(void) { int *p = 0; (void)(p * p); } /* { dg-error "invalid operands to binary" } */
void f9(void) { struct X *ip = 0; (void)(ip - ip); } /* { dg-error "arithmetic on pointer to an incomplete type" } */
void f10(void) { int i = 1; F4 f4 = {}; (void)(i + f4); } /* { dg-error "involves truncation" } */
void f11(void) { int i = 1; int *p = 0; (void)(i - p); } /* { dg-error "invalid operands to binary" } */
void f12(void) { int i = 1; F4 f4 = {}; (void)(i - f4); } /* { dg-error "involves truncation" } */
void f13(void) { int i = 1; F4 f4 = {}; (void)(i * f4); } /* { dg-error "involves truncation" } */
void f14(void) { float f = 1; V4 v4 = {}; (void)(f + v4); } /* { dg-error "cannot convert value to a vector" } */
void f15(void) { float f = 1; V4 v4 = {}; (void)(f - v4); } /* { dg-error "cannot convert value to a vector" } */
void f16(void) { float f = 1; V4 v4 = {}; (void)(f * v4); } /* { dg-error "cannot convert value to a vector" } */
void f17(void) { int i = 1; struct X *ip = 0; (void)(i + ip); } /* { dg-error "invalid use of undefined type .struct X." } */
void f18(void) { int i = 1; struct X *ip = 0; (void)(ip - i); } /* { dg-error "invalid use of undefined type .struct X." } */
void f19(void) { V4 v4 = {}; _Decimal64 dd = 1; (void)(v4 + dd); } /* { dg-error "cannot mix operands of decimal floating and vector types|invalid operands to binary ." } */
void f20(void) { V4 v4 = {}; _Decimal64 dd = 1; (void)(v4 - dd); } /* { dg-error "cannot mix operands of decimal floating and vector types|invalid operands to binary -" } */
void f21(void) { _Complex int ci = 1; F4 f4 = {}; (void)(f4 + ci); } /* { dg-error "vector value used where a floating-point was expected|invalid operands to binary ." } */
void f22(void) { _Complex int ci = 1; F4 f4 = {}; (void)(f4 - ci); } /* { dg-error "vector value used where a floating-point was expected|invalid operands to binary -" } */
void f23(void) { int *p = 0; (void)(p / p); } /* { dg-error "invalid operands to binary" } */
void f24(void) { int *p = 0; (void)(p % p); } /* { dg-error "invalid operands to binary" } */
void f25(void) { int i = 1; F4 f4 = {}; (void)(i / f4); } /* { dg-error "involves truncation" } */
void f26(void) { int i = 1; F4 f4 = {}; (void)(i % f4); } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation|invalid operands to binary %" } */
void f27(void) { int i = 1; int *p = 0; (void)(i << p); } /* { dg-error "invalid operands to binary" } */
void f28(void) { float f = 1; V4 v4 = {}; (void)(f / v4); } /* { dg-error "cannot convert value to a vector" } */
void f29(void) { long l = 1; V4 v4 = {}; (void)(l << v4); } /* { dg-error "involves truncation" } */
void f30(void) { V4 v4 = {}; _Decimal64 dd = 1; (void)(v4 * dd); } /* { dg-error "cannot mix operands of decimal floating and vector types|invalid operands to binary ." } */
void f31(void) { V4 v4 = {}; _Decimal64 dd = 1; (void)(v4 / dd); } /* { dg-error "cannot mix operands of decimal floating and vector types|invalid operands to binary /" } */
void f32(void) { _Complex int ci = 1; F4 f4 = {}; (void)(f4 * ci); } /* { dg-error "vector value used where a floating-point was expected|invalid operands to binary ." } */
void f33(void) { int *p = 0; (void)(p & p); } /* { dg-error "invalid operands to binary" } */
void f34(void) { struct S s = {}; (void)(s < s); } /* { dg-error "invalid operands to binary" } */
void f35(void) { int i = 1; F4 f4 = {}; (void)(i < f4); } /* { dg-error "involves truncation" } */
void f36(void) { long l = 1; V4 v4 = {}; (void)(l & v4); } /* { dg-error "involves truncation" } */
void f37(void) { int i = 1; F4 f4 = {}; (void)(i == f4); } /* { dg-error "involves truncation" } */
void f38(void) { V4 v4 = {}; V2 v2 = {}; (void)(v4 < v2); } /* { dg-error "comparing vectors with different element types" } */
void f39(void) { float f = 1; int *p = 0; (void)(f == p); } /* { dg-error "invalid operands to binary" } */
void f40(void) { V4 v4 = {}; (void)(v4 && v4); } /* { dg-error "used vector type where scalar is required|invalid operands to binary &&" } */
void f41(void) { int i = 1; V4 v4 = {}; i = v4; } /* { dg-error "incompatible types when" } */
void f42(void) { struct S s = {}; (void)(s && s); } /* { dg-error "used struct type value where scalar is required|invalid operands to binary &&" } */
void f43(void) { union U un = {}; (void)(un && un); } /* { dg-error "used union type value where scalar is required|invalid operands to binary &&" } */
void f44(void) { int i = 1; V4 v4 = {}; (void)(i && v4); } /* { dg-error "invalid operands to binary" } */
void f45(void) { V4 v4 = {}; V2 v2 = {}; (void)(v4 == v2); } /* { dg-error "comparing vectors with different element types" } */
void f46(void) { int i = 1; int *p = 0; (void)(i ? i : p); } /* { dg-error "pointer/integer type mismatch in conditional expression" } */
void f47(void) { int i = 1; V4 v4 = {}; (void)(i ? i : v4); } /* { dg-error "type mismatch in conditional expression" } */
void f48(void) { int *p = 0; p += p; } /* { dg-error "invalid operands to binary" } */
void f49(void) { int *p = 0; p *= p; } /* { dg-error "invalid operands to binary" } */
void f50(void) { int *p = 0; p %= p; } /* { dg-error "invalid operands to binary" } */
void f51(void) { int *p = 0; p |= p; } /* { dg-error "invalid operands to binary" } */
void f52(void) { int *p = 0; p <<= p; } /* { dg-error "invalid operands to binary" } */
void f53(void) { int i = 1; int *p = 0; i += p; } /* { dg-error "makes integer from pointer without a cast" } */
void f54(void) { int i = 1; F4 f4 = {}; f4 += i; } /* { dg-error "involves truncation" } */
void f55(void) { int i = 1; F4 f4 = {}; f4 |= i; } /* { dg-error "invalid operands to binary" } */
void f56(void) { int *p = 0; V4 v4 = {}; p |= v4; } /* { dg-error "invalid operands to binary" } */
void f57(void) { float f = 1; V4 v4 = {}; f += v4; } /* { dg-error "cannot convert value to a vector" } */
void f58(void) { V4 v4 = {}; V2 v2 = {}; v2 |= v4; } /* { dg-error "invalid operands to binary" } */
void f59(void) { int i = 1; struct X *ip = 0; ip += i; } /* { dg-error "invalid use of undefined type .struct X." } */
void f60(void) { V4 v4 = {}; _Decimal64 dd = 1; v4 += dd; } /* { dg-error "cannot mix operands of decimal floating and vector types|invalid operands to binary ." } */
void f61(void) { V2 v2 = {}; _Decimal64 dd = 1; v2 |= dd; } /* { dg-error "invalid operands to binary" } */
void f62(void) { _Complex double cd = 1; F4 f4 = {}; f4 += cd; } /* { dg-error "vector value used where a floating-point was expected|invalid operands to binary ." } */
void f63(void) { &1; } /* { dg-error "lvalue required as unary .&. operand" } */
void f64(void) { &0; } /* { dg-error "lvalue required as unary .&. operand" } */
void f65(void) { !xo; } /* { dg-error ".xo. has an incomplete type .struct X.|wrong type argument to unary exclamation mark" } */
void f66(void) { +vf; } /* { dg-error "wrong type argument to unary" } */
void f67(void) { +fn; } /* { dg-error "wrong type argument to unary" } */
void f68(void) { xo++; } /* { dg-error ".xo. has an incomplete type .struct X.|wrong type argument to increment" } */
void f69(void) { 1->a; } /* { dg-error "invalid type argument of .->. .have .int.." } */
void f70(void) { 0->a; } /* { dg-error "invalid type argument of .->. .have .int.." } */
void f71(void) { !vf(); } /* { dg-error "invalid use of void expression|void value not ignored as it ought to be" } */
void f72(void) { vf[0]; } /* { dg-error "subscripted value is" } */
void f73(void) { fn[0]; } /* { dg-error "subscripted value is" } */
void f74(void) { vf()++; } /* { dg-error "invalid use of void expression|void value not ignored as it ought to be" } */
void f75(void) { (V4)1; } /* { dg-error "which has different size" } */
void f76(void) { (V4)0; } /* { dg-error "which has different size" } */
void f77(void) { vf()->a; } /* { dg-error "void value not ignored as it ought to be" } */
void f78(void) { (V4)vf; } /* { dg-error "cannot convert value to a vector" } */
void f79(void) { (V4)fn; } /* { dg-error "cannot convert value to a vector" } */
void f80(void) { sizeof xo; } /* { dg-error "invalid application of .sizeof. to incomplete type .struct X." } */
void f81(void) { sizeof xa; } /* { dg-error "invalid application of .sizeof. to incomplete type" } */
void f82(void) { if (vf()); } /* { dg-error "void value not ignored as it ought to be" } */
void f83(void) { if (sf()); } /* { dg-error "used struct type value where scalar is required" } */
void f84(void) { fn("ab"); } /* { dg-error "makes integer from pointer without a cast" } */
void f85(void) { fn(L"a"); } /* { dg-error "makes integer from pointer without a cast" } */
void f86(void) { (int)sf(); } /* { dg-error "aggregate value used where an integer was expected" } */
void f87(void) { (char)sf(); } /* { dg-error "aggregate value used where an integer was expected" } */
void f88(void) { (double)vf; } /* { dg-error "pointer value used where a floating-point was expected" } */
void f89(void) { (double)fn; } /* { dg-error "pointer value used where a floating-point was expected" } */
void f90(void) { (int *)1.5; } /* { dg-error "cannot convert to a pointer type" } */
void f91(void) { (V4)undecl; } /* { dg-error "undeclared" } */
void f92(void) { (_Bool)sf(); } /* { dg-error "used struct type value where scalar is required" } */
void f93(void) { (int *)sf(); } /* { dg-error "cannot convert to a pointer type" } */
void f94(void) { (struct S)1; } /* { dg-error "conversion to non-scalar type requested" } */
void f95(void) { (struct S)0; } /* { dg-error "conversion to non-scalar type requested" } */
void f96(void) { int y = "ab"; } /* { dg-error "makes integer from pointer without a cast" } */
void f97(void) { int y = L"a"; } /* { dg-error "makes integer from pointer without a cast" } */
void f98(void) { char y[] = 1; } /* { dg-error "invalid initializer" } */
void f99(void) { char y[] = 0; } /* { dg-error "invalid initializer" } */
void f100(void) { typeof(xo) y; } /* { dg-error "storage size of .y. isn.t known" } */
void f101(void) { typeof(xa) y; } /* { dg-error "array size missing in .y." } */
void f102(void) { auto y = vf(); } /* { dg-error "variable or field .y. declared void" } */
void f103(void) { (double)undecl; } /* { dg-error "undeclared" } */
void f104(void) { typeof(vf()) y; } /* { dg-error "variable or field .y. declared void" } */
void f105(void) { char y[] = L"a"; } /* { dg-error "cannot initialize array of .char. from a string literal with type array of .int." } */
void f106(void) { V4 v4 = {}; if (v4); } /* { dg-error "used vector type where scalar is required" } */
void f107(void) { V2 v2 = {}; if (v2); } /* { dg-error "used vector type where scalar is required" } */
void f108(void) { V4 v4 = {}; fn(v4); } /* { dg-error "redefinition of .t1826.|incompatible type for argument 1" } */
void f109(void) { V2 v2 = {}; fn(v2); } /* { dg-error "incompatible type for argument 1" } */
void f110(void) { __builtin_isnan(1); } /* { dg-error "non-floating-point argument in call to function .__builtin_isnan." } */
void f111(void) { __builtin_isnan(0); } /* { dg-error "non-floating-point argument in call to function .__builtin_isnan." } */
void f112(void) { (_Complex double)vf; } /* { dg-error "pointer value used where a complex was expected" } */
void f113(void) { (_Complex double)fn; } /* { dg-error "pointer value used where a complex was expected" } */
void f114(void) { struct X *ip = 0; *ip; } /* { dg-error "invalid use of undefined type .struct X." } */
void f115(void) { struct X *ip = 0; !*ip; } /* { dg-error "invalid use of undefined type .struct X.|wrong type argument to unary exclamation mark" } */
void f116(void) { struct X *ip = 0; ip++; } /* { dg-error "increment of pointer to an incomplete type .struct X." } */
void f117(void) { struct X *ip = 0; --ip; } /* { dg-error "decrement of pointer to an incomplete type .struct X." } */
void f118(void) { struct X *ip = 0; *ip++; } /* { dg-error "increment of pointer to an incomplete type .struct X." } */
void f119(void) { switch (vf) { default: } } /* { dg-error "switch quantity not an integer" } */
void f120(void) { switch (fn) { default: } } /* { dg-error "switch quantity not an integer" } */
void f121(void) { V4 v4 = {}; (double)v4; } /* { dg-error "vector value used where a floating-point was expected" } */
void f122(void) { V2 v2 = {}; (double)v2; } /* { dg-error "vector value used where a floating-point was expected" } */
void f123(void) { V4 v4 = {}; int y = v4; } /* { dg-error "incompatible types when" } */
void f124(void) { V2 v2 = {}; int y = v2; } /* { dg-error "incompatible types when" } */
void f125(void) { union U un = {}; if (un); } /* { dg-error "used union type value where scalar is required" } */
void f126(void) { union U un = {}; (_Bool)un; } /* { dg-error "used union type value where scalar is required" } */
void f127(void) { struct X *ip = 0; typeof(*ip) y; } /* { dg-error "storage size of .y. isn.t known" } */
void f200(void) { enum E e = A; int *p = 0; e = p; } /* { dg-error "incompatible types when assigning to type .enum E. from type" } */
void f201(void) { enum E e = (void *)0; } /* { dg-error "incompatible types when initializing type .enum E. using type" } */
void f202(void) { union U un = {}; V4 v4 = {}; un = v4; } /* { dg-error "incompatible types when assigning to type .union U. from type" } */
typedef union { V4 v; F4 f; } __attribute__((transparent_union)) TU; void ft(TU);
void f203(void) { V4 v4 = {}; F4 f4 = {}; ft(v4); ft(f4); } /* { dg-error "incompatible type for argument 1" } */
typedef _Decimal32 D3 __attribute__((vector_size(16))); struct bf { int a : 3; };
void f210(void) { D3 d = {}; _Decimal32 x = 1; _Decimal64 y = 1; d - x; d - 1.0dd; d - y; } /* { dg-error "conversion of scalar ._Decimal64. to vector.* involves truncation" } */
void f211(void) { D3 d = {}; d - 1; } /* { dg-error "conversion of scalar .int. to vector.* involves truncation" } */
void f212(void) { V4 v = {}; v - 1.0df; } /* { dg-error "cannot mix operands of decimal floating and vector types" } */
void f213(int x) { __asm__("" : "=r"((long)x)); } /* { dg-error "lvalue required in .asm. statement" } */
void f214(const int x) { __asm__("" : "=r"((int)x)); } /* { dg-error "read-only (parameter|variable)" } */
void f215(struct bf *x) { __asm__("" : "=m"(x->a)); } /* { dg-error "cannot take address of bit-field" } */
void f216(void *x) { __asm__("" : : "rm"(*x)); } /* { dg-error "invalid use of void expression" } */
void f217(void *x) { __asm__("" : : "m"(*x)); } /* { dg-error "memory input .*is not directly addressable" } */
void f218(int x) { __asm__("" : : "m"(x)); __asm__("" : : "m"((unsigned)x)); __asm__("" : : "m"(x + 1)); } /* { dg-error "memory input .*is not directly addressable" } */
