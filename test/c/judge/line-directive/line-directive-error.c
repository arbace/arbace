/* The VM's c282, a finding out of scope: an error after `#line 1000` is at line 1000 for gcc; ci's checker names the physical
   line (4 at c-items-282-1222: "4: static assertion failed"), as __builtin_LINE did (854's review, F7). */
#line 1000
_Static_assert (0, "here");
int main (void) { return 0; }
