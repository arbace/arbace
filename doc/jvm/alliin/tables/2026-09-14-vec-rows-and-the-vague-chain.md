# `cloiure/core/Vec`, 25 rows to 15, and the doubled-pc front closed

Base: master `1be1c6f6`, own module decompile `class=2718 differing=8
round-only=0 reference-only=16 caused=0`. The eight are

| class | `norm -l` | `norm` code | raw | what differs |
| --- | --- | --- | --- | --- |
| `core$condp$emit__1` | 0 | 0 | 89 | `const__N` names only |
| `pprint$translate_param` | 0 | 0 | 60 | `const__N` names only |
| `java/io$escaped_utf8_urlstring__GT_str` | 4 | 0 | 4 | one row, dossier |
| `core/Vec` | 86 | 0 | 222 | 25 rows, then `const__N` names |
| `core$with_open` | 30 | 24 | 88 | rows, code, `const__N` |
| `core/server__init` | 210 | 210 | 210 | assigned elsewhere |
| `core$generate_class` | 948 | 844 | 1028 | assigned elsewhere |
| `core__init` | 97627 | 97075 | 127472 | assigned elsewhere |

`norm` is `javap -p -c -constants [-l]` with `#N` and `const__N` normalised
away. **Three of the eight are pure `const__N` renumbering** and `core/Vec` is a
fourth once its rows are right, so the constant-registration family is the
largest single blocker on the clj half at this master.

## The 25 rows, per method

| method | pc | ref | round | cause |
| --- | --- | --- | --- | --- |
| `equals` | 2 | 173 | 172 | `(identical? this o)`, `seconds` polluted from `VecSeq` |
| `equals` | 20 | 174 | 172 | `(or …IPersistentVector…)`, clause pin |
| `equals` | 60, 77, 116 | 177 | 176 | inner `cond` head, `low` imported from line 102 |
| `equals` | 98 | 179 | 178 | `(.equals …)` clause, clause pin wrote 177 over 179 |
| `equals` | 163 | 181 | 179 | `(or …Sequential…)`, `seconds` polluted from `VecSeq` |
| `equiv` | 5 | 241 | 240 | `(or …IPersistentVector…)`, clause pin |
| `equiv` | 45, 62, 101 | 244 | 243 | inner `cond` head |
| `equiv` | 83 | 246 | 245 | `(= (.nth …) …)` clause, clause pin |
| `equiv` | 148 | 248 | 246 | `(or …Sequential…)` |
| `hashCode` | 52, 61 | 193 | 195 | `recur`'s arguments span 193-195 |
| `hashCode` | 58 | 194 | 195 | same |
| `hasheq` | 4 | 200 | 195 | whole method left at the end of 195 |
| `valAt` | 10 | 315 | 314 | `(let [i (int k)]` left at the end of 314 |
| `invoke` | 10 | 326 | 325 | the same `let`, same text |
| `arrayFor` | 90-115 | 352 | 353 | `recur`'s arguments span 352-353 |

## The root cause of ten of them: `(if :else false nil)` has no identity

`CloiureSugar.cond` builds the chain bottom up, so the terminal
`(if :else V nil)` becomes a one-clause `cond` first and the level above it
absorbs it through the `rest.made` branch, which lowers the chain's `low` to
`rest.line`. `rest.line` is `lineOf(rest, places)` and `places` is **unit-wide**:
`(if :else false nil)` is the text of every chain in the file that ends in
`:else false`, so its entry is the minimum over all of them. In `gvec.clj` that
is **102** -- `VecSeq`'s `equiv` -- seventy lines above the `deftype Vec` form,
and it is imported as `low` by six separate chains:

```
VXLOWA from=172 to=102 line=172 sub=[(if (if or__1__auto__3 …]
VXLOWA from=177 to=102 line=177 sub=[(if :else false nil)]
VXLOWA from=181 to=102 line=181 sub=[(if :else false nil)]
VXLOWA from=240 to=102 line=240 sub=[(if (if or__1__auto__2 …]
VXLOWA from=244 to=102 line=244 sub=[(if :else false nil)]
VXLOWA from=248 to=102 line=248 sub=[(if :else false nil)]
```

With `low = 102` the clause pin's guard `at2 > low` is true at every clause, so
the pin fires where it should not and `CloiureBody.note` **overwrites a
placement the class file recorded**, taking `places` to the minimum of the two
and adding the pin's line to `seconds`:

```
VXPIN2 had=179 at2=177 low=102 key=[(.equals ^java.lang.Object (.nth …) (nth o i))]
VXPIN2 had=103 at2=172 low=102 key=[(identical? this o)]
VXPIN2 had=246 at2=244 low=102 key=[(= (.nth …) (nth o i))]
VXPIN2 had=178 at2=245 low=102 key=[(== i cnt)]
VXPIN2 had=241 at2=240 low=102 key=[(if or__1__auto__1 …)]
```

