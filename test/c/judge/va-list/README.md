# va-list: `va_list` as x86-64's array (after-tag 276; doc/c/SPEC.md §7.9)

`c.judge-test/va-list-array` builds each program, linked with musl, and runs it on cirun; each checks its own values and returns 0.

- `va4.c`: queue 879's review 4 (data/879/review/va4.c), byte for byte: `va_copy` into a `va_list` parameter writes the caller's
  `va_list`. gcc 15.2: 0 (main, 2026-12-20). ci before the model: status 139.
- `vsize.c`: `sizeof (va_list)` 24, `_Alignof` 8, `_Generic` on a `va_list` object and on a parameter (the decayed pointer),
  `va_arg` through a `va_list *`; prints `24 8 1 1 1`. gcc's answer: a probe for main (`.tmp/for-main/c276b/`).
- `vchain.c`: a `va_list` given to a function is the caller's (each callee's `va_arg` advances it: `1 2 3 | 4`), and a
  `va_list` passed to musl's `vsnprintf` (`5-x-2.5 7`). gcc's answer: a probe for main.
- `vcopy.c`: `va_copy` into a struct member, a `va_list *` read by another function, a copy independent of its source (611).
  gcc's answer: a probe for main.
- `vfields.c`: ci's own field values (gp_offset 48, fp_offset 176, overflow_arg_area the next slot), which llvmi's and cppi's
  lowered `va_arg` read: ci's model, not gcc's (gcc passes the first variadic arguments in registers).
