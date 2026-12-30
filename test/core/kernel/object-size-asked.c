/* Whether an object's size is a constant, asked beside whether it is the unknown one (doc/core/SPEC.md §15.56). A train is a row of wagons' numbers with a 0 behind the last, and `shunt` moves one along a track. Of two places that gcc 15.2 can tell nothing of, both sizes are the constant -1, and `head_first` moves the train, the first wagon first.
   The 0 that c2r answered went to `turned`, for a track of so many places that nobody has them. gcc's object names `head_first`, which nothing else here calls: that is the proof. `slow_train` asks one place alone and has no proof, for `whistle` calls `slowly` too: its
   question keeps the 0, and the row `zero` says so. A track whose length is known, or that the running program reckons, has its places filled, the last wagon first. Judged with object-size-asked.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-zero: slow_train */
/* c2r-mutant: cp-size */
#define SHUNTING static inline __attribute__((__always_inline__))
#define ENDLESS (~0ul)
int head_first(const short *train, short *track), slowly(const short *train, short *track);
/* (as many wagons as there are places, turned round: the first goes last) */
int turned(const short *train, short *track, unsigned long places);
void signal(const short *);
short *lay(int gauge, unsigned long bytes) __attribute__((__alloc_size__(2)));

SHUNTING int shunt(const short *const train, short *const track) {
  const unsigned long there = __builtin_dynamic_object_size(track, 1), here = __builtin_dynamic_object_size(train, 1);
  if (there == ENDLESS && __builtin_constant_p(there) && here == ENDLESS && __builtin_constant_p(here)) return head_first(train, track);
  return turned(train, track, (there < here ? there : here) / sizeof *track);
}
SHUNTING int slow_train(const short *const train, short *const track) {
  const unsigned long there = __builtin_dynamic_object_size(track, 0);
  if (__builtin_constant_p(there) && there == ENDLESS) return -slowly(train, track);
  return turned(train, track, there / sizeof *track);
}

int back(short *yard, int by) { return shunt(yard + by, yard); }
int siding(const short *train) { short track[5]; const int wagons = shunt(train, track); signal(track); return wagons; }
short *new_track(const short *train, unsigned long bytes) { short *track = lay(1435, bytes); shunt(train, track); return track; }
void at_night(const short *train, short *track) { slow_train(train, track); }
void whistle(short *track, const short *train) { slowly(train, track); }
