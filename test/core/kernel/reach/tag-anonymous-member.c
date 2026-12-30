/* keep: int base_v; } */
/* c2r-flags: -fms-extensions */
struct base { int base_v; };
struct derived { struct base; int more; };
int f(struct derived *d) { return d->base_v; }
