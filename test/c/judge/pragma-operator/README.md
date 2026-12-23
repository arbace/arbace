# The `_Pragma` operator (after-tag 227)

`c.judge-test/pragma-operator` runs each program here on ci, and its print, each expected to return 0, and reads silent1-pack.c's
forms: `_Pragma ("pack (1)")` is `^:c/operator (c/pragma "pack (1)")` (doc/c/SPEC.md §9.2), printed as the operator.

- silent1-pack.c: data/870/silent1.c's lines 3 and 4, byte for byte, with its `sizeof (struct P) != 5` test. gcc 15.2 returns 0
  for silent1.c (main, 2026-12-20, reports/870-ci-constructors-cleanup.md), so `struct P` is 5 bytes there.
- body.c: the operator inside a body, `pack (1)` then `pack ()`, as a `#pragma pack` there (CS290 (a); C23 6.10.11).
- macro.c (c-left-3-1223): the operator from a macro's expansion, between declarations and between statements, and two of one
  macro executed in their order (`pack(push, 1)` then `pack(2)`: 6 bytes; reversed, 5). gcc 15.2 returns 0 at -O0 and -O2.
- inline.c (c-left-3-1223): push_macro and pop_macro seen by the rest of their own line, in the text, a replacement list and a
  macro's argument. gcc 15.2 returns 0 at -O0 and -O2.
- esc.c: a pragma whose string holds `\"` and `\\` (`message`), then `pack(2)` on the same line, then a `#pragma pack ()`.

body.c and esc.c are not run by gcc yet: their expected 0 follows from 6.10.11 (the operator is the directive), and gcc's
run is owed (the branch's .tmp/for-main/c276/).
