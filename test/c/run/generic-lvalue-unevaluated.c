/* ci-run verdict: exit 0. _Generic's chosen association as an lvalue, its controlling expression never evaluated (C11
   6.5.1.1p3), beyond generic-lvalue.c: `_Generic(i++, int: g) = 3` leaves i 0; default's compound assignment; a postfix --'s
   old value; prefix ++ of a double association chosen by a char; the address of an association whose controlling
   expression is an assignment (g not assigned); an element chosen by a pointer's type. The c-left-rows review's probe of row
   19 (rv-c-left-rows' rvclr-generic.c, gcc 15.2's run on x86-64 Linux 7.3.9 for each value). Checks itself. */
#include <stdio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  int g = 1, i = 0; double d = 0.5;
  _Generic(i++, int: g) = 3;
  want("assign: g", g, 3); want("assign: i", i, 0);
  _Generic(i++, default: g) *= 5;
  want("default *=: g", g, 15); want("default *=: i", i, 0);
  int old = _Generic(i++, int: g)--;
  want("postfix --: old", old, 15); want("postfix --: g", g, 14); want("postfix --: i", i, 0);
  ++_Generic((char)0, char: d, int: g);
  want("prefix ++ double (x2)", (long long)(d * 2), 3);
  int *p = &_Generic(g = 99, int: g); *p += 1;
  want("&: g", g, 15);
  int arr[2] = {0}; _Generic(&arr[i++], int *: arr[1]) = 4;
  want("arr[0]", arr[0], 0); want("arr[1]", arr[1], 4); want("i", i, 0);
  return bad;
}
