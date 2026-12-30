/* Our own writing (khost-1226), a tram that never leaves its depot: a variable that a loop writes with the very constant it had before keeps it, in the loop and after. One written with another doesn't.
 * nobj-with: --place
 * nobj-no-undef: missing
 * nobj-mutant: loop-other
 * nobj-mutant: store-sole
 */
extern int missing(int);
int depot(int riders) { int stop = 0, aboard = 0; while (riders > 0) { if (stop) aboard = missing(stop); aboard += riders; riders -= 3; stop = 0; } if (stop) missing(aboard); return aboard; }
int bells(int day) { int rung = 7, sum = 0; for (int h = 0; h < 5; h++) { if (rung != 7) missing(h); switch ((day + h) & 3) { case 0: rung = 7; sum += 2; break; case 2: sum += rung; } } return sum; }
/* the tram that does go: from the second turn on it stands elsewhere */
int line(int riders) { int stop = 0, sum = 0; while (riders-- > 0) { sum = sum * 3 + stop; stop = 4; } return sum * 10 + stop; }
int loops(int riders) { int stop = 6, sum = 0; do { sum += stop; if (riders & 1) stop = 6; else stop = riders; riders >>= 1; } while (riders); return sum * 10 + stop; }
int turns(int riders) { int stop = 3, sum = 0; do { sum += stop; stop++; stop = stop > 5 ? 3 : stop; } while (riders-- > 0); return sum; }
/* the stop is reckoned by a function that does something beside: what it says is known */
static int whistled;
static inline int first(int day) { whistled += day; return 0; }
int yard(int day) { int stop = first(day), sum = 0; do { sum += day; if (stop) missing(sum); stop = first(sum); } while (--day > 0); return sum * 100 + whistled; }
