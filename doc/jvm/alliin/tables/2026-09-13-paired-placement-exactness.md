# `exact` is a property of the key, not of the occurrence count:
# `core/VecSeq`'s `125:4`, and the controlled comparison that found it

Base `33aee7f3`, worktree `alliin-emptyfield`, branch `vecseq-rows`. Build,
both module decompiles and every AOT in this worktree. Re-derived base:
`class=2718 differing=16 round-only=0 reference-only=16 caused=0`, **99.41%**,
which agrees with the banner for the first time in nine rounds.

## 1. The controlled comparison

`cloiure/core/VecSeq` carries two methods with **byte-identical bytecode**:

```
  public cloiure.lang.ISeq more();           public cloiure.lang.ISeq chunkedMore();
    0: aload_0                                 0: aload_0
    1: checkcast   ISeq                        1: checkcast   IChunkedSeq
    4: invokeinterface ISeq.next               4: invokeinterface IChunkedSeq.chunkedNext
    ... identical through 38: areturn        ... identical through 38: areturn
  LineNumberTable: 59:0 89:4 90:14 90:32    LineNumberTable: 59:0 125:4 126:14 126:32
```

`gvec.clj:88-90` and `:124-126` are the same three lines of source. We get
`more` right and `chunkedMore` wrong by one row, `126:4` against the wanted
`125:4`. Two methods of one `deftype`, identical evidence, one placed and one
not, is the cheapest possible controlled comparison, and four gated prints
inside `CloiureWriter.Fn.cuts` -- `PLACE`, `HITD`, `RAWD`, `FOUND`, `ADDC`,
`CUTD` -- took it to a single bit.

| | `more` | `chunkedMore` |
| --- | --- | --- |
| `places` for the method form | 89 exact | 125 exact |
| `places` for the `(let …)` | **90** (the body's line, wrong) | **126** (the body's line, wrong) |
| `places` for the init `(.next …)` / `(.chunkedNext …)` | 89 exact | 125 exact |
| `hits()` `solid` on the init | **true** | **false** |
| `raw` | 1179:89 firm, 1210:90, 1218:89 **firm** | 2212:125 firm, 2250:126, 2258:125 |
| cuts returned | 1178:89, 1215:89 | 2211:125, 2250:**126**, 2258:125 |
| emitted | head and `let` on 89, `or` cut to 90 | head on 125, `let` cut to **126** |

**Both `let` keys carry the wrong line.** The difference is that in `more` the
init is `firm`, so the floor pass -- `live[i]` is set only by a cut with
`cut[2] == 1` or a column, and any later non-firm cut above the running floor is
dropped -- removes the bogus 90 cut at 1210. In `chunkedMore` nothing after 2250
is live, so the bogus 126 cut survives and breaks the line.

## 2. Why the init is not firm, and why that is wrong

`firm.add(at)` in `cuts()` requires `solid && exact.contains(akey)`. The key
**is** in `EXACT` in both methods. `solid` is `hits()`'s fourth field, and
`hits()` sets it `Boolean.TRUE` on exactly one of its four branches -- the one
where the key occurs **once** in the rendered text:

```java
TreeSet<Integer> all = ... seconds.get(key);
if (all == null) {                       // unique occurrence
    out.add(new Object[]{key, at, line, Boolean.TRUE});
} else if (all.size() > 1 && at == text.lastIndexOf(key)) {
    out.add(new Object[]{key, at, line, Boolean.FALSE});
} else {                                  // position-paired
    ...
    out.add(new Object[]{key, spots.get(i), line, Boolean.FALSE});
}
```

`(.chunkedNext ^cloiure.lang.IChunkedSeq this)` occurs **twice** in the
`deftype`'s rendered text -- at `gvec.clj:87` inside `next` and at `:126` inside
`chunkedMore` -- with recorded lines `{87, 125}`, so it arrives through the
position-paired branch and comes back `Boolean.FALSE`. `(.next
^cloiure.lang.ISeq this)` occurs once and comes back `Boolean.TRUE`.

**So a placement lost the emitter's own record that its line is the form's own
row purely because the same text is rendered somewhere else in the same
form.** `solid` conflates two different facts: *this occurrence is certainly the
one the placement names*, which is what the uniqueness test establishes, and
*this line is the form's own row*, which is `EXACT` membership and is a property
of the key. The second does not depend on the first.

