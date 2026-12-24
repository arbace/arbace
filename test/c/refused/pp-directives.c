/* { dg-do preprocess } */
/* { dg-options "-std=gnu23 -w" } */
/* c-front-silent-1224: directives the preprocessor passed over without a word. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
enum { zz = 1 };
#nonsense /* { dg-error "invalid preprocessing directive #nonsense" } */
#nonsense x /* { dg-error "invalid preprocessing directive #nonsense" } */
#include_nxt <stddef.h> /* { dg-error "invalid preprocessing directive #include_nxt" } */
#+ /* { dg-error "invalid preprocessing directive #." } */
#
# "a" /* { dg-error "invalid preprocessing directive #.a." } */
# 1x /* { dg-error ".1x. after .#. is not a positive integer" } */
# 1.5 /* { dg-error ".1.5. after .#. is not a positive integer" } */
# 5 x /* { dg-error ".x. is not a valid filename" } */
#line /* { dg-error "unexpected end of file after .#line.|attempt to use poisoned .yy." } */
#line -1 /* { dg-error ".-. after .#line. is not a positive integer|invalid .#pragma push_macro. directive" } */
#line x /* { dg-error ".x. after .#line. is not a positive integer|invalid .#pragma push_macro. directive" } */
#line 1.5 /* { dg-error ".1.5. after .#line. is not a positive integer|invalid .#pragma pop_macro. directive" } */
#line 0x10 /* { dg-error ".0x10. after .#line. is not a positive integer" } */
#line 1 x /* { dg-error ".x. is not a valid filename" } */
#line 1 L"a" /* { dg-error ".L.a.. is not a valid filename" } */
#ident /* { dg-error "invalid #ident directive" } */
#ident x /* { dg-error "invalid #ident directive" } */
#ident "x"
#sccs L"x" /* { dg-error "invalid #sccs directive" } */
#assert /* { dg-error "assertion without predicate" } */
#assert 1 /* { dg-error "predicate must be an identifier" } */
#assert x /* { dg-error "missing ... after predicate" } */
#assert x(y)
#unassert /* { dg-error "assertion without predicate" } */
#pragma GCC error "m" /* { dg-error "m" } */
#pragma GCC error m /* { dg-error "invalid .#pragma GCC error. directive" } */
#pragma GCC poison zz 1 /* { dg-error "invalid .#pragma GCC poison. directive" } */
int a = sizeof zz; /* { dg-error "attempt to use poisoned .zz." } */
#pragma GCC poison yy
int yy; /* { dg-error "attempt to use poisoned .yy." } */
#pragma push_macro /* { dg-error "invalid .#pragma push_macro. directive" } */
#pragma push_macro(x) /* { dg-error "invalid .#pragma push_macro. directive" } */
#pragma pop_macro("a" /* { dg-error "invalid .#pragma pop_macro. directive" } */
#pragma push_macro("a")
_Pragma("GCC error \"x\"") /* { dg-error "x" } */
#if 0
#nonsense
#line x
#define 1
#endif
int z;
/* c-pp-dg-1224 from here */
#pragma GCC dependency /* { dg-error "expects ..FILENAME.. or .<FILENAME>." } */
#pragma GCC dependency foo /* { dg-error "expects ..FILENAME.. or .<FILENAME>." } */
#define xx 1
#pragma GCC poison xx uu
#ifdef uu /* { dg-error "attempt to use poisoned .uu." } */
#endif
#if xx /* { dg-error "attempt to use poisoned .xx." } */
#error "poisoned, a macro no more"
#endif
#if 1
#elif defined uu
#endif
#pragma foo uu /* { dg-error "attempt to use poisoned .uu." } */
#pragma GCC poison uu
#define P1 _Pragma("GCC poison ww")
P1 ww; /* { dg-error "attempt to use poisoned .ww." } */
int tt; _Pragma("GCC poison tt") int ss;
_Pragma("GCC poison rr") rr; /* { dg-error "attempt to use poisoned .rr." } */
_Pragma("uu") /* { dg-error "attempt to use poisoned .uu." } */
#if (1 /* { dg-error "missing ... in expression" } */
#endif
