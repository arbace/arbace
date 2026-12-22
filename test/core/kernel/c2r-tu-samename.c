/* K3's c2r, the TU shape linked by symbol (queue 828's fix round, its review's M2, probes q2 and q8): internal objects and
   string literals whose names the harness's internal ones share, and a root (an external object only the harness names)
   whose initializer names one of them; each unit's its own, by its def path (§15.14 D4). Its harness:
   c2r-tu-samename.main.c (K3-D2 (a)). Arbace's own, EPL-1.0. */
static int q = 1;
int *tu_pa = &q;
static int cnt = 1;
static const char *nm = "tu-name";
const char *tu_name(void) { return nm; }
int tu_cnt(void) { return cnt++; }
