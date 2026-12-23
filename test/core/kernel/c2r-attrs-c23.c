/* Item 226 (doc/core/SPEC.md §15.22): K3-S5's attributes (c2r-attrs.c) as C23 spells them, `[[gnu::x]]`, and inside a declarator's
   parentheses or after its `*`, each the declaration's own as gcc 15.2 gives it (c/c-decl.cc's grokdeclarator; the checker's
   decl-attr-items): c2r read only `__attribute__` on the declaration's own keys, and printed these without their sections,
   bindings and hints, without a word. The attributes judge (c2r_attrs_bad) holds each one's fact from the C alone; C2R_FAULT
   attr-places (the old reading) must fail it. A constructor spelled so: c2r-ctor-spell.c. Its harness: c2r-attrs-c23.main.c.
   Arbace's own, EPL-1.0.
   c2r-run: equal */
[[gnu::section(".init.data")]] int c23_level = 3;
static int *(__attribute__((used)) c23_keep) = &c23_level;

[[gnu::section(".init.text")]] int c23_init(void) { return c23_level + 1; }
int (__attribute__((section(".text.paren"))) paren_fn)(void) { return 7; }
void *__attribute__((section(".text.star"))) star_fn(void) { return 0; }

[[gnu::noinline]] int c23_add(int a, int b) { return a + b; }
[[gnu::cold]] int c23_rare(int x) { return x - 1; }

[[gnu::weak]] int c23_hook(int x) { return x + 10; }
int (__attribute__((weak)) paren_hook)(int x) { return x + 20; }

[[gnu::noreturn]] void c23_stop(void) { for (;;) c23_level++; }

int c23_run(int x) { return c23_init() + paren_fn() + (star_fn() == 0) + c23_add(x, 1) + c23_rare(x) + c23_hook(x) + paren_hook(x) + *c23_keep; }
