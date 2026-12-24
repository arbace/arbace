/* ci-run verdict: exit 0. A macro's variable arguments with the blanks written around their commas (c-front-silent-1224): `a , b,c`
   stringized is "a , b,c", ci gave "a, b,c"; a line end or a comment is a blank; the same through __VA_OPT__, a named variable
   parameter and GNU's `, ## args`, which ci refused for a named one, and whose comma it dropped where the argument was only empty.
   Each row's text is gcc 15.2's own (-std=gnu23). Checks itself. */
#include <stdio.h>
#include <string.h>
static int bad, row;
static void check (const char *got, const char *want) { row++; if (strcmp (got, want)) { printf ("%d: \"%s\", not \"%s\"\n", row, got, want); bad = 1; } }
#define T(x, w) check (x, w)
#define S(...) #__VA_ARGS__
#define N(args...) #args
#define F(a, ...) #a "|" #__VA_ARGS__
#define FN(a, rest...) #a "|" #rest
#define O(...) #__VA_OPT__(__VA_ARGS__)
#define OT(...) #__VA_OPT__([ __VA_ARGS__ ])
#define OS(...) #__VA_OPT__(  #__VA_ARGS__  )
#define G(a, ...) S(a, ##__VA_ARGS__)
#define GN(a, rest...) S(a, ##rest)
#define P(...) S(x ## __VA_ARGS__ ## y)
#define E1(...) S(__VA_ARGS__)
#define E2(a, ...) S(a,__VA_ARGS__)
#define E3(a, ...) S(a , __VA_ARGS__)
#define EMPTY
#define CM ,
#define SP a , b
#define W(...) S([__VA_ARGS__])
#define V(...) S(__VA_OPT__(__VA_ARGS__) |)

static void rows0 (void) {
  T (S(a , b,c), "a , b,c");
  T (S(a ,b , c,d ,e), "a ,b , c,d ,e");
  T (S( a , b ), "a , b");
  T (S(,), ",");
  T (S( , ), ",");
  T (S( ,), ",");
  T (S(, ), ",");
  T (S(a,,b), "a,,b");
  T (S(a, ,b), "a, ,b");
  T (S(a , , b), "a , , b");
  T (S(a ,, b), "a ,, b");
  T (S(), "");
  T (S( ), "");
  T (N(a , b,c), "a , b,c");
  T (N(a ,
      b
      ,c), "a , b ,c");
  T (S(a/**/,/**/b), "a , b");
  T (S(a /* x */ , /* y */b,/* z */ c/* w */ ,d), "a , b, c ,d");
  T (S(a
,b), "a ,b");
  T (S(a // t
      ,b // u
      , c), "a ,b , c");
  T (F(p , a , b,c), "p|a , b,c");
  T (F(p,a , b,c), "p|a , b,c");
  T (F(p , a ,b), "p|a ,b");
  T (F(p), "p|");
  T (F(p,), "p|");
  T (F(p , ), "p|");
  T (FN(p , a , b,c), "p|a , b,c");
  T (O(a , b,c), "a , b,c");
  T (O(a ,b), "a ,b");
  T (O(), "");
  T (OT(a , b,c), "[ a , b,c ]");
  T (OS(a , b,c), "\"a , b,c\"");
  T (G(p, a , b,c), "p, a , b,c");
  T (G(p,a ,b), "p,a ,b");
  T (G(p , a), "p, a");
  T (G(p), "p");
  T (G(p,), "p,");
  T (GN(p, a , b,c), "p, a , b,c");
  T (GN(p , a ,b), "p, a ,b");
  T (GN(p), "p");
  T (P(a , b,c), "xa , b,cy");
  T (P(a ,b), "xa ,by");
  T (E1(a , b,c), "a , b,c");
  T (E1(a ,b , c), "a ,b , c");
  T (E1( a , b ), "a , b");
  T (E2(p,a , b), "p,a , b");
  T (E2(p , a ,b), "p,a ,b");
  T (E3(p,a ,b), "p , a ,b");
  T (E1(EMPTY a EMPTY , EMPTY b,EMPTY c), "a , b, c");
  T (E1(a CM b), "a , b");
  T (E1(SP ,SP), "a , b ,a , b");
  T (E1(SP,SP), "a , b,a , b");
  T (S(EMPTY a EMPTY , EMPTY b), "EMPTY a EMPTY , EMPTY b");
  T (W(a , b), "[a , b]");
  T (W( a ,b ), "[a ,b]");
  T (W(), "[]");
  T (V(a , b,c), "a , b,c |");
  T (V(a ,b), "a ,b |");
  T (V(), "|");
  T (S((a , b) , (c,d) ,"x , y" , ','), "(a , b) , (c,d) ,\"x , y\" , ','");
  T (S(f (a , b),g(c ,d)), "f (a , b),g(c ,d)");
  T (S(a  ,   b), "a , b");
  T (S(a	,	b), "a , b");
  T (S(a ,\
b , \
 c), "a ,b , c");
  T (E1(S(a , b) , S(c ,d)), "\"a , b\" , \"c ,d\"");
}

