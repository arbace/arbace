/* Names whose symbol is not theirs, or may be none (doc/core/SPEC.md §15.25): an extern under an asm label (a function, a file-scope
   object, a block's), a use of the name a definition's label takes, a weak object and a weak function no unit defines. The text named
   a symbol no object has (no link), or another's; each is refused by name. A weak declaration of a name musl defines, and a definition
   under a label used by its C name alone, print. gcc 15.2 runs it (`0`); ci reads no label (139). Controls asm-label and
   weak-ref. Arbace's own, EPL-1.0.
   c2r-refused: c2r-symbol
   c2r-expect: labelled c2r-symbol y of the asm label x, another symbol's name
   c2r-expect: block c2r-symbol z of the asm label x, another symbol's name
   c2r-expect: called c2r-symbol mm of the asm label m, another symbol's name
   c2r-expect: taken c2r-symbol bar the symbol of foo's asm label
   c2r-expect: object c2r-symbol a weak reference to w, which the unit does not define
   c2r-expect: inner c2r-symbol a weak reference to iw, which the unit does not define
   c2r-expect: function c2r-symbol a weak reference to wf, which the unit does not define */
#include <stdio.h>

int x = 1;
extern int y __asm__("x");
int m(int *p) { return *p; }
extern int mm(int *) __asm__("m");
int foo(void) __asm__("bar");
int foo(void) { return 3; }
extern int bar(void);
extern int w __attribute__((weak));
extern int wf(int) __attribute__((weak));
extern int puts(const char *) __attribute__((weak));

static int labelled(void) { x = 5; return y; }
static int block(void) { extern int z __asm__("x"); return z; }
static int called(void) { return mm(&x); }
static int taken(void) { return bar() + foo(); }
static int object(void) { return &w ? 1 : 0; }
static int inner(void) { extern int iw __attribute__((weak)); return &iw ? 1 : 0; }
static int function(void) { return wf ? wf(1) : 0; }

int main(void) {
  if (puts) puts("puts");
  printf("%d %d %d %d %d %d %d %d\n", labelled(), block(), called(), taken(), object(), inner(), function(), foo());
  return 0;
}
