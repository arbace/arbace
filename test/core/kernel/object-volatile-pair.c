/* A structure of two scalars with padding, read through a pointer to volatile (doc/core/SPEC.md §15.45): rustc moves the two scalars, so the padding behind them was the target's old bytes, or the frame's. gcc 15.2 has the source's, c2r zero under the options that zero what C leaves open, as a kernel is built: neither is old.
   A sensor whose reading, a kind and a value, is taken once. Written from that idea alone, judged with object-volatile-pair.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-aliasing -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: volatile-pair */
struct reading { unsigned char kind; int value; };
struct wide { long value; unsigned char kind; };
struct log { int n; struct reading last; struct wide most; };
extern void seen(void *);
void take(struct reading *to, void *sensor) { *to = *(const volatile struct reading *)sensor; }
void take_wide(struct wide *to, const volatile struct wide *sensor) { *to = *sensor; }
void take_in(struct log *l, void *sensor, void *other) { l->last = *(volatile struct reading *)sensor; l->most = *(volatile struct wide *)other; l->n++; }
void take_by(struct wide *to, void *sensor) { struct wide held = *(const volatile struct wide *)sensor; seen(&held); *to = held; }
void take_held(struct reading *to, void *sensor) { struct reading held; seen(&held); held = *(const volatile struct reading *)sensor; seen(&held); *to = held; }
