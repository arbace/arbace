/* External names Rust does not take as they are, across two units (doc/core/SPEC.md §15.24): defined, an `export_name` of the C
   symbol; undefined, an extern item with its `link_name`; and a function `__c2r_weak_hook` beside a weak hook, whose body's symbol
   it was (now hook.c2r_weak, no C name). hooked calls the weak hook: in the unit as a crate of its own (pN.tu.rs) by its symbol,
   which another unit's strong definition takes, never the body's item (the symbols judge). Controls names-extern, names-export
   and weak-own. Arbace's own, EPL-1.0. */
int self = 3, self_ = 4;
int crate(int x) { return x + self * 10 + self_; }
int crate_(int Some) { return Some + 1; }
extern int c2r_t1;
extern int None(int);
extern int None_(int);
int read_it(int *p) { int k; *p = (k = c2r_t1++) + None(2) + None_(2); return k; }
__attribute__((weak)) int hook(int x) { return x + 1; }
int __c2r_weak_hook(int x) { return x + 2; }
__attribute__((weak)) int h$(int x) { return x + 5; }
int hooked(int x) { return hook(x) * 10 + h$(0); }
