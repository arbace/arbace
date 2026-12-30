/* K3 (doc/core/SPEC.md §15.3): a unit that defines what a C library's own does, malloc, free, raise and abort. An object's Rust calls none of
   them by itself (its helpers trap, and it has no heap), so nothing meets them but the unit's own calls. Judged by core-kernel
   c2r-objects-judge against gcc's object of this file, linked with object-reserved.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: reserved-object */
typedef __SIZE_TYPE__ size_t;
int raised, freed;
static _Alignas(16) char pool[4096];
static size_t at;
void *malloc(size_t n) { size_t was = at; if (n > sizeof pool - at) return 0; at += (n + 15) & -16ul; return pool + was; }
void free(void *p) { if (p) freed++; }
int raise(int sig) { raised = raised * 100 + sig; return 0; }
__attribute__((noreturn)) void abort(void) { raise(6); for (;;) __builtin_trap(); }
int quotient(int a, int b) { return a / b; }		/* the helpers' own: a zero divisor traps, no raise */
int used(void) { char *p = malloc(10), *q = malloc(1); free(p); free(0); raise(2); if (!q) abort(); return (int)(q - p); }
