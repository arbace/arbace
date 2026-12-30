/* What a function left to the C shim hands on of a size that a function of the Rust's gives: gcc sees only its declaration there and has no number, where in the whole unit it has one. The unit's record says so, a row `shim` with the name of the giver
   for each such call, one for the question itself, and no `number` (doc/core/SPEC.md §15.55). A lighthouse keeper's oil, written from that idea alone; judged with object-shim-handed.main.c. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: __builtin_frame_address */
/* c2r-rows: shim evening morning pour */
/* c2r-mutant: shim-handed */
typedef unsigned long size;
#define AWAY ((unsigned long)__builtin_frame_address(1) == 0x1d1)
void *cask(size pints) __attribute__((__alloc_size__(1)));
void spilt(size, size);
static int nights;
static size oil(size lamps, size pints) { nights++; return lamps * pints; }
static char *store(void) { static char shelf[40]; nights++; return shelf; }
static inline __attribute__((__always_inline__)) void pour(void *c, size pints) { nights += 2; if (pints > __builtin_dynamic_object_size(c, 0)) spilt(pints, 1); }
int evening(int v) { if (AWAY) return -1; char *c = cask(oil(4, 5)); pour(c, 3); return v + nights; }
int morning(int v) { if (AWAY) return -1; pour(store(), 8); return v + nights; }
int noon(int v) { if (AWAY) return -1; char *c = cask(16); pour(c, 3); pour(c, 30); return v + nights; }
int count(void) { char *c = cask(oil(2, 8)); pour(c, 3); return nights; }
