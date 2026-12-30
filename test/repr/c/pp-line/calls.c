#include "inc.h"
#define ID(x) x
#define TWO(x, y) x y
#define L __LINE__
#define LL L
#define CALL(x) __LINE__
#define BOTH(x) x __LINE__ x
#define ALIAS ID
#define ALIAS2 ALIAS
#define ATWO TWO
#define ACALL CALL
#define ABOTH BOTH
#define STR(x) #x
#define XSTR(x) STR(x)
#define ASTR STR
#define AXSTR XSTR
#define CAT(a, b) a ## b
#define XCAT(a, b) CAT(a, b)
#define ACAT CAT
#define AXCAT XCAT
#define E
#define EF() 
#define ONE 1
#define PAIR ID(100) + ID
#define TAIL(x) x + ID
#define VA(...) __VA_ARGS__
#define AVA VA
#define OPT(a, ...) a __VA_OPT__(__LINE__ __VA_ARGS__)
#define AOPT OPT
#define WRAP(x) ALIAS(x)
#define AWRAP WRAP
#define INNER(x) ID(x) __LINE__
#define RET(x) ID
c01 __LINE__ L LL CALL(0);
c02 ID(

 __LINE__ L
 LL);
c03 ALIAS(

 __LINE__ L
 LL);
c04 ALIAS2(

 __LINE__

 L);
c05 ID(ALIAS(

 __LINE__
 ) __LINE__

 __LINE__);
c06 ALIAS(ID(

 __LINE__
 ) __LINE__

 __LINE__);
c07 ALIAS(ALIAS(

 __LINE__
 ) __LINE__

 __LINE__);
c08 TWO(

 __LINE__,

 __LINE__);
c09 ATWO(

 __LINE__,

 __LINE__);
c10 ID(
 ONE
 __LINE__
 ONE
 __LINE__);
c11 ID(
 E
 __LINE__
 EF()
 __LINE__);
c12 TWO(
 ONE,
 __LINE__);
c13 TWO(
 ID(1),
 __LINE__) __LINE__;
c14 CALL(

 0);
c15 ACALL(

 0);
c16 BOTH(

 __LINE__);
c17 ABOTH(

 __LINE__);
c18 STR(

 __LINE__);
c19 XSTR(

 __LINE__);
c20 ASTR(

 __LINE__);
c21 AXSTR(

 __LINE__);
c22 CAT(x,

 __LINE__);
c23 XCAT(x,

 __LINE__);
c24 ACAT(x,

 __LINE__);
c25 AXCAT(x,

 __LINE__);
c26 PAIR(

 __LINE__

 L);
c27 TAIL(

 __LINE__)(

 __LINE__

 L);
c28 ALIAS

 (

 __LINE__);
c29 ID

 (

 __LINE__);
c30 VA(

 __LINE__,

 L,
 CALL(

 ));
c31 AVA(

 __LINE__,

 L,
 CALL(

 ));
c32 OPT(

 __LINE__,

 L);
c33 AOPT(

 __LINE__,

 L);
c34 WRAP(

 __LINE__

 L);
c35 AWRAP(

 __LINE__

 L);
c36 INNER(

 __LINE__

 );
c37 RET(

 __LINE__)(

 __LINE__);
c38 ID(ID(

 __LINE__)

 __LINE__);
c39 ID(ID(ALIAS(

 __LINE__))

 __LINE__);
c40 ID(ID)(

 __LINE__);
c41 ID(
 ID)(

 __LINE__

 L);
c42 ID(L
 __LINE__

 __LINE__ ALIAS(

 __LINE__) __LINE__

 __LINE__);
c43 ALIAS(1) __LINE__ ALIAS(

 1

) __LINE__;
c44 ID(

 1

) __LINE__ L;
#line 1000
c45 ALIAS(

 __LINE__);
c46 ID(

 __LINE__);
c47 HALIAS(

 __LINE__) HL HID(

 __LINE__);
c48 E ID(

 __LINE__);
c49 ID(ACALL(

 0)

 CALL(

 0));
c50 ID(
 CALL
 (
 0
 )
 __LINE__);
c51 L

 (__LINE__);
c52 ID(

 __COUNTER__ __LINE__
 __LINE__);
c53 ID(

 __FILE__ __LINE__
 __LINE__);
c54 ID(

 __INCLUDE_LEVEL__
 __LINE__);
c55 STR(L

 __LINE__) L;
