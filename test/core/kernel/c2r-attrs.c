/* K3-S5's c2r (queue 831; doc/core/K3-BRIEF.md §4, KDS §4.6-§4.7): a TU's GNU attributes that the link and objtool need, each
   printed as its Rust: section → #[unsafe(link_section)] (an initcall's table and __init's text), used → #[used] (an internal
   object nothing names kept), weak and alias → global_asm! (.weak, .set), noreturn → `-> !`, always_inline, noinline and cold
   → #[inline(always)], #[inline(never)] and #[cold]. Written from gcc's manual (Common Function and Variable Attributes) and
   C23, no kernel text. Its harness: c2r-attrs.main.c (K3-D2 (a)). Arbace's own, EPL-1.0. */
int boot_level __attribute__((section(".init.data"))) = 3;
static int keep_me __attribute__((used)) = 42;
static int counter;

__attribute__((section(".init.text"))) int init_fn(void) { return boot_level + 1; }

typedef int (*initcall_t)(void);
static initcall_t tu_initcall __attribute__((section(".initcall6.init"), used)) = init_fn;

__attribute__((noinline)) int slow_add(int a, int b) { return a + b; }
static inline __attribute__((always_inline)) int quick(int x) { return x * 2; }
__attribute__((cold)) int rare(int x) { return x - 1; }

__attribute__((weak)) int hook(int x) { return x + 10; }
int hook_alias(int x) __attribute__((alias("hook")));

__attribute__((noreturn)) void tu_stop(void) { for (;;) counter++; }

int tu_run(int x) { counter++; return init_fn() + slow_add(x, 1) + quick(x) + rare(x) + hook(x) + counter; }
