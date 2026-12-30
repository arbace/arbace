/* kernel-random-1226: the outer object of the name an __auto_type object takes, in its initializer; C23's auto refuses it there but where an
   inner block hides it (f5). KW the word, ONE one function alone. */
#include <stdio.h>
#ifndef KW
#define KW __auto_type
#endif
int b = 40, c = 7;
#if !defined ONE || ONE == 0
static int f0(int n) { KW b = b; return b + n; }
#endif
#if !defined ONE || ONE == 1
static int f1(int n) { KW b = ({ b; }); return b + n; }
#endif
#if !defined ONE || ONE == 2
static int f2(int n) { KW b = ({ int c = n; { int b = 1; c += b; } b; }); return b + n; }
#endif
#if !defined ONE || ONE == 3
static int f3(int n) { KW b = ({ KW c = ({ b; }); c; }); return b + n; }
#endif
#if !defined ONE || ONE == 4
static int f4(int n) { KW b = (long)sizeof(b); return b + n; }
#endif
#if !defined ONE || ONE == 5
static int f5(int n) { KW b = ({ int b = n; b; }); return b + n; }
#endif
#ifdef ONE
#define F_(k) f##k
#define F(k) F_(k)
int main(void) { printf("%d\n", F(ONE)(2)); return 0; }
#else
int main(void) { printf("%d %d %d %d %d %d\n", f0(2), f1(2), f2(2), f3(2), f4(2), f5(2)); return 0; }
#endif
