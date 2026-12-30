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
#define RET0() ID
#define RETA(x) ALIAS
#define RETP(x) ID x
#define ORET RET(0)
#define ORETA RETA(0)
#define ORET0 RET0()
#define OPEN ID (
#define FOPEN(x) ID ( x
#define LP (
#define OCALL ID(ID)
#define NEST(x) ALIAS2(x) L
#define MID ID(ID(1) L) ID
#define TWOF ID(1) ID(
#define LAST x ID
#define ID3(x) x ID
#define AID3 ID3
d01 RET(0)(

 __LINE__

 L);
d02 RET0()(

 __LINE__

 L);
d03 RETA(0)(

 __LINE__

 L);
d04 RETP(

 (__LINE__

 L));
d05 ORET(

 __LINE__

 L);
d06 ORETA(

 __LINE__

 L);
d07 ORET0(

 __LINE__

 L);
d08 OPEN

 __LINE__

 L);
d09 FOPEN(

 L)

 __LINE__

 L);
d10 ID LP

 __LINE__

 L);
d11 MID(

 __LINE__

 L);
d12 TWOF

 __LINE__

 L);
d13 LAST(

 __LINE__

 L);
d14 ID3(

 __LINE__)(

 __LINE__);
d15 AID3(

 __LINE__)(

 __LINE__);
d16 AID3(

 __LINE__)(

 __LINE__)

 __LINE__ L;
d17 RET(

 0)(

 __LINE__);
d18 RET(

 0)

 (

 __LINE__) __LINE__;
d19 ID(RET(

 0)(

 __LINE__)

 __LINE__);
d20 ID(

 ALIAS)(

 __LINE__);
d21 ID3(0)(ALIAS(

 __LINE__)

 __LINE__);
d22 ALIAS(RET(0)(

 __LINE__)

 __LINE__);
d23 E ALIAS(

 __LINE__);
d24 EF() ALIAS(

 __LINE__);
d25 ID(E ALIAS(

 __LINE__));
d26 ID(1 L ALIAS(

 __LINE__));
d27 RET(0)

 __LINE__;
d28 ALIAS

 __LINE__;
d29 ALIAS

 L;
d30 ID(ALIAS

 __LINE__);
d31 ID(ID

 __LINE__

 L);
d32 RETA(

 0)(

 __LINE__);
d33 ID(

 RETA(

 0)(

 __LINE__));
d34 TWO(

 ID

 (0) L,

 __LINE__);
d35 LAST(ID(

 __LINE__) L

 L);
d36 LAST(LAST(

 __LINE__) L

 L);
d37 ID(LAST(LAST(

 __LINE__) L

 L)

 L);
d38 NEST(

 __LINE__

 L);
d39 ID3(ID3(

 __LINE__)(

 L))(

 L);
