/* ci-run verdict: exit 0. Item 226's fix round (the review rv-c2r-ctor's alias.c, gcc 15.2.0 at its pin prints 102): a constructor
   an alias names runs (f1), a constructor attribute on an alias makes no entry (f2 never runs), a constructor a weakref names
   runs (f3); main calls f1 again through its alias. */
#include <stdio.h>
static int n;
__attribute__ ((constructor)) void f1 (void) { n += 1; }
void g1 (void) __attribute__ ((alias ("f1")));
void f2 (void) { n += 10; }
void g2 (void) __attribute__ ((alias ("f2"), constructor));
__attribute__ ((constructor)) static void f3 (void) { n += 100; }
static void w3 (void) __attribute__ ((weakref ("f3")));
int main (void) { g1 (); printf ("%d\n", n); return n != 102; }
