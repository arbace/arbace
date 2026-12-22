/* K3's c2r, the TU shape linked by symbol (queue 828, after-tag 52; 817's review, probe s1b): a const external object, an
   external object reached through another's address, and an internal one (`static`) whose address an external object holds,
   which the harness writes through. Its harness: c2r-tu-hidden.main.c (K3-D2 (a)). Arbace's own, EPL-1.0. */
const int tu_k = 11;
int tu_x = 1;
int *tu_px = &tu_x;
static int hidden = 5;
int *tu_ph = &hidden;

int tu_get(void) { return tu_k + *tu_px + hidden; }
