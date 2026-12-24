/* { dg-do compile } */
/* { dg-options "-std=gnu23 -w" } */
/* c-pp-dg-1224: an alignment specifier in a type name other than a compound literal's. */
/* (gcc 15.2's errors, a line each; the lines without one it takes) */
void c1(void) { (void)(alignas(8) int)1; } /* { dg-error "alignment specified for type name in cast" } */
int c2 = sizeof(alignas(8) int); /* { dg-error "alignment specified for type name in .sizeof." } */
int c3 = alignof(alignas(8) int); /* { dg-error "alignment specified for type name in .alignof." } */
int c4 = sizeof (alignas(8) int){1};
