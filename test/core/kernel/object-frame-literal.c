/* kstack-1227 (doc/core/SPEC.md §15.88): a literal of constants with an array in it, of null pointers, of structures or of a number that is not
   zero, is a constant of the Rust: rustc at opt-level s makes such an array in memory of its own by a loop and copies it, so the frame would hold it
   twice. The bounds below are the object's size with a little; what is no constant (an argument, an address) stays outside. A post's vans, sheds and
   seals. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-text: #![no_builtins] */
/* c2r-opt: s */
/* c2r-frame: empty_van 280 */
/* c2r-frame: van_of 280 */
/* c2r-frame: sorted 700 */
/* c2r-frame: sealed 300 */
/* c2r-frame: rounds 280 */
/* c2r-frame: loaded_again 280 */
/* c2r-mutant: frame-const */
int post(void *what, unsigned long bytes);
extern int parcel;
struct van { short driver; void *shelf[28]; int road; char full; };
struct sack { const char *town; void *letter[3]; short weight; };
struct shed { struct sack hung[14]; void *keeper; long opened; };
struct seals { short wax[110]; char ribbon; };
struct chutes { int (*to[9])(int); long open; };
union cargo { double room[30]; struct van van; };
struct ship { void *mast[4]; union cargo hold; short flag; };
int empty_van(void) { struct van v = { .full = 0 }; return post(&v, sizeof v); }
int van_of(short driver) { struct van v = { .driver = driver }; return post(&v, sizeof v); }
/* a shed whose sacks go one by one; the sorting may be begun at its end */
int sorted(int sacks, int late) {
  struct shed s = { .opened = 6 }; int sum = 0;
  if (late) goto closing;
  while (sacks-- > 0) {
    sum += post(s.hung + sacks, sizeof *s.hung);
closing:
    sum -= post(&s, sizeof s);
  }
  return sum; }
#define WAX(x) (x), (x), (x), (x), (x), (x), (x), (x), (x), (x), (x)
int sealed(void) { struct seals s = { { WAX(-2), WAX(-2), WAX(-2), WAX(-2), WAX(-2), WAX(-2), WAX(-2), WAX(-2), WAX(-2), WAX(-2) }, 'r' }; return post(&s, sizeof s); }
/* a new one each turn, whatever the last turn wrote in it */
int rounds(int n) { int sum = 0; do { struct van v = { .road = 12 }; v.shelf[n * 2] = &parcel; sum += post(&v, sizeof v); v.driver = 77; } while (n--); return sum; }
/* given whole again */
int loaded_again(int at) {
  struct van v = { .full = 1 }; v.shelf[at] = &parcel;
  int first = post(&v, sizeof v);
  v = (struct van){ .road = 2 }; return first * 2 + post(&v, sizeof v); }
/* a member that is an address, or an argument, is no constant */
int kept_by(void *who) {
  struct shed s = { .keeper = &parcel, .hung[13].letter[2] = &s, .hung[1].letter[0] = who };
  int own = s.hung[13].letter[2] == (void *) &s; s.hung[13].letter[2] = 0;
  return own * 2 + (s.keeper == &parcel) + post(&s.hung[1], sizeof s.hung[1] * 13); }
int closed(long open) { struct chutes c = { .open = open }; int shut = 9; for (int i = 8; i >= 0; i--) if (c.to[i]) shut--; return shut * 100 + c.open; }
int racks(int at) { void *small[4] = { 0 }; void *large[25] = { 0 }; large[at] = &parcel; small[3] = large[at - 1]; return post(small, sizeof small) - post(large, sizeof large); }
int shipped(short flag) { struct ship s = { .flag = flag }; s.hold.van.road = 9; s.mast[3] = &parcel; return post(s.mast, sizeof s.mast) + post(&s.hold, sizeof s.hold); }
struct van given(void) { return (struct van){ .road = 31 }; }
/* a static's initializer is a constant as it is */
long opened(int sack) { static struct shed yard = { .opened = 8 }; return sack < 0 ? yard.opened-- : (long) yard.hung[sack].letter[1]; }
