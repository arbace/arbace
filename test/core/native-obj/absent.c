/* Our own writing (khost-1226): a function no object of the link defines, named in an arm that gcc's passes find never runs: a trap stands for its call.
 * nobj-with: --absent gone
 * nobj-no-undef: gone
 * nobj-mutant: absent-asked
 */
extern int gone(int);
enum at { FIRST, SECOND, LAST };
int run(int x, int *to) {
  enum at at = FIRST;
  for (int n = 0; n < 3; n++) switch (at) { case FIRST: x += 2; at = SECOND; break; case SECOND: x += *to; at = FIRST; break; case LAST: x = gone(x); }
  return x; }
