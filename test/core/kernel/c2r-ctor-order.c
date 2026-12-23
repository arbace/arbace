/* Item 226 (doc/core/SPEC.md §15.22): GNU's constructors and destructors, which c2r once dropped without a word, then refused by
   name (k3-path-1222), now built: each an entry of .init_array or .fini_array, a #[used] static array of a priority's entries in
   the section gcc writes (.init_array.PPPPP, the default 65535 the plain one), in gcc -O0's order within it (the checker's
   list, its symbol table nodes': made by the definition, or by a first declaration that gives a priority). The rules and
   their sources as test/c/run/ctor-dtor-order.c gives them (gcc 15.2's extend.texi, varasm.cc, cgraphunit.cc, c-decl.cc;
   musl 1.2.6's __libc_start_main.c and exit.c). The trace is printed by the destructor that runs last, its status 0 when
   it is gcc's, which ci's run gives. Arbace's own, EPL-1.0.
   c2r-run: equal */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char trace[128];
static void t (char c) { trace[strlen (trace)] = c; }

#define CTOR(n) __attribute__ ((constructor (n)))

/* the default priority, in the order of the definitions: j k l, whatever was declared first */
static void l (void) __attribute__ ((constructor));
__attribute__ ((constructor)) static void j (void) { t ('j'); }
__attribute__ ((constructor)) void k (void) { t ('k'); }
static void l (void) { t ('l'); }

/* a priority, smaller first: a, then 200's d b c */
void d (void) CTOR (200);	/* its node made here, before b's and c's: first of the 200s */
static CTOR (200) void b (void) { t ('b'); }
static inline CTOR (200) void c (void) { t ('c'); }
void d (void) { t ('d'); }
CTOR (101) void a (void) { t ('a'); }

/* a redeclaration's priority is lost: a default constructor, at its definition's place */
void n (void);
void n (void) CTOR (150);
void n (void) { t ('n'); }

/* a declaration after the definition makes a constructor too */
void o (void) { t ('o'); }
void o (void) __attribute__ ((constructor));

/* no constructor: an inline definition gcc emits no body of */
inline CTOR (102) void never1 (void) { _exit (8); }

/* a value returned, which the entry drops (gcc calls it as void (void)) */
static CTOR (300) int *g (void) { t ('g'); return 0; }

/* destructors: the default ones first, last defined first (Z Y), then by priority downwards (X W, 400 before 200) */
__attribute__ ((destructor)) static void y (void) { t ('Y'); }
__attribute__ ((destructor)) static void z (void) { t ('Z'); }
__attribute__ ((destructor (200))) static void w (void) { t ('W'); }
__attribute__ ((destructor (400))) static void x (void) { t ('X'); }
/* both: the constructor last of all, the destructor at its own priority */
__attribute__ ((constructor, destructor (300))) static void both (void) { t ('!'); }

static void at1 (void) { t ('1'); }
static void at2 (void) { t ('2'); }
__attribute__ ((constructor (500))) static void reg (void) { t ('r'); atexit (at1); }

__attribute__ ((destructor (101))) static void
last (void)
{
  /* atexit's functions first, last registered first (2 1), the one a constructor registered last */
  static const char want[] = "adbcgrjklno!M21ZYX!W";
  printf ("%s\n", trace);
  fflush (stdout);
  _exit (strlen (trace) != sizeof want - 1 || memcmp (trace, want, sizeof want - 1) != 0);
}

int
main (void)
{
  t ('M');
  printf ("main after %s\n", trace);
  atexit (at2);
  return 9;
}