## 3. The rule

In the position-paired branch, the pairing is exact by construction when every
occurrence gets its own recorded line -- `skip == spots.size() - all.size() == 0`
-- because `spots` is ascending in position and `all` is a `TreeSet` ascending in
line, and the emitter is forward-only. That case is marked solid; the two
genuinely ambiguous cases keep `Boolean.FALSE`:

- the `all.size() > 1 && at == text.lastIndexOf(key)` collapse, which picks one
  occurrence out of several and names one line for it, and
- the `repeated(...)` path with `skip > 0`, where occurrences outnumber lines and
  the leading ones are matched by a text-window heuristic.

Three lines in `CloiureWriter.Fn.hits`.

## 4. Measured

| | class | differing | round-only | reference-only |
| --- | ---: | ---: | ---: | ---: |
| master `33aee7f3`, module decompile + `cljhalf.sh` | 2718 | **16** | 0 | 16 |
| `vecseq-rows` | 2718 | **16** | 0 | 16 |

**0 gained, 0 lost.** The rule changes **1030 distinct `firm` decisions** across
the 45 emitted files and moves the emitted text in **11**: `core.clj`,
`core_print.clj`, `core_proxy.clj`, `core/server.clj`, `genclass.clj`,
`gvec.clj`, `main.clj`, `java/process.clj`, `pprint/cl_format.clj`,
`pprint/pretty_writer.clj`, `test/tap.clj`. A thousand decisions and no class
moving either way is the reading that matters: the flag was not load bearing
anywhere else, and it was load bearing and wrong in `VecSeq`.

| | master | `vecseq-rows` |
| --- | --- | --- |
| `cljhalf.sh` | `class=2718 differing=16 round-only=0 reference-only=16 caused=0` | identical |
| `mass.py` | `classes=16 total-delta=1182` | identical |
| `cdelta.py` | `2 classes, extra 1, missing 1, net +0` | identical |
| `cljround.sh` | -- | `117 of 117, 100.00% inverted, **100.00% byte identical**, byte baseline 41: 41 match 0 newly differ, instruction baseline 6: 6 match 0 newly differ` |
| `shape.sh` | -- | `shape ok` on `CloiureWriter`, `CloiureBody`, `CloiureSugar` |
| `grep -rn 'getenv(' src` | 2 | 2 |

What it buys is one row. `cloiure/core/VecSeq` goes **3 wrong rows to 2**:

| wanted | master | `vecseq-rows` |
| ---: | ---: | ---: |
| `125:4` | `126:4` | **`125:4`** |
| `104:20` | `103:20` | `103:20` |
| `99:46` | `98:46` | `98:46` |

## 5. `core/VecSeq` has a preimage, and it needs both halves

The two remaining rows are the **form's head left at the end of the previous
line** -- the group `doc/tables/2026-09-09-lines-tail-19.md` names as the largest
and widest by risk. The emitted text is

```
98:  (+ i (.count ^cloiure.lang.IPersistentCollection s)) (recur (inc i)
99:  (next s))) i)))
...
103: (identical? this o) true (or (instance? cloiure.lang.Sequential o)
104: (instance? java.util.List o)) (loop [me this you (seq o)] …
```

against `gvec.clj:99`'s `(recur (inc i) (next s))` and `:104`'s
`(or (instance? cloiure.lang.Sequential o) (instance? java.util.List o))`, each
written whole on one line. A cut fired for the **sub-form** at the wanted line
while the form itself has no placement there.

Moving those two heads by hand -- two newlines, the file token-identical under
`tr -d ' \n\r\t'` with its line count preserved -- is the preimage the frame
asks for, and it was AOT'd on both trees:

| tree | `differing` | `core/VecSeq` |
| --- | ---: | --- |
| master | 16 | 3 wrong rows |
| master + the two head moves | **16** | 1 wrong row, `126:4` against `125:4` |
| `vecseq-rows` | 16 | 2 wrong rows |
| `vecseq-rows` + the two head moves | **15** (99.45%) | **byte-identical** |

So `core/VecSeq` is reachable, and it closes on the head hoist **and** this rule
and on neither alone. The head moves without this rule are worth **0**; with it
they are worth **1**. This change is a zero-cost enabling half, not a gain, and
should be merged with the head hoist rather than for its own number.
