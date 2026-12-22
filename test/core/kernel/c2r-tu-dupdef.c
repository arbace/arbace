/* K3's c2r, the TU shape linked by symbol (queue 828's fix round, its review's M1, probe q1): an external object the harness
   defines too, two definitions of one symbol, which a link refuses (gcc: multiple definition of `g'; rustc: symbol `g` is
   already defined); rust-front refuses it by name, never merges the two (c2r-controls' is-dup-def). Its harness:
   c2r-tu-dupdef.main.c. Arbace's own, EPL-1.0. */
int g = 1;
int tu_g(void) { return g; }
