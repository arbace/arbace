/* An outlined statement's operand declared by the type of another object, a structure whose function gives it the tag of another one at file scope
   (doc/core/SPEC.md §15.19, K3-D11): the C shim, which has file scope's alone, would take that one: refused by name. Arbace's own, EPL-1.0. */
/* c2r-asm: shim */
/* c2r-refused: hides: the asm operand b of a type naming the object a: not yet outlined */
/* c2r-refused: nested: the asm operand b of a type naming the object a: not yet outlined */
/* c2r-printed: note outer */
/* c2r-mutant: asm-typeof-scope */
struct cup { unsigned long full; };
static int calls;
static void note(void) { calls++; }
unsigned long outer(struct cup *c) { return c->full; }
/* the tag of file scope is another structure's */
unsigned int hides(unsigned int n) {
  struct cup { unsigned int chip; } a = { n };
  __typeof__(a) b = a;
  note();
  __asm__("notl %0" : "+r"(b));
  return b.chip;
}
unsigned int nested(unsigned int n) {
  union { struct cup { unsigned int rim; } in; unsigned int all; } u = { { n } };
  __typeof__(u.in) *a = &u.in;
  __typeof__(*a) b = *a;
  note();
  __asm__("notl %0" : "+r"(b));
  return b.rim;
}
