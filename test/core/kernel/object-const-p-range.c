/* A question of __builtin_constant_p that gcc answers by the range of a running number (doc/core/SPEC.md §15.56, "A range as proof"): a shelf of boards, and whether `many` of them from the board `at` on still stand on it. `stands` is inline alone, and
   gcc's object shows it inlined at each call. Where gcc knows that there are 64 boards at most it looks at the first board only, for a wall of 64 stands behind the shelf; else at the last too: what a caller is told at the shelf's end says which.
   1: of a shift of two bits, doubled perhaps; past a return that leaves no more than 64; of a number cut to 64; of an unsigned char's quarter; of what is left over, through two always_inline functions; of a loop's counter; of what a function of the unit gives; and a question of a function's own.
   0: of 65 at most, one too many; of 64 at most, doubled; of any number; where a condition before it said nothing of the number; and of 64 at most where one of two questions asks for 20 (`halved`; which way the other goes nobody sees).
   Judged with object-const-p-range.main.c. Arbace's own. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-gcc-object */
/* c2r-mutant: ck-range */
/* c2r-mutant: ck-range-wide */
/* c2r-mutant: ck-range-every */
/* c2r-mutant: sites-range-write */
typedef unsigned long u64;
#define PART_OF static inline __attribute__((__always_inline__))
extern u64 shelf;
int lay(u64 at, u64 many);
void counted(u64 many);

static inline int stands(u64 at, u64 many) {
  if (__builtin_constant_p(many <= 64) && many <= 64) return at < shelf;
  u64 last = at + many;
  return last <= shelf && last >= at;
}
PART_OF int cleared(u64 at, u64 many) { return stands(at, many) ? lay(at, many) : -1; }
PART_OF int spread(u64 at, u64 room, u64 many) {
  u64 both = many < room ? many : room, rest = (many > room ? many : room) - both;
  if (rest) return cleared(at + both, rest);
  return lay(at, both);
}
int shifted(u64 at, unsigned how) { u64 many = 1ul << (how & 3); if (how & 8) many *= 2; return stands(at, many) ? lay(at, many) : -1; }
int returned(u64 at, unsigned many) { if (many < 8 || many > 64) return -7; return stands(at, many) ? lay(at, many) : -1; }
int cut(u64 at, u64 many) { if (many > 64) many = 64; return stands(at, many) ? lay(at, many) : -1; }
int quarter(u64 at, unsigned char many) { return stands(at, many / 4) ? lay(at, many / 4) : -1; }
int left_over(u64 at, unsigned many) { if (many < 8 || many > 64) return -7; return spread(at, 24, many); }
int turned(u64 at) { int n = 0; for (unsigned many = 1; many <= 32; many *= 2) n += stands(at, many) ? lay(at, many) : -1; return n; }
static u64 fewer(u64 many) { return many % 50 + 1; }
int given(u64 at, u64 many) { u64 few = fewer(many); return stands(at, few) ? lay(at, few) : -1; }
int own(u64 at, u64 many) {
  if (many > 64) return -7;
  if (__builtin_constant_p(!(many > 64)) && many <= 64) return lay(at, many);
  counted(many);
  return -2;
}

int one_more(u64 at, unsigned many) { if (many > 65) return -7; return stands(at, many) ? lay(at, many) : -1; }
int doubled(u64 at, unsigned many) { if (many > 64) return -7; many *= 2; return stands(at, many) ? lay(at, many) : -1; }
int any(u64 at, u64 many) { return stands(at, many) ? lay(at, many) : -1; }
int unsaid(u64 at, u64 many) { if (many > 64) counted(many); return stands(at, many) ? lay(at, many) : -1; }
/* (two questions of one number: the range says the one) */
static inline int halved(u64 at, u64 many) {
  if (__builtin_constant_p(many <= 64)) at += many; else at = many + at;
  return __builtin_constant_p(many <= 20) ? lay(at, 1) : lay(at, many);
}
int two_asked(u64 at, u64 many) { if (many > 64) return -7; return halved(at, many); }
int known(u64 at) { return halved(at, 1) + stands(at, 9); }
