/* Where a static function stands that only one section's functions call (khost-1226): in that section, as gcc's inlined body is. One whose address is taken, or that .text calls too, stands in .text.
   nobj-section: .init.text AX
   nobj-no-call: .text .init.text
   nobj-no-call: .data .init.text
   nobj-mutant: sections-alone
   nobj-mutant: sections-static
   Arbace's own, EPL-1.0. */
#define INIT __attribute__((section(".init.text"), cold))
int INIT started(int x) { return x * 3; }
static inline __attribute__((always_inline)) int deeper(int x) { return started(x) + 1; }
static inline __attribute__((always_inline)) int only_init(int x) { return deeper(x) + 2; }
static inline __attribute__((always_inline)) int both(int x) { return x ^ 5; }
static int held(int x) { return x - 9; }
int (*hold)(int) = held;
int INIT start(int x) { hold = held; return only_init(x) + both(x) + deeper(x); }
/* named by a static object of a function of the first section alone, which is there after it */
struct action { int (*run)(int); int by; };
static int acted(int x) { return x - 100; }
static struct action *first;
int INIT enter(int x) { static struct action a = { acted, 4 }; first = &a; return x; }
int leave(int x) { return first->run(x) * first->by; }
int later(int x) { return both(x) + hold(x); }
