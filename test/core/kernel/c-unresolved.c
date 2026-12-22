/* C's link and functions nothing defines (queue 837 and its review: M2, L1, L4; doc/core/SPEC.md §13.12). Linked under its
   id by bin/core-kernel llvm-sample, which requires the refusal :link-unresolved naming exactly
   addr_code addr_init plain_static_only:
   - addr_code and addr_init, whose addresses alone the program takes, in code and in an initializer (an address is a
     reference: L4);
   - plain_static_only, which only never calls: gcc -O0 emits a static function nothing references, so its calls are the
     program's (queue 869; test/c/static-kept/README.md);
   - not inline_static_only, which only never_inline calls: gcc -O0 emits a static inline function only when reached (M2).
   L1's alias of a function nothing defines is not here: since item 281's follow-up the checker refuses it as gcc does, before
   any link (test/c/judge/884-run/alias-undefined-target.c, bin/ci's judge test). Not run. */
void addr_code(void);
void addr_init(void);
void plain_static_only(void);
void inline_static_only(void);

void (*table[1])(void) = { addr_init };

static void never(void) { plain_static_only(); }
static inline void never_inline(void) { inline_static_only(); }

int main(void) {
  void (*volatile p)(void) = addr_code;
  return p == 0;
}
