/* Our own writing (khost-1226), a museum whose tower is shut: an arm never taken is no code, though it has a label, where only the arm itself jumps there. One that others jump into stays.
 * nobj-with: --place --peep none
 * nobj-no-undef: missing
 * nobj-absent: height
 * nobj-mutant: own-labels
 * nobj-mutant: closed-region
 */
extern int missing(int), ask(int *);
static inline int height(int rooms, int *seen) { return 0; }
int visit(int rooms) {
  int seen = 0, tower = height(rooms, &seen);
  if (tower) { while (rooms > 0) { if (rooms == ask(&tower)) goto stairs; rooms -= 2; } seen = missing(rooms); stairs: seen += missing(4); }
  return seen * 2 + rooms + ask(&tower);
}
/* by the window */
int window(int rooms) { int seen = 1, door = height(rooms, &seen); if (rooms & 1) goto inside; if (door) { seen = 50; inside: seen += rooms; } return seen; }
/* and out of the arm of one room into the other's */
int hall(int rooms) { int seen = 0, left = height(rooms, &seen); if (rooms > 2) { seen = 7; if (rooms > 3) goto right; } else if (left) { seen = 90; right: seen = seen * 3 + rooms; } return seen; }
