/* __func__ is an object of its own (C11 6.4.2.2): no string literal of the same bytes has its address, whichever way the two meet, and in one
   function it is one object; two literals compared as they stand, neither held in a pointer first (doc/core/SPEC.md §15.3).
   Judged against gcc's object of this file, linked with object-func-compare.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: func-shared */
/* c2r-mutant: str-compare */
/* c2r-mutant: func-macro */
extern const char *kept;
int own(void) { return (__func__ == "own") + 2 * (__func__ == __func__); }
int held(void) { const char *name = "held"; kept = name; return (name == __func__) * 4 + (kept[1] == __func__[1]); }
const char *given(void) { return __func__; }
int differ(int c) { return (c ? "left" : "right") != __func__ && "left" != "right"; }
int apart(void) { return (__func__ == __FUNCTION__) + 2 * (__FUNCTION__ == __FUNCTION__) + 4 * (__PRETTY_FUNCTION__ == __FUNCTION__) + 8 * (__FUNCTION__[4] == __func__[4]); }
