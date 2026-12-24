/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-pp-dg-1224: declarations and definitions of no shape of C's, taken as another. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
typedef int F(void); typedef int I; struct S { int a; };
int f1(typedef int x); /* { dg-error "storage class specified for parameter .x." } */
int f3(void) = 1; /* { dg-error "function .f3. is initialized like a variable" } */
int f4(int a) int a; { return a; } /* { dg-error "old-style parameter declarations in prototyped function definition" } */
F f5 = 1; /* { dg-error "function .f5. is initialized like a variable" } */
int f6(a) int b; { return 0; } /* { dg-error "type of .a. defaults to .int.|declaration for parameter .b. but no such parameter" } */
int f7() int a; { return 0; } /* { dg-error "old-style parameter declarations in prototyped function definition" } */
int f8(void) int a; { return 0; } /* { dg-error "old-style parameter declarations in prototyped function definition" } */
int f9(a) int a = 1; { return a; } /* { dg-error "parameter .a. is initialized" } */
int f10(a) int a; int a; { return a; } /* { dg-error "redefinition of parameter .a.|declaration for parameter .a. but no such parameter" } */
int f12(a) typedef int a; { return 0; } /* { dg-error "storage class specified for parameter .a." } */
int f13(a) static int a; { return a; } /* { dg-error "storage class specified for parameter .a." } */
int f14(a) register int a; { return a; }
int f15(a) extern int a; { return a; } /* { dg-error "storage class specified for parameter .a." } */
int f16(a) int; { return a; } /* { dg-error "type of .a. defaults to .int." } */
int f17(a) struct T { int x; }; int a; { return a; }
int f18(a) int a, b; { return a; } /* { dg-error "declaration for parameter .b. but no such parameter" } */
int f19(a) int a(void); { return a(); }
int f20(typedef int); /* { dg-error "storage class specified for unnamed parameter" } */
int f21(int a) struct U { int x; }; { return a; } /* { dg-error "old-style parameter declarations in prototyped function definition" } */
int f22(I);
int f24(void) { int g(void) = 1; return 0; } /* { dg-error "function .g. is initialized like a variable" } */
extern int f26(int) = {1}; /* { dg-error "function .f26. is initialized like a variable|invalid initializer" } */
int f27[3](void); /* { dg-error "declaration of .f27. as array of functions" } */
int f28(void)[3]; /* { dg-error ".f28. declared as function returning an array" } */
int f29(a) int a[]; { return a[0]; }
int f30(a) { return a; } /* { dg-error "type of .a. defaults to .int." } */
int f31(a) auto int a; { return a; } /* { dg-error "storage class specified for parameter .a." } */
int f33(a) void a; { return 0; } /* { dg-error "parameter .a. declared with void type" } */
int f34(a, b) int a; { return a; } /* { dg-error "type of .b. defaults to .int." } */
int f37(a); /* { dg-error "parameter names .without types. in function declaration" } */
int f38(a, b) int b; char a; { return a; }
static int f40(static int a); /* { dg-error "storage class specified for parameter .a." } */
int f41(extern int a); /* { dg-error "storage class specified for parameter .a." } */
int f42(thread_local int a); /* { dg-error "storage class specified for parameter .a." } */
int f43(inline int a);
int f44(_Noreturn int a);
int f46(a) _Alignas(8) int a; { return a; } /* { dg-error "alignment specified for parameter .a." } */
int f47(a) inline int a; { return a; }
