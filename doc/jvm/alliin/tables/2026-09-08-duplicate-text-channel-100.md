# The duplicate-text channel at 134: 100 keys, and what each half wants (2026-09-08)

Branch `lines-record2-aed29a` off master `8b5dd585`, worktree
`agent-aed29abc635eef494`. Base re-derived here: **`class=2718 differing=134`**,
not the 137 the last green gate read. The census is one whole-module decompile
with a `getenv`-gated dump in `CloiureWriter.Fn.hits`, cross-checked against 45
per-unit decompiles; both give the same 100 keys.

`hits()` pairs a key's recorded lines with its occurrences in the emitted text
and drops the key when the counts differ. Over the module that is **100 distinct
keys**, and they are **two populations, not one**.

| | keys | shape | what it is |
| --- | ---: | --- | --- |
| surplus (`spots > lines`) | **81** | our text carries a site more than once | a duplicated subtree, or distinct sites sharing text |
| deficit (`spots < lines`) | **19** | the source writes the text at more places than our text holds | short, common expressions |

## The 81 surplus: one is a duplication and eighty are not

Key length over the 81: min 2, median 17, max 127 -- **28 are 12 characters or
fewer**, 28 are 13 to 30 and 25 are longer. `core.clj`'s thirteen are `(first
fd)`, `(next fd)`, `(first sigs)`, `(first fdecl)`, `(first options)`, `(next
options)`, `(first body)`, `(first references)`, `{}`, `[]` and `(% x)` twice:
seven occurrences of `(first fdecl)` for five recorded lines is seven
*different* sites that share text, and no ordinal alignment of them means
anything. Tail-aligning all 81 reads **`143 -> 149`** on the previous base, two
gained and eight lost.

Exactly **one** of the 81 is a genuine duplication --
`genclass.clj`'s `(.loadArgs ^cloiure.asm.commons.GeneratorAdapter gen)` at
9 occurrences against 7 lines, where `doseq`'s chunked and unchunked arms carry
the same body twice -- and `CloiureWriter.Fn.repeated` is the test that finds it
and nothing else. **The channel is closed at one key.**

## The 19 deficit: the opposite shape, and not reachable by alignment at all

| lines | spots | key |
| ---: | ---: | --- |
| 7 | 3 | `(int 0)` |
| 7 | 5 | `(inc i)` |
| 7 | 6 | `#{"NO_SOURCE_PATH" "NO_SOURCE_FILE"}` |
| 5 | 3 | `{}` |
| 4 | 3 | `(seq o)` |
| 4 | 3 | `#{:colon :at}` |
| 4 | 2 | `#'cloiure.core/*out*` |
| 3 | 2 | `(instance? cloiure.lang.Sequential o)`, `(identical? this o)`, `(instance? java.util.List o)`, `(or (instance? …) (instance? …))`, `(seq this)`, `(unchecked-multiply-int 31 hash)`, `(unchecked-inc i_7)`, `#'cloiure.core/*e`, `#'cloiure.core/*read-eval*` twice, `{}` twice |

**That reading was wrong and the sequel below corrects it.** It said these were
sites the source wrote and our emission does not contain; measured, **not one of
them is**. See "The deficit half, re-derived at 128" at the end of this file.

## Five measurements on this channel

| attempt | result |
| --- | --- |
| earlier, unnamed | −2 |
| earlier, unnamed | −12 |
| earlier, unnamed | −49 |
| earlier, unnamed | one-for-one |
| unguarded tail alignment (2026-09-08) | `143 -> 149`, 2 gained 8 lost |
| `repeated`, the duplication test (2026-09-08) | `143 -> 141`, 2 gained 0 lost, fires on 1 of 81 |

The channel is closed at one key, with the split above behind it.

## What the other two mechanisms turned out to be

Neither is a `hits()` question and neither is the rowless-parent shape.

**`core$to_array_2d`** is `CloiureBody.hoisted` rewriting the loop's exit
continuation to `"nil"` by string surgery and orphaning every placement key that
spans the substitution. `CloiureBody.resite` re-keys them; `p < at` and not
`p <= at`, because the continuation's own placement is still wanted.
`134 -> 132`, two gained and none lost.

**`core/reducers$fn__6`** is `CloiureForms` merging the `places` of an
`extend-protocol`'s `Top`s with `CloiureBody::agree`, which collapses a
disagreement to `-1` that `record`'s `had > 0` guard can never repair.
`CloiureBody.note` builds a `seconds` set there instead. `132 -> 131`, one
gained and none lost. Extending `soleRow` to `InvocationExprent` for it has a
radius of **0 of 45 files**: the placement was right and the merge lost it.

# The deficit half, re-derived at 128 (2026-09-08)

Branch `lines-deficit-aed29a` off master `d7fad40d`. **Base re-derived here:
`class=2718 differing=128`.** The census is unchanged at 100 keys, 81 surplus
and 19 deficit; the 19 collapse to **18 distinct (key, spots, lines)** rows.

