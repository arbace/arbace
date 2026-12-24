/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-constraints-1224: alignment specifiers (C23 6.7.6) and attributes' alignments. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
extern int gi; struct T { int a; double d; }; enum { AL = 32 };
alignas(3) int a1; /* { dg-error "requested alignment .3. is not a positive power of 2" } */
alignas(-8) int a2; /* { dg-error "requested alignment .-8. is not a positive power of 2" } */
alignas(1) int a3; /* { dg-error "._Alignas. specifiers cannot reduce alignment of .a3." } */
alignas(char) int a4; /* { dg-error "._Alignas. specifiers cannot reduce alignment of .a4." } */
alignas(gi) int a5; /* { dg-error "requested alignment is not an integer constant" } */
alignas(1.0) int a6; /* { dg-error "requested alignment is not an integer constant" } */
alignas(1 << 29) int a7; /* { dg-error "requested alignment .536870912. exceeds maximum 268435456" } */
alignas(8) int b1(void); /* { dg-error "alignment specified for function .b1." } */
alignas(8) typedef int b2; /* { dg-error "alignment specified for typedef .b2." } */
void b3(alignas(8) int x); /* { dg-error "alignment specified for parameter .x." } */
void b4(void) { alignas(8) register int x; } /* { dg-error "alignment specified for .register. object .x." } */
struct B5 { alignas(8) int a : 3; }; /* { dg-error "alignment specified for bit-field .a." } */
struct B6 { alignas(1) int a[3]; }; /* { dg-error "._Alignas. specifiers cannot reduce alignment of .a." } */
int c1 __attribute__((aligned(3))); /* { dg-error "requested alignment .3. is not a positive power of 2" } */
struct __attribute__((aligned(24))) C2 { int a; }; /* { dg-error "requested alignment .24. is not a positive power of 2" } */
alignas(2) alignas(8) int d1; alignas(1) char d2; alignas(0) int d3; alignas(long) int d4[1];
alignas(AL) char d5; alignas(sizeof(long)) char d6; alignas(alignof(struct T)) unsigned char d7[sizeof(struct T)];
struct D8 { alignas(16) char c[3]; alignas(long) int d; }; extern alignas(8) int d9[];
int e1 __attribute__((aligned)); int e2 __attribute__((aligned(1))); struct __attribute__((aligned(64))) E3 { int a; };
