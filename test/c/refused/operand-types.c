/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-front-silent-1224: operands, conversions and conditions of types their operator does not take. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
typedef int V4 __attribute__((vector_size(16))); typedef long long V2 __attribute__((vector_size(16))); typedef float F4 __attribute__((vector_size(16)));
enum E { A, B }; struct X; struct S { int a; char *p; unsigned bf : 5; long lb : 40; }; union U { int a; float f; }; void vf(void); int fn(int); int nf(); struct S sf(void); extern struct X xo; extern int xa[];
void t434(void) { int *p = 0; (void)(p + p); } /* { dg-error "invalid operands to binary . .have .int .. and .int ..." } */
void t2234(void) { int *p = 0; (void)(p * p); } /* { dg-error "invalid operands to binary . .have .int .. and .int ..." } */
void t1551(void) { struct X *ip = 0; (void)(ip - ip); } /* { dg-error "arithmetic on pointer to an incomplete type" } */
void t26(void) { int i = 1; F4 f4 = {}; (void)(i + f4); } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation" } */
void t914(void) { int i = 1; int *p = 0; (void)(i - p); } /* { dg-error "invalid operands to binary - .have .int. and .int ..." } */
void t926(void) { int i = 1; F4 f4 = {}; (void)(i - f4); } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation" } */
void t1826(void) { int i = 1; F4 f4 = {}; (void)(i * f4); } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation" } */
void t204(void) { float f = 1; V4 v4 = {}; (void)(f + v4); } /* { dg-error "cannot convert value to a vector" } */
void t1104(void) { float f = 1; V4 v4 = {}; (void)(f - v4); } /* { dg-error "cannot convert value to a vector" } */
void t2004(void) { float f = 1; V4 v4 = {}; (void)(f * v4); } /* { dg-error "cannot convert value to a vector" } */
void t21(void) { int i = 1; struct X *ip = 0; (void)(i + ip); } /* { dg-error "invalid use of undefined type .struct X." } */
void t1530(void) { int i = 1; struct X *ip = 0; (void)(ip - i); } /* { dg-error "invalid use of undefined type .struct X." } */
void t748(void) { V4 v4 = {}; _Decimal64 dd = 1; (void)(v4 + dd); } /* { dg-error "cannot mix operands of decimal floating and vector types" } */
void t1648(void) { V4 v4 = {}; _Decimal64 dd = 1; (void)(v4 - dd); } /* { dg-error "cannot mix operands of decimal floating and vector types" } */
void t791(void) { _Complex int ci = 1; F4 f4 = {}; (void)(f4 + ci); } /* { dg-error "vector value used where a floating-point was expected" } */
void t1691(void) { _Complex int ci = 1; F4 f4 = {}; (void)(f4 - ci); } /* { dg-error "vector value used where a floating-point was expected" } */
void t3134(void) { int *p = 0; (void)(p / p); } /* { dg-error "invalid operands to binary / .have .int .. and .int ..." } */
void t4034(void) { int *p = 0; (void)(p % p); } /* { dg-error "invalid operands to binary % .have .int .. and .int ..." } */
void t2726(void) { int i = 1; F4 f4 = {}; (void)(i / f4); } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation" } */
void t3626(void) { int i = 1; F4 f4 = {}; (void)(i % f4); } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation" } */
void t4514(void) { int i = 1; int *p = 0; (void)(i << p); } /* { dg-error "invalid operands to binary << .have .int. and .int ..." } */
void t2904(void) { float f = 1; V4 v4 = {}; (void)(f / v4); } /* { dg-error "cannot convert value to a vector" } */
void t4584(void) { long l = 1; V4 v4 = {}; (void)(l << v4); } /* { dg-error "conversion of scalar .long int. to vector .V4. .aka .__vector.4. int.. involves truncation" } */
void t2548(void) { V4 v4 = {}; _Decimal64 dd = 1; (void)(v4 * dd); } /* { dg-error "cannot mix operands of decimal floating and vector types" } */
void t3448(void) { V4 v4 = {}; _Decimal64 dd = 1; (void)(v4 / dd); } /* { dg-error "cannot mix operands of decimal floating and vector types" } */
void t2591(void) { _Complex int ci = 1; F4 f4 = {}; (void)(f4 * ci); } /* { dg-error "vector value used where a floating-point was expected" } */
void t5834(void) { int *p = 0; (void)(p & p); } /* { dg-error "invalid operands to binary & .have .int .. and .int ..." } */
void t6982(void) { struct S s = {}; (void)(s < s); } /* { dg-error "invalid operands to binary < .have .struct S. and .struct S.." } */
void t6326(void) { int i = 1; F4 f4 = {}; (void)(i < f4); } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation" } */
void t5484(void) { long l = 1; V4 v4 = {}; (void)(l & v4); } /* { dg-error "conversion of scalar .long int. to vector .V4. .aka .__vector.4. int.. involves truncation" } */
void t7226(void) { int i = 1; F4 f4 = {}; (void)(i == f4); } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation" } */
void t7045(void) { V4 v4 = {}; V2 v2 = {}; (void)(v4 < v2); } /* { dg-error "comparing vectors with different element types" } */
void t7394(void) { float f = 1; int *p = 0; (void)(f == p); } /* { dg-error "invalid operands to binary == .have .float. and .int ..." } */
void t8844(void) { V4 v4 = {}; (void)(v4 && v4); } /* { dg-error "used vector type where scalar is required" } */
void t9049(void) { int i = 1; V4 v4 = {}; i = v4; } /* { dg-error "incompatible types when assigning to type .int. from type .V4. .aka .__vector.4. int.." } */
void t8782(void) { struct S s = {}; (void)(s && s); } /* { dg-error "used struct type value where scalar is required" } */
void t8813(void) { union U un = {}; (void)(un && un); } /* { dg-error "used union type value where scalar is required" } */
void t8124(void) { int i = 1; V4 v4 = {}; (void)(i && v4); } /* { dg-error "invalid operands to binary && .have .int. and .V4. .aka .__vector.4. int..." } */
void t7945(void) { V4 v4 = {}; V2 v2 = {}; (void)(v4 == v2); } /* { dg-error "comparing vectors with different element types" } */
void t9028(void) { int i = 1; int *p = 0; (void)(i ? i : p); } /* { dg-error "pointer/integer type mismatch in conditional expression" } */
void t9048(void) { int i = 1; V4 v4 = {}; (void)(i ? i : v4); } /* { dg-error "type mismatch in conditional expression" } */
void t10928(void) { int *p = 0; p += p; } /* { dg-error "invalid operands to binary . .have .int .. and .int ..." } */
void t11198(void) { int *p = 0; p *= p; } /* { dg-error "invalid operands to binary . .have .int .. and .int ..." } */
void t11468(void) { int *p = 0; p %= p; } /* { dg-error "invalid operands to binary % .have .int .. and .int ..." } */
void t12008(void) { int *p = 0; p |= p; } /* { dg-error "invalid operands to binary . .have .int .. and .int ..." } */
void t11738(void) { int *p = 0; p <<= p; } /* { dg-error "invalid operands to binary << .have .int .. and .int ..." } */
void t10802(void) { int i = 1; int *p = 0; i += p; } /* { dg-error "assignment to .int. from .int .. makes integer from pointer without a cast" } */
void t11034(void) { int i = 1; F4 f4 = {}; f4 += i; } /* { dg-error "conversion of scalar .int. to vector .F4. .aka .__vector.4. float.. involves truncation" } */
void t12114(void) { int i = 1; F4 f4 = {}; f4 |= i; } /* { dg-error "invalid operands to binary . .have .F4. .aka .__vector.4. float.. and .int.." } */
void t12010(void) { int *p = 0; V4 v4 = {}; p |= v4; } /* { dg-error "invalid operands to binary . .have .int .. and .V4. .aka .__vector.4. int..." } */
void t10858(void) { float f = 1; V4 v4 = {}; f += v4; } /* { dg-error "cannot convert value to a vector" } */
void t12109(void) { V4 v4 = {}; V2 v2 = {}; v2 |= v4; } /* { dg-error "invalid operands to binary . .have .V2. .aka .__vector.2. long long int.. and .V4. .aka .__vector.4. int..." } */
void t10989(void) { int i = 1; struct X *ip = 0; ip += i; } /* { dg-error "invalid use of undefined type .struct X." } */
void t11024(void) { V4 v4 = {}; _Decimal64 dd = 1; v4 += dd; } /* { dg-error "cannot mix operands of decimal floating and vector types" } */
void t12113(void) { V2 v2 = {}; _Decimal64 dd = 1; v2 |= dd; } /* { dg-error "invalid operands to binary . .have .V2. .aka .__vector.2. long long int.. and ._Decimal64.." } */
void t11039(void) { _Complex double cd = 1; F4 f4 = {}; f4 += cd; } /* { dg-error "vector value used where a floating-point was expected" } */
void t307(void) { &1; } /* { dg-error "lvalue required as unary .&. operand" } */
void t308(void) { &0; } /* { dg-error "lvalue required as unary .&. operand" } */
void t145(void) { !xo; } /* { dg-error ".xo. has an incomplete type .struct X." } */
void t192(void) { +vf; } /* { dg-error "wrong type argument to unary plus" } */
void t193(void) { +fn; } /* { dg-error "wrong type argument to unary plus" } */
void t357(void) { xo++; } /* { dg-error ".xo. has an incomplete type .struct X." } */
void t731(void) { 1->a; } /* { dg-error "invalid type argument of .->. .have .int.." } */
void t732(void) { 0->a; } /* { dg-error "invalid type argument of .->. .have .int.." } */
void t138(void) { !vf(); } /* { dg-error "invalid use of void expression" } */
void t563(void) { vf[0]; } /* { dg-error "subscripted value is neither array nor pointer nor vector" } */
void t564(void) { fn[0]; } /* { dg-error "subscripted value is neither array nor pointer nor vector" } */
void t350(void) { vf()++; } /* { dg-error "invalid use of void expression" } */
void t1473(void) { (V4)1; } /* { dg-error "cannot convert a value of type .int. to vector type .__vector.4. int. which has different size" } */
void t1474(void) { (V4)0; } /* { dg-error "cannot convert a value of type .int. to vector type .__vector.4. int. which has different size" } */
void t721(void) { vf()->a; } /* { dg-error "void value not ignored as it ought to be" } */
void t1464(void) { (V4)vf; } /* { dg-error "cannot convert value to a vector" } */
void t1465(void) { (V4)fn; } /* { dg-error "cannot convert value to a vector" } */
void t516(void) { sizeof xo; } /* { dg-error "invalid application of .sizeof. to incomplete type .struct X." } */
void t517(void) { sizeof xa; } /* { dg-error "invalid application of .sizeof. to incomplete type .int..." } */
void t880(void) { if (vf()); } /* { dg-error "void value not ignored as it ought to be" } */
void t883(void) { if (sf()); } /* { dg-error "used struct type value where scalar is required" } */
void t1843(void) { fn("ab"); } /* { dg-error "passing argument 1 of .fn. makes integer from pointer without a cast" } */
void t1853(void) { fn(L"a"); } /* { dg-error "passing argument 1 of .fn. makes integer from pointer without a cast" } */
void t1148(void) { (int)sf(); } /* { dg-error "aggregate value used where an integer was expected" } */
void t1201(void) { (char)sf(); } /* { dg-error "aggregate value used where an integer was expected" } */
void t1252(void) { (double)vf; } /* { dg-error "pointer value used where a floating-point was expected" } */
void t1253(void) { (double)fn; } /* { dg-error "pointer value used where a floating-point was expected" } */
void t1369(void) { (int *)1.5; } /* { dg-error "cannot convert to a pointer type" } */
void t1483(void) { (V4)undecl; } /* { dg-error ".undecl. undeclared .first use in this function." } */
void t1307(void) { (_Bool)sf(); } /* { dg-error "used struct type value where scalar is required" } */
void t1360(void) { (int *)sf(); } /* { dg-error "cannot convert to a pointer type" } */
void t1420(void) { (struct S)1; } /* { dg-error "conversion to non-scalar type requested" } */
void t1421(void) { (struct S)0; } /* { dg-error "conversion to non-scalar type requested" } */
void t2002(void) { int y = "ab"; } /* { dg-error "initialization of .int. from .char .. makes integer from pointer without a cast" } */
void t2012(void) { int y = L"a"; } /* { dg-error "initialization of .int. from .int .. makes integer from pointer without a cast" } */
void t2162(void) { char y[] = 1; } /* { dg-error "invalid initializer" } */
void t2163(void) { char y[] = 0; } /* { dg-error "invalid initializer" } */
void t2265(void) { typeof(xo) y; } /* { dg-error "storage size of .y. isn.t known" } */
void t2266(void) { typeof(xa) y; } /* { dg-error "array size missing in .y." } */
void t2205(void) { auto y = vf(); } /* { dg-error "variable or field .y. declared void" } */
void t1271(void) { (double)undecl; } /* { dg-error ".undecl. undeclared .first use in this function." } */
void t2258(void) { typeof(vf()) y; } /* { dg-error "variable or field .y. declared void" } */
void t2171(void) { char y[] = L"a"; } /* { dg-error "cannot initialize array of .char. from a string literal with type array of .int." } */
void t872(void) { V4 v4 = {}; if (v4); } /* { dg-error "used vector type where scalar is required" } */
void t873(void) { V2 v2 = {}; if (v2); } /* { dg-error "used vector type where scalar is required" } */
void t1826(void) { V4 v4 = {}; fn(v4); } /* { dg-error "redefinition of .t1826." } */
void t1827(void) { V2 v2 = {}; fn(v2); } /* { dg-error "incompatible type for argument 1 of .fn." } */
void t2427(void) { __builtin_isnan(1); } /* { dg-error "non-floating-point argument in call to function .__builtin_isnan." } */
void t2428(void) { __builtin_isnan(0); } /* { dg-error "non-floating-point argument in call to function .__builtin_isnan." } */
void t1570(void) { (_Complex double)vf; } /* { dg-error "pointer value used where a complex was expected" } */
void t1571(void) { (_Complex double)fn; } /* { dg-error "pointer value used where a complex was expected" } */
void t233(void) { struct X *ip = 0; *ip; } /* { dg-error "invalid use of undefined type .struct X." } */
void t155(void) { struct X *ip = 0; !*ip; } /* { dg-error "invalid use of undefined type .struct X." } */
void t339(void) { struct X *ip = 0; ip++; } /* { dg-error "increment of pointer to an incomplete type .struct X." } */
void t392(void) { struct X *ip = 0; --ip; } /* { dg-error "decrement of pointer to an incomplete type .struct X." } */
void t367(void) { struct X *ip = 0; *ip++; } /* { dg-error "increment of pointer to an incomplete type .struct X." } */
void t987(void) { switch (vf) { default: } } /* { dg-error "switch quantity not an integer" } */
void t988(void) { switch (fn) { default: } } /* { dg-error "switch quantity not an integer" } */
void t1243(void) { V4 v4 = {}; (double)v4; } /* { dg-error "vector value used where a floating-point was expected" } */
void t1244(void) { V2 v2 = {}; (double)v2; } /* { dg-error "vector value used where a floating-point was expected" } */
void t1985(void) { V4 v4 = {}; int y = v4; } /* { dg-error "incompatible types when initializing type .int. using type .V4. .aka .__vector.4. int.." } */
void t1986(void) { V2 v2 = {}; int y = v2; } /* { dg-error "incompatible types when initializing type .int. using type .V2. .aka .__vector.2. long long int.." } */
void t871(void) { union U un = {}; if (un); } /* { dg-error "used union type value where scalar is required" } */
void t1295(void) { union U un = {}; (_Bool)un; } /* { dg-error "used union type value where scalar is required" } */
void t2275(void) { struct X *ip = 0; typeof(*ip) y; } /* { dg-error "storage size of .y. isn.t known" } */
