/* item 406: `#line L` with L a macro (6.10.4p5: replaced; gcc's 900, not yet answered by main) is not read: ci keeps the raw
   line (5); `#line __LINE__` is the directive's own line (6, so the next line is 6) */
#define L 900
#line L
_Static_assert (0, "after a macro's #line");
#line __LINE__
_Static_assert (0, "after __LINE__");
int main (void) { return 0; }
