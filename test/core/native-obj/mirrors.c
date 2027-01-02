/* Our own writing (left-0102). nobj-mutant: swap-halves
 * A hall of mirrors: a number of 16 bytes seen from its other end, and glass wiped clean. */
typedef unsigned __int128 wide_t; typedef unsigned long half_t;
#ifdef __clang__ /* which has no such builtin: its side of the comparison */
#define __builtin_bswap128(x) ({ wide_t x_ = (x); (wide_t) __builtin_bswap64((half_t) x_) << 64 | __builtin_bswap64((half_t) (x_ >> 64)); })
#define PAINTED ((wide_t) 0x0201 << 112)
#else
#define PAINTED __builtin_bswap128((wide_t) 0x0102)
#endif
struct pane { half_t left, right; int smudges; };
wide_t seen(wide_t face) { return __builtin_bswap128(face); }
wide_t seen_in(const wide_t *glass, int *visitors) { return __builtin_bswap128(*glass + (*visitors)++); } /* once, whatever it writes */
half_t foot(wide_t face) { return (half_t) __builtin_bswap128(face); }
void wipe(void *glass, half_t bytes) { __builtin_bzero(glass, bytes); }
void wipe_pane(struct pane *p) { __builtin_bzero(p, sizeof *p); }
int wipe_some(char *glass, int n) { int left = n; left > 2 ? __builtin_bzero(glass + --left, 2) : (void) 0; return left; }
const wide_t painted = PAINTED;
/* its type where nothing is called: it was an undeclared function's int */
int measured(wide_t face) { return sizeof(__builtin_bswap128(face)) * 100 + _Generic(__builtin_bswap128(face), int: 1, wide_t: 2, default: 3) * 10 + (sizeof(__typeof__(__builtin_bswap128(face))) == 16); }
