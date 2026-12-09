# The line tier at 97, ranked by form: there is no second `defdirectives` (2026-09-08)

Master `f9c6c315`, `class=2718 differing=97`, `LINESONLY` 58 classes. Every row
the reference has and we do not -- **176 of them** -- attributed to its
`(source file, reference line)` and then to the top-level form that contains
that line, by scanning the shipped `.clj` for column-0 opens.

`defdirectives` was found this way and it was **one form, 130 rows, 30 classes**.
Nothing here is that shape.

## By form

| rows | classes | form |
| --- | --- | --- |
| 27 | 3 | `genclass.clj:135` `(defn- generate-class [options-map]` |
| 19 | 1 | `main.clj:207` `(defn ex-triage` |
| 10 | 4 | `cl_format.clj:1327` `(defdirectives` |
| 8 | 1 | `genclass__init`, no source line |
| 8 | 3 | `core_proxy.clj:48` `(defn- generate-proxy [^Class super interfaces]` |
| 7 | 1 | `cl_format.clj:401` `(defn- format-ordinal-english …)` |
| 6 | 1 | `pprint_base.clj:372` `(defn- pll-mod-body [var-sym body]` |
| 6 | 1 | `core.clj:7248` `(let [^java.util.Properties …` |
| 6 | 2 | `core.clj:4480` `(defn ^:private destmap*` |
| 5 | 1 | `gvec.clj:59` `(deftype VecSeq …` |
| 4 | 1 | `repl.clj:131` `(defmacro doc` |
| 4 | 1 | `cl_format.clj:1275` `(defn- format-logical-block …)` |
| 4 | 1 | `cl_format.clj:1773` `(defn- collect-clauses …)` |
| 4 | 1 | `reducers.clj:255` `(defn cat` |
| 4 | 1 | `core.clj:2795` `(defn filter` |

**46 top-level forms hold the 58 classes, and 42 of the 46 hold exactly one.**
One holds four -- the remains of `defdirectives` -- two hold three, one holds
two. The largest by rows, `generate-class`, is 27 rows in 3 classes.

## By file

| rows | classes | file |
| --- | --- | --- |
| 36 | 14 | `cl_format.clj` |
| 28 | 4 | `genclass.clj` |
| 25 | 11 | `core.clj` |
| 25 | 4 | `main.clj` |
| 8 | 3 | `core_proxy.clj` |
| 8 | 1 | `genclass__init` |
| 7 | 2 | `pprint_base.clj` |
| 6 | 2 | `gvec.clj` |
| 6 | 3 | `dispatch.clj` |
| 5 | 3 | `core_deftype.clj`, `core_print.clj` |
| 5 | 2 | `repl.clj` |

Even the densest file, `cl_format.clj`, is 14 classes over eleven forms.

## Rows per class

| rows | classes |
| --- | --- |
| 21, 19 | 1 each -- `core$generate_class$emit_forwarding_method__1`, `main$ex_triage` |
| 8, 7 | 1 each |
| 6, 5 | 2 each |
| 4 | 8 |
| 3 | 9 |
| 2 | 11 |
| 1 | 18 |
| 0 reference-only (our-only rows alone) | 4 |

**46 of the 58 classes carry four rows or fewer, and 29 carry one or two.**

## What this settles

The front has **no concentration left by form**. Closing the 43 classes that 98%
needs cannot come from finding another form: it would take about forty separate
rules, one per form, on populations of one to four rows.

So the only route large enough is a **mechanism** that reaches many one-class
forms at once. The tier's own split names the only such mechanism on it -- 134
of the 259 disagreeing rows are within three lines and belong to the two
`lineAt` readings -- and **all three offsets that could express it are refused**:
the tie-break at a shared offset stays `>= at` (first-row-wins is 0 gained, 7
lost), the offset asked about stays the range start (own-offset is 0 gained, 16
lost), and `lineOf` already reads the invoke (29 of 297651 sites, 28 of them in
classes that already match).

What that mechanism wants is not another offset but a different kind of
evidence: **which of the rows inside a form's bytecode range belongs to the form
itself**, which the `LineNumberTable` does not record and no offset is a proxy
for. Until something supplies that, the line tier is 46 single-form questions.
