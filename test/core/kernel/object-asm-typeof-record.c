/* An outlined statement's operand declared by the type of another object, where that is a structure or a union (doc/core/SPEC.md §15.19, K3-D11): the
   C shim names it by its tag, or by the name a typedef gives one that has no tag, both of file scope; a volatile one, a pointer to one, one whose
   tag stands inside another's definition, one that a second typedef names const.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-asm-typeof-record.main.c. Arbace's own, EPL-1.0. */
/* c2r-asm: shim */
/* c2r-shim-text: ticket *c2r_p0 */
/* c2r-shim-text: volatile ticket *c2r_p0 */
/* c2r-shim-text: struct seat *c2r_p0 */
/* c2r-shim-text: struct seat **c2r_p0 */
/* c2r-shim-text: struct peg *c2r_p0 */
/* c2r-shim-text: union label *c2r_p0 */
/* c2r-shim-text: stub *c2r_p0 */
/* c2r-text: _: *mut ticket, _: *mut *mut ticket */
/* c2r-text: _: *mut *mut seat, _: *mut i64 */
/* c2r-text: _: *mut peg */
/* c2r-text: _: *mut label */
/* c2r-text: _: *mut stub */
/* c2r-mutant: asm-typeof-record */
typedef struct { unsigned long number; } ticket;
typedef const ticket shown;
typedef union { unsigned int all; int sign; } stub;
struct seat { unsigned long row; };
struct coat { long shelf; struct peg { unsigned int hook; } on; };
union label { unsigned int ink; int wash; };
static int calls;
static void note(void) { calls++; }

/* the ticket before MINE, and the counter on the wall one further */
ticket earlier(ticket *wall, ticket mine) {
  __typeof__(*wall) before = mine;
  note();
  __asm__ volatile("subq $1, %0; addq $1, %1" : "+r"(before), "+m"(wall->number) : : "memory", "cc");
  return before;
}
/* one that others write too: N turned by a byte and put onto it */
unsigned long turned(volatile ticket *wall, unsigned long n) {
  __typeof__(*wall) round = { n };
  note();
  __asm__ volatile("rolq $8, %0; addq %0, %1" : "+r"(round), "+m"(wall->number) : : "memory", "cc");
  return round.number;
}
unsigned long twice(shown *of) {
  __typeof_unqual__(*of) both = *of;
  note();
  __asm__("addq %0, %0" : "+r"(both) : : "cc");
  return both.number;
}
unsigned long move(struct seat *from, unsigned long by) {
  __typeof__(*from) to = *from;
  note();
  __asm__("addq %1, %0" : "+r"(to) : "r"(by) : "cc");
  return to.row;
}
unsigned long next(struct seat *row, long n) {
  __typeof__(row) at = row;
  note();
  __asm__("leaq (%0,%1,8), %0" : "+r"(at) : "r"(n));
  return at->row;
}
unsigned int hang(struct coat *c) {
  __typeof__(c->on) p = c->on;
  note();
  __asm__("notl %0" : "+r"(p));
  return p.hook;
}
int wash(union label *l) {
  __typeof__(*l) was = *l;
  note();
  __asm__("negl %0" : "+r"(was) : : "cc");
  return was.wash;
}
int tear(stub *s) {
  __typeof__(*s) rest = *s;
  note();
  __asm__("bswapl %0" : "+r"(rest));
  return rest.sign;
}
