/* Our own writing (khost-1226): a function that may use instructions its unit may not: whole registers' alone, none of which has to be written.
 */
typedef unsigned long ul;
static __attribute__((target("lzcnt,bmi,bmi2"))) ul field(ul v, int from, int n) { return (v >> from) & ((1UL << n) - 1); }
__attribute__((target("popcnt"), noinline)) int ones(ul v) { int n = 0; for (; v; v &= v - 1) n++; return n; }
ul both(ul v, int wide) { return wide ? field(v, 4, 12) : field(v, 8, 3) + __builtin_ctzl(v | 256) * 100 + ones(v) * 10000; }
