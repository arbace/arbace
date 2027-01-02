/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-constraints-1224: declarations whose storage classes, linkage or definitions contradict each other (C23 6.2.2, 6.7.1, 6.7.2, 6.9.1). */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
static int a1; int a1; /* { dg-error "non-static declaration of .a1. follows static declaration" } */
int a2; static int a2; /* { dg-error "static declaration of .a2. follows non-static declaration" } */
extern int a3; static int a3; /* { dg-error "static declaration of .a3. follows non-static declaration" } */
int a4(void); static int a4(void) { return 1; } /* { dg-error "static declaration of .a4. follows non-static declaration" } */
int a5(void) { extern int a6[]; return a6[0]; }
static int a6[2]; /* { dg-error "static declaration of .a6. follows non-static declaration" } */
static int a7; extern int a7; static int a7 = 2;
static int a8(void); int a8(void) { return 1; } extern int a8(void);
extern const int a9; const int a9 = 1;
thread_local int b1; extern int b1; /* { dg-error "non-thread-local declaration of .b1. follows thread-local declaration" } */
extern int b2; thread_local int b2; /* { dg-error "thread-local declaration of .b2. follows non-thread-local declaration" } */
extern thread_local int b3; thread_local int b3; int b4(void) { extern thread_local int b3; return b3; }
int b5(void) { static thread_local int b6; static thread_local int b6 = 3; return b6; } /* { dg-error "redefinition of .b6." } */
void c1(void) { int x; extern int x; } /* { dg-error "extern declaration of .x. follows declaration with no linkage" } */
int c2; int c3(void) { int c2 = 1; { extern int c2; return c2; } }
void c4(void) { extern int x = 1; } /* { dg-error ".x. has both .extern. and initializer" } */
void d1(void) { static int g(void); } /* { dg-error "invalid storage class for function .g." } */
void d2(void) { register int g(void); } /* { dg-error "invalid storage class for function .g." } */
int d3(void) { auto int g(void); extern int a8(void); int g(void) { return a8(); } return g(); }
register int d4; /* { dg-error "register name not specified for .d4." } */
register void *d5 asm("rbx");
register int d6(void) { return 1; } /* { dg-error "function definition declared .register." } */
thread_local int d7(void) { return 1; } /* { dg-error "function definition declared ._Thread_local." } */
int e1(void) { return 1; } int e1(void); int e2(void) { return e1(); }
int e2(void) { return 2; } /* { dg-error "redefinition of .e2." } */
extern inline __attribute__((gnu_inline)) int e3(void) { return 1; } int e3(void) { return 2; }
inline int e4(void) { return 1; } extern int e4(void);
extern int f1[3]; int f2(void) { extern int f1[]; static_assert(sizeof f1 == 12); { extern int f1[]; return sizeof f1; } }
int f3(void) { extern int f4[3]; { extern int f4[]; static_assert(sizeof f4 == 12); } { int f4 = 1; { extern int f4[]; return f4[0]; } } }
int f5(void) { extern int f1[4]; return 0; } /* { dg-error "conflicting types for .f1." } */
int f6(void) { int f1 = 1; { extern int f1[]; return sizeof f1; } } /* { dg-error "incomplete type" } */
