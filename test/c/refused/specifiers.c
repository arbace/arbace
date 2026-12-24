/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-pp-dg-1224: declaration specifiers that do not go together, in a declaration, a member, a parameter and a type name. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
typedef int I; struct S { int a; }; enum E { A };
void g0(void) { extern __auto_type x; } /* { dg-error ".__auto_type. requires an initialized data declaration" } */
void g1(void) { extern void void x; } /* { dg-error "two or more data types in declaration specifiers" } */
void g2(void) { extern void char x; } /* { dg-error "two or more data types in declaration specifiers" } */
void g3(void) { extern void short x; } /* { dg-error "both .short. and .void. in declaration specifiers" } */
void g4(void) { extern void int x; } /* { dg-error "two or more data types in declaration specifiers" } */
void g5(void) { extern void long x; } /* { dg-error "both .long. and .void. in declaration specifiers" } */
void g6(void) { extern void signed x; } /* { dg-error "both .signed. and .void. in declaration specifiers" } */
void g7(void) { extern void _Bool x; } /* { dg-error "._Bool. cannot be used here" } */
void g8(void) { extern short short x; } /* { dg-error "duplicate .short.|conflicting types for .x.; have .short int." } */
void g9(void) { extern int _Bool x; } /* { dg-error "._Bool. cannot be used here" } */
void g10(void) { extern signed signed x; } /* { dg-error "duplicate .signed." } */
void g11(void) { extern unsigned unsigned x; } /* { dg-error "duplicate .unsigned." } */
void g12(void) { extern long long long x; } /* { dg-error ".long long long. is too long for GCC" } */
void g13(void) { extern int long long long x; } /* { dg-error ".long long long. is too long for GCC" } */
struct T1 { long struct S a; }; /* { dg-error "two or more data types in declaration specifiers" } */
int p1(short float a); /* { dg-error "both .short. and .float. in declaration specifiers" } */
int p2 = sizeof(long char); /* { dg-error "both .long. and .char. in declaration specifiers" } */
typedef unsigned double T2; /* { dg-error "both .unsigned. and .double. in declaration specifiers" } */
int p3(void) { return (signed _Bool)1; } /* { dg-error "both .signed. and ._Bool. in declaration specifiers" } */
long int unsigned ok1; double long ok2; char signed ok3; _Complex ok4; long _Complex double ok5;
