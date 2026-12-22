/* C's link and functions nothing defines (queue 837 and its review: M2, L1, L4; doc/core/SPEC.md §13.12). Linked under its
   id by bin/core-kernel llvm-sample, which requires the refusal :link-unresolved naming exactly
   addr_code addr_init alias_name alias_target plain_static_only:
   - addr_code and addr_init, whose addresses alone the program takes, in code and in an initializer (an address is a
     reference: L4);
   - alias_name, an alias of alias_target, which nothing defines: called on a path the run never takes, it would fault as
     alias_target does (L1; gcc refuses the alias at compile time);
   - plain_static_only, which only never calls: gcc -O0 emits a static function nothing references, so its calls are the
     program's (queue 869; test/c/static-kept/README.md);
   - not inline_static_only, which only never_inline calls: gcc -O0 emits a static inline function only when reached (M2).
   Not run. */
void addr_code(void);
void addr_init(void);
void plain_static_only(void);
void inline_static_only(void);
void alias_target(void);
void alias_name(void) __attribute__((alias("alias_target")));

void (*table[1])(void) = { addr_init };

static void never(void) { plain_static_only(); }
static inline void never_inline(void) { inline_static_only(); }

int main(int argc, char **argv) {
  void (*volatile p)(void) = addr_code;
  if (argc > 100) alias_name();
  return p == 0;
}
