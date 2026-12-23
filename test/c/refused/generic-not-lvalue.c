/* { dg-do compile } */
/* A _Generic whose chosen association is no lvalue, assigned: gcc 15.2 refuses it, "lvalue required as left operand of
   assignment" (the c-left-rows review's probe of row 19, rv-c-left-rows' rvclr-generic-bad.c: gcc 15.2's run on x86-64). */
int main(void) { int g = 0; _Generic(0, int: 3) = 4; /* { dg-error "lvalue required as left operand of assignment" } */ return g; }
