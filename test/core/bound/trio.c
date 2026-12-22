/* CR8 between managed worlds (doc/core/SPEC.md §36.13): the fourth world of the program trio, C, built without musl (CI_NO_MUSL=1
   bin/ci nodes) into trio.nodes, raised into the flat unit of trio.core. JavaScript calls c_twice; C calls JavaScript back through
   the export js_inc, which JavaScript answers. */

/* the export, answered by JavaScript: (fn [s64] [s64]) */
extern long js_inc(long x);

/* js_inc twice: (fn [s64] [s64]) */
long c_twice(long x)
{
    return js_inc(js_inc(x));
}

/* the builder links a program; the boundary calls its functions, never main */
int main(void) { return 0; }
