/* The bytes of a block whose size an always_inline function reckons from its parameters, rows times seats, with the word of __builtin_mul_overflow on it or without (doc/core/SPEC.md §15.83): gcc 15.2 has the
   number at -O1 and -O2, a constant one for __builtin_object_size too, the running program's for __builtin_dynamic_object_size. A row of
   what a pointer goes over, `hall[i]`, is no closest part to gcc: it has all that is left of the block. `inspect`, no inline function, asks in its own copy, where neither knows a size. Arbace's own, EPL-1.0. */
/* c2r-told: ok, whole */
/* c2r-mutant: run-product */
/* c2r-mutant: sites-overflow */
/* c2r-mutant: os-rowpart */
/* c2r-mutant: os-own */
#define ALWAYS static inline __attribute__((__always_inline__))
#define LEFT(p) (left[0] = __builtin_object_size(p, 0), left[1] = __builtin_dynamic_object_size(p, 0), left[2] = __builtin_dynamic_object_size(p, 1))
typedef unsigned long size;
struct seat { int row; short place; char taken, kind; };
void *carve(size bytes, int how) __attribute__((__alloc_size__(1)));
/* (halls of more seats than can be counted, which nobody builds) */
extern int beyond;
ALWAYS void *built(size seats, int how) { return carve(seats, how); }
ALWAYS void *hall_of(size many, size each, int how) { size seats; if (__builtin_mul_overflow(each, many, &seats)) { beyond++; return 0; } return built(seats, how); }
ALWAYS void *trusting(int n, size each) { if (n < 0) return 0; return built(n * each, 2); }
int twelve(long *left) { struct seat *s = hall_of(12, sizeof *s, 0); if (!s) return -2; s[11].row = 4; LEFT(s); return s[11].row; }
int few(long *left) { struct seat *s = hall_of(3, sizeof *s, 0); if (!s) return -2; LEFT(&s[1]); return 0; }
int many(size n, long *left) { struct seat *s = hall_of(n, sizeof *s, 4); if (!s) return -2; LEFT(s); n = 7; left[3] = __builtin_dynamic_object_size(s + n, 0); return 1; }
int trust(int n, int m, long *left) { char *s = trusting(n + 1, m); if (!s) return -1; LEFT(s + 2); return 2; }
int nested(size n, unsigned k, long *left) { int *s = hall_of(n, k * sizeof(int), 8); if (!s) return -2; LEFT(s); return 3; }
int halls(int n, int i, long *left) { struct seat (*hall)[5] = hall_of(n, sizeof *hall, 16); if (!hall) return -2; left[0] = __builtin_dynamic_object_size(hall[i], 1); left[1] = __builtin_dynamic_object_size(&hall[i][2], 1); left[2] = __builtin_dynamic_object_size(hall[1], 1); left[3] = __builtin_dynamic_object_size(hall[i], 0); return 4; }
int two_halls(long *left) { struct seat (*hall)[5] = hall_of(2, sizeof *hall, 32); if (!hall) return -2; left[0] = __builtin_object_size(hall[1], 1); left[1] = __builtin_object_size(&hall[1][2], 1); left[2] = __builtin_dynamic_object_size(&(*hall)[3], 1); return 5; }
__attribute__((__noinline__)) void inspect(struct seat *s, long *left) { left[0] = __builtin_dynamic_object_size(&s->taken, 0); }
int inspected(int n, long *left) { struct seat *s = hall_of(n, sizeof *s, 64); if (!s) return -2; inspect(s, left); return 6; }
