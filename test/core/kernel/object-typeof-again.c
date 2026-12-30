/* A function declared once more by its own typeof, `extern` left out as C lets it be (doc/core/SPEC.md §15.67): a declaration, no object. c2r
   took it for a static without a Rust form and gave it to the C shim, where no type was left for it. Judged by core-kernel
   c2r-objects-judge against gcc's object of this file, linked with object-typeof-again.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: typeof-fn-var */
/* c2r-same-undef */
int own(int x) { return x * 3 + 1; }
__typeof__(own) own __attribute__((__cold__));
static int hidden(int x) { return x - 7; }
__typeof__(hidden) hidden __attribute__((noinline));
/* another unit's, by the type of one here */
__typeof__(own) far, unused;
typedef int step_t(int);
step_t step;
int step(int x) { return own(x) + hidden(x); }
int (*const steps[])(int) = { own, hidden, far, step };
int run(int x) { int r = 0; for (unsigned i = 0; i < sizeof steps / sizeof *steps; i++) r = r * 5 + steps[i](x); return r + far(x); }
