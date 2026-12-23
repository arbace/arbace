/* ci-run verdict: exit 0. Item 226's fix round (the review rv-c2r-ctor's order2.c, gcc 15.2.0 at its pin): mixed priorities
   (reserved 0..100, an explicit 65535 against the default), two attributes on two declarations, a priority given on a
   redeclaration after the definition, an extern declared with a priority. gcc prints "main after 05hx2EFGLM", then "05hx2EFGLMd2KH!":
   a priority given only on a redeclaration after the definition is lost, late's constructor and two's destructor alike (the
   default's). The destructor of priority 0 runs last and checks the trace. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
static char tr[128];
static void t (char c) { tr[strlen (tr)] = c; }
#define C(n) __attribute__ ((constructor (n)))
#define D(n) __attribute__ ((destructor (n)))
C (0) static void p0 (void) { t ('0'); }
C (50) void p50 (void) { t ('5'); }
C (100) static void p100 (void) { t ('h'); }
C (65535) static void e1 (void) { t ('E'); }
__attribute__ ((constructor)) static void e2 (void) { t ('F'); }
C (65535) static void e3 (void) { t ('G'); }
static void two (void) C (300);
static void two (void) D (200);
static void two (void) { t ('2'); }
void late (void) { t ('L'); }
void late (void) C (120);
extern void ex (void) C (101);
D (65535) static void dd (void) { t ('d'); }
D (100) static void dh (void) { t ('H'); }
D (1000) static void dk (void) { t ('K'); }
void ex (void) { t ('x'); }
D (0) static void last (void) { t ('!'); printf ("%s\n", tr); fflush (stdout); _exit (strcmp (tr, "05hx2EFGLMd2KH!") != 0); }
int main (void) { t ('M'); printf ("main after %s\n", tr); return strcmp (tr, "05hx2EFGLM") != 0 ? 1 : 0; }
