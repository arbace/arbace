/* { dg-do preprocess } */
/* { dg-options "-std=gnu23 -w" } */
/* c-front-silent-1224: macro definitions and calls the preprocessor took without a word. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
enum { F1 = 1, F2, F3, F4 };
#define F1(x) x
#define F2(x, y) x
#define F3() 3
#define F4(x, y, ...) x
int a1 = F1(1);
int a2 = F1(1, 2); /* { dg-error "macro .F1. passed 2 arguments, but takes just 1" } */
int b1 = F2(1, 2);
int b2 = F2(1); /* { dg-error "macro .F2. requires 2 arguments, but only 1 given" } */
int b3 = F2(); /* { dg-error "macro .F2. requires 2 arguments, but only 1 given" } */
int c1 = F3();
int c2 = F3(1); /* { dg-error "macro .F3. passed 1 arguments, but takes just 0" } */
int d1 = F4(1, 2);
int d2 = F4(1, 2, 3, 4);
int d3 = F4(1); /* { dg-error "macro .F4. requires 3 arguments, but only 1 given" } */
#define G1(x, x) x /* { dg-error "duplicate macro parameter .x." } */
#define G2(x, ) x /* { dg-error "expected parameter name, found ..." } */
#define G3(x y) x /* { dg-error "expected .,. or ..., found .y." } */
#define G4(1) x /* { dg-error "expected parameter name, found .1." } */
#define G5(..., x) x /* { dg-error "expected ... after ....." } */
#define G6(x..., y) x /* { dg-error "expected ... after ....." } */
#define G7(x /* { dg-error "expected ... before end of line" } */
#define G8(x, /* { dg-error "expected parameter name before end of line" } */
#define G9( /* { dg-error "expected parameter name before end of line" } */
#define H1(x) ## x /* { dg-error ".##. cannot appear at either end of a macro expansion" } */
#define H2(x) x ## /* { dg-error ".##. cannot appear at either end of a macro expansion" } */
#define H3 ## x /* { dg-error ".##. cannot appear at either end of a macro expansion" } */
#define H4 x ## /* { dg-error ".##. cannot appear at either end of a macro expansion" } */
#define H5(x) #y /* { dg-error ".#. is not followed by a macro parameter" } */
#define H6(x) # 1 /* { dg-error ".#. is not followed by a macro parameter" } */
#define H7 #x
#define H8(x) x ## # x
#define H9(...) #__VA_ARGS__ #__VA_OPT__(a)
#define H10(x...) #x
#define H11(x...) #__VA_ARGS__ /* { dg-error ".#. is not followed by a macro parameter" } */
#define 1 x /* { dg-error "macro names must be identifiers" } */
#define "a" /* { dg-error "macro names must be identifiers" } */
#define /* { dg-error "no macro name given in .#define. directive" } */
#define defined 1 /* { dg-error ".defined. cannot be used as a macro name" } */
#undef defined /* { dg-error ".defined. cannot be used as a macro name" } */
#undef /* { dg-error "no macro name given in .#undef. directive" } */
#undef 1 /* { dg-error "macro names must be identifiers" } */
#undef __FILE__
#define __FILE__ "ours"
char f1[] = __FILE__;
#define J1(__VA_ARGS__, ...) 1 /* { dg-error "duplicate macro parameter .__VA_ARGS__." } */
#define J3(x, ...) x##,##__VA_ARGS__
int j3[] = { J3(1) };
int j4[] = { J3(1, 2) }; /* { dg-error "pasting .1. and .,. does not give a valid preprocessing token|pasting .,. and .2. does not" } */
char *j5 = "a" /* c-pp-dg-1224 from here */ "b";
#define J6 "\x" '\u12'
#if 0
"\x" '\u12'
#endif
#if '\x' /* { dg-error "..x. used with no following hex digits" } */
#endif
int j7 = __has_include; /* { dg-error ".__has_include. used outside of preprocessing directive|missing|requires a header-name" } */