Module-wide in the 1624-class `cloiure.core`-plus-`repl` staging the pin fires at
**36 sites, 14 with no placement to overwrite (its intended case), 13 where the
pin's line equals the one already there, and 9 where it changes the value** --
five of the nine in `Vec` and two more in `Vec`'s other methods. And the extra
line in `seconds` is worse than the lowered `places` value, because `hits()`
then reads `all.size() > spots.size()` and drops the key **entirely**:
`(or (instance? …IPersistentVector o) (instance? …RandomAccess o))` has
`sec=[174, 240, 241]` against 2 occurrences in the `Vec` text, where without the
pin it is `[174, 241]` against 2 and both place.

## The rule and what it is worth

The line a made sub-`cond` carries is `places.get(its own text)`, and `note` and
`record` set that entry to `all.first()` -- the **minimum over every recording of
that text in the unit**. So the rule is: mark a built `cond` **vague** when its
source text is in `seconds()`, and refuse to lower `low` from a vague sub-chain.
**25 wrong rows to 15.** Three variants were built and measured:

| variant | Vec wrong rows | module `differing` | lost |
| --- | --- | --- | --- |
| master | 25 | 8 | -- |
| `!places.containsKey(bare)` on the clause pin | 23 | not taken | -- |
| refuse the lowering from any `:else`/`true` terminal | 15 | **10** | `pprint$fn__41`, `pprint$format_ordinal_english` |
| refuse it from a **vague** sub-chain | **15** | **8** | none |

The `containsKey` guard is **subsumed**: with `low` right, `at2 > low` is false
at exactly those clauses, so the pin never fires there. And the blanket `:else`
refusal is wrong where the terminal's text is unique -- `cl_format.clj:426`'s
`(print (cond …))` and `:1495`'s `(let [mod_case_writer (cond …)]` both want the
lowering and lose their `cond` head to the next line without it. Ambiguity, not
the `:else`, is the discriminator.

## The doubled-pc front is closed

A direct `LineNumberTable` census over all 2718 AOT classes -- every pc carrying
two or more distinct lines, compared pc by pc -- reads at this master:

```
reference doubled pcs 497 in 417 classes; reproduced 495 ; ours 497
classes with a missed doubled pc: 1
   2 cloiure/core/Vec.class
```

The two are `equals` pc 60 `(177, 178)` against our `(176, 178)` and `equiv`
pc 45 `(244, 245)` against our `(243, 245)` -- the inner `cond` heads. With the
rule both come back and the census is **497 of 497 in 417 classes, 0 missed**.

## The fifteen that are left

Four mechanisms, none of which closes the class:

- **`seconds` polluted across top-level forms** (`equals` pc 2 and 163, `equiv`
  pc 148). `(identical? this o)` is recorded at 103 in `VecSeq`'s `equiv`, at 173
  in `Vec`'s `equals` and at 406 in `Vec`'s `compareTo`; the `Vec` text carries
  two of the three occurrences, so `all.size()=3 > spots.size()=2` and the key is
  dropped. The fix is a **floor**: `hits()` already refuses a line above the
  form's end (`bound`), and `CloiureWriter.Fn` carries `start` as well as `end`,
  so refusing a line below the form's own opening line would leave
  `{173, 406}` against two spots and place both. Not built.
- **A form's head left at the end of the previous line** (`hasheq` 200, `valAt`
  315, `invoke` 326) -- the documented group, and `valAt` and `invoke` are the
  same text `(let [i (int k)]` in two methods of one class.
- **A call whose arguments span two source lines** (`hashCode` 193/194,
  `arrayFor` 352). The call's row is its own line and the later argument's is
  the next; we emit the whole call on one line.
- Nothing else.

## The class cannot close on rows, and the preimage says so exactly

Hand-laid-out into the emitted `gvec.clj` so that every one of the 25 rows is
right, `cljone.sh` reports the normalised `javap -p -c -constants -l` delta at
**0** and `cmp` still differs, in nothing but six `const__N` **field names** --
the pool indices `#188` and `#288` are identical on both sides:

| | ref | round |
| --- | --- | --- |
| `:else` keyword | `const__12` | `const__13` |
| `java.lang.Object` class | `const__28` | `const__29` |
| `EMPTY-NODE` var | `const__41` | `const__43` |

**+1 from `const__12` and +2 from `const__41`, and the arithmetic is exact.**
`Compiler.registerConstant` de-duplicates: the reference registers
`cloiure.core/=` once, at `gvec.clj:175`'s `(= cnt (count o))`, and every later
`(= i cnt)` reuses it, while our `(== i cnt)` registers **a second var** -- +1
before `const__12`. The same at `:294`, where the reference's
`(> (.count this) 0)` reuses the `>` registered at `:263` and `:273` and our
`(pos? …)` registers a fresh one -- +1 more by `const__41`. Both sites compile to
**identical instructions** (`lcmp; ifne` for `=` and `==` on two primitives), so
the class file records the choice only in this numbering.

Replacing five `(== …)` with `(= …)` at `gvec.clj:178`, `:190`, `:245`, `:261`
and `:288` and one `(pos? (.count …))` with `(> (.count …) 0)` at `:294`, **on
top of** the layout, makes `Vec` byte-identical and the whole library
`class=2734 differing=0`. Either half alone leaves `differing=1`.
