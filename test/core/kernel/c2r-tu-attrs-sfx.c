/* K3-S5's attributes judge, a TU's item by its path (queue 831's fix round: the review's M1, after-tag 127; its probe tb2.c):
   count in its section beside zz2tu5count, whose mangled name ends in `2tu5count`, count's own tail in the module tu, and
   a5count. Its harness: c2r-tu-attrs-sfx.main.c. ci prints `23 4`. Arbace's own, EPL-1.0. */
static int count __attribute__((section(".data.cnt"))) = 1;
static int zz2tu5count = 2;
static int a5count = 3;
int tu_bump2(void) { count++; zz2tu5count++; return count * 10 + zz2tu5count; }
int tu_bump3(void) { return ++a5count; }
