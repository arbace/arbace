# 884's programs run, and the shapes beside C's link's rules (queue 885)

Queue 884 (data/884/run) wrote nineteen programs for the shapes beside C's link's rules, and the main host ran them with gcc 15.2
and clang 23 (data/884/answers-amd64.txt, 2026-12-21, x86_64, Alpine gcc 15.2.0 and clang 23.1.5 at their pins):

    for f in r*.c; do b=${f%.c}; if gcc -std=gnu23 -w -O0 $f -o d.out 2>e.txt; then ./d.out; echo "$b status $?"; else echo "$b error: $(grep -m1 -E 'error|undefined reference' e.txt)"; fi; done

and the same with `clang`. Queue 885 makes ci follow gcc's answer on each: r12 (`roundeven` declared by its plain name and
called on a constant: folded as the builtin, 2), r17 (an asm with no output evaluates its input, 5: test/c/judge/asm-inputs/)
and r19 (an object only declared and read: the link refuses `ug`). The other sixteen were gcc's already.

The rest are queue 885's, beside those rules, and the main host ran them too (data/885/answers-amd64.txt, 2026-12-21, the same
command with each row's `-std`):

- y-shapes-run.c: 884's y01 to y09, y15 and y19 (test/c/judge/dead-code/) as statements of one program that defines neither
  `und` nor `ug`: gcc drops every reference to them, so it links; `side ()` is called twice all the same (status 2). clang
  keeps `und` (its link refuses it).
- r12 and roundeven-plain-spellings.c at -std=c17: the plain names are no builtins before C23 in ISO C (builtins.def's
  DEF_C23_BUILTIN), so musl's missing roundeven refuses the link; at gnu23 the three spellings fold (4 + 20 - 200 + 400 = 224;
  clang folds none). roundeven-plain-volatile.c: not a constant, the library's function called, which musl lacks.
- roundeven-plain-defined.c and roundeven-plain-defined-after.c: the unit defines `roundeven` (before the call, after it).
  gcc folds the call all the same (2 and 2: the declaration matches the builtin); clang calls the definition (12 and 12).
  The name is reserved (C23 7.1.3), the program's behaviour undefined, and either answer conforms: the user ruled roundeven
  as gcc (decision 98, 2026-12-21; doc/c/SPEC.md §7.9), and ci gives 2 for both since queue 891 (12 before). The note column
  marks the two rows `decision 98`.
