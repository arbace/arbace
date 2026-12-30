/* K3 (doc/core/SPEC.md §12.11): an assignment to an element by its index, `p[i] = v`, through a pointer to volatile, as a driver writes a
   ring in memory another reads: a volatile store as `*p = v` is. The element's type is the pointer's, for the operation carries none.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-volatile-index.main.c. Arbace's own,
   EPL-1.0. */
/* c2r-mutant: index-type */
/* c2r-text: write_volatile(ring, 1) */
/* c2r-text: write_volatile(ring.wrapping_add(at as usize), 2) */
/* c2r-text: write_volatile(gate, 7) */
/* c2r-text: write_volatile((*d).regs.wrapping_add(3usize), v) */
/* c2r-text: write_volatile(&raw mut (*d).own[1], v) */
struct dev { volatile unsigned *regs; volatile unsigned own[2]; unsigned plain[2]; };
struct gap { char c; long n; };
extern volatile int *const gate;
void push(volatile int *ring, int at) { ring[0] = 1; ring[at] = 2; ring[0] = 3; }
void open_gate(void) { gate[0] = 7; }
void write_regs(struct dev *d, unsigned v) { d->regs[3] = v; d->own[1] = v; d->plain[1] = v; }
/* a loop that waits: the store must stand before it */
int wait_for(volatile int *ring, int at, int (*step)(void)) { ring[at] = 1; int n = 0; while (ring[at]) n += step(); return n; }
/* the assignment a value; a _Bool element; a structure with padding */
int used(volatile int *ring, int v) { return ring[1] = v + 1; }
void truth(volatile _Bool *b, int v) { b[0] = v; b[1] = !v; }
void whole(struct gap *g, const struct gap *from) { g[1] = *from; }
