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
#line 100
#if ID( \
 \
 __LINE__) == 100
ID is 100;
#endif
#line 100
#if ID( \
 \
 __LINE__) == 101
ID is 101;
#endif
#line 100
#if ID( \
 \
 __LINE__) == 102
ID is 102;
#endif
#line 100
#if ALIAS( \
 \
 __LINE__) == 100
ALIAS is 100;
#endif
#line 100
#if ALIAS( \
 \
 __LINE__) == 101
ALIAS is 101;
#endif
#line 100
#if ALIAS( \
 \
 __LINE__) == 102
ALIAS is 102;
#endif
#line 100
#if AXCAT( \
 \
 1,__LINE__) == 1100
AXCAT is 100;
#endif
#line 100
#if AXCAT( \
 \
 1,__LINE__) == 1101
AXCAT is 101;
#endif
#line 100
#if AXCAT( \
 \
 1,__LINE__) == 1102
AXCAT is 102;
#endif
#line 100
#line ALIAS( \
 \
 __LINE__)
after line L;
#line 200
#include ID( \
 "inc.h")
L;
