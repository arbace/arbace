/* What the kernel's plugin latent_entropy_plugin.so would have done to a unit, and c2r does not (doc/core/SPEC.md §15.64): it fills an object marked `latent_entropy` with
   random numbers and mixes one in at the end of each function marked so. c2r prints the objects as written, zeros, the functions without the mixing, and says
   so in a line. Judged as by a gcc without the plugin, to which the attribute is an unknown word. Arbace's own, EPL-1.0. */
/* c2r-only: -fplugin=./scripts/gcc-plugins/latent_entropy_plugin.so */
/* c2r-options: -fplugin=./scripts/gcc-plugins/latent_entropy_plugin.so latent_entropy=zero */
/* c2r-told: not in the Rust: latent_entropy: 2 functions, 3 objects (drawn pool seeds) */
/* c2r-mutant: entropy-silent */
#define MARK __attribute__((latent_entropy))
unsigned long pool MARK;
static unsigned seeds[3] MARK;
static unsigned plain[3];
void early(int) MARK;                          /* by its declaration alone */
void early(int v) { seeds[0] += v; plain[0] += v; }
MARK static __attribute__((noinline)) int late(int v) { static unsigned char drawn[8] MARK; return drawn[v & 7]++ + seeds[1]; }
MARK __attribute__((noreturn)) void last(void) { for (;;) pool++; }    /* what does not return has no end to mix at */
int all(int v) { early(v); late(v); return late(v) * 100 + (int)pool * 10 + seeds[0] + plain[0] + plain[2]; }
