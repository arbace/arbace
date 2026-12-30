/* kread-1226 (doc/core/SPEC.md §15.46): C's `const` objects stand in read-only memory: tables of functions, pointers, arrays, an address
   as an integer, one aligned over its type, a block's, a literal's; one volatile, one in a named section, and one that is not const beside
   them. Before, each that is external or holds a pointer was a `static mut`, in .data. Arbace's own, EPL-1.0. */
/* c2r-mutant: const-section */
/* c2r-mutant: const-block */
struct ops { int (*get)(int); const char *name; int flags; const struct ops *next; };
struct pair { long a, b; };
static int twice(int x) { return x * 2; }
int thrice(int x) { return x * 3; }
extern int cell;
int cell = 7;
const struct ops ops_twice = { twice, "twice", 1, 0 };
const struct ops ops_thrice = { .get = thrice, .name = "thrice", .next = &ops_twice };
static const struct ops table[2] = { { twice, "t0", 2 }, { thrice, "t1", 3, &ops_thrice } };
const char *const names[3] = { "a", "bc", 0 };
static const char *const own_names[2] = { "own", "names" };
const int numbers[4] = { 1, 2, 3 };
const struct pair zeros;
int *const to_cell = &cell;
const unsigned long as_word = (unsigned long)&cell;
int (*const caller)(int) = thrice;
const int wide __attribute__((aligned(64))) = 5;
int *const wide_pointer __attribute__((aligned(32))) = &cell;
const volatile int watched = 6;
const int in_section __attribute__((section(".init.rodata"))) = 8;
const struct ops ops_section __attribute__((section(".ops.keep"), used)) = { thrice, "s" };
int after_init __attribute__((section(".data..ro_after_init"))) = 9;
int plain = 10;
const char *moving = "moving";
const struct ops *first(void) { return &ops_thrice; }
const struct ops *entry(int i) { return &table[i & 1]; }
const char *const *own(void) { return own_names; }
const long *member(void) { return &zeros.b; }
const struct ops *block(int n) {
  static const struct ops here = { twice, "here", 4 };
  static const struct pair many[2] = { { 1, 2 }, { 3, 4 } };
  static int count = 1;
  count += n + many[n & 1].b;
  return count > 3 ? &here : &ops_twice;
}
struct holder { const struct pair *p; const struct ops *o; };
struct holder held = { &(const struct pair){ 11, 12 }, &(const struct ops){ thrice, "held", 13 } };
int walk(void) {
  int s = 0;
  for (const struct ops *o = &table[1]; o; o = o->next) s = s * 10 + o->get(1) + o->flags;
  for (int i = 0; names[i]; i++) s += names[i][0];
  return s + numbers[1] + *to_cell + caller(2) + wide + *wide_pointer + watched + in_section + ops_section.get(1) + after_init + plain + (as_word == (unsigned long)&cell) + moving[0] + (int)zeros.a;
}
