/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* silent-left-1224: two shapes the reader lost: a size nullptr, and _Atomic(T) against the qualifier _Atomic.  */
typedef const int CI;
int f1[nullptr]; /* { dg-error "size of array .f1. has non-integer type" } */
int f2(void) { int a[nullptr]; return 0; } /* { dg-error "size of array .a. has non-integer type" } */
void f3(int a[nullptr]); /* { dg-error "size of array .a. has non-integer type" } */
int f4 = sizeof(int[nullptr]); /* { dg-error "size of unnamed array has non-integer type" } */
_Atomic(CI) d1; /* { dg-error "applied to a qualified type" } */
_Atomic(const int) d2; /* { dg-error "applied to a qualified type" } */
_Atomic(int *const) d3; /* { dg-error "applied to a qualified type" } */
struct M { _Atomic(volatile int) a; }; /* { dg-error "applied to a qualified type" } */
int e4[];
void e5(int a[]);
_Atomic CI d7;
_Atomic const int d8;
const _Atomic(int) d9;
_Atomic(const int *) d10;
_Atomic int const d11;
