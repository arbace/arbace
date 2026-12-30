/* object-inline.c's header: an inline definition whose extern declaration stands in the unit, and one that has none. Arbace's own, EPL-1.0. */
inline int by_header(int a) { return a + 8; }
inline __attribute__((__always_inline__)) int header_only(int a) { return a + 9; }
/* GNU's extern inline that the unit then defines */
extern inline __attribute__((__gnu_inline__)) int again(int a) { return a + 100; }
