# Whole-program summaries of the unit store: a design

Status: a design with measurements, 2026-12-22, branch `store-summaries-design-1222` from `unit-stores-1222` (8a10d1374).
**Nothing was built**; no file under `arbace/`, `go/`, `bin/` or `test/` changed. The user ruled the summaries for after the
present goal: first the final proofs, then the store on, then this. The decisions (§8) are the user's; none is ruled.

It follows SPEC §39 (the store as built) and §39.11 (the plan of the summaries, CR6-S7 to S26). It keeps §39.11's rule, no
analysis reads another unit's body, and its table of the analyses A1 to A13. What is new: where a second run's time goes with the
store **warm**, which moves the order of the work, and the interface in the terms of the store that was built. Where the two
differ (§4.6) this one was written later, with the store at hand.

## Summary

- **At C's stages the summaries are the second thing to do, not the first.** With every function kept, cgo's stage still takes
  18.4 of 25.0 s (31 functions), c2r's 47.0 of 45.3 (musl's regcomp.c: the store saves nothing). Nearly half of that is **the same
  walk made again**: c2r lists every operation of the unit 267 times and walks it with the parents 763 times; cgo searches the
  whole package nine times for one name. One index a run ends it, and needs no store.
- **An edit that adds a line makes every later function again** in cgo and c2r: the C reader's `:line` metadata is in the key as
  it stands. Of c2r-sxj.c's 43 functions 42 have another key after one comment line. A patched copy, which numbers those lines as the others
  are numbered, misses none.
- **The summaries are then worth a further 18 to 57% of what is left at a body or signature edit** (cgo about a fifth, c2r a
  third, native on bzip2 over half). They exist already in all but name: the census's facts, 1.4 to 2.5% of the unit's text, move
  for 0 or 1 of the 31 and 43 functions at a body edit, and for the new function and its caller when one is added.
- **Expected at a body edit, the stage alone** (computed, §5): cgo 17.4 to 7.5 s, then 5.3; c2r on regcomp.c 44.4 to 14.8, then
  12.6; native on bzip2 with musl 17.8 to 5.8. flatc has nothing to gain (0.8 of 2.7 s now), and the managed compilers have no
  whole-program fact: theirs is the printed text (8.1 of 13.4 s).
- **Outside the stage** lies as much again: loading the evaluated tools takes 21 s (cgo) and 33 s (c2r) a process, reading bzip2's
  unit 19 s. The first is SS-D4's; the second goes when the key travels with the unit (§4.1).

## 1. How it was measured

amd64, stage 0, one thread (`ARBACE_KERNEL_JOBS=1`), every namespace of the core **evaluated** from source. A probe on ARBACE_PATH
wraps the stages' functions and charges each its own time, less that of the wrapped functions it calls. In one process: the stage
without a store twice, cold, warm, then each edit through the store. **One run each, the host at a load of 20 to 40**: a
difference under a fifth says nothing. The text was compared for off, cold and warm (the same in every row
below but OCaml's library, not compared), not again for
the edits, which SPEC §39.8's judge compares on its own programs. The probe is not in git (the worktree's `.tmp/ss*`).

The programs: small, c-sample.c; middle, cgo-ops-arith.c (31 functions, printf from musl) and c2r-sxj.c (43); large, musl's
regcomp.c as an object of its own (40 functions reached, c2r), and bzip2 with musl's functions as a flat unit (246 with code, 6.3
MB of text, raised in 30 s). For the managed compilers the samples of SPEC §39.12 (at 92a823bcf), and OCaml's standard library (71
units, 7.6 MB lowered).

