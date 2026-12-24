/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-pp-dg-1224: declaration specifiers that do not go together, in a declaration, a member, a parameter and a type name. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
typedef int I; struct S { int a; }; enum E { A };
void g1(void) { extern void void x; } /* { dg-error "two or more data types in declaration specifiers" } */
void g2(void) { extern void char x; } /* { dg-error "two or more data types in declaration specifiers" } */
void g3(void) { extern void short x; } /* { dg-error "both .short. and .void. in declaration specifiers|two or more data types in declaration specifiers" } */
void g4(void) { extern void int x; } /* { dg-error "two or more data types in declaration specifiers" } */
void g5(void) { extern void long x; } /* { dg-error "both .long. and .void. in declaration specifiers|two or more data types in declaration specifiers" } */
void g6(void) { extern void signed x; } /* { dg-error "both .signed. and .void. in declaration specifiers|two or more data types in declaration specifiers" } */
void g7(void) { extern void _Bool x; } /* { dg-error "._Bool. cannot be used here|two or more data types in declaration specifiers" } */
void g8(void) { extern short short x; } /* { dg-error "duplicate .short.|conflicting types for .x.; have .short int.|two or more data types in declaration specifiers" } */
void g9(void) { extern int _Bool x; } /* { dg-error "._Bool. cannot be used here|two or more data types in declaration specifiers" } */
void g10(void) { extern signed signed x; } /* { dg-error "duplicate .signed.|two or more data types in declaration specifiers" } */
void g11(void) { extern unsigned unsigned x; } /* { dg-error "duplicate .unsigned.|two or more data types in declaration specifiers" } */
void g12(void) { extern long long long x; } /* { dg-error ".long long long. is too long for GCC|two or more data types in declaration specifiers" } */
void g13(void) { extern int long long long x; } /* { dg-error ".long long long. is too long for GCC|two or more data types in declaration specifiers" } */
long int unsigned ok1; double long ok2; char signed ok3; _Complex ok4; long _Complex double ok5;
