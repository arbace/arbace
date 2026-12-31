/* Our own writing. nobj-refused: a loop left by its name
 * nobj-opts: -std=gnu2y */
int leaves (int n) { int r = 0; outer: for (;;) { for (;;) { if (r++ > n) break outer; } } return r + 100; }
