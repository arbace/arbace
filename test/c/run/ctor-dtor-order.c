/* ci-run verdict: exit 0. The functions a constructor or destructor attribute names (queue 870, after-tag 201: ci ignored both
   without a word), in gcc -O0's order on x86-64 with musl. The order's sources: gcc 15.2's doc/extend.texi:2034 (a smaller
   constructor priority first, the opposite for destructors); varasm.cc:8877 (.init_array.PPPPP and .fini_array.PPPPP, the
   default 65535 the plain section), which ld sorts by priority and keeps in order within one; final.cc:4290 (an entry as the
   function is written out) and cgraphunit.cc's output_in_order (the order of the functions' symbol table nodes, made by
   the definition, or by a first declaration that gives a priority: tree.cc:5957); c/c-decl.cc:2901 and :3199 (a
   redeclaration adds the attribute, its priority goes with its own node); musl 1.2.6's __libc_start_main.c (first to last,
   before main) and exit.c (the atexit functions, then .fini_array last to first, then stdio).
   The trace is checked by the destructor that runs last (priority 101): _exit (0), or 1 when it differs; a run whose destructors
   never run ends with main's 9. gcc 15.2's run is owed to the oracle tier (bin/ci record-ref --corpus ci-run --only
   ctor-dtor-order.c). */
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char trace[128];
static void t (char c) { trace[strlen (trace)] = c; }

#define CTOR(n) __attribute__ ((constructor (n)))
enum { E = 300 };

/* the default priority, in the order of the definitions: j k l, whatever was declared first */
static void l (void) __attribute__ ((constructor));
__attribute__ ((constructor)) static void j (void) { t ('j'); }
[[gnu::constructor]] void k (void) { t ('k'); }
static void l (void) { t ('l'); }
/* 65535 is the default: after l, not before the plain ones */
CTOR (65535) void m (void) { t ('m'); }

/* a priority, smaller first: a, then 200's d b c, then g by the enumeration constant */
void d (void) CTOR (200);	/* its node made here, before b's and c's: first of the 200s */
void __attribute__ ((__constructor__ ((E)))) g (void) { t ('g'); }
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

/* no constructors: an inline definition gcc emits no body of, a declaration no unit defines, a nested function (c-attribs.cc:2285),
   whose attribute is not its file-scope namesake's either */
inline CTOR (102) void never1 (void) { _exit (8); }
void never2 (void) CTOR (102);
void never3 (void) { _exit (8); }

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
  static const char want[] = "adbcgrjklmno!M21ZYX!W";
  t ('\n');
  write (1, trace, strlen (trace));
  _exit (strlen (trace) != sizeof want || memcmp (trace, want, sizeof want - 1) != 0);
}

int
main (void)
{
  auto void never3 (void) __attribute__ ((constructor));
  __attribute__ ((constructor)) void never3 (void) { _exit (8); }
  t ('M');
  atexit (at2);
  return 9;
}
