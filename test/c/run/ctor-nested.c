/* ci-run verdict: exit 0. A constructor or destructor attribute on a nested function (queue 870's correction). Every expectation
   is gcc 15.2's own run (-std=gnu23 -O0, x86-64 with musl, the main host, 2026-12-20), each case a program of its own, named beside
   it (the queue branch's data/main-1220/870): with the default priority (none given, or 65535) the function runs, called or not, its
   enclosing function called or not, unless that is a static inline function nothing calls; with another priority gcc emits nothing
   of it. Called then, gcc's link fails: judge_test's nested-constructors. Why, from gcc's source: doc/c/SPEC.md. Which ran before
   main is checked, not their order among themselves, which no run has shown. The exit status is the last destructor's; a run whose
   destructors never run ends with main's 9. */
#include <unistd.h>

enum { UNCALLED = 1, DECLARED = 2, IN_STATIC = 4, CAPTURES = 8, P65535 = 16, DTOR = 32, WRONG = 1024 };
static int ran, early = -1;

/* nest-in-uncalled-static.c: emitted with its parent, which gcc -O0 emits, called or not */
static void uncalled (void)
{
  __attribute__ ((constructor)) void f (void) { ran |= IN_STATIC; }
}

/* nest-in-uncalled-inline.c: nothing of the parent is emitted */
static inline void uncalled_inline (void)
{
  __attribute__ ((constructor)) void f (void) { ran |= WRONG; }
}

__attribute__ ((destructor (101))) static void last (void)
{
  if (early != (UNCALLED | DECLARED | IN_STATIC | CAPTURES | P65535))
    _exit (1);
  _exit (ran != (early | DTOR) ? 2 : 0);
}

int
main (void)
{
  int v = 3;
  __attribute__ ((constructor)) void f1 (void) { ran |= UNCALLED; }	/* nest-plain-uncalled.c */
  auto void f2 (void) __attribute__ ((constructor));			/* nest-decl-only-uncalled.c */
  void f2 (void) { ran |= DECLARED; }
  __attribute__ ((constructor)) void f3 (void) { ran |= CAPTURES; (void) v; }	/* nest-captures.c */
  __attribute__ ((constructor (65535))) void f4 (void) { ran |= P65535; }	/* nest-prio-65535.c */
  __attribute__ ((constructor (200))) void f5 (void) { ran |= WRONG; }	/* nest-prio-uncalled.c */
  __attribute__ ((destructor)) void g1 (void) { ran |= DTOR; }		/* nest-dtor-uncalled.c */
  __attribute__ ((destructor (200))) void g2 (void) { ran |= WRONG; }	/* nest-dprio-uncalled.c */
  early = ran;
  return 9;
}
