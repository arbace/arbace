/* CR8 between managed worlds (doc/core/SPEC.md §36): the third world of the program duo, C, built without musl (CI_NO_MUSL=1
   bin/ci nodes) into duo.nodes, raised into the flat unit of duo.core. OCaml calls c_fold with a closure lent for the call; C calls
   it back through the export ml_apply1. The closure may be a Scheme procedure's reference: then Scheme's frames, OCaml's, C's,
   OCaml's and Scheme's stand on one stack. */

/* the export, answered by OCaml: (fn [(borrow "ifn") s64] [s64]) */
extern long ml_apply1(long f, long x);

/* f over 1..n, summed: (fn [(borrow "ifn") s64] [s64]) */
long c_fold(long f, long n)
{
    long s = 0;
    for (long i = 1; i <= n; i++) s += ml_apply1(f, i);
    return s;
}

/* the builder links a program; the boundary calls its functions, never main */
int main(void) { return 0; }
