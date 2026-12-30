/* kernel-survey-1-1226 (doc/core/SPEC.md §15.58): what follows a labelled block that ends in a break out of itself is reached: a switch
   whose arms fall into each other and whose last one does nothing, as the last statement of a way back and of a state.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: ends-label */
extern int step(int what);
/* the switch holds the way back, and code follows it */
int again(int n) {
  int turn = 0;
top:
  turn += step(1);
  switch (n) {
  case 2: if (turn < 3) goto top;
  case 1: step(2); break;
  default: ;
  }
  step(3);
  return turn;
}
/* the same as its block's last statement */
int last(int n) {
  int turn = 0;
  if (n < 9) {
top:
    turn += step(1);
    switch (n) {
    case 2: if (turn < 3) goto top;
    case 1: step(2);
    case 0: break;
    default: ;
    }
  }
  return turn * 10 + step(4);
}
/* a label jumped to both ways: the switch ends a state's statements */
int state(int n) {
  int turn = 0;
  if (n == 3) goto in;
  step(5);
in:
  turn += step(1);
  if (turn < n) goto in;
  { step(6); switch (n) { case 2: step(7); case 1: break; default: ; } }
out:
  step(8);
  if (turn++ < 4) goto out;
  return turn;
}
