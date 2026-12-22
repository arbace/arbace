# What gcc gives an effect and ci doesn't build, refused by name (after-tag 227's unrun parts; queue 870's rule)

The programs are the queue's data/c276/run/ files, byte for byte. gcc 15.2 returns 0 for each (main, 2026-12-22,
data/c276/answers-amd64.txt, -std=gnu23 -O0); ci returned 1 without a word. `c.judge-test/refused-227` requires ci to refuse
each by name instead (read, checked, then the builder's refusal of the unit, `arbace.c.check`'s unsupported-key):

- u227-hardbool.c: `typedef char __attribute__ ((__hardbool__ (0x5a, 0xa5))) hbool;`, "the attribute hardbool" (gcc stores
  0xa5 for true; clang ignores the attribute with a warning and returns 1)
- u227-initarr.c: `__attribute__ ((section (".init_array"), used)) static void (*p) (void) = init;`, "the attribute section
  (\".init_array\") on an object" (gcc's start code calls `init` before main); `.fini_array` and `.preinit_array` likewise.
  The control section-plain.c, an object in a section of another name, is built (not refused).
- u227-rsp.c: `register void *sp __asm__ ("rsp");` in a block, "a register variable bound to the stack pointer (rsp)" (gcc reads
  rsp there; ci read an unset local, null). Also `esp`, `sp` and a leading `%`, gcc's names of the same register. The control
  register-rbx.c, a block's register variable bound to rbx, written before it is read, is built (not refused).
