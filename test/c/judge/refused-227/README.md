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

After-tag 419 (the user's ruling of 2026-12-22 05:27 UTC: refuse `scalar_storage_order` by name; building it after the tag), the
same test:

- s227-sso.c: c-items-276-1222's probe (the VM's cr2-review .tmp/c276/p/s227-sso.c, byte for byte), its struct line
  data/870/silent1.c's line 5 byte for byte: `struct __attribute__ ((scalar_storage_order ("big-endian"))) BE { int i; };` and a
  read of its first byte. gcc 15.2 returns 0 (silent1.c's answer, main 2026-12-20, the queue's data/main-1220/870/README.md: the
  int stored big-endian); ci returned 8 without a word. Now "the attribute scalar_storage_order".
- sso-typedef.c: the attribute after a typedef's declarator, `typedef struct S T __attribute__ ((scalar_storage_order
  ("big-endian")));` (gcc's handler gives the TYPE_DECL's structure type the order; gcc's answer owed, 0 expected), the same
  refusal.

After-tag 429 (the user's ruling of 2026-12-22 07:26 UTC: refuse only `"big-endian"`), the same test's controls, built (not
refused): `"little-endian"` is x86-64's own order, gcc's handler sets no reverse order and the program is gcc's without it.

- sso-little.c: `scalar_storage_order ("little-endian")` on a structure's definition after the keyword and as
  `[[gnu::scalar_storage_order ("little-endian")]]`, the first byte of each read (0 expected from gcc, as on any x86-64 order).
- sso-little-typedef.c: the attribute after a typedef's declarator of a structure, sso-typedef.c's with the other order.

After-tag 461 (the user's ruling of 2026-12-22 09:08 UTC: the pragma's little-endian accepted as the attribute's), a control too:

- pragma-little.c: the queue's data/c429/pragma-little.c byte for byte, `#pragma scalar_storage_order little-endian` before a
  structure, `default` after it. gcc 15.2 returns 0 (data/c429/answers-amd64.txt, 2026-12-22T08:28Z), as it does for
  sso-little.c and sso-little-typedef.c. The pragma's big-endian stays refused by name (c.judge-test/section-14-refused-by-name).

kernel-attrs-1226 (built as recommended, not ruled by the user), the same test: GNU's `copy (EXPR)`, which gives a type, a member or an
object the attributes of another, was read past, so the layout was the plain one without a word. Arbace's own programs, gcc's answers owed:

- copy-struct.c (a packed structure's attributes copied to another), copy-typedef.c (`[[gnu::copy (..)]]`), copy-member.c, copy-object.c: "the
  attribute copy on a type or an object".
- The control copy-function.c, `copy` on a function's definition, is built.
