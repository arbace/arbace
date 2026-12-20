/* C's link and functions nothing defines (queue 837 and its review: M2, L1, L4; doc/core/SPEC.md §13.12). Linked under its
   id by bin/core-kernel llvm-sample, which requires the refusal :link-unresolved naming exactly
   addr_code addr_init alias_name alias_target:
   - addr_code and addr_init, whose addresses alone the program takes, in code and in an initializer (an address is a
     reference: L4);
   - alias_name, an alias of alias_target, which nothing defines: called on a path the run never takes, it would fault as
     alias_target does (L1; gcc refuses the alias at compile time);
   - not dead_static_only, which only never calls: a static function nothing references, which gcc -O0 does not emit (M2).
   Not run. */
void addr_code(void);
void addr_init(void);
void dead_static_only(void);
void alias_target(void);
void alias_name(void) __attribute__((alias("alias_target")));

void (*table[1])(void) = { addr_init };

static void never(void) { dead_static_only(); }

int main(int argc, char **argv) {
  void (*volatile p)(void) = addr_code;
  if (argc > 100) alias_name();
  return p == 0;
}
