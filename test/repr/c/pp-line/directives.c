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
#define EQ(a, b) ((a) == (b))
#define AEQ EQ
#if ID( \
  __LINE__) == 35
i1 35;
#elif ID( \
  __LINE__) == 34
i1 34;
#else
i1 none;
#endif
#if ALIAS( \
  __LINE__) == 43
i2 own;
#elif ALIAS(\
\
  __LINE__) == 45
i2 line;
#elif __LINE__ == 48
i3 first;
#endif
#line ALIAS(\
 500)
i4 __LINE__;
i5 ALIAS(

 L
#if __LINE__ == 506
 yes L
#else
 no __LINE__
#endif
 L);
#include XSTR(inc.h)
i6 ALIAS(
_Pragma("GCC poison foo")
 L);
i7 ALIAS(1) L
 L;
i8 VA(ALIAS)(

 L);
i9 AVA(ALIAS)(

 L);
i10 ALIAS(

 L
#if ID(1) && ID(ID(L)) && F(
 yes L
#endif
#if ID(1) && ID(ID(L))
 yes L
#endif
 L);
i11 PAIR(

 L
#if ID(1) && ID(ID(L))
 yes L
#endif
 L);
i12 ID(

 L
#if ALIAS(1) && ALIAS(ID(L))
 yes L
#endif
 L);
