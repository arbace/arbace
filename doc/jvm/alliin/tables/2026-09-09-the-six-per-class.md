# The six left of the seven, read per class: five mechanisms (2026-09-09)

`pprint$pll_mod_body$inner__1` closed at `c8a0eaa7`; the other six were traced
one at a time with the full `cuts()`/`emit` probe -- the `raw` collapse,
`found.merge`, `cuttable`, the nail loop, the monotone floor, `settled()`, the
nesting loop and `emit`'s own skip, each printing its line. **The six are five
mechanisms and only the two proxy classes share one.**

**And the grouping criterion that produced "seven accepted by `hits()`" was too
weak.** It asked whether *any* key carried the wanted line, not whether the
**form's own** key did. Two of the six fail that stricter test: for
`pprint$pretty_character` the keys `hits()` accepted at 497 are `32`, `64`,
`"Control-"`, `(+ base_char 64)`, `(char (+ base_char 64))` and
`(str "Control-" (char (+ base_char 64)))` -- every part of the clause **except
the clause's test** `(< base-char 32)`, which is what the reference row is on.

## Per class

| class | wanted | mechanism |
| --- | --- | --- |
| `core$generate_proxy$…$iter__2__1$fn__1` | 231 | the nesting loop, then the monotone floor |
| `core$generate_proxy$…$iter__2__1$fn__1$fn__1` | 231 | the same, in the child class |
| `core$fn__82$fn__1` | 7249 | `settled()` raises the floor to 7265 |
| `pprint$pretty_character` | 497 | the clause test has no placement; an atom inside it cuts |
| `pprint$inc_s` | 576 | the clause test has no placement; the clause value cuts |
| `instant$validated$fn__1` | 152 | the placement itself is 151 in this body's own `places` |

### The two proxy classes -- the nesting loop, and then the floor

```
LOWX from=231 to=230 ctx=(if (not (considered msig)) (cons
CUTX floor line=231 floor=230
```

The landed `borrowed` test does not reach it: the outer head is `if`, and
excluding `if` was measured at 1 gained and **2 lost**. Note the second line --
even without the lowering, the cut at 231 is then removed by the monotone floor,
so this class wants **two** decisions changed, not one.

### `core$fn__82$fn__1` -- `settled()`

```
CUTX settled line=7249 floor=7265
```

`settled(cuts)` walks the distinct cut lines upward and returns the first suffix
that is monotone non-decreasing. Here nothing below **7265** survives, so the
`(with-open [^java.io.InputStream version_stream …] …)` cut at 7249 is discarded
along with everything else in the low half of the form. This is the `def`-value
path at `CloiureWriter:1540`, and it is the only one of the six where the
placement is discarded wholesale rather than moved.

### `pretty_character` and `inc_s` -- the clause test has no placement

`cl_format.clj:495-498`:

```clojure
(print (cond
        special special
        (< base-char 32) (str "Control-" (char (+ base-char 64)))
        (= base-char 127) "Control-?"
```

We emit `(print (cond special special (< base_char` on 495 and
`32) (str "Control-" (char (+ base_char 64))) (== base_char 127)` on 497, because
the cut that fires for 497 is at the position of the **atom `32`**, inside the
test:

```
CUTX emitfire line=497 at=495 pos=269 ctx=32) (str "Control-" (char (+ base_
```

`inc_s` is the same defect one level out -- the cut that fires for 576 is
`(apply str "1" (repeat (inc len_1) "0"))`, the clause's **value**, so the test
`(neg? i)` stays at the end of 575:

```
CUTX emitfire line=576 at=575 pos=66 ctx=(apply str "1" (repeat (inc len_1)
```

In both, no key for the clause's test carries the wanted line. `beforeHead` is
the machinery meant to walk a cut back to its form's head and it is guarded by
`!owned(text, back, places)`; whether that guard is what refuses here has not
been printed.

### `instant$validated$fn__1` -- the placement is one line low

```
CUTX emitskip line=151 at=151 pos=1169 ctx=(new-instance years months days ho
```

The `(new-instance …)` key carries **151** in this body's own `places`. An
earlier reading recorded it as accepted at 152; that came from a per-unit run
covering six files, where a *different* body's `places` carried the same key at
152. **The answer depends on which body's snapshot is read**, which is the
`Top`/`Def` distinction, and the honest statement is that nothing in this class's
own placement map holds 152.

## The reading

**Five mechanisms across six classes is a tail, and the population that shares
one is two.** The predicate search over the 97 lowerings has now failed five
times -- `host == from`, `host == to`, `prev == to`, `col > 0` and the head --
and the per-class read has produced a different mechanism almost every time,
which is the same lesson that collapsed the head partitions at 96, 94 and 84 and
is now saying the opposite: **this block does not collapse.**

The two things worth taking from it: the proxy pair needs the nesting loop *and*
the floor, so it is not a one-decision class; and `pretty_character`/`inc_s`
share "the clause test has no placement", which is a recording question and not
a `cuts()` one, so it belongs with the four macro-inverse classes of group 3
rather than here.
