/* CR8 between managed worlds (doc/core/SPEC.md §36.16): the flat world of the program quartet, C, built without musl (CI_NO_MUSL=1
   bin/ci nodes) into quartet.nodes, raised into the flat unit of quartet.core. Python calls c_twice; C calls Python back through
   the export py_inc, which Python answers. */

/* the export, answered by Python: (fn [s64] [s64]) */
extern long py_inc(long x);

/* py_inc twice: (fn [s64] [s64]) */
long c_twice(long x)
{
    return py_inc(py_inc(x));
}

/* the builder links a program; the boundary calls its functions, never main */
int main(void) { return 0; }
