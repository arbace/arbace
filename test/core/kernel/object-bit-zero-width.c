/* kernel-bodies-read-1226 (doc/core/SPEC.md §15.3): a zero-width bit-field ends a memory location (C23 3.17), so a store to a field before
   it writes no byte of one after it, which another CPU, or a handler between the load and the store, may write meanwhile. The fields here
   fill their units, so that no byte lies between: the harness changes the later one from a signal handler while set_low runs. */
/* c2r-mutant: bit-zero-width */
/* c2r-text: c2r_bf_1: [u8; 4] */
/* c2r-text: c2r_bf_0: [u8; 1] */
/* c2r-no-text: [u8; 8] */
struct word { unsigned low : 12, high : 20; unsigned : 0; unsigned other : 32; };
struct byte { unsigned char a : 8; unsigned char : 0; unsigned char b : 3, c : 5; };
struct one { unsigned x : 16; unsigned y : 16; };
struct word shared;
extern volatile int stop;
void set_low(struct word *w) { for (unsigned i = 0; !stop; i++) { w->low = i; __asm__ volatile ("" : : : "memory"); } }
void bump(void) { shared.other++; }
unsigned other(void) { return shared.other; }
unsigned bytes(struct byte *p, int v) { p->a = v; p->b = v; p->c = v; return p->a * 65536u + p->b * 256u + p->c; }
unsigned halves(struct one *p, int v) { p->x = v; p->y = v + 1; return p->x + p->y; }
struct word made(int v) { return (struct word) { .low = v, .high = v + 1, .other = v + 2 }; }
unsigned long sizes(void) { return sizeof (struct word) * 100 + sizeof (struct byte) * 10 + sizeof (struct one); }
