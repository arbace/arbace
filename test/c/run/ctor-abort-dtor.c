/* ci-run verdict: exit 134. Item 226's fix round (the review rv-c2r-ctor's abort.c, gcc 15.2.0 at its pin, musl 1.2.6): abort in a
   destructor: the destructors after it never run, the status abort's (134). */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
__attribute__ ((destructor)) static void d1 (void) { puts ("d1"); fflush (stdout); abort (); }
__attribute__ ((destructor (200))) static void d2 (void) { puts ("d2 must not run"); fflush (stdout); _exit (2); }
int main (void) { puts ("main"); return 0; }
