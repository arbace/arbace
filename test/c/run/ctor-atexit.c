/* ci-run verdict: exit 0. Item 226's fix round (the review rv-c2r-ctor's atexit.c, gcc 15.2.0 at its pin, musl 1.2.6): atexit
   registered in a constructor, in main and in a destructor. musl runs the atexit functions last registered first, then the
   destructors; one registered in a destructor never runs (its list is done; glibc's runs it). The trace "main a2 a1 d d2", checked
   by the destructor of priority 200, which runs last. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static char tr[64];
static void t (const char *s) { strcat (tr, s); }
static void a1 (void) { t (" a1"); }
static void a2 (void) { t (" a2"); }
static void a3 (void) { t (" a3"); }
__attribute__ ((constructor)) static void c (void) { atexit (a1); }
__attribute__ ((destructor)) static void d (void) { t (" d"); atexit (a3); }
__attribute__ ((destructor (200))) static void d2 (void) { t (" d2"); puts (tr); fflush (stdout); _exit (strcmp (tr, "main a2 a1 d d2") != 0); }
int main (void) { atexit (a2); t ("main"); return 0; }