**Not measured**: a large program for cgo (native-sample.c's run is thrown away: two copies of it, started by mistake, wrote one
store), and flatc on bzip2 (stopped for the host's memory). Scheme's, Python's, JavaScript's and Haskell's compilers were measured
on their samples alone.

## 2. Where a warm run's time goes

Seconds of the stage, every unit kept. *Front*: raising to the structured dialect, the link, reading the library's nodes. *Walks*:
lists of all operations, searches of the whole package. *Facts*: what is computed of one function (or of one operation) without
the others. *Joins*: what is computed of all the facts. *Text*: printing, and cf2g's machine functions. *Store*: keys, digests,
reading entries.

| stage, program | units | off | warm | front | walks | facts | joins | text | store |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| cgo c-sample | 4 | 6.2 | 3.5 | 0.2 | **2.0** | 0.2 | 0.1 | 0.8 | 0.3 |
| cgo cgo-ops-arith | 31 | 25.0 | 18.4 | 1.7 | **8.6** | 1.8 | 0.4 | 3.6 | 2.3 |
| c2r c-sample | 4 | 0.9 | 0.7 | 0.0 | 0.2 | 0.1 | 0.1 | 0.2 | 0.1 |
| c2r c2r-sxj | 43 | 6.1 | 6.7 | 0.3 | **3.3** | 1.3 | 0.6 | 0.4 | 0.9 |
| c2r regcomp | 40 | 45.3 | 47.0 | 3.0 | **21.8** | **10.4** | 4.1 | 3.1 | 4.7 |
| flatc c-sample | 8 | 0.22 | 0.06 | | | | 0.00 | 0.02 | 0.03 |
| flatc native-sample | 59 | 2.7 | 0.6 | | | | 0.04 | 0.1 | 0.4 |
| native c-sample | 4 | 0.34 | 0.26 | | | 0.06 | 0.00 | | 0.2 |
| native native-sample | 56 | 5.2 | 3.2 | | | 1.3 | 0.1 | | 1.9 |
| native bzip2 | 246 | 38.5 | 18.6 | | | **7.3** | 0.5 | | **10.7** |
| managed OCaml's library | 71 | 52.2 | 13.4 | | | | 0.00 | **8.1** | 5.2 |

- **The walks** are not the analyses. `k/all-ops` makes a path's text for every operation, and most of its callers drop it. On
  c2r-sxj.c one `all-ops` and one `census/walk` of the whole unit take 0.30 s; the stage's take 3.3. In cgo `uses-sym?` searches
  the package for one symbol, 0.6 s each time, nine times; `wide-decls` and `marked?` go over it again.
- **The store's own cost** is up to half its digest (5.0 of 10.7 s on bzip2, 0.5 of 2.3 at cgo): SHA-256 of 6.3 M characters takes 1.1 s, of which 1.06 is the evaluated search
  for a lone surrogate, character by character, and 0.03 the bytes and the digest.
- **The joins are cheap**: the rungs, reach, the V set, the link and the layout are at most a tenth of a warm run, and part of
  that is walks of bodies still.
- **The managed compilers** read no other unit. A warm run prints every kept package from its forms again (410,698 forms for
  OCaml's library) and writes it.

**Before the stage**, which no summary changes:

| | seconds |
|---|---|
| a process that loads flatc, native, cgo, c2r and ends (GOMEMLIMIT=2GiB; 1.1 s with nothing loaded) | 3.7, 4.4, 21.8, 33.9 |
| reading and checking the C: c-sample, cgo-ops-arith, regcomp | 1.2 to 1.7, 2.6 to 4.0, 12 to 16 |
| reading the flat unit's text: native-sample, bzip2 | 1.7 to 2.0, 19.0 |

## 3. The facts, one by one

What each reads of a unit, whether it is a join over what each unit says of itself, what moves it, and its size. *Join* means a
summary a unit and one cheap fixpoint; *body* means it needs bodies as it is written today.

| fact | reads of each unit | join? | moved by | size |
|---|---|---|---|---|
| the census: rungs, causes, statics' classes (cfacts) | callees, causes, each static's uses and how; an initializer's addresses | **join**, today's code but for `:ops` | a callee or a cause more or less; a static whose address leaves | 420 characters a function (measured, with its references) |
| c2r's reach, the address-taken set, nested frames' reentry | functions and objects named | **join** | a reference more or less | in the above |
| c2r's `static-muts`, `va-names`, `own-abort?`, asm's volatile operations | statics written or let out; names of va_lists; whether abort is named; its asm statements | **join**, a union | that set | a few names |
| c2r's `escapes` | where a tagged value goes inside the function | **join** once made per function: a tag never leaves by a call's argument today | the function's flow | a set of [TAG :return, :global, :atexit] |
| c2r's V set, structs, statics' order | the printed function's callees, whether it has an unsafe block, the statics by first read | **join**; the entry of the function holds them already | the function's Rust | in the entry |
| cgo's plain set, Go variables, `needs-t` | whether a function raises, under the answers of the others | **body** (a raise is made again a turn); a join after CR6-S14's split | a cause that depends on a callee | conditions, a few names |
| cgo's helpers, structs and wide constants used | the symbols its Go names | **join**, a union, off the **output** | its Go text | a set of symbols a declaration |
| the names taken (`:gname`, `:rname` read whole) | every function's name | no fact: a question asked too widely (§4.4) | a function added | |
| flatc's link | which statics are thread-local, which functions have code; the indices | **join**, built (the key's facts, the marks) | a static's `:ro`; code gained or lost | in the key |
| native's `unit-callees`, `unit-wrets`, aliases, `fnrefs` | its frame, its wide yields or the callee they come from, the functions it takes the address of | **join** | its frame, its return, its address taken | 200 characters a function (SPEC §39.11.6) |
| native's image: layout, reach, symbol names | statics' sizes; references | **join** in program order; the indices in the code are not (CR12-P76 (b)) | any insertion | the link |
| the managed compilers' tables, OCaml's closure | the dialects' tables; the units named | the tables are no unit's: they stay in the key. The closure is a **join**, built (`.unit`) | a table's edit; a unit named | 121 characters a unit |

**Do the summaries stand still?** The census's facts with the function and object references, off c2r-sxj.c (43 functions) and
cgo-ops-arith.c (31):

| edit | c2r-sxj: moved | cgo-ops-arith: moved |
|---|---|---|
| a body | none | conv_negative, itself, by its count of operations alone (`:ops`: `+ 1` is one more), which no analysis reads |
| a signature | add3 and its three callers | main, the caller |
| a static's initializer | none | none |
| a function added and called | it and its caller | it and its caller |
| a line added | none | none |

The size is 17,968 of 708,265 characters and 13,061 of 915,396.

## 4. The interface

### 4.1 A unit's own key, made once, and it travels

Today each stage walks a unit to write its text, hashes it, and looks up. The front that makes the unit makes its **own key**
instead: the SHA-256 of `store/text` of the unit in its own numbers (§39.6), its lines counted from its first, metadata's lines
too. It is held beside the unit, `{:unit NAME :own SHA :line L}`. Every stage's parts name `[:own SHA]` (the store takes `[:sha
D]` now), so an unchanged unit is hashed once a run for all stages. A flat unit whose file is held a unit at a time (CR6's
`split`, the link's list) need not even be read: a later stage wants of an unchanged unit its key, its summary and its entry. That
is the 19 s of bzip2.

### 4.2 The summary's entry

`(store/open "summary-cfacts")`, a stage like the others: the code, the switches and the stamp are the store's (§39.2), the parts
one, `[:own SHA]`. The value:

    {:unit "conv_ptr" :callees #{"printf" "cmp_ptr"} :machine #{} :p2 #{} :p3 #{...} :statics #{...} :static-fates [...] :fn-refs [...] :obj-refs [...]}

It is an entry **of its own, beside the results**, not a field of them (SS-D2): a raise's entry is found by the answers of the
present program, and those come of the summaries, so the summary must be had first. Its rules:

- It is a function of the unit alone. The stage gets the unit, no program, so nothing else can be read: a summary asks no
  questions.
- It holds what a join or a consumer reads, and no more. `:ops`, places and lines are out; one such field costs the cutoff at
  every edit, as `:ops` shows.
- It names other units by name, never by a number. A **name with two bearers** (two files' static functions of one name) is the
  front's to tell apart, as CR6-Q-D4 has it.
- An operation its rule does not know gives `{:refused WHY}`, and every join has a top for it: an unknown callee may do anything.
  Absent is never taken for harmless.

### 4.3 The join

`(join SUMMARIES)` runs whole, each run, over all the summaries, and is **not stored** (CR6-S20 stored it by component): its cost
is that of the joins of §2 less their walks, and a stored one would be one more thing that can go stale. Its result is maps by
name, among the program's facts: `:rung {f :P2}`, `:callees`, `:static-class`, `:reached`, `:muts`, `:taken`, and native's
`:frame` and `:wret`. Two rules: a greatest fixpoint (the plain set, P3) starts from all and only removes, a least one only adds,
so neither depends on the order of the units; and a name with no summary is top.

### 4.4 Who depends on what

A unit's result depends on its callees' **joined facts**, not their bodies, and the store asks and records which (§39.3): nothing
is declared (against CR6-S9). An entry's questions are the list:

| consumer | of itself | of a unit it names | of the whole |
|---|---|---|---|
| cgo's raise-fn | rung, needs-t, frame | a callee's type, plain, needs-t; a static's Go variable and type; a record's layout | whether one name is taken |
| c2r's translate-fn | rung, frame, escapes | a callee's type and GNU attributes; a static's type, mut or not | the same |
| native's emission | frame, wret, aliased | a callee's frame, wret, native or not; through a pointer: those of every function whose address is taken | |
| flatc | | thread-local or not, code or not | |

**A question must be as narrow as the need.** Three that are not make every function again when one is added: cgo's `:names`
starts as the set of all `:gname`'s names (cgo.ae:3725, 3761) and c2r's `taken` as all of `:rname`'s, where a name's choice needs
"is NAME taken?" asked of each candidate; and `:gvars` answers with a static's declaration, initializer and all, so that `counter
= 7` made 8 raises main again. The statics' type and their initializer are two facts.

### 4.5 Early cutoff

It needs no graph of what depends on what. After an edit: the changed unit's own key misses, so its summary is made; the join
runs; every unit asks its questions of the new facts. An answer that is the same has the same digest, and the unit is kept. So a
body edit whose summary is the same remakes one unit at every stage, and a rung that moves remakes the callers that asked for it,
and theirs only if their own moves. What is paid for every unit is the lookup, not the work: about 3.6 ms an entry (cgo-ops-arith:
2.3 s of store over 641 lookups, evaluated).

### 4.6 Against §39.11

| §39.11 | here | why |
|---|---|---|
| a consumer declares what it read (CR6-S9) | it is asked | built so (CR6-S1); a declaration goes stale |
| the unit's by-name key (CR6-S24) | the own key of §4.1 | cgo and c2r have no by-name key; one digest serves every stage |
| a component's join stored by digest (CR6-S20) | joined whole each run | the joins cost little, and it is one key fewer |
| first the census's summary, then escapes, then cgo's split (US-D7) | first the walks and the keys, then the summaries; the split last or never | §2; SS-D1, SS-D3 |
| the whole form kept as the oracle (CR6-S10) | kept | §4.7 |

### 4.7 How a wrong hit is judged

1. **The summary**: ARBACE_UNIT_STORE_CHECK=1 makes each kept summary again and compares (§39.1's check, nothing new).
2. **The join**: `:whole`, today's analysis over the bodies, against the join over the summaries, equal as data. In the judge
   always; in ordinary runs under CHECK.
3. **The consumer**: as built, the unit made on the program's own facts and compared (CR6-S2 (c)).
4. **Rows that renumber**, each with the units to be made again **named**, so that one too many fails as one too few does: a line
   more, a local more, a string more, a function more before the others, two functions exchanged. The first and the fourth are the
   ones that fail today.
5. **Mutants, each to be caught by 2 or 3**: a callee left out of the summary; a static's fate `:ok` where its address leaves; an
   unknown callee taken as P3; a summary kept under a moved key; the join stopped one turn early; a question of a callee's rung
   left unasked.

### 4.8 Prior art

From memory where no path is given; the entries of doc/DEFINITION-HASH-SURVEY.md §3 have their sources there.

| | its mechanism | taken here, or not |
|---|---|---|
| LLVM's ThinLTO | a summary a module holds each function's linkage, size, calls and references by GUID; a serial "thin link" joins them (dead symbols, imports, read-only globals); each backend's cache key holds its module's hash, those of the modules it imports from and the decisions of the index | **the shape of §4**: summary, one cheap serial join, units keyed by the joined decisions. Its read-only global is c2r's `static-muts`. Its import copies bodies, so an importer's key holds the imported module's hash; the passes' inline (A8) is the like, and stays keyed by the callee's body |
| rustc's red and green queries | a graph of queries kept from the last run; a node is green when its inputs' fingerprints are | the fingerprint of an answer, and cutoff by it. Not the graph: our questions stand in the entry |
| Salsa | queries memoised by revision; a value recomputed and equal is "backdated", so its readers are not run | the same cutoff, for a process that lives on; ours starts new each time |
| Go's export data | a package's importers read its exported declarations, inlinable bodies and each parameter's **escape tag**, not its source; `cmd/go` keys a compile by its dependencies' content IDs (go1.27.1, src/cmd/go/internal/work/exec.go:434) | the tag is §3's row of `escapes`: `leaks`, the least dereferences from a parameter to the heap and to each result (src/cmd/compile/internal/escape/leaks.go), joined bottom up by component. Go's key is the whole package's content: coarser than asking |
| Unison | a definition's hash holds its references' hashes | not taken: every dependant's key moves with a body (measured for c2j: a median of 118 units a commit against 4 by late bound keys, §2.5) |

## 5. What it would win

Computed from §2's rows, not run. **now**: measured, the store warm but for the edit. **S0**: the walks once (0.30/3.29 of c2r's,
the ratio measured on c2r-sxj; cgo's nine searches as one) and the digest without its evaluated loop. **S1-S2**: the facts of the
units that moved alone. **text**: cf2g's machine code only for functions left to the machine, and c2r's Rust text kept a function.
Seconds of the stage.

| stage, program | change | off | now | made again | S0 | S1-S2 | text |
|---|---|---:|---:|---:|---:|---:|---:|
| cgo cgo-ops-arith | a body | 25.0 | 17.4 | 1 of 31 | 9.4 | 7.5 | 5.3 |
| | a signature | | 22.9 | 2 | 11.9 | 9.8 | 7.9 |
| | a static's initializer | | 22.3 | 1 | 11.7 | 9.7 | 8.0 |
| | a new function | | 33.1 | **all** | as a body's, and 2 units | | |
| c2r c2r-sxj | a body | 6.1 | 6.7 | 1 of 43 | 3.9 | 2.5 | 2.0 |
| | a signature | | 6.6 | 6 | 3.7 | 2.6 | 2.3 |
| | a static's initializer | | 6.0 | 2 | 3.3 | 2.1 | 1.8 |
| | a new function | | 9.9 | **all** | as a body's, and 2 units | | |
| c2r regcomp | a body | 45.3 | 44.4 | 1 of 40 | 24.7 | 14.8 | 12.6 |
| | a signature | | 44.9 | 2 | 26.9 | 17.6 | 14.7 |
| | a static's initializer | | 65.3 (13.7 of them inside the store's lookups, 0.3 when warm; not explained, so no forecast) | 2 | | | |
| | a new function | | 70.6 | **29 of 41** | as a body's, and 2 units | | |
| native bzip2 | a body | 38.5 | 17.8 | 1 of 246 | 13.6 | 5.8 | |
| | a frame | | 18.4 | 1 | 14.0 | 6.1 | |
| | a static's initializer | | 18.2 | 0 | 13.8 | 5.8 | |
| | a new function | | 38.9 | **87**, by their indices | 34.4 | 29.2; as a body's with relocations (US-D4) | |
| flatc native-sample | any of the four | 2.7 | 0.6 to 0.8 | 0 or 1 of 59 | 0.5 to 0.6 | | |

- c-sample (4 functions) stays where it is or gains a second (cgo: 4.4 to 1.8): the store is for programs of tens of functions.
- **"A new function" and "a line more" are the ordinary edits**, and are the two the store fails on now. The line's cure was tried
  on a patched copy: 43 of 43 keys of c2r-sxj.c the same, 3 of c-sample.c's 4 (why main's moves was not found). The new function's
  cure (§4.4) was not tried; "2 units" is the rule's expectation.
- **A whole process gains less**: for cgo-ops-arith's body edit 21 s of loading and 3 of reading stand before the stage's 17.4, or
  its 5.3.
- **Managed**: a kept unit's Go text held in its entry would save about 8 of 13.4 s on OCaml's library, and an edit makes one unit
  again as now. Not a summary; it goes with CR6-S28 of SPEC §39.12, which is on managed-units-1222, not in this base.
- These are evaluated programs' times. Compiled, all of them shrink, not in one proportion (doc/DEFINITION-HASH-SURVEY.md §14.11
  has one loop at 4.7).

## 6. The slices

unit-stores-1222 took 4.6 hours by the clock for four stages (15:51 to 20:29 UTC): 2.3 to the first hand-over, 2.3 for the
review's round, on a loaded host. The hours below are an agent's by that measure, a review's round included.

| slice | what | first failing fixture | hours |
|---|---|---|---|
| **S0a** the keys | metadata's lines numbered; names asked one by one; a static's type apart from its initializer; the surrogate's search in the encoder | unit-stores' row "a line more" on c2r-sxj.c, to make 0 again: makes 42. "A function more before the others", to make 2: makes all | 2 |
| **S0b** the walks | c2r: one index of the unit's operations with their parents, handed to the analyses; cgo: each declaration's set of symbols, kept in goprint's entry | a count of whole walks a run, in unit-stores' c2r and cgo rows: at most 2; today 267 and 763 calls (regcomp, warm), 9 searches (cgo). Text the same | 3 |
| **S1** the census's summary | `summary-cfacts`, the own key, the join; the census, reach and the references of cgo and c2r read it | a body edit computes the facts of 1 function: today 43 | 3.5 |
| **S2** c2r's other facts | escapes a function, static-muts, va-names, own-abort, asm; the Rust text kept a function | the same count for `escapes`; the mutant "its address does not leave" caught by `:whole` | 3 |
| **S3** native | frame, wide yields, references as a summary; the unit's key and summary without its text read | bzip2's body edit: `callee-frame` computed once, today 246 times | 3.5 |
| **S4** cf2g for the machine's functions alone | the plain ones' machine code is made and dropped now | its call count on an all-plain program: 0, today 31 | 1.5 |
| S5 cgo's split (CR6-S14) | raise-fn's conditions | a cold run's raises: 2 a function, today 3 | 5, after SS-D3 |
| S6 relocations in native's code (US-D4) | CR12's | bzip2 with a function more: 2 made, today 87 | not judged here |

In that order: S0a and S0b need nothing of the rest and stand alone if the work stops there; S1 before S2 and S3, for the own key
and the join. S0a to S4: about 16.5 hours; S0 alone 5, for the larger half of the gain at C's stages.

## 7. Risks

- **A summary short of a fact** gives a wrong program, not a slow one, and no unit's own check sees it: its consumers ask the
  joined fact and get the wrong answer the same way twice. Only `:whole` sees it (§4.7, 2). So `:whole` may not be deleted as dead
  code, and must not share the summary's functions where it can be helped.
- **A narrower question can be too narrow**: "is NAME taken" depends on the candidates tried, in their order. They are all asked,
  each a question, so it holds; an entry just gets longer. The mutant leaves one unasked.
- **The index in c2r** is shared by analyses that walk in different orders (`all-ops`: forms; `walk`: with parents). Names are
  given by the first seen, so an index in another order moves the Rust. The judge's texts would show it.
- **c2r.ae and cgo.ae are where every branch of the core writes.** S0b touches many of their lines: on its own, right after the
  merges, landed in a day.
- **The measure**: one run each on a loaded host. The slices' fixtures count calls, not seconds, for that reason.

## 8. Decisions for the user (not ruled)

- **SS-D1. The order.** (a) S0 first, the walks and the keys, then the summaries; (b) the summaries first, as US-D7. *Recommended:
  (a)*: at a body edit S0 takes regcomp's 44.4 s to about 25 and cgo's 17.4 to about 9, without a new kind of entry, and it is
  what keeps the store alive after an ordinary edit.
- **SS-D2. Where a summary lives.** (a) an entry of its own under the unit's own key, one stage an analysis; (b) a field of the
  unit's result. *Recommended: (a)* (§4.2): (b) is found only by answers that need the summary.
- **SS-D3. cgo's split of raise-fn (US-D3).** (a) build it now; (b) leave the loop, since the store takes its later turns; (c)
  drop it. *Recommended: (b)*, against §39.11's (a): with the store on it saves at most 62 of 641 lookups, well under 1 s of
  cgo-ops-arith's 17.4 (computed), and it is the riskiest slice. It pays in a cold run alone (4.4 s of raises without a store).
- **SS-D4. The loading of the core's tools.** (a) leave it; (b) an executable with the core's namespaces compiled in, as the tools
  of the gate are; (c) one process that takes many programs, as the sample drivers do. *Recommended: (b), as a slice of its own
  after S0*: 21 and 33 s a process are more than any stage's gain on these programs. What it costs the build was not looked at.
- **SS-D5. When a summary may be trusted by default.** (a) one kept entry of sixteen made again in ordinary runs, and `:whole`
  compared in the gate's row; (b) the check on demand alone. *Recommended: (a)*, as j2g's classes (DH3-D13); a wrong summary is
  the fault the consumers cannot see.
