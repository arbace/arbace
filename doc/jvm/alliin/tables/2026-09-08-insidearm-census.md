# `insideArm` at 95: 677 decisions, 2 classes (2026-09-08)

`CloiureBody.lineAt(offset)` normally returns the line of the last row at or
before the offset. Its last clause is the exception nobody had characterised:

```java
if (at >= 0 && next > 0 && this.insideArm(at, offset, nextAt)) {
    return next;
}
```

`insideArm(at, offset, nextAt)` is true when some if-arm span `[start, end)` has
`start > at`, `start <= offset < end` and `nextAt < end` -- that is, when the
preceding row lies *outside* an arm that contains the offset and the next row
lies inside it. Then `lineAt` returns the **next** row's line instead of the
preceding one. It is the only rule in the tree that answers "what line does an
expression with no row of its own inherit", and it is reachable only for a
rowless offset: `at == offset` makes `start > at && start <= offset`
unsatisfiable.

## The census

Dumped from one whole-module decompile of `build/modules/alliin.cloiure` with a
print at the decision point and a second at `expr()`'s placement, single
threaded. **The instrumented tree is `diff -rq`-identical to the round's**, so
the dump is inert. Counted as **distinct `(class, offset)` sites**, not per
render pass -- a body is rendered several times and the raw line counts are 913307
and 6657.

| | |
| --- | --- |
| sites where a substitution was possible (`at >= 0 && next > 0`) | **39864** |
| sites where `insideArm` fired | **1061** |
| sites where it **changed the line** (`next != prev`) | **677** |
| classes holding a changed site | **119** |
| of those, byte-identical in the round | **96** |
| of those, differing | **23** |
| changed sites in byte-identical classes | **594** |
| changed sites in differing classes | **83** |

**88% of what it decides lands in classes that already match**, which is the
bound every candidate in this family has died against.

## Right against wrong, over the decisions it changes

Each changed site was joined to the shipped `.clj` at the reference line: take
the head symbol of the emitted form, strip its qualification, and find the lines
between `prev` and `next` that write it in head position. **65 of the 677 are
decidable that way** -- the rest are forms whose head is not a symbol (481), a
head the expansion does not spell the way the source does (116), or a token
written on more than one line of the window (15). That is the same thin decidable
fraction the `cuts()` arbitration had, 127 of 2130.

| candidate | right | of 65 | right in a differing class |
| --- | --- | --- | --- |
| `prev` -- disable `insideArm` | 0 | **0.0%** | 0 |
| `next` -- what it does now | 22 | **33.8%** | 1 |
| `prev + 1` | 19 | 29.2% | 4 |
| `next - 1` | 15 | 23.1% | 6 |
| midpoint | 12 | 18.5% | 3 |

**The direction is never wrong and the magnitude usually is.** Not one of the 65
wants the preceding row; 22 want the next row exactly, and the other **43 want a
line strictly between the two**. `truth - prev` is 1 in 19 cases, 2 in 15, 3 in
10, 4 or 5 in 6, and 20 in the 15 sites of a single class. The worked example is
`cloiure/core$asm_type`: `(str c)` occupies pc 123-126 inside the arm [119,192),
its preceding row is `662: 113` outside the arm, the arm's first row is
`665: 127`, and the source writes it on **663**.

The seven scorable wrong decisions in differing classes are `core$asm_type`
(663 wanted, 665 taken), `core$filter$fn__2` twice (2822 / 2823),
`core$drop_while$fn__1$fn__1` (2976 / 2977), `core$add_annotations` twice
(5632 / 5633) and `pprint$pprint_ns_reference$fn__1` (213 / 214).

## What each alternative costs, measured

| build | `differing` | gained | lost | radius |
| --- | --- | --- | --- | --- |
| `next` (master) | **95** | -- | -- | -- |
| bounded to the exprent's own range | 97 | 0 | 2 | 10 files |
| `next - 1` when it stays above `prev` | **95** | **0** | **0** | 9 files |
| disabled entirely | 97 | 0 | 2 | 10 files |

The two lost are the same pair every time -- `cloiure/core$get_proxy_class` and
`cloiure/core$sequence` -- so **the bounded variant was a full disable at every
site that mattered**, and the whole predicate is worth exactly **two classes**.

## The reading

**This family is finished.** `insideArm` decides 677 sites in 119 classes and is
worth two of them; no reading of it gains anything. Its direction is right at
every one of the 65 decisions the source can settle, so it cannot simply be
removed, and its overshoot cannot be corrected from the class file: the line the
source actually wrote -- 663 in `asm_type` -- carries **no row anywhere in the
class**, which is why it is between two rows in the first place. There is no
evidence to recover it from.

So the six classes attributed to this predicate do not have it as their
actionable cause. `next - 1` puts `add_annotations`' and `filter$fn__2`'s rows
where the reference wants them and closes neither -- `core$add_annotations`
differs in its `LocalVariableTable` gensym names (`temp__1__auto__1` against
`temp__2__auto__1`), which is a different cause entirely. **A wrong decision in a
differing class is not that class's cause**, and this census is the measurement
that says so for a whole family at once.
