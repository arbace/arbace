/* Our own writing (knative-1226). nobj-refused: a pragma that hides */
#pragma GCC visibility push(hidden)
int inside(int x) { return x; }
#pragma GCC visibility pop
