# Journal

An append-only log of important decisions and actions, oldest first. Never edit past entries; add
a new entry to correct or supersede one. The goal is that the progress could be recreated from this
log.

This journal starts over at the tag `arbace-reaps-18-crops-v1` (2026-12-22; the user, 2026-12-20: "after the tag the journal should
be reset"). Its journal from the cut (2026-12-14) to the tag is doc/JOURNAL.md at that tag
(https://github.com/arbace/arbace/blob/arbace-reaps-18-crops-v1/doc/JOURNAL.md): the cut, the trim and GG1-GG5. Everything before
the cut is arbace-2026's (https://github.com/arbace/arbace-2026): its journal at the tag `arbace-2026-final` (2026-12-08 to the
cut), then the journals at its milestone tags `arbace-reaps-15-crops-v1` (2026-11-07 to 12-08), `arbace-reaps-4-crops-v1`,
`arbace-reaps-3-crops-v2`, `arbace-reaps-3-crops-v1`, `arbace-interprets-go1.27.1-v1` and `arbace-inside-itself-v1`, and on the
frozen branches `arbace-for-golang` and `arbace-for-java-26` (doc/AGENDA.md, "History").

## 2026-12-22 05:20 UTC: the journal starts over after the tag arbace-reaps-18-crops-v1

The tag `arbace-reaps-18-crops-v1` (annotated, the tag object 105d69a2e) names main's 94f191a57, the commit that holds the last
clean run's record (`test/gate/clean-arbace-reaps-18-crops-v1.edn`, as the run wrote it: `:failed`, its four failures and the three
its proofs found fixed forward, each step proven alone after the run) and the milestone's journal made complete, its last entry the
known wrong results and losses at the tag. Created locally at 04:14 UTC by the user's night instruction ("all i want is to have the
tag in the morning"); main (039f5cc05..94f191a57) and the tag pushed to GitHub's origin at 05:19 UTC on the user's word ("push main
and the tag arbace-reaps-18-crops-v1 to GitHub, please"), the tag alone by name (arbace-2026's tags stay off this repository).
What it holds (the tag's message): REAP for eighteen crops, 72 of 72 cells checked with 0 problems; crops-score with every crop at
100 maturity and independence, completeness 100 for sixteen, C++ 99.9 and JVM .class 99.6.

This commit, the first after the tag and before any merge (.tmp/gg3/journal-reset-plan.md, step 3): the journal starts over, the
tag's journal (975 lines, 2026-12-14 to 2026-12-22) kept at the tag; the places that pointed at the cut's entry here point at the tag
(CLAUDE.md's "Where the history is", README.md's documents list, doc/ARBACE-2026.md's head, doc/AGENDA.md's head, its "Next" and its
"History"). No gate step declares doc/JOURNAL.md (checked against GT7's plan inputs). The alternative, appending to the cut's journal,
was not taken: the user's rule is a journal per milestone (CLAUDE.md, "Records"). Owed at the first core merge (step 4): the core
branches carry nine entries of their own (core-1215 on, 322 lines) on top of the old journal; that merge's conflict in doc/JOURNAL.md
is resolved once, this journal with those nine entries appended, so the later core merges have them in their base.

## 2026-12-22 05:28 UTC: the journal's reset pushed; the user's rulings of the morning; eight branches bundled and deleted from mac

The reset (824aac318) pushed to GitHub's origin on the user's word ("Yes, then ask decidables"), 94f191a57..824aac318. Then eight
decidables asked, each ruled as recommended (the questions and answers in .tmp/gg3/decisions-for-user-1218.md, "RULED ... 2026-12-22"):
- **The essential budget's three exceptions kept as measured**: `:essential-mem-gib-by {:cpp 5 :ocaml 4 :rust 3.5 :js 3.5}` in
  test/gate/steps.edn's `:budgets`, held PROVISIONAL at the tag (fix #5), now ruled; the alternative, slimming oi-essential,
  rust-read-essential and jsi-bun-essential under GTS215's 3 GiB, not taken.
- **Item 419** (ci ignores `scalar_storage_order`: 8 where gcc gives 0): refused by name now under queue 870's rule, the six rows that
  pass without reading the bytes (pr86659-1, pr86659-2, pr87623 at eval and AOT) a refusal class with evidence, the attribute built
  after; the alternatives, refusing for good or building at once, not taken.
- **Item 401** (the native C++ reader's silent 0 for an unrecorded `__has_*` name): the corpora's names recorded from the pinned g++
  (`bin/repr-cpp has-add`), then an unrecorded name refused by name after a census.
- **CR12-P44** (first entries, 1427 steps in 98 programs): (c), a caller's direct callees checked and their `fntab` entries filled at
  the caller's own first entry, no new exit kind; not (d)'s check exit, (b)'s check at load or (a) as now.
- **Confirmed as built**: CR12-P43 (a)-(d) (long double's compares and conversions natively on arm64, cr12-next-1221 c85b057da);
  items 400 (C++: `__has_*` outside `#if` prints its answer) and 403 (MLIR: an alias in an op's custom form expanded in the form);
  C's SPEC notes §7.9, §10.3 (gcc's words for a main-file linemarker under -pedantic-errors) and §11.2.
- **GG6's branches**: the six of F4 (a) (doc/GREAT-GREAT-SURVEY.md §8.1, their tips as its table lists them), `js114-sweepu-1212`
  (f06e302f7, the en-US Intl commit held by JSS8 (a)) and `js-row-1211` (4c4e3d4c2) bundled in `.tmp/keep/branches-gg6-1222.bundle`
  (8 heads, `git bundle verify` okay, prerequisite `arbace-2026-final`), their tips listed in `.tmp/keep/deleted-branches-gg6-1222.txt`,
  then deleted from `mac` each with `--force-with-lease` at its bundled tip, and the local ones removed.
Left for the user: the parts of the nine modules that make no sense on Arbace, as they are measured; the MLIR oracle bundle (data/218)
on the host Mac when they choose.

## 2026-12-22 05:32 UTC: the rulings pushed; four more decidables ruled

2743cfee3 pushed to GitHub's origin on the user's word ("Yes, then ask decidables"). The four still open, three of them noted on
2026-12-20 and not asked before, each ruled as recommended (.tmp/gg3/decisions-for-user-1218.md, "RULED 05:32 UTC 2026-12-22"):
- **C SPEC §10.3, 406's recommendation** (noted by the Mac as not covered by the morning's question, which named only the forms' raw
  line and 416's gcc's words): a main-file diagnostic stays `LINE: message`, the presumed line with no file name, when `#line` names
  another file, where gcc writes `FILE:LINE:`: every judge of ci's reads that form as the main file's (dg's `error-line`,
  `main-file?`); not gcc's `FILE:LINE`.
- **86** (869, c-static-kept-869-1220 e1c9ea11c): ci folds after the tag what gcc -O0 folds in constant statements, so an undefined
  call behind `if (0)` and its kin drops and the program links (torture's 20030330-1.c, medce-1.c, c23-unreachable-1.c pass again);
  until then their rows stay recorded as refused (837's rule); not (a), refusing for good.
- **82** (J-S4-D10, 866, doc/core/SPEC.md §29.17): the 42 test262 tests with no unit on the core accepted as "refused, no unit" only
  when the test expects that SyntaxError, as built (ff9ffc288); not (b), counting them equal, or (c), a cause row each.
- **83** (J-S4-D11): the Wasm shim's js/hello on the core as built, and the shim's whole 45-row corpus on the core as the next step.

## 2026-12-22 05:35 UTC: pushing main without asking each time

e048f6fd7 pushed to GitHub's origin on the user's word, which added: "then you are allowed to push without asking each time". Since
the milestone each push of main had been asked; from now on main's fast-forward pushes of finished, checked work go without asking
(doc/AGENDA.md, "Standing rules"). Tags, releases (the seed's assets), deletions on GitHub and force pushes are still asked first.

## 2026-12-22 05:59 UTC: item 425, rust-front's mutability check, ruled as built; rustc's second round of answers

The Mac's rf-312-1222 (9776a3a2b, from k2c-merge-1221's 3c020f741) ports rustc 1.99.1's check_access_permissions, is_mutable and
report_mutability_error into `arbace.rust.front.mutability` (doc/core/SPEC.md §15.5): E0596 for a mutable borrow (`&mut`, `&raw mut`,
`addr_of_mut!`, an autoref) of an immutable static's place or of a non-mut binding bound with its value, E0594 for an assignment
to such a place. rustc 1.99.1 and gcc 15.2 at their pins here answered the Mac's probes (data/rf312 in the queue, 04:36 and 05:55
UTC): b01-b14 word for word and line:column as rust-front; a static's and a constant's initializers and an extern block's immutable
static checked alike (E0596); `&raw mut` of a `let x: i32;` before its assignment E0381, not E0596; and main's two probes for the
check's third mutant: an immutable static of `*mut i32` initialized by `&raw mut` of an immutable static gives E0277 (not Sync) then
E0596, the same wrapped in a Sync type E0596 alone (its control, item 426). Asked at once (item 425), the user ruled each as
recommended: (a) the check stays on THIR, covering what needs no dataflow, the dataflow cases (E0381, item 424) later; not a port of
MIR's borrow checker now; (b) c2r's judge keeps no verdict of its own for E0596/E0594: rust-front's refusal is the program's, as
rustc's. Found on the way (item 423, Medium): core-kernel-c2r-sample is red on k2c-merge-1221's head itself (874's 4c2b4b063 keeps
`__builtin_va_copy` a call, which c2r refuses before its va-ptr-store rules), so that step is red on the merged line until 423's cure.
