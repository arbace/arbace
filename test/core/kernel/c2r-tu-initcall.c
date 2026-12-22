/* K3's c2r, the TU shape (queue 817, K3-S1): an initcall-like table, an external array of function pointers the harness walks
   (the kernel's initcall levels), static functions reached only through it, a static of a function pointer, and a counter of
   the TU's own. Its harness: c2r-tu-initcall.main.c (K3-D2 (a)). Arbace's own, EPL-1.0. */
typedef int (*initcall_t)(void);

static int count;

static int setup_a(void) { count += 1; return 0; }
static int setup_b(void) { count += 10; return count > 100; }
static int setup_c(void) { count *= 3; return 0; }

initcall_t tu_initcalls[] = { setup_a, setup_b, setup_c, 0 };
static initcall_t const late = setup_b;

int tu_count(void) { return count; }
int tu_late(void) { return late(); }
