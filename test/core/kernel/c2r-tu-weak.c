/* K3's pair of units (doc/core/SPEC.md §15.20, rule 14): a weak function its own unit calls, defined strong by the harness, which C's link
   gives to every call. One crate holds no two definitions of a symbol, one of them module asm's: refused by name, never the
   unit's own body called. An object alone takes the linker's (object-path.c). Its harness: c2r-tu-weak.main.c. ci prints `14 5`.
   c2r-expect: tu/hook c2r-symbol the weak function hook defined strong by the other unit
   Arbace's own, EPL-1.0. */
int __attribute__((weak)) hook(int v) { return v; }
int __attribute__((weak)) kept(int v) { return v + 1; }
int tu_hooked(int v) { return hook(v); }
int tu_kept(int v) { return kept(v); }
