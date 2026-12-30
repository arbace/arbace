# The forwarding copies of `dynCore`: a design on paper

2026-12-26, kuser-1226. Nothing is built or changed; for after the final proofs. Nothing here is ruled. Measured on the stage 0 of 2026-12-19
(849,113,248 bytes) by reading its function table; what is estimated says so.

## What they are

`arbace.j2g.dyn/sub-forms` writes a Go type `DynSub_C` for each of the 183 classes a proxy or a class of Java forms may extend
(J2G-SPEC §5.12): C's struct and a `dynCore`, both embedded. `dynCore` has a Go method for each slot of the world's interfaces (4,327)
and each marker `Is_J` (1,302). Our generator writes these once (SZ4); **gc** then writes one more function for each promoted method of
each type, since a type's method table needs an address that takes *that* type's pointer. Each is this alone (`(*DynSub_Throwable).CompareTo_O__I`):
spill, `TESTB AL,(AX)`, `ADDQ $0xa8,AX` (where the core lies in this struct), `JMP (*dynCore).CompareTo_O__I`. The linker keeps all, since a
kept interface type keeps the methods of its names on every kept type. SZ4 met 18 types of 1,300 methods; now it is 183 of 5,650.

| of 1,033,368 copies | bytes |
|---|---:|
| code | 34,754,976 |
| function records and their index | 99,200,544 |
| names | 64,385,156 |
| 16 bytes each in the types' method tables (by the format, not measured) | 16,533,888 |
| **all** | **214,874,564, a quarter of the file** |

The markers are 237,893 of them, 47 MB. The classes' own methods (5,554, 2,038 names, 1,488 of these not in the core) are real code and aren't counted.

## What must stay

- `x.(J)` must hold for an object of a run-time class for each J of the world, and its methods must reach the slots: jrt's and the translated code's
  calls are Go interface calls. This alone needs the copies.
- Reflection doesn't: jrt's members call through a generated `C_invoke` that converts to J or `C_I`, and find slots by name (`dynSlots`, `dynOwn_C`,
  `dynCfSupers_C`, `dynCfCtors_C`, ...). These tables stay as they are. I found no Go reflection over a `DynSub_C`'s methods in `go/arbace/jrt`
  (its one `MethodByName` asks for "Load").
- Each of the 183 classes keeps its full proxy behaviour, program interfaces included (the user, 2026-12-02): neither fewer classes nor fewer slots.

## The ways

**A. An interface assertion that answers the core.** `J_Cast(x)` gives `&x.dynCore`; only one type has the methods. Refused here: a reference would then have
two Go values, the object and its core, and Java's `==` is Go's equality of interfaces. Each conversion from J to Object, each comparison, map key and
type switch, in all translated code and in jrt by hand, would have to go back through `Self`.

**B. One type, the superclass by a table (recommended for a trial).** `Dyn` for all: header, `dynCore`, and `Sup`, a pointer to a C struct of its own allocation in place
of the embedded one. Its methods: the core's 5,629, the 1,488 names the classes add, and `Self_X` for each class and its superclasses, which answers from `Sup`. An unset
slot of a class's method finds C's implementation in the class's table (`dynCfSupers_C` has it already, by boxed arguments; a typed one would be faster).
One object stays one Go value. What it asks:
1. `x.(C_I)` then holds for *every* run-time object, so classes need the nominal check that interfaces have (`DynImplements`, behind the header's flag): in the
   generated `C_InstanceOf`/`C_Cast` and catch clauses, and by hand in jrt and j2g's templates: 566 assertions to a class's interface, 228 of them to one of the 183, each to be read.
2. `Sup`'s struct has a header of its own that must never be used: identity hash, monitor and dynamic flag are the outer one's. Code that goes from `*C` to the header is to be listed.
3. Two classes of the list whose methods have one Go name and two signatures: the generator must refuse them by name (not counted yet).
4. Speed: a load and an assertion more for a field of C in a run-time object, an allocation more for each, a table's call for an unset method. To be measured on
   exceptions, on proxies of `Writer` and on interpreted classes extending `HashMap` and `InputStream`.

**C. The linker folds them.** Copies with the same stack shape share one record and one name: up to 163.6 MB (records and names) without touching the semantics, code and method tables
stay. It changes Go's linker, which is pinned (`seed/goroot.sha256`), and saves nothing at compile time. A decision about the toolchain, so the user's.

**D. No marker where none is needed.** In the closed world a marker says something only where a class has all of J's methods without implementing J. j2g could leave the others out:
up to 47 MB, less what must stay (not counted). It goes with any way; a program added later (split builds) can make a left-out marker needed, so it needs a check at its build.

## Expected

| | the file | package `lang` compiled |
|---|---:|---|
| today | 849 MB | 2.37 GB with its 183 types and DWARF, 0.19 GB without either (J2G-SPEC §4.2); a split program's shards, 0.9 GB each, are the same copies |
| B | about 634 MB (estimate: less the copies, the new methods and the 5,554 old ones within 2 MB of each other) | near the 0.19 GB (estimate) |
| C | about 685 MB (estimate, at best) | as today |
| D | 802 MB at best | a fifth less of the copies |

The gain of B at the build may outweigh the file's. Memory at the prompt changes little: the copies are hardly ever read.

## The first step, if it is wanted

B on `test/programs/split-proxy` alone, behind a switch of j2g: the size, the four speeds above, and the suites of proxies and of Java forms. Controls: a cast of a proxy of `Writer` to
`Reader` must throw ClassCastException, and `System.identityHashCode`, `synchronized` and `WeakReference` on an object of a class extending `HashMap` must agree on one object.
Then jrt's 228 assertions, then the whole world. Stop if an unset method of an interpreted class costs more than twice today's.
