# JavaScript's row, on its branch line

Status: built on the branch `js-row-1211` (queue 663), at JS5.6b (`71c65478f`), with JS5.7 and JSS43-JSS46 merged from `js5-options-1211` (`9b6b61c03`), scored apart with `bin/crops-score --ref`. Under
JSS2 (a) (the user, 2026-12-10; doc/js/JS-SURVEY.md §14) the row enters main's `test/reap/cells.edn` and `test/crops/crops.edn` at
JS12, in one commit, at or near 100; until then it lives on the branch line and is rebased as JS5's line moves, so that the score can
be watched as it moves. The plan is doc/js/JS-SURVEY.md §13.3 (the row) and §12 (independence); the precedent is MLIR's row
(doc/mlir/ROW.md) and its adapter.

## 1. The cells

`test/reap/cells.edn`'s `:js` ("JavaScript") is the last of `:languages`, after `:mlir` (§13.3 says after `:wasm`; it was written
before MLIR's row existed, and the newest row goes last). Every judge is the input's own: test262's negative metadata and harness
asserts, QuickJS's own asserts, a case's `:full` print byte for byte with its forms read back, TypeScript's error baselines by the
verdict. No engine and no tool runs at check time.

| cell | sources (reader) | record |
|---|---|---|
| read | `bin/repr-js check`: test262 in the goals its flags name with its harness, QuickJS's files, Arbace's own cases (`:asm-counts`, `:include #"^(test262\|quickjs\|arbace-own)"`); `bin/repr-js check typescript`: TypeScript's cases by unit (`:asm-counts`, `:include #"^typescript"`) | `test/js/read-reap.edn`, derived (§2) |
| eval | `bin/jsi check` (`:asm-rows :class-of :reason`); jsi selfcheck `:role :beside` (same reader) | `test/js/check-eval.edn`, `check-selfcheck.edn` |
| AOT | `bin/jsi check --aot` (`:asm-rows :class-of :reason`; JS9.3, its `:until "JS9"` removed when its record was written) | `test/js/check-aot.edn`, classes `test/js/divergences-aot.edn` |
| print | `bin/repr-js check`'s print side, every case read (`:include #"^roundtrip/"`); the strip, TypeScript printed as JavaScript (`:include #"^strip/"`) | `test/js/print-reap.edn`, derived (§2) |

- The eval cell's classes are `test/js/divergences-eval.edn`, the check's own. Its `:pending` classes (`:js5`, `:js6`: a later
  milestone's construct or built-in, a file planned and not run or a run that reaches one) are work the plan schedules, so the
  cell's `:kind-map` makes them `:deferred`. Its `:na` class `:caller-extension` cites the user's ruling of 2026-12-11. Its
  `:decided` said "proposed at JS4.5a", which D625-2 (a)'s check reads as pending wording; it now says "raised at JS4.5a".
- The lower check (`test/js/check-lower.edn`) is not in the row. Its record is a census (`:units`, `:results`, `:digest`, `:dirs`,
  `:non-pass`) that no reader takes. It is all passes (57,601 of 57,601).
- The demos (`test/js/web`) are not in the read cell. Their check, `bin/repr-js check page`, records the page build's digests
  (`expected.sha256`), not a read verdict per module.
- Out-of-scope cases (a feature `test/js/features.edn` excludes: 2,597 of test262's, 2,296 of TypeScript's) are not recorded as
  cases. The records class them `out-of-scope`, and the row leaves them out (§14).

## 2. The adapter: `bin/repr-js reap-rows [--check]`

The read records (`test/js/read-results.edn`, `ts-results.edn`, written by `bin/repr-js check --record`) are counts by corpus and
verdict, which no reader of `test/reap/main.ae` takes. `main.ae` stays unchanged (main's ruling, 2026-12-11). As MLIR's
`bin/repr-mlir reap-rows` does, an adapter on JavaScript's side (`bin/lib/repr-js/reap-rows.bash`, `test/js/reap_rows.ae`, the
namespace `js.reap-rows`; Makefile `js-reap-rows`) derives two committed files from the records and their known files alone, with no
run. Both are in the shape of `:asm-counts`, rows `[ID {:stated N :met N :by {CLASS N}}]`, where `:stated` must equal `:met` plus the
classes' sum:

- `test/js/read-reap.edn` has a row `CORPUS` for each corpus's passes (every verdict `pass/...`). It also has a row `ID` for each known
  entry of that corpus, from `test/js/read-known.edn` and `ts-known.edn`'s `:known`. These are its non-passes, `fail/...` and
  `rejected-all/...`.
- `test/js/print-reap.edn` has a row `roundtrip/CORPUS` for each corpus's cases that read (every verdict `.../read`). Each of these
  was printed `:full` byte for byte and `:lines` read back to the same forms, or the check would fail. It has a row
  `strip/typescript` for the strip's passes: `pass`, plus `invalid-js` (JSS41 (a)) and `invalid-ts` (JSS42). It also has a row `strip/ID` for each of the
  strip's known units (`ts-known.edn`'s `:strip-known`) and each refused unit (`test/js/ts-strip-errors.edn`).

