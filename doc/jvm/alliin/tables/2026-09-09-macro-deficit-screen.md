# Screening the remaining population by macro deficit, no build (2026-09-09)

The test that separates a payable narrow guard from an unpayable one, applied as
a filter over the whole remaining front instead of a round per class: for each
candidate, **count its sites and split them by whether the class already
matches**. A count is cheap where a build is not.

The screen is the per-form count in the shipped library against the emitted tree,
then the per-file split for every form whose deficit is small enough to be a
shape rather than a family.

## The general families -- already priced, no candidate

| form | source | emitted | deficit |
| --- | --- | --- | --- |
| `when` | 242 | 1 | 241 |
| `->` | 60 | 0 | 60 |
| `binding` | 50 | 2 | 48 |
| `lazy-seq` | 45 | 3 | 42 |
| `when-not` | 37 | 0 | 37 |
| `if-not` | 18 | 0 | 18 |
| `doto` | 14 | 1 | 13 |
| `with-out-str` | 9 | 0 | 9 |
| `->>` | 8 | 0 | 8 |

Hundreds of sites each, and `CLAUDE.md` already prices this reading: **a
call-count deficit measures how much of the library we emit expanded, not how
many classes would close**. The reference bytecode of the differing population
carries `LazySeq` in **0** classes and `binding` scores 56 byte-identical
carrying 151 sites against 6 differing carrying 30.

## Population 0 -- not a defect at all

**`with-open`, deficit 2.** The two source sites the emitted tree lacks are
`core.clj:3855` and `core.clj:4876`, and both are **inside macro definitions** --
`with-open`'s own body and `with-in-str`'s -- where the form is syntax-quoted
rather than expanded. `core$fn__82$fn__1` and `core$slurp`, the two differing
classes that mention `with-open`, both have theirs emitted; their defect is the
line, not the inverse.

## Population = the family -- refused

**`set!`**, 45 sites in 25 files against the library's 45, one in a differing
class: 44 at risk to gain one. **`SPLITS` ∩ `MERGES`**, 0 of 719 merged pairs in
`cl_format.clj`. Both priced last round.

## The third kind -- one candidate

**`dotimes` in `genclass.clj`: 6 sites, 0 recovered**, while 14 of the library's
21 are recovered elsewhere. That is a file-specific failure and not the family.

| site | enclosing fn | class | state |
| --- | --- | --- | --- |
| `:220` | `emit-forwarding-method` | `core$generate_class$emit_forwarding_method__1` | **differing** |
| `:241` | `emit-forwarding-method` | the same | **differing** |
| `:338`, `:352`, `:385` | `generate-class`'s body | `core$generate_class` | differing, **write-off** |
| `:694` | `add-annotations` | `core$add_annotations` | byte-identical -- **the one at risk** |

**And it would close the class it reaches.** `emit_forwarding_method__1`'s three
remaining wrong rows are exactly those two sites:

```
ref line 220: 269   ours line 221: 269
ref line 241: 521   ours line 239: 521
ref line 241: 575   ours line 243: 575
```

So the candidate is **1 class to gain, 1 byte-identical class at risk**, against
`borrowed`'s one decision of 97 and `condpSunk`'s one site of 31. It is the only
third-kind shape the screen found.

**Its cross-check is `loop`, which is the one form we emit *more* of than the
library writes** -- 133 against 131, and `genclass.clj` alone is +6, exactly the
six `dotimes` it fails to recover. `utilities.clj` is +4 against a `for` deficit
of 2 and a `cond` deficit of 1; `core_proxy.clj` +3 against a `for` deficit of 1.

## The rest, counted but not split

| form | deficit | where |
| --- | --- | --- |
| `cond` | 7 | `cl_format.clj` 5, `utilities.clj` 1, `dispatch.clj` 1 |
| `when-let` | 6 | `core.clj` 6, `repl.clj` 2, `core_deftype.clj` 1, `genclass.clj` 1, less two invented in `core_proxy.clj` and `utilities.clj` |
| `for` | 4 | `utilities.clj` 2, `cl_format.clj` 1, `core_proxy.clj` 1 |
| `condp` | 3 | `core.clj` 1, `core_deftype.clj` 1, `dispatch.clj` 1 |
| `if-let` | 3 | `core.clj` 2, `core_deftype.clj` 1 |
| `case` | 2 | `core_deftype.clj` 2 |
| `doseq` | 2 | `repl.clj` 2, `core.clj` 1, less one invented in `core_proxy.clj` |
| `if-some` | 2 | `core.clj` |
| `when-first`, `when-some` | 1 each | `core.clj` |

Each of these is a shape rather than a family, and each needs the same
site-by-class split before it is worth a round. **`cond`'s five in
`cl_format.clj` are already characterised** -- the guard-B refusals of
`pprint$rtrim`, `pprint$compile_format$fn__1` and `pprint$collect_clauses$fn__1`
plus the closed two-clause gate of `pprint$format_logical_block`.
