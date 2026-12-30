/* A function that calls itself with a constant that changes, one by another: a copy for the constants a condition asks is made for the first few values, not for each there is, and
   the rest is the function's own business; the constant that stays the same stays one. Our own writing: a tram's ticket, reckoned along a line written in letters.
   nobj-absent: constprop.60
   nobj-mutant: copies-on */
extern void stamp(int fare, char stop);
/* s: a stop, z: the next zone, t: one minute's wait, .: the end */
static int ride(const char *line, int fare, const int child) {
  const int paid = fare > 300 ? 300 : fare; /* no ride costs more */
  stamp(__builtin_constant_p(paid) ? paid : paid + 0, *line);
  switch (*line) {
  case 's': return ride(line + 1, paid, child);
  case 'z': return ride(line + 1, paid + 5, child);
  case 't': return 1 + ride(line + 1, paid, child);
  default: return __builtin_constant_p(child) && child ? paid / 2 : child ? paid >> 1 : paid;
  }
}
int grown(const char *line) { return ride(line, 20, 0); }
int small(const char *line) { return ride(line, 10, 1); }
/* out by day, home by night */
static int home(const char *line, int bell);
static int out(const char *line, int bell) { stamp(__builtin_constant_p(bell) ? bell : bell + 0, 'o'); return *line == '.' ? bell : home(line + 1, bell > 150 ? 150 : bell + 3); }
static int home(const char *line, int bell) { stamp(__builtin_constant_p(bell) ? bell : bell + 0, 'h'); return *line == '.' ? -bell : out(line + 1, bell > 150 ? 150 : bell + 4); }
int bells(const char *line) { return out(line, 1); }
