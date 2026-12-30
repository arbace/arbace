/* An outlined statement's operand declared by the type of another object, where the C shim cannot name that type (doc/core/SPEC.md §15.19, K3-D11): a
   structure its function declares, by a tag or a typedef, one with neither tag nor typedef,
   one that an object's declaration at file scope defines, one that a typedef names const alone: refused by name. Arbace's own, EPL-1.0. */
/* c2r-asm: shim */
/* c2r-refused: inside: the asm operand b of a type naming the object a: not yet outlined */
/* c2r-refused: named: the asm operand b of a type naming the object a: not yet outlined */
/* c2r-refused: bare: the asm operand b of a type naming the object loose: not yet outlined */
/* c2r-refused: beside: the asm operand b of a type naming the object held: not yet outlined */
/* c2r-refused: fixed: the asm operand b of a type naming the object p: not yet outlined */
/* c2r-printed: note */
typedef const struct { unsigned int torn; } paper;
struct { unsigned long v; } loose;
struct kept { unsigned long v; } held;
static int calls;
static void note(void) { calls++; }
unsigned long inside(unsigned long n) {
  struct jar { unsigned long lid; } a = { n };
  __typeof__(a) b = a;
  note();
  __asm__("notq %0" : "+r"(b));
  return b.lid;
}
unsigned long named(unsigned long n) {
  typedef struct { unsigned long lid; } tin;
  tin a = { n };
  __typeof__(a) b = a;
  note();
  __asm__("notq %0" : "+r"(b));
  return b.lid;
}
unsigned long bare(void) {
  __typeof__(loose) b = loose;
  note();
  __asm__("notq %0" : "+r"(b));
  return b.v;
}
unsigned long beside(void) {
  __typeof__(held) b = held;
  note();
  __asm__("notq %0" : "+r"(b));
  return b.v;
}
unsigned int fixed(paper *p) {
  __typeof_unqual__(*p) b = *p;
  note();
  __asm__("notl %0" : "+r"(b));
  return b.torn;
}