A class takes the entries of its `:known` file under its `:key` whose reason one of its `:match` finds and whose id every
`:id-match` finds, the first class that does. An entry that no class takes is `:unclassified`, and `bin/reap` fails on it. The
adapter holds the counts together:

- each corpus's non-passes equal its known entries;
- the record's `:known` equals their sum;
- the strip's `known` and `strip-error` counts equal the two lists' sizes;
- no other strip verdict appears.

`--check` requires all of this, plus the two files equal to their regeneration. It also requires the three controls of
`test/js/controls-reap-rows.edn` to be caught, each a change that `--check` must catch:

- `:class-removed`: a class removed (the class of `ts-known.edn`'s first entry: `read-known.edn` is empty since JSS40 (a));
- `:record-changed`: one of test262's passes recorded as `fail/read`;
- `:list-shrunk`: a strip-error unit dropped from the list.

The record holds only the strip's counts. `test/js/ts-strip-errors.edn` names the units: `bin/repr-js check typescript --record`
writes it from the passing run that writes the record (queue 663). `:strip-errors` holds the 127 units both strippers refuse and tsc
accepts, each with its StripError message. `:invalid-ts` holds the 39 refusals of a construct tsc rejects, each with its message and
the paired code. The lists are vectors because one case has two units named `file3.ts`. `--check` catches a list whose size differs
from the record's.

## 3. The classes and the rulings they cite

Queue 663 put the user's rulings of 2026-12-11 into `bin/repr-js check`, its TypeScript reader and its strip (doc/js/SPEC.md §12.5,
"As built: the read level's rulings"). The classes left:

| ruling | cases | class (file) | kind | before -> after |
|---|---|---|---|---|
| JSS39 (a): `CanBlockIsFalse` files not recorded | eval: none recorded already; read: the files read in both goals, host-independent | none | - | 0 -> 0 |
| JSS40 (a): test262's fixtures are input to their tests | 30 fixtures | none: the check's rule (the record's `:classed` "fixture") | - | 30 n/a -> no cases |
| JSS41 (a): TypeScript's read judged by the verdict | accept-grammar 49 | `:accept-grammar` (read) | `:na` | 49 n/a -> 49 n/a |
| | reject-othercode 105, reject-es 33 | passes (the verdict rule) | - | 138 deferred -> 138 passes |
| | reject-stricter 12 | 9 fixed (JS2's ports, the pretty baselines read); 3 `:reject-stricter` (read) | `:deferred` | 12 deferred -> 3 deferred |
| | accept-regex 16 | 1 fixed (TS1538); 15 `:accept-regex` (read), the case's `@target` | `:deferred` | 16 deferred -> 15 deferred |
| | manual 6 | `:manual` (read) | `:deferred` | 6 deferred -> 6 deferred |
| | the strip's invalid-js | passes (print) | - | 449 -> 455 passes (6 new, from the reader's fixes) |
| JSS42: the strip's 176 strip-errors | 127 decorator units | `:strip-decorator` (print) | `:na` | 127 n/a -> 127 n/a |
| | 39 constructs tsc rejects | passes, `invalid-ts` (the check's `:strip` pairs) | - | 39 deferred -> 39 passes |
| | 6 destructuring exports in a namespace | passes (the strip's transform) | - | 6 deferred -> 6 passes |
| | 4 whose tsc emit is invalid JavaScript | `:strip-tsc-emit` (print) | `:deferred` | 4 deferred -> 4 deferred |
| `:strip-known` (no ruling) | 5 in `import defer` | none: the check classes them out of scope (the record's `:classed` "import-defer") | - | 5 deferred -> no cases |
| | the other 7 | `:strip-known` (print) | `:deferred` | 7 deferred -> 7 deferred |

Every `:na` class's `:decided` cites the user with the date, as `crops.edn`'s `:na-rules :js` (D625-2 (a)) requires. The empty
classes are gone (`:fixture`, `:reject-othercode`, `:reject-es`, `:strip-transform`; since JSS43-JSS46 `:reject-stricter` and `:strip-known`).

Then the user's rulings of 2026-12-11 on the questions this file asked, JSS43-JSS46 (queue 663; doc/js/SPEC.md §12.5, "As built:
JSS43-JSS46"), merged from `js5-options-1211`:

| ruling | cases | class (file) | kind | before -> after |
|---|---|---|---|---|
| JSS43 (a): the 39 `invalid-ts` refusals verdict agreements | 39 | passes, as since JSS42 | - | 39 passes -> 39 passes |
| JSS44 (a): the 4 refusals whose tsc emit is invalid JavaScript | 4 | `:strip-tsc-emit` (print) | `:na` | 4 deferred -> 4 n/a |
| JSS45 (c): the 4 early errors tsc does not report | 4 | `:strip-early-error` (print, new) | `:na` | 4 deferred -> 4 n/a |
| | the 3 module-option units (the strip's goal as tsc emits the unit) | 1 passes (`usingDeclarationsTopLevelOfModule.2`); 2 `:strip-module-emit` (print, new): read in tsc's own goal, tsc's emit itself invalid JavaScript | `:deferred` | 3 deferred -> 2 deferred |
| JSS46 (a): the cases read at their options, `@target` and `@strict` | the 2 JSDoc types | `:jsdoc-type` (read, new) | `:na` | 2 deferred -> 2 n/a |
| | `function*f(yield)` | passes (read as strict) | - | 1 deferred -> 1 pass |
| | accept-regex 15 | 1 passes (TS1503 at es2015); 14 `:accept-regex` (read): TS1501 on `u` at es5, which typescript-go's scanner does not check | `:deferred` | 15 deferred -> 14 deferred |
| | manual 6 | `:manual` (read): 4 TS2880 typescript-go's parser raises whatever the options, 2 outside the program | `:deferred` | 6 deferred -> 6 deferred |
| JSS47 (a): accept-regex's 14 n/a, the port follows typescript-go | 14 | `:accept-regex` (read) | `:na` | 14 deferred -> 14 n/a |
| JSS48 (a): manual's 6 n/a | 6 | `:manual` (read) | `:na` | 6 deferred -> 6 n/a |
| JSS49 (a): the 2 module-emit units n/a, as JSS44 (a) | 2 | `:strip-module-emit` (print) | `:na` | 2 deferred -> 2 n/a |

`:reject-stricter` and `:strip-known` held nothing after it and are gone. The record's other change, `FunctionDeclaration5_es6`'s
stripped print, is a pass by the invalid-js rule (TS1212), the strip's invalid-js 455 -> 456.

## 4. The crop, its independence, and what the scores wait for

`test/crops/crops.edn` has the crop as `{:id :js :name "JavaScript" :steps #"^(js|jsi)-" :branches #"^mac/js-"}`. Its control
rules are the eval family's (`test/js/controls-eval.txt`) and, since queue 663, the read and print families': `bin/repr-js check`
runs or judges each line of `test/js/controls-read.txt` and `controls-print.txt` whose subject is one of its cases, and fails on a
`_control/` line it does not catch. `test/crops/independence.edn` has five stages:

- read 1, eval 1, print 1 and judge 1: jsi built by TamaGo's go, `arbace.repr.js.check` and `arbace.js.check` on stage 0, and
  TypeScript's verdicts from the pinned corpus's own baselines (data, no tsc);
- AOT 0, because the stage does not exist until JS9.

No stage has a gate step. The user's ruling for queue 663 adds none before JS12. As a result, the four stages claimed at 1 are
printed UNVERIFIED (their score stands), and the gate-step maturity item is 0.

`bin/crops-score --ref js-row-1211`, before queue 663's rulings (`4c4e3d4c2`) and after:

| | before | after | below 100 because |
|---|---|---|---|
| completeness | 73.0 | 73.0 | the mean of four cells, below |
| read | 99.8 (113,312 / 0 / 172; 79 n/a) | 99.98 (113,460 / 0 / 24; 49 n/a) | 15 accept-regex and 6 manual (an option or a program the judge does not model), 3 reject-stricter (two JSDoc types, one strict-mode difference) |
| eval | 92.2 (73,817 / 0 / 6,247; 23 n/a) | 92.2 (unchanged) | 2,237 `:js5` (JS5's remaining slices), 4,010 `:js6` (JS6: RegExp's matcher, Date) |
| AOT | 0 (no check yet) | 0 (no check yet) | JS9 (js2g, `test/js/check-aot.edn`) |
| print | 99.9 (116,715 / 0 / 61; 127 n/a) | 99.99 (116,772 / 0 / 11; 127 n/a) | 7 strip-known (the strip's or a ruling), 4 strip-tsc-emit (a ruling) |
| maturity | 65.8 | 79.2 | the four cells recorded 75 (AOT, JS9); gate steps 0 (JS12); controls 20 -> 100 (5 of 5 families); every non-pass classed 100, a REAP row 100, records without a host path 100 |
| independence | 80.0 | 80.0 | AOT 0 (JS9); read, eval, print and judge 1, UNVERIFIED until a gate step runs them (JS12) |

Then after JSS43-JSS46 with JS5.7 merged (`bin/crops-score --ref js-row-1211`, before the merge at `93a2ce199`, after at this
commit):

| | before | after | below 100 because |
|---|---|---|---|
| completeness | 73.0 | 73.6 | the mean of four cells, below |
| read | 99.98 (113,460 / 0 / 24; 49 n/a) | 99.98 (113,462 / 0 / 20; 51 n/a) | 14 accept-regex (TS1501 on `u` at es5, which typescript-go does not check) and 6 manual (TS2880 whatever the options; 2 units outside the program): a ruling each |
| eval | 92.2 (73,817 / 0 / 6,247; 23 n/a) | 94.5 (75,649 / 0 / 4,416; 23 n/a) | JS5.7 (modules), merged with Part A's base: 404 `:js5`, 4,012 `:js6` |
| AOT | 0 (no check yet) | 0 (no check yet) | JS9 |
| print | 99.99 (116,772 / 0 / 11; 127 n/a) | 99.998 (116,773 / 0 / 2; 135 n/a) | 2 strip-module-emit (tsc's own emit invalid JavaScript in its goal: a ruling) |
| maturity | 79.2 | 79.2 | unchanged |
| independence | 80.0 | 80.0 | unchanged |

Then after JSS47-JSS49 (only the three classes' kinds changed): read 100 (113,462 / 0 / 0; 71 n/a) and print 100 (116,773 / 0 / 0;
137 n/a); completeness 73.6 (read 100, eval 94.5, AOT 0, print 100), maturity 79.2, independence 80.0. What is left: eval's 404
`:js5` (JS5.8) and 4,012 `:js6` (JS6), the AOT cell (JS9), and maturity's recorded cells (AOT) and gate steps (JS12).

Then after JS5.8 (iterator helpers, explicit resource management, QuickJS's `test_builtin` a row per function): eval 95.07 (77,817 /
2 / 4,037; 23 n/a), `:js5` empty, `:js6` 4,037, and two `:design` rows awaiting the user's rulings, JSS50 (`test_json` reads
QuickJS's `e.stack`, `:quickjs-error-stack`) and JSS51 (`test_weak_ref` asserts QuickJS's reference counting, which ECMA-262's
KeepDuringJob forbids, `:quickjs-refcount`), both recommended (a), n/a; completeness 73.77, maturity 79.2, independence 80.0.

Then after JSS50 (a) and JSS51 (a) (the user, 2026-12-11: both classes `:na`): eval 95.07 (77,817 / 0 / 4,037; 25 n/a), every eval
row not passing in `:js6`; completeness 73.77, maturity 79.2, independence 80.0.

Then after JS5.9 (JS5's exit: `test/harness` in the plan, `:js5` removed, `test/js/census.bash` proving every in-scope file of
test262 a row): eval 95.06 (78,033 / 0 / 4,055; 25 n/a), `test/harness`'s 234 rows 216 passing and 18 `:js6`; completeness 73.77,
maturity 79.2, independence 80.0. Open: JSS52 (the `using` test upstream left without its `.js` extension, recommended (a), out).

Then after JSS52 (a) and JSS53 (a) (the user, 2026-12-11: the extensionless `using` file out, as test262's runners leave it;
`test_line_column_numbers` n/a in `:quickjs-line-column`): eval 95.06 (78,033 / 0 / 4,054; 26 n/a); completeness 73.77, maturity
79.2, independence 80.0.

Then after JS6.1 and JS6.2 (RegExp's matcher, rt's own, and the plan's RegExp feature skips retired but the property escapes): eval
97.83 (80,307 / 0 / 1,780; 26 n/a), the `:js6` left 1,362 property-escape skips, 399 Date, 17 `\p` aborts and 2 typeof Date;
completeness 74.46, maturity 79.2, independence 80.0.

Then after JS6.3a and JS6.4 (Unicode property escapes from the six UCD 17.0.0 files jdk26u carries, and Date, its checks in UTC set
by jsi itself): eval 99.44 (82,872 / 0 / 467; 26 n/a), the `:js6` left 444 rows of JS6.3b's properties (the four UCD 17.0.0 files
fetched by pin on the user's OK of 2026-12-11, `test/js/ucd.edn`), 22 runs that reach Intl and QuickJS's `test_regexp` (JSS57);
completeness 74.9, maturity 79.2, independence 80.0.

Then after JS6.3b and JS6.5, JS6's exit (Script_Extensions, Changes_When_NFKC_Casefolded and the properties of strings from the
four pinned UCD 17.0.0 files; Intl absent, ECMA-402 parked by JSS8 (a); `:js6` removed): eval 100 (83,337 / 0 / 0; 27 n/a:
`:caller-extension` 23 and QuickJS's four, `test_regexp` among them by JSS57 (a)); the read, eval and print cells at 100, the AOT
cell (JS9) the row's remaining points; completeness 75.0, maturity 79.2, independence 80.0.

Then after JS6T.1-JS6T.4 (Temporal without ECMA-402: the ISO 8601 calendar, UTC and offset time zones, epoch nanoseconds as rt's
own 128-bit integer; its 9,250 test262 rows in the plan from JS6T.1, `:js6t` pending until each slice ran them): eval 100 (92,587
/ 0 / 0; the same 27 n/a), no `:js6t` row left (the class stays until JS6T.5, the exit, which waits for JSS63 and JSS64); the read
and print cells unchanged (they held Temporal's files since JS1); completeness 75.0, maturity 79.2, independence 80.0.

Then after JS9.1-JS9.3 (rt's staged definitions generated, js2g, and `bin/jsi check --aot`: the eval level's runs as js2g's Go
built by TamaGo's go in 680 shards, each judged by eval's verdict and then the AOT rule): AOT 100 (92,587 / 0 / 0; the same 27
n/a, in eval's classes written whole in `test/js/divergences-aot.edn`; no row differs from eval's, and no function of a unit known
at build ran on the machine). Its `:until "JS9"` is removed now that its record is written (bin/reap counts an `:until` whose file
exists as stale), and independence's AOT stage is 1 as doc/js/SPEC.md §14.4 words it, ahead of JS9.6, which adds the essential
subset `test/js/essential-aot.txt`; completeness 100, maturity 80.6, independence 100.

## 5. Questions

JSS43-JSS46 answered this file's questions of queue 663, JSS47-JSS49 the three they left, JSS50-JSS51 JS5.8's two and JSS52-JSS53
JS5.9's two (the user, 2026-12-11): `:accept-regex` (14) n/a (JSS47 (a), the port follows typescript-go), `:manual` (6) n/a (JSS48
(a)), `:strip-module-emit` (2) n/a (JSS49 (a)), `:quickjs-error-stack`, `:quickjs-refcount` and `:quickjs-line-column` (1 each) n/a
(JSS50 (a), JSS51 (a), JSS53 (a)); the `using` file without its `.js` extension out of the census (JSS52 (a)). The read, eval and
print cells are at 100, and the AOT cell since JS9.3; `:js5` was removed at JS5.9, `:js6` at JS6.5;
`:js6t` holds no row since JS6T.4 and goes at JS6T.5.

Ruled since JS6's plan (the user, 2026-12-11, doc/js/SPEC.md §13.5): JSS54 (b), the host's zone for `jsi run` and UTC set by jsi
for every check; JSS55 (b), Date.parse's month-name form; JSS56 (a), `test/staging` out until JS6T's exit; JSS24's UCD part, the
four UCD 17.0.0 files fetched by pin; JSS57 (a), ECMA-262's text for a match's index when lastIndex names a surrogate pair's
trail, QuickJS's `test_regexp` n/a (`:quickjs-lastindex-trail`, as JSS51 (a)). None is open.

Left:

- CLAUDE.md: `test/docs/claude-md-test.bash` counts the rows and crops from `cells.edn` and `crops.edn`, and requires CLAUDE.md to
  say "seventeen rows, 68 cells since" and "each of the seventeen crops'". This branch does not edit CLAUDE.md, so the test fails on
  those two lines alone, until JS12, when the row enters main in one commit and main changes CLAUDE.md's counts with it (main's ruling
  on Q1 (a), 2026-12-11).