**The claim above -- that the deficit keys are sites the source wrote and our
emission does not contain -- is false, and this is the measurement that says
so.** Normalising whitespace on both sides and counting the key in the shipped
`.clj` against the whole emitted file, over a whole-module decompile of master's
own build:

| file | lines | spots | file occ | src occ | key |
| --- | ---: | ---: | ---: | ---: | --- |
| `core/server.clj` | 3 | 2 | 3 | 0 | `#'cloiure.core/*e` |
| `genclass.clj` | 3 | 2 | 2 | 0 | `(unchecked-inc i_7)` |
| `genclass.clj` | 3 | 2 | 5 | 5 | `{}` |
| `genclass.clj` | 7 | 3 | 3 | 1 | `(int 0)` |
| `gvec.clj` | 3 | 2 | 3 | 3 | `(identical? this o)` |
| `gvec.clj` | 3 | 2 | 3 | 3 | `(instance? cloiure.lang.Sequential o)` |
| `gvec.clj` | 3 | 2 | 3 | 3 | `(instance? java.util.List o)` |
| `gvec.clj` | 3 | 2 | 3 | 3 | `(or (instance? …) (instance? …))` |
| `gvec.clj` | 3 | 2 | 3 | 3 | `(seq this)` |
| `gvec.clj` | 3 | 2 | 3 | 3 | `(unchecked-multiply-int 31 hash)` |
| `gvec.clj` | 4 | 3 | 4 | 4 | `(seq o)` |
| `gvec.clj` | 7 | 5 | 7 | 7 | `(inc i)` |
| `main.clj` | 3 | 2 | 4 | 0 | `#'cloiure.core/*read-eval*` |
| `main.clj` | 7 | 6 | 6 | 0 | `#{"NO_SOURCE_PATH" "NO_SOURCE_FILE"}` |
| `pprint/cl_format.clj` | 4 | 3 | 4 | 1 | `#{:colon :at}` |
| `pprint/pprint_base.clj` | 4 | 2 | 3 | 0 | `#'cloiure.core/*out*` |
| `repl/deps.clj` | 3 | 2 | 3 | 3 | `{}` |
| `tools/deps/interop.clj` | 5 | 3 | 4 | 4 | `{}` |

**`src occ > file occ` is 0 of 18.** Eight rows are exactly equal, eight are a
surplus in the emission (`#'cloiure.core/*out*` 0 against 43 module-wide, the
unresugared `binding`; `(unchecked-inc i)` 0 against 9, the unresugared
`dotimes`; `#{"NO_SOURCE_PATH" "NO_SOURCE_FILE"}` 0 against 6), and two are
equal once whitespace is normalised -- `gvec.clj`'s third `(or (instance?
cloiure.lang.Sequential o) (instance? java.util.List o))` is emitted **split
across two lines**, which a naive `grep -c` reads as a missing site and is not
one.

**So `spots < lines` does not mean a lost site. It means more distinct lines
were `place`d for a key than the key occurs in the text `hits()` was handed**,
and there are two causes:

- **13 of 18 are a scope artifact.** The whole emitted file holds at least as
  many occurrences as there are recorded lines; the `places` map is unit- or
  group-wide -- `CloiureNs` and `CloiureForms` merge several `Top`s into one --
  while `text` is one form's. `gvec.clj`'s `(inc i)` is recorded at 56, 99, 179,
  195, 246, 419 and 460, which is the whole file against one `deftype`.
- **5 are placements from renderings that did not survive**, and every one of
  them is a key the source does not contain that many of anyway.

## The `(int 0)` correctness lead is clean

`genclass.clj` records `(int 0)` at seven lines and the file holds three while
the source holds one, which is the shape a dropped `RT.intCast` would have. It
is not one. `(. gen push (int 0))` at `genclass.clj:346` comes back as
`(.push ^cloiure.asm.commons.GeneratorAdapter gen (int 0))` **twice** -- the
`doseq` chunked and unchunked arms -- and so do `(int i)` at 354 and `(int 1)`
at 361. The other two emitted `(int 0)` are `dotimes`'s own `(loop [i (int 0)]`
in an expansion the source writes as `(dotimes …)`.

`core.clj` is the one file where the source holds `(int 0)` twice and the
emitted text holds it zero times, at `core.clj:3270` and `:4841`. Both are
**inside syntax-quoted macro templates** -- `doseq`'s and `for`'s expansion
bodies -- so the reader namespace-qualifies them, and we emit
`(cloiure.core/int 0)`, which is correct. Module-wide the count is source 14
against emitted 17.

**No probe is warranted and none was armed.**

## What a rule here would need, and why it is circular

The scope half wants `hits()` to see only the lines belonging to the form it is
given -- a **lower** bound beside the `bound` it already takes. The only line
the record carries for a form is `topLine`, and Clojure's reader binds `LINE`
*after* it has read a form, so `topLine` is where the form **ends**. Using it as
a lower bound drops every interior line. The form's opening line is not known
until the cuts have been computed, which is the thing the bound would feed. The
bound is circular with its consumer, and that is the price of this half.