- Queue 891's four, which still call the unit's definition (read from gcc's c-decl.cc and c-common.cc; the main host ran
  them with gcc 15.2 and clang 23, data/891a/answers-amd64.txt: gcc 12 on each): roundeven-plain-defined.c at `-std=gnu23
  -fno-builtin` (the row's std column holds the option after a space), roundeven-plain-defined-volatile.c (no constant),
  roundeven-plain-defined-static.c (a static definition discards the builtin) and roundeven-plain-defined-oldstyle.c (so does
  an old-style definition no prototype precedes). clang gives 12 on the first three and refuses the fourth at gnu23 ("unknown
  type name 'x'": C23 removed old-style definitions, which gcc still accepts in gnu23).
- obj-*.c, C's link's object rule (doc/c/SPEC.md §7.8): an undefined object referenced from what gcc -O0 keeps refuses the link
  (obj-array-unknown, an `extern int ug[]`; obj-initializer, a file-scope `&ug`; obj-static-fn, an uncalled static function's
  read, gcc -O0 emitting it, clang not: 0); a weak one does not (obj-weak, obj-block-weak: address 0), nor a tentative
  definition (obj-tentative), a definition after the use (obj-defined-later, obj-array-defined), a reference gcc drops
  (obj-dead, obj-addr-cond: `!&ug` folded false; obj-statements: `ug; (void) ug; &ug;`, neither built nor run), an uncalled
  static inline function's (obj-static-inline), or musl's objects (obj-libc: errno, environ, stdin, stdout, optind).
- e*.c, item 318 (the non-author review of 884, 885 and 891 (a), its F2; the main host ran them with gcc 15.2 and clang 23,
  data/c-line-review/answers-amd64.txt, 2026-12-21, the same command at gnu23): a folded condition without side effects that
  names an object its unit does not define is its constant of any arithmetic type (doc/c/SPEC.md §7.8). e1 (an `__int128`
  `ugw * 0`), e2 (`if ((ug, 0.0))`), e5 (`(ug, 0.0) ? 1 : 6`), e6 (`while ((ug, 0.0))`) and e9 (a `_BitInt(200)` `ugb * 0`)
  read address 0 on ci until then (status 139), gcc and clang taking the constant's branch; e4 (`(ug, 0)`) and e7 (a
  `long long` `ugl * 0`) are the int-like controls ci built as their constant since queue 885 (clang keeps e7's `ugl`).
- f*.c, w*.c and m*.c, data/885f2 (885's F2 round, written on the VM; the main host ran them with gcc 15.2 and clang 23,
  data/885f2/answers-amd64.txt, 2026-12-21, the same command at gnu23): more folded conditions naming an undefined object.
  The f's and w's are item 318's too: `while ((ug, 0.0f))`, `do { } while ((ug, 0.0))`, a long double (`(ug, 0.0L)`, and
  `(ug, 1.0L) ? 16 : 1`), a `_Float128` (`(ug, 0.0f128)`, whose suffix clang refuses), an `__int128` (`(ug, (__int128) 1)`)
  and an `unsigned _BitInt(100)` `ugu & 0` in `for`; ci read address 0 on each (139) before item 318. The m's are item 327's
  (decision 86, the user's "drop what gcc 15.2 drops at -O0, and only that"): a complex constant condition, an imaginary
  constant (`(ug, 0.0i)`, `(ug, 1.0i) ? 13 : 1`) or a constant converted to a complex type (`(_Complex double) 0`, `1`,
  `(_Complex int) 0`, `(_Complex float) 0`), which gcc folds (its parts' truth values: c_common_truthvalue_conversion) and
  ci kept, its link refusing `ug`, until item 327 (doc/c/SPEC.md §7.8).
- q06 and q08, data/885c (item 327's round, written on the VM; the main host ran them with gcc 15.2 and clang 23,
  data/885c/answers-amd64.txt, 2026-12-21 11:50 UTC, the same command at gnu23): item 332 (decision 86), a long double constant
  condition below double's range, `if (1e-400L)` (gcc 46, clang's link refuses `nowhere`) and `if ((ug, 1e-400L))` (48 with
  both). Its x87 value is not 0; ci's cfold read its double, 0, and refused q06's link and gave q08 1 until item 332.
- q01 to q04, data/885c too: item 333 (decision 86), the complex constants that fold since: `(_Complex double) __builtin_nan
  ("")` (41: a NaN part is not 0), `-1.0i` (42), `__builtin_complex (0.0, 0.0)` (43: false) and `2.0 * 1.0i` (44); gcc folds
  each, clang none (its link refuses `nowhere`), and ci's link refused `nowhere` until item 333. x2-imag-ldouble-tiny is the VM's
  own: `if (1e-400Li)`, an imaginary long double below double's range, which item 327 folded true while ci built the constant
  from its double, 0, so that its run reached the dead `nowhere` (status 139); since item 333 the builder builds an imaginary
  constant's part from its exact value (91). The main host ran it with gcc 15.2 and clang 23 (data/885p/answers-amd64.txt,
  2026-12-21 14:36 UTC, the same command at gnu23): gcc 91, clang's link refuses `nowhere`.
- c10-nan-lt, data/885p too: item 353 (decision 86), `if (__builtin_nan ("") < 1.0) return nowhere (); return 80;`. gcc 15.2
  folds a quiet NaN's ordered comparison false at -O0, and so does clang 23 (80 with both), where data/885p's README expected
  gcc's link to refuse `nowhere` (fold_relational_const declines it under trapping math). ci folded it only in a static
  initializer, and its link refused `nowhere`, until item 353. Since the 885q fix-up (n22 below) the fold is a condition's
  alone, not a constant's.
- c08-real-div-imag, data/885p too: item 353, `if (2.0 / 1.0i) return 78; return nowhere ();`. gcc 15.2 folds a division by a
  complex constant (2.0 converted to `2.0 + 0.0i` first, then const_binop's do_mpc_arg2 with mpc_div: -2i), so 78; clang
  23's link refuses `nowhere`. ci folded no division by a complex, and its link refused `nowhere`, until item 353.
- f1-overflow-fold, data/885p too: item 351 (decision 86), `if (1e308 * 10.0) return 1; return nowhere ();`. The product
  overflows, and gcc's const_binop folds no overflow under flag_trapping_math (nor a division by 0), so gcc -O0 computes it at
  run time and keeps `nowhere`, whose link both gcc's and clang's refuse. ci folded the infinity and gave 1 until item 351.
- n22-constant-p, n20-object-lt-nan and v11-complex-part-overflow, data/885q (the VM's probes for items 353 and 351, main's
  answers data/885q/answers-amd64.txt, 2026-12-21 15:42 UTC, the same command at gnu23), the 885q fix-up (decision 86):
  - n22, `return __builtin_constant_p (__builtin_nan ("") < 1.0) ? 122 : 123;`: gcc 15.2 gives 123, so to gcc an ordered
    comparison with a NaN is no constant, though c10's condition folds; clang 23 gives 122. ci gave 123 before item 353, 122
    at it, and 123 since the fix-up (the checker's value stays nil, cfold folds the condition).
  - n20, `double d = 1.0; ... if (d < __builtin_nan ("")) return nowhere ();`: neither gcc nor clang folds an object's ordered
    comparison with a NaN, and both links refuse `nowhere`, as ci's.
  - v11, `if ((1e308 + 1.0i) * 10.0) return 1; return nowhere ();`: the real part's product overflows; gcc folds the
    condition (1), clang's link refuses `nowhere`. ci gave 1 before item 351, refused the link at it, and gives 1 since the
    fix-up; since 885r (below) by the imaginary part alone, 10.0, the real part's product declined.
- v13 to v20, data/885r (the VM's probes, main's answers data/885r/answers-amd64.txt, 2026-12-21 16:02 UTC, the same command at
  gnu23), item 351's complex round and item 362 (decision 86): gcc 15.2 folds a complex condition part by part. c-typeck.cc's
  build_binary_op splits a real and a complex operand's operation into its parts, const_binop declines a part that overflows
  or divides by 0 (item 351), and c_common_truthvalue_conversion's `re != 0 || im != 0` is true only through a part that is a
  constant not 0, whatever the other; a 0 part beside a declined one folds nothing.
  - v13, `(1e308 + 0.0i) * 10.0`, v15, `(1e308 + 0.0i) + (1e308 + 0.0i)`, and v16, `(1.0 + 1.0i) / 0.0`: no part makes the
    condition true, and both links refuse `nowhere`; ci gave 13, 15 and 16 at the 885q fix-up, which folded a part's overflow.
  - v14, `__real__ ((1e308 + 1.0i) * 10.0) > 0.0`: the real part declined, not folded (clang 14).
  - v17, `__builtin_constant_p ((1e308 + 1.0i) * 10.0) ? 17 : 27`: 27, no complex constant when a part is declined (clang 17).
  - v18, `static int calls; static int side (void) { calls++; return 0; } ... if (side () + 1.0i) return 18 + calls;`: the
    imaginary part 1.0 makes the condition true, and the call is made (19); clang's link refuses `nowhere`, and so did ci's.
  - v19, `(1e308 + 0.0i) * (10.0 + 0.0i)`: MPC's product of two complex constants, which do_mpc_ckconv declines whole.
  - v20, `__builtin_constant_p (2.0 * 1.0i) ? 20 : 30`: a complex constant is a constant (20 with both); ci gave 30 (item 362).
- n24 to n27, data/885r too, item 363 (decision 86): an ordered comparison with a NaN constant folds only at the jump that
  tests it (item 353's c10 rule).
  - n25, `if (!(__builtin_nan ("") < 1.0)) return 125; return nowhere ();`: gcc's link refuses `nowhere`
    (invert_tree_comparison refuses the comparison under trapping math, and the jump tests a temporary); clang gives 125,
    and so did ci, whose cfold folded `!` of the comparison's `:cfv`.
  - n26, `if (__builtin_nan ("") < 1.0 && 1) return nowhere (); return 126;`: 126 with both (fold's `x && 1` is x).
  - n24, `__builtin_constant_p (__builtin_nanl ("") < 1.0L) ? 124 : 125`: 125, a long double's comparison no constant either
    (clang 124); n27, `int x = __builtin_nan ("") < 1.0; if (x) ...`: an object's value, not folded by either.
- n28 to n31, data/885s (the VM's probes, main's answers data/885s/answers-amd64.txt, 2026-12-21 16:31 UTC, the same command
  at gnu23), item 363's parity (decision 86): gcc folds the comparison through an even count of inversions (`!`, `== 0`)
  between the jump and the comparison, and not through an odd one.
  - n28, `if ((__builtin_nan ("") < 1.0) == 0) return 128; return nowhere ();`: `== 0` of a truth value is its `!`, one
    inversion, and gcc's link refuses `nowhere` (clang 128).
  - n29, `if ((__builtin_nan ("") < 1.0) != 0) return nowhere (); return 129;`: `!= 0` is no inversion, 129 with both; ci kept
    `nowhere` at b05e57fc0, reading `!= 0` as a fresh comparison.
  - n30, `if (!!(__builtin_nan ("") < 1.0)) return nowhere (); return 130;`: two inversions, 130 with both; ci kept `nowhere`
    at b05e57fc0 (never under `!`).
  - n31, `if (__builtin_expect (__builtin_nan ("") < 1.0, 0)) return nowhere (); return 131;`: through `__builtin_expect`'s
    first operand, 131 with both; ci gave 131 at ae7fabb55 and kept `nowhere` at b05e57fc0 (the 885s round's reading).
- n38, n44 and n50, data/885t (the VM's probes, main's answers data/885t/answers-amd64.txt, 2026-12-21 17:09 UTC, the same
  command at gnu23), item 363's parity (decision 86): `== 0` of an operand already inverted does not invert it back, and
  `== 1` is no inversion.
  - n38, `if (((__builtin_nan ("") < 1.0) == 0) == 0) return nowhere (); return 138;`: gcc's link refuses `nowhere`, while
    clang gives 138, and so did ci at 4fc26ea86, counting two inversions.
  - n50, `if (!(__builtin_nan ("") < 1.0) == 0) return nowhere (); return 150;`: the same over `!x` (clang 150, ci 150 at
    4fc26ea86).
  - n44, `if ((__builtin_nan ("") < 1.0) == 1) return nowhere (); return 144;`: 144 with both (fold's `x == 1` of a truth
    value is x); ci kept `nowhere` at 4fc26ea86, reading `== 1` as a fresh comparison.
- n47, n49, v34 and v37, data/885t too: what gcc's front end folds to a constant or to the comparison before the jump, which
  ci kept as no constant at 4fc26ea86 (`nowhere`).
  - n47, `if ((__builtin_nan ("") < 1.0 && 1) != 0) return nowhere (); return 147;`: fold's `x && 1` is x, and `x != 0` is x
    (147 with both).
  - n49, `int n; ... if ((n && 0) == 0) return 149; return nowhere ();`: c_fully_fold's `n && 0` is 0, the object's read
    dropped (clang's link refuses `nowhere`).
  - v34, `if (__imag__ 2.0) return nowhere (); return 34;`: a real floating constant's imaginary part is the constant 0.0
    (clang's link refuses `nowhere`).
  - v37, `double d = 2.0; ... if (__imag__ (d + 1.0i) > 0.0) return 37; return nowhere ();`: fold's IMAGPART_EXPR of the
    COMPLEX_EXPR (d + 0.0, 1.0) is 1.0, the real part's read dropped (clang's link refuses `nowhere`).
- n67, n69 and n71, data/885u (the VM's probes, main's answers data/885u/answers-amd64.txt, 2026-12-21 18:12 UTC, the same
  command at gnu23), the omit round (decision 86): `(x && 0) == 0` folds whatever x, as n49's object did. c_fully_fold's
  `x && 0` is fold's omit_one_operand, `(x, 0)` when x has a side effect, and fold_binary takes `(x, 0) == 0` as `(x, 0 == 0)`:
  the condition is 1 and x is still evaluated. ci kept `nowhere` on the three at fc5d2c58c.
  - n67, `volatile int n; ... if ((n && 0) == 0) return 167; return nowhere ();`: the volatile read kept (clang's link refuses
    `nowhere`).
  - n69, `if ((side () && 0) == 0) return 169; return nowhere ();`: the call kept (clang's link refuses `nowhere`). n69b, the
    VM's own (gcc's answer data/885v, 169): n69 with `side ()` counting its calls, `return 168 + calls;`, 169, the call made.
  - n71, `if ((__builtin_nan ("") < 1.0 && 0) == 0) return 171; return nowhere ();`: the comparison has no side effect and is
    dropped (171 with both).
- v43 to v45, v47 and v51, data/885u too, the omit round: c-common.cc's build_real_imag_expr gives `__real__` of an integer or
  real operand the operand, and `__imag__` omit_one_operand's 0 of its type. ci kept `nowhere` on v43 to v45 and v47 and gave
  61 on v51 at fc5d2c58c.
  - v43, `if (__imag__ 2) return nowhere (); return 43;` (43 with both); v44, `double d = 2.0; if (__imag__ d) ...`, d's
    read dropped (clang's link refuses `nowhere`); v45, `if (__real__ 0.0) ...` (clang's link refuses `nowhere`).
  - v47, `volatile double vd = 2.0; if (__imag__ (vd + 1.0i) > 0.0) return 47; return nowhere ();`: the volatile read kept,
    `(vd, 1.0)`, and the condition folds (clang's link refuses `nowhere`).
  - v51, `static const double cd = 2.0; ... return __builtin_constant_p (__imag__ cd) ? 51 : 61;`: `__imag__ cd` is the
    constant 0.0 (51 with both).
  - v49b, the VM's own (gcc's answer data/885v, 41): `static int calls; static double side (void) { calls++; return 2.0; }
    ... if (__imag__ (side () + 1.0i) > 0.0) return 40 + calls; return nowhere ();`, 41, the call made; ci's builder built the
    checker's constant part and dropped the call at fc5d2c58c (40).
- v63, data/885v (the VM's probes, main's answers data/885v/answers-amd64.txt, 2026-12-21 19:04 UTC, the same command at
  gnu23), item 377 (decision 86): `static int calls; static double side (void) { calls++; return 2.0; } ... double r =
  __builtin_roundeven (__imag__ (side () + 2.5i)); return 40 + calls + (int) r;` is 43. gcc gimplifies the argument, the
  COMPOUND_EXPR (side () + 0.0, 2.5), so the call is made, then folds the call of the constant 2.5 to 2.0 (gimplify_call_expr's
  fold_call_expr); clang calls roundeven, and its link refuses it. ci gave 42 at 59c93b0a5: roundeven-fold built the constant
  alone and dropped the call.
- v54, v56, v58 and v62, data/885v too, item 378's round (decision 86): build_real_imag_expr's `__imag__` of an integer or
  real operand is omit_one_operand's 0 whatever the operand, `(x, 0.0)` when x has a side effect, which the condition keeps.
  ci kept `nowhere` on v54, v56 and v62 and gave 58 on v58 at 63938cd43.
  - v54, `static double side (void) ... if (__imag__ side ()) return nowhere (); return 53 + calls;`: the call made, 54
    (clang's link refuses `nowhere`).
  - v56, `volatile double vd = 2.0; if (__imag__ vd) return nowhere (); return 56;`: the read kept (clang's link refuses
    `nowhere`).
  - v58, item 378, `volatile double vd = 2.0; return __builtin_constant_p (__imag__ (vd + 1.0i)) ? 58 : 68;`: `(vd, 1.0)` has a
    side effect, no constant to fold_builtin_constant_p (TREE_SIDE_EFFECTS), 68 (68 with both).
  - v62, `struct s { double a; }; ... struct s s = { 2.0 }; if (__imag__ s.a) return nowhere (); return 62;`: the member's read
    dropped (clang's link refuses `nowhere`).
- v64 to v71 are the VM's own, item 377's round, gcc's answers since data/885w (main's answers data/885w/answers-amd64.txt,
  2026-12-21 20:00 UTC, the same command at gnu23), ci's on each: the same shape, a builtin's call folded over an operand with
  a side effect, each `return 40 + calls + r;`, the call counted. ci built the checker's constant alone at 59c93b0a5 and gave
  one less on each.
  - v64, roundeven's plain name (decision 98's fold), 43.
  - v65, `__builtin_isnanf (__imag__ (side () + 2.5i))`, 41; v71 the same under `+ 1`, 42.
  - v66, `__builtin_expect (__imag__ (side () + 3i), 0)` of an int side (), 44 (its first operand: gcc's fold_builtin_expect
    of a constant first operand drops the second).
  - v67, `__builtin_assoc_barrier (__imag__ (side () + 2.5i))`, 43; v68, `__builtin_popcountg ((unsigned) __imag__ (side () +
    3i))`, 43.
  - v69, `__builtin_add_overflow_p (1, 2, __imag__ (side () + 2i))`, 41: fold_builtin_arith_overflow keeps the third operand
    (omit_one_operand).
  - v70, `__builtin_choose_expr (1, __imag__ (side () + 2.5i), 0.0)`, 43: the chosen operand.
- v72, v82 and v85, data/885w (the VM's probes), the unfold round (decision 86): what gcc leaves of item 377's folds. gcc's
  convert_arguments converts an argument to its parameter's type after c_fully_fold made it the COMPOUND_EXPR `(side (), 2.5)`,
  and convert_to_real_1 puts the conversion inside it unfolded, `(side (), (float) 2.5)`, which gimplifies to a temporary: the
  call is never folded (gimplify_call_expr's fold_call_expr sees no constant) and runs. A conversion with no change of mode, or
  none, keeps the fold (v63, v64, v81 and v83's `(float)` cast, folded by c_fully_fold). ci folded the three at d4e52db02.
  - v72, `if (__builtin_isnanf (__imag__ (side () + 2.5i))) return nowhere (); return 40 + calls;`: a double to isnanf's float,
    no constant, so `nowhere` is kept (ci 41 at d4e52db02; clang has no `__builtin_isnanf`). v65 and v71's values are the
    same at run time (41, 42).
  - v82, `long double r = __builtin_roundevenl (__imag__ (side () + 2.5i));`: a double to long double, roundevenl is called
    (ci 43 at d4e52db02; clang calls it too).
  - v85, `__builtin_roundeven (__builtin_isnanf (__imag__ (side () + 2.5i)) + 2.5)`: isnanf's call is no constant, nor is
    roundeven's argument, so roundeven is called (ci 43 at d4e52db02; clang has no `__builtin_isnanf`).
- v24 to v27, data/885s too, item 368 and item 351's complex round (decision 86): gcc judges a complex condition part by part
  whatever reads its parts, and clang's link refuses `nowhere` on v24 to v26.
  - v24, `double d = 2.0; ... if (d + 1.0i) return 24;`: the real part `d + 0.0` is read from an object, no constant, and the
    imaginary 1.0 decides; ci kept `nowhere` at b05e57fc0, its cfold judging the whole condition (const-free?).
  - v25, `(_Complex float) ((1e308 + 1.0i) * 10.0)`: a conversion keeps the parts one by one, the imaginary 10.0f decides.
  - v26, `__builtin_complex ((double) side (), 1.0)`: the imaginary 1.0 decides, and side () is called.
  - v27, `__imag__ ((1e308 + 1.0i) * 10.0) > 0.0`: `__imag__` reads the imaginary part, 10.0 (27 with both).
- p05 to p07, data/885q (the VM's probes for item 353, main's answers data/885q/answers-amd64.txt, 2026-12-21 15:42 UTC, the
  same command at gnu23), item 359's round A (decision 86): folds gcc makes and ci did not at 2d66cda64 (each `nowhere`).
  - p05 `1.0i == 1.0i` (135), p06 `1.0i != 2.0i` (136) and p07 `(_Complex double) 2.0 == 2.0` (137): fold-const.cc's
    fold_relational_const compares two COMPLEX_CSTs part by part, `==` true when both parts' are, `!=` when either is; a real
    operand is converted to the complex type first, its imaginary part 0. clang folds the three too.
  - p08 `if (1 ? 1.0i : 0.0i)` (138) and p09 `if (0 ? 1.0i : 0.0i)` (139): c_fully_fold's fold_ternary takes the operand the
    constant condition chooses, a COMPLEX_CST, and the condition is its parts' (`re != 0 || im != 0`). clang keeps `nowhere`.
  - p10 `if ((4 + 2i) / (1 + 1i))` (140), GNU's complex int: const_binop's wide algorithm (C's flag_complex_method 2), each step
    a truncating division in the part type, gives 3 - i. clang keeps `nowhere`.
  - n11 to n17, the isless family: `__builtin_isless`, `__builtin_isgreater`, `__builtin_islessequal`,
    `__builtin_isgreaterequal` and `__builtin_islessgreater` of `__builtin_nan ("")` and 1.0 fold false (111 to 115),
    `__builtin_isunordered` of them true (116), `__builtin_isless (1.0, 2.0)` true (117): builtins.cc's
    fold_builtin_unordered_cmp negates an unordered comparison (`!(x UNGE y)` for isless), which fold_relational_const folds
    with no trapping guard. clang folds the seven too.
  - p01 `if (__builtin_nan ("1"))` (131), p02 `__builtin_nan ("1") == __builtin_nan ("1")` (132) and p03 `if (__builtin_nan
    ("0x8"))` (133): fold-const-call.cc's fold_const_builtin_nan folds any tag real.cc's real_nan reads (not "x": p04's call
    of nan stays). clang keeps `nowhere` on p01 and p03.
  - n08 `__builtin_nans ("") < 1.0` (108), n09 `1.0 < __builtin_nans ("")` (109) and n10 `__builtin_nans ("") == 1.0` (110): a
    signaling NaN compares as any NaN with HONOR_SNANS off (no -fsignaling-nans): `==` folds 0 in the trees, an ordered
    comparison at the condition's jump (c10). clang folds the three too.
  - n21 `double d = 1.0; ... if (d == __builtin_nan (""))` (121): match.pd's comparison with a NaN constant folds `x == NaN` to
    0 and `x != NaN` to 1 under trapping math, x dropped (its ordered comparisons stay: n20). clang keeps `nowhere`.
- f1d, f5i, f5n, f6b, f6f, f6g, f6k and x3, data/885z (the VM's probes for item 359's round A, main's answers
  data/885z/answers-amd64.txt, 2026-12-21 21:47 UTC, the same command at gnu23), its family 7 (decision 86): where gcc
  answered against the round's first six families (ci kept `nowhere` on f1d to f6f, gave 70 on f6g, `link ud` on f6k and 0 on x3).
  - f1d `double d = 1.0; ... if (d + 1.0i == 2.0i)` (5): fold_binary compares two COMPLEX_EXPRs part by part, and a part
    that decides (`1.0 == 2.0` false) decides the whole, d dropped. clang keeps `nowhere`.
  - f5i `if (__builtin_nans (""))` (10): a signaling NaN of a tag real_nan reads is a constant, not 0. clang keeps `nowhere`.
  - f5n `-__builtin_nans ("") == 1.0` (15): a negated signaling NaN compares as one (n10). clang folds it too.
  - f6b `volatile double vd = 1.0; ... if (vd == __builtin_nan (""))` (2): the comparison folds, the volatile read kept
    (omit_one_operand). f6f `d + 1.0 == __builtin_nan ("")` (6): any operand of a real type, not an object alone. clang keeps
    `nowhere` on both.
  - f6g `__builtin_constant_p (d == __builtin_nan (""))` (7): with no side effect, the comparison is fold's constant 0. clang
    gives 70.
  - f6k `extern double ud; ... if (ud == __builtin_nan (""))` (11): folded, ud never referenced. clang's link refuses `ud`.
  - x3 `double d = __builtin_nan ("1");` (1): its bits' low byte, real_nan's payload kept. clang gives 1 too.
- v73, v74, v89 to v93 and v97, data/885w (the VM's probes, main's answers data/885w/answers-amd64.txt, 2026-12-21 20:00 UTC),
  item 383 (decision 86): folds gcc makes that ci did not at aeca3484d (each `nowhere`, v74 a roundeven call). clang keeps each
  link.
  - v73 `if (__builtin_roundeven (__imag__ (side () + 2.5i)) != 2.0)` (41): the argument gimplified first, `(side (), 2.5)`,
    the call of 2.5 folds (gimplify_call_expr's fold_call_expr) and so does the jump's comparison; side () is called. The
    checker gives the call its value, marked `:eff` (roundeven-call).
  - v74 `__builtin_roundeven ((side (), 2.5))` (43): the comma gimplified first, its last operand's 2.5 folds (roundeven-const).
  - v89 `__imag__ *p`, v90 the same through a pointer to volatile, v91 `__imag__ a[i]`, v92 `__imag__ p->a`, v93 `__imag__ (d
    = 2.0)` and v97 `__imag__ (side (), 2.0)`, each a condition (6 to 15): `__imag__` of a real operand is omit_one_operand's
    0 whatever its shape, its effect kept (v90's read, v93's assignment, v97's call).
- b8 to b15, data/885b (the VM's probes for item 383, main's answers data/885b, 2026-12-21 22:33 UTC, the same command at
  gnu23), byte for byte: `if (__builtin_roundeven (2.5) != 2.0)` folds (b8, 1; clang `link roundeven`) and
  `__builtin_constant_p (__builtin_roundeven (2.5))` is 1 (b9, 8; clang 18), the call of a constant folded in the front end;
  `if (__builtin_roundeven ((side (), 2.5)) != 2.0)` folds once the comma is gimplified, side () called (b10, 41; clang `link
  roundeven`; ci kept `nowhere` at item 383's commit e1b4e83ac); `__builtin_roundevenl ((side (), 2.5))` calls roundevenl (b11);
  `__builtin_constant_p` of `__builtin_roundeven (__imag__ (side () + 2.5i))` is 0 (b12, 17), of `__imag__ *p` 1 (b13, 2), of
  `__imag__ (d = 2.0)` 0 (b14, 13); and `if (__imag__ a[i])` of a volatile index folds, the read kept (b15, 4; clang keeps
  `nowhere`).
- v94, data/885w (main's answer 2026-12-21 20:00 UTC), items 381 and 386 (decision 86): `__builtin_constant_p ((double)
  __imag__ (vd + 1.0i))` is 0 (22; clang 22 too): fold_unary moves the conversion into the COMPOUND_EXPR `(vd + 0.0, 1.0)`,
  which keeps its side effect, and fold_binary does the same for a binary operator or a comparison (fold-const.cc); ci gave 12
  at aeca3484d. b16, b17 and b20, data/885b (main's answers 2026-12-21 22:56 UTC; clang has no `__builtin_isnanf`), item 386,
  by that mechanism: `if (__builtin_isnanf (__imag__ (side () + 2.5i) * 2.0))` keeps `nowhere` (b16; ci 41 at aeca3484d), its
  conversion to float a temporary; `__builtin_roundevenl (__imag__ (side () + 2.5i) + 0.5)` calls roundevenl (b17; ci 44);
  `__builtin_constant_p (__imag__ (side () + 2.5i) * 2.0)` is 0 (b20, 30; ci 20).
- b18 and b19, data/885b (main's answers 2026-12-21 22:56 UTC), item 385 (decision 86): with no change of mode, isnan of an
  operand that hides a side effect is builtins.cc's fold_builtin_classify `x unord x` over a SAVE_EXPR, the effect kept and
  nothing folded: `if (__builtin_isnanf (__imag__ (sidef () + 2.5if)))` keeps `nowhere` (b18; ci 41 at aeca3484d; clang has
  no `__builtin_isnanf`), and so does `__builtin_isnan` of the double one (b19, ci's answer at aeca3484d already, a guard).
- b25 and b26, data/885b (main's answers 2026-12-21 23:29 UTC; clang's owed), item 383's fix-up (decision 86): an operand a
  decided `||`, `&&` or `?:` never evaluates is dead, and the comma's gimplified value (b10's `:gv`) under it is none of the
  builder's effects (`live-operands`): `!(1 || (undefined_fn (), 0))` is 0 and `0 && (undefined_fn (), 1) ? 1 : 25` 25, both
  linked with nothing undefined. b29 and b30, the VM's probes (.tmp/for-main/885b; gcc 15.2's and clang 23's answers
  data/885b, main 2026-12-22 00:07 UTC): `static int x = 1 ||
  (undefined_fn (), 0);` and a file-scope `int y = 0 && (undefined_fn (), 1);` fold and link (41, 25), where 2730d3eee refused
  the link (undefined_fn); gcc.dg-torture's stkalign.c's fragment is the base's again. b31, the VM's probe, item 382's fix-up:
  `case s.a:` and `case s.in.y:` of a C23 constexpr struct take the members' values (30, gcc's and clang's too, data/885b;
  the builder threw at aeca3484d).
- frexpf-867.c, data/867's frexpf.c byte for byte (gcc 15.2's and clang 23's answers data/885b, main 2026-12-22 00:07 UTC),
  item 282: `__builtin_frexpf` and `__builtin_frexpl` are musl's frexpf and frexpl, "0.75 2 0.625 4"; ci's builder has them
  since queue 854's fix round (5f132e4ca's builtin-aliases), which 867's line lacked ("undefined function __builtin_frexpf"),
  so the row is a guard. frexp-family.c, the VM's probe (c282; gcc's and clang's answers data/c282, 00:36 UTC): the frexp, ldexp and modf builtins of
  double, float and long double, on constants (gcc folds them) and on volatile operands (the library's calls): a subnormal's
  exponent, a signed zero, an overflow to infinity, modf of an infinity.
- alias-867.c, data/867's alias.c byte for byte (gcc 15.2's and clang 23's answers data/885b, main 2026-12-22 00:07 UTC),
  item 281: a function `alias ("twice")` is twice, one function, one id and one address at C's link (`fn-target`, both
  links), so `&dbl == &twice` is 1 (ci 0 at 4932d3980, the alias a function of its own, `fnalias`). The VM's probes (c282;
  gcc's and clang's answers data/c282, 00:36 UTC): a weak alias (0 at 4932d3980), one declared before its target (0), a static target and a static alias
  (0, 0), an alias of an alias (cirun faulted at 4932d3980, "undefined function dbl2": fnalias's order), the alias's address
  in a static initializer and a table (0 0; the link's ids are taken after the functions are chosen), `main` an alias of the
  program's entry and an object's alias (`alias IDX TARGET 0`), both guards, and an alias of a function the unit declares and
  does not define, which gcc's and clang's front ends refuse ("'dbl' aliased to undefined symbol 'nowhere'") and ci's checker
  since item 281's follow-up, with gcc's message (C's link refused nowhere by name at 0d15df68f, both names at 4932d3980).
  The follow-up's probes (gcc's and clang's answers data/c282's chk2, 01:08 UTC; their comments predate the answers):
  alias-undeclared-target.c, a target the unit never declares, and alias-external-target.c, a target the unit declares and
  calls, both "'dbl' aliased to undefined symbol 'nowhere'" (gcc) at the alias's line, the checker's refusal (item 407 for
  the second; the link refused nowhere by name at da2411101).

`answers.tsv`: each program, its `-std` (and its other options), gcc's answer, clang's, ci's, and a note: `status N` (the exit
status), `"OUT" status N` (the standard output too, a string as the reader reads it, its last newline dropped: the main
host's answers' form), `link NAMES` (the link refuses the names; gcc's and clang's columns hold the first undefined reference their link
printed, the command's grep -m1), `error` (the compiler's error; ci's checker refuses r14 as gcc does). clang's is recorded,
never followed: it differs from gcc's on twelve of 884's nineteen, on five of queue 885's twenty, on one of queue 891's
four, on one of item 318's seven, on one of data/885f2's thirteen (w3, `error`), on five of data/885c's six (q06, q01 to q04),
on two of data/885p's four (x2, c08), on two of data/885q's three (n22, v11) and six of item 359's round A's twenty (p08,
p09, p10, p01, p03, n21) and six of its family 7's eight (f1d, f5i, f6b, f6f, f6g, f6k), on five of data/885r's twelve (v14, v17,
v18, n24, n25), on four of data/885s's eight (n28, v24, v25, v26), on five of data/885t's seven (n38, n50, n49, v34, v37),
on five of data/885u's eight (n67, n69, v44, v45, v47), on six of data/885v's seven rows (n69b, v49b, v54, v56, v62, v63)
on seven of data/885w's eleven (v64, v65, v67, v69, v71, v72, v85), on all eight of item 383's (v73, v74, v89 to v93,
v97), and on four of data/885b's eight (b8, b9, b10, b15) (doc/c/SPEC.md §7.8).

`c.judge-test/link-884-run` (bin/ci judge-test) reads each, links it with musl under its id (arbace.c.runtime/check-unresolved),
runs it on cirun, and requires ci's column, and gcc's on every row gcc answered.
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/), but the r's, queue 884's (data/884/run), Arbace's own as well.
