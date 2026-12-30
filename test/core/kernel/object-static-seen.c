/* kflags-1226 (doc/core/SPEC.md §15.43; doc/core/KERNEL-RUST-RULES.md, T2): a static that its unit never writes, placed in a section or `used`, is read from
   its memory: a table of the section's bounds, an assembly or the loader may have written it. The kernel's: __ro_after_init, __read_mostly, __initdata and
   __section(..) with __used, module_param's and early boot's words. A const one is its value for gcc too.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-text: static fixed: */
/* c2r-text: static plain: */
/* c2r-mutant: static-seen */
static int knob __attribute__((section("knobs"))) = 9;
static int level __attribute__((section("levels"), used)) = 3;
static const int fixed __attribute__((section("constants"), used)) = 4;
static int plain = 6;
int read_knob(void) { return knob; }
int read_level(void) { return level > 2 ? level * 10 : level; }
int read_fixed(void) { return fixed + plain; }
