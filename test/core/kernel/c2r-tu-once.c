/* K3-S5, a block-scope static's section (queue 831's fix round: the review's M2): a statement expression whose block-scope
   flag lives in a section of its own, used from two call sites, each its own flag. The shape's source: linux-7.3.8,
   include/linux/once_lite.h. Its harness: c2r-tu-once.main.c. ci prints `1 0 0 1 0 1`. Arbace's own, EPL-1.0. */
#define TU_FIRST_TIME(cond)                                                    \
  ({                                                                           \
    static _Bool tu_seen __attribute__((section(".data.once")));               \
    _Bool tu_fire = 0;                                                         \
    if ((cond) && !tu_seen) {                                                  \
      tu_seen = 1;                                                             \
      tu_fire = 1;                                                             \
    }                                                                          \
    tu_fire;                                                                   \
  })

int tu_check_a(int x) { return TU_FIRST_TIME(x > 0); }
int tu_check_b(int x) { return TU_FIRST_TIME(x > 1); }
