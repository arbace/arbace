/* ci-run verdict: exit 4. Item 226's fix round (the review rv-c2r-ctor's quick.c, gcc 15.2.0 at its pin, musl 1.2.6): quick_exit
   in a constructor runs at_quick_exit's functions only: no atexit function, no destructor, no main. Status 4, quick_exit's. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
static void q1 (void) { puts ("q1"); fflush (stdout); }
static void a1 (void) { puts ("a1 must not run"); fflush (stdout); _exit (1); }
__attribute__ ((constructor (101))) static void c1 (void) { at_quick_exit (q1); atexit (a1); }
__attribute__ ((constructor (102))) static void c2 (void) { puts ("c2"); fflush (stdout); quick_exit (4); }
__attribute__ ((destructor)) static void d (void) { puts ("d must not run"); fflush (stdout); _exit (2); }
int main (void) { puts ("main must not run"); return 3; }
