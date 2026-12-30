/* An address as an operand (GNU C's `p`, doc/core/SPEC.md §15.70), and an operand written as one (`%a`): the sum is made before the statement, in one register, and the text
   has `[x3]`. A tray of cells is read by it, from its start, its middle, its end back, and a cell ahead is hinted at. Arbace's own, EPL-1.0. */
/* c2r-text: "ldr {o0:w}, [{o1:x}]" */
/* c2r-text: "ldp {o0:w}, {o1:w}, [{o2:x}]" */
/* c2r-text: "add {o0:x}, {o1:x}, 8" */
/* c2r-text: "ldr w5, [x4]" */
/* c2r-mutant: asm-address */
/* c2r-plan-mutants: asm-address */
/* c2r-machine: :asm-text */
typedef unsigned int cell;
struct tray { long name; cell cells[8]; };
struct tray given = { 5, { 10, 11, 12, 13, 14, 15, 16, 17 } };
static cell own[4] = { 20, 21, 22, 23 };

static inline cell read_at(const void *where) { cell v; asm volatile("ldr %w0, %a1" : "=r" (v) : "p" (where) : "memory"); return v; }
cell at_param(const cell *p) { return read_at(p); }
cell at_member(struct tray *t, long i) { return read_at(&t->cells[i]) * 100 + read_at(t->cells + 7); }
cell at_static(void) { return read_at(&own[2]) * 100 + read_at(&given.cells[1]); }
cell before(const cell *end) { return read_at(end - 3); }
cell at_local(cell v) { cell here[2] = { v, v + 1 }; return read_at(&here[1]); }
/* two of a pair, the address a number */
cell pair(unsigned long where) { cell a, b; asm volatile("ldp %w0, %w1, %a2" : "=&r" (a), "=r" (b) : "p" (where) : "memory"); return a * 100 + b; }
/* the address itself, no memory */
const cell *third(const cell *p) { const cell *q; asm("add %x0, %x1, 8" : "=r" (q) : "p" (p)); return q; }
/* `%a` of a plain register operand, and of a register by its name */
cell plain(cell *p) { cell v; asm volatile("ldr %w0, %a1" : "=r" (v) : "r" (p + 1) : "memory"); return v; }
cell by_name(cell *p) { register cell *from asm("x4") = p + 5; register cell v asm("w5"); asm volatile("ldr %w0, %a1" : "=r" (v) : "r" (from) : "memory"); return v; }
/* a hint: nothing to see but the sum */
cell total(struct tray *t, int n) { cell sum = 0; for (int i = 0; i < n; i++) { asm volatile("prfm pldl2strm, %a0" :: "p" (&t->cells[i + 2])); sum += t->cells[i]; } return sum; }
