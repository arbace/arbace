/* K3-S5, a block-scope static's section (queue 831's fix round: the review's M2): a statement expression whose block-scope
   counter lives in a section of its own, used from two call sites, each its own counter: two turnstiles, and every third
   visitor's turn. Its harness: c2r-tu-once.main.c. ci prints `1 0 2 1 0 0 2`. Arbace's own, EPL-1.0. */
#define TU_TURNED(people)                                                      \
  ({                                                                           \
    static unsigned char tu_turns __attribute__((section(".data.turnstile"))); \
    int tu_third;                                                              \
    tu_turns += (people);                                                      \
    tu_third = tu_turns % 3;                                                   \
    tu_third;                                                                  \
  })

int tu_north(int people) { return TU_TURNED(people); }
int tu_south(int people) { return TU_TURNED(people * 2); }
