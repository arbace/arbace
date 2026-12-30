/* Our own writing. A guard word in every function is another rule than the one built. */
/* nobj-opts: -fstack-protector-all */
/* nobj-opts-arm64: -fstack-protector-all */
/* nobj-refused: -fstack-protector-all */
long shed(long a) { return a + 1; }