#undef S
#define S(...) #__VA_ARGS__
#define X(...) S(__VA_ARGS__)
#define A1(...) S(x, ##__VA_ARGS__)
#define A2(...) S(x,##__VA_ARGS__)
#define A3(a, ...) S(x , ## __VA_ARGS__ | a)
#define A4(a, r...) S(x,## r)
#define A5(a, r...) S(x ## r)
#define A6(a, b) S(a ## b)
#define A7(a, ...) S(f(a, ##__VA_ARGS__))
#define A8(a, ...) S(__VA_OPT__(a, ##__VA_ARGS__) z)
#define A9(a, ...) S([a __VA_OPT__(,) __VA_ARGS__])
#define B1(a, ...) S(a,##__VA_ARGS__,z)
#define ONE 1
#define L(a, ...) S(a, ##__VA_ARGS__)

static void rows1 (void) {
  T (A1(), "x");
  T (A1( ), "x");
  T (A1(a), "x,a");
  T (A1( a ,b), "x, a ,b");
  T (A1(a , b,c), "x,a , b,c");
  T (A2(), "x");
  T (A2(a), "x,a");
  T (A2( a), "x, a");
  T (A2(a , b), "x,a , b");
  T (A3(p), "x | p");
  T (A3(p,), "x , | p");
  T (A3(p, q ,r), "x , q ,r | p");
  T (A3(p,q , r), "x ,q , r | p");
  T (A4(p), "x");
  T (A4(p,), "x,");
  T (A4(p, ), "x,");
  T (A4(p,q), "x,q");
  T (A4(p, q), "x, q");
  T (A5(p), "x");
  T (A5(p,), "x");
  T (A5(p,q , r), "xq , r");
  T (A6(p,q), "pq");
  T (A6(,q), "q");
  T (A6(p,), "p");
  T (A6(,), "");
  T (A7(p), "f(p)");
  T (A7(p,), "f(p,)");
  T (A7(p, q , r), "f(p, q , r)");
  T (A8(p), "z");
  T (A8(p,), "z");
  T (A8(p,q , r), "p,q , r z");
  T (A9(p), "[p ]");
  T (A9(p,), "[p ]");
  T (A9(p,q , r), "[p , q , r]");
  T (B1(p), "p,z");
  T (B1(p,), "p,,z");
  T (B1(p, q ,r), "p, q ,r,z");
  T (L(ONE, ONE , ONE,ONE), "1, ONE , ONE,ONE");
  T (X(ONE , ONE,ONE), "1 , 1,1");
}

int main (void) {
  rows0 (); rows1 ();
  if (!bad) printf ("variadic-blanks: ok, %d rows\n", row);
  return bad;
}
