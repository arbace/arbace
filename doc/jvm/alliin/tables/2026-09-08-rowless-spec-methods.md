# Spec methods with no LineNumberTable row of their own (2026-09-08)

Every `deftype`/`reify`/`defrecord` method that `CloiureForms.specs` emits, whose
`LineNumberTable` holds one row or none, and whose own code constructs a nested
Cloiure class. Taken from `javap -p -c -l` over `build/modules/alliin.cloiure`
at master `e3a76acb`; the spec order itself is a `SPECDUMP`-gated print in
`CloiureForms.members` over a whole-module decompile, 65 group lines across 29
classes.

`bodyLine` returns `-1` for each of these, so `regroup` carries the previous
method's line forward and the spec is emitted beside its class-order neighbour.
`specLine` gives it the `formLine` of the class it constructs.

| class | method | rows | constructs | formLine | inherited | moves |
| --- | --- | --- | --- | --- | --- | --- |
| `cloiure/core/Vec` | `iterator` | `line 169: 0` | `Vec$reify__2` | 425 | 216 | **yes** |
| `cloiure/core/Vec` | `listIterator` | `line 169: 0` | `Vec$reify__1` | 470 | 467 | no |
| `cloiure/core/Vec` | `containsAll` | `line 169: 0` | `Vec$fn__2` | 435 | 434 | no |
| `cloiure/core/reducers/Cat` | `coll_fold` | `line 230: 0` | `Cat$fn__1` | 249 | 241 | no |

`reducers/Cat` is byte-identical against the reference and stays so -- its
emitted file does not change, because 249 is already past the 241 it inherited.
That is the whole of this rule's exposure to the constant-ordering bound.

## The rowless methods a nested class cannot reach

The same dump lists 30 further spec methods with `bodyLine <= 0` and no nested
class to take a line from -- `remove` 4, `deref` 4, `add` 3, `withMeta` 2,
`set` 2, `seq` 2, `meta` 2, `count` 2, `addAll` 2, and `toArray`, `subList`,
`size`, `retainAll`, `removeAll`, `reduce`, `listIterator`, `length`,
`containsAll`, `cons`, `clear` once each. Each is a field read or a bare
`throw`, so it writes no row and constructs nothing; nothing recoverable names
its source line, and each stays where its class-order neighbour puts it.
