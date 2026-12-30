/* dropped: _Static_assert */
struct dead { int v; };
_Static_assert(sizeof(struct dead) == 5, "wrong");
int f(void) { return 0; }
