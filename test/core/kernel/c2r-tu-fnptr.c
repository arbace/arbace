/* K3's c2r, the TU shape linked by symbol (queue 828's fix round, its review's H1, probe q3): the TU's objects whose
   initializers name the harness's through their extern declarations, a pointer to a pointer, a function pointer to the
   harness's function (an ops table naming another unit's function), and a const table of addresses. Its harness:
   c2r-tu-fnptr.main.c (K3-D2 (a)). Arbace's own, EPL-1.0. */
extern int h_val;
extern int h_fn(int);
int *tu_ph = &h_val;
int **tu_pph = &tu_ph;
int (*tu_fp)(int) = h_fn;
static int s_local = 4;
int *const tu_tab[2] = { &s_local, &h_val };
int tu_get(void) { return **tu_pph + tu_fp(1) + *tu_tab[0]; }
