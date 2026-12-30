/* dropped: _Static_assert */
static inline void never(void) { _Static_assert(sizeof(int) == 5, "wrong"); }
int f(void) { return 0; }
