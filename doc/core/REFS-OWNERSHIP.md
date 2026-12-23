# Owned pointers: the Box rung's design (refs-own-design-1222)

A design, nothing built (refs-own-design-1222, 2026-12-22). **The user's ruling** (relayed in the slice's brief): pointers that
may name one object become `&Cell<T>` in Rust in this goal (built: SPEC §15.7.2 at `d48acba731`); owned fields (`Box`) are a later
stage of their own; Go is unchanged. This document prepares that later stage: what holds pointer parameters back today and where
their objects come from (§1), the form each origin takes (§2, one real program written both ways), the facts cfacts lacks (§3),
what breaks (§4), and the slices with their decisions (§5). Every decision here is a proposal, **none is ruled**.

**Bases.** cfacts at `f30c66f18` (cfacts-1222 after its review; `doc/core/SPEC.md` §15.7.1 there, line 4508), c2r's references
at `d48acba731` (refs-rust-1222; §15.7.2, line 4684), cgo's at `9c4374fcfb` (refs-go-1222's step 2), main at `a762fd571`. main
holds none of the three yet, so the SPEC lines cited are those of `d48acba731`'s `doc/core/SPEC.md`, which holds both sections.

## 0. In short

- Over the 69 corpus programs read (CompCert-3.6's `test/c`, benchmarksgame's C, a sample of the others), cfacts gives a
  pointer parameter a shape for **40 of 283** and Rust can borrow **29**. Of the **254 held back for Rust**, **69** take an
  object of the heap or a pointer read from a structure (§1.4), **43** are `main`'s `argv`, **104** are objects cfacts already
  names (a local, a static, a literal) and stopped by the function's own uses, **8** are read from a static, and **30** have
  no call or no object.
- What stops the heap's 69 is one rule, PP3 (`:source`, a pointer read from memory, §15.7.1 line 4625): **31** directly, the
  rest behind it (`:from-parameter`, `:stored`, `:reassigned`, `:retyped` at `free`). Turned off as the mutants turn it off,
  **33 of the 34** `:source` parameters of the corpus take a shape and all 33 are borrowable (§1.6): the corpus's shaped
  parameters would go from 40 to 84. **The owner is the missing fact**: who holds the allocation while the call borrows it.
- The corpus allocates little: 65 allocation calls and 45 frees in 69 programs, 28 of which allocate at all; no arena; 4
  programs with a self-linked structure that the heap fills (the three binary-trees, lists.c) and two with lists of their own
  (chomp.c, knucleotide.c). The Box rung is a small rung by count and a large one by facts: ownership is a whole-program
  question, the parameters' shapes are not.
- binarytrees.c written both ways (§2.2): Go ran on the VM with the pinned Go, 254 bytes equal to gcc's record (sha256
  `a5814ed8…`), which ci's AOT run passes; the Rust waits for main's rustc (`.tmp/own/for-main/`, §2.2).
- Five slices (OWN-S1..S5, §5.2), about **13 hours** in all by what refs-rust and refs-go took; five decisions (OWN-D1..D5,
  §5.3).

## 1. Counts

### 1.1 What was counted, and how

**The lists** (356 programs, the scratch `.tmp/own/all.tsv` of the slice): the **corpus**, 70 programs: CompCert-3.6's `test/c`
(24), benchmarksgame's C programs (29) and 17 of the refs-go review's sample (mir 3, cxgo 1, tcc 1, torture 6, ci-run 6), every
one an id of `test/c`'s checks (`test/c/check-linux-amd64.edn`), read from ccorpus2 v1.6.0 (`modernc.org/ccorpus2@v1.6.0/assets`);
and the **fixtures**, 286: `test/core/kernel`'s c2r and cgo fixtures (171, 14 of them object-*), the cfacts review's programs
(`test/core/kernel/cfacts-review/`, 88), the rungs' C (`test/core/kernel/rungs/c/`, 8) and the references' own (19, among them
refs-go's six `cgo-refs-*.c` of `aeb372651d`). Fixtures are written to exercise the analysis, so the corpus is the measure; both
are given. Two programs are not read and count nowhere: `test/core/kernel/object-decls.c` (read error at 28:8, a fixture of the
object tier read here with the C reader's options) and benchmarksgame `nbody-4.c` (`<immintrin.h>`).

**Three runs** on the VM, each under `bin/heavy-lock` with `HEAVY_MEM_GIB=8`, `taskset -c 0-3`, two threads, `ulimit -v
8388608`, on stage 0 with `ARBACE_PATH` over an overlay of `d48acba731`'s `arbace/` and `test/core/`:

| run | what | UTC | rc |
| --- | --- | --- | --- |
| 1 | cfacts' own count, `arbace.kernel.cgo.census ptrs ROOT all.tsv 2` with `CGO_CENSUS_FNS` (every parameter's row) | 21:07:09-21:11:12 | 0 |
| 1 | the origin probe (below), first version | 21:11:12-21:15:44 | 0 |
| 2 | the origin probe, final (callees followed, out-parameters, interior pointers) | 21:19:37-21:25:00 | 0 |
| 3 | cfacts again over the corpus with `*ptr-rule-off*` `:source`, then `:retyped` (§1.6) | 21:27:00-21:30:06 | 0 |

**The origin probe** (scratch, `.tmp/own/probe/origins.ae`, not kept: OWN-S1 makes it cfacts' own) reads and raises each
program as the census does, takes `facts/pointer-params` (with `:whole?` when the unit defines `main`), and follows every call
of every function with a pointer parameter back to where the argument's object comes from: a parameter's argument to its
callers' (a fixpoint over the call graph; `main`'s `argv` and `envp` are `:argv`); a local to the values stored into it
(`place.init`, `flat.store`, `flat.update`; its address given to a callee is followed into that callee); a global to
`:static-pointer`; `p->m` and `s.m` to `:link` when the member's pointee is the structure that holds it, else `:member`; an
allocator's result (`malloc`, `calloc`, `realloc`, `aligned_alloc`, `strdup`) to `:heap`, and a function returning one (to any
depth) to `:heap-callee`; a function storing one through its out-parameter (bisect.c's `dallocvector`) to an allocation too.
A heap origin is classed by the frees the program makes: freed in the allocating function, freed by a callee of the owner
(`free` reached through the parameters it is passed to, a fixpoint), or never freed. The probe trusts what cfacts already
names (`:root`, §15.7.1's `:from`); it is a count, not a proof: no path sensitivity, no aliasing beyond the locals' stores.

### 1.2 cfacts' own totals (run 1, all 356)

1054 pointer parameters in 241 programs; **458 with a shape** (43.5%), **319 Rust's to borrow** (30.3%), 24 null-able, 48
with a length. Shapes: `:ref-mut` 159, `:ref` 149, `:slice` 85, `:slice-mut` 41, `:out` 21, `:unused` 3. The analysis failed
on none. **Held back: 596 with a cause (Go's and Rust's), and 139 more with a shape but `:borrow` (Rust's alone: `:address-kept`
59, `:two-names` 59, `:named-by-callee` 16, `:passed-to` 5): 735 for Rust.** By group: corpus 283 parameters, 40 shaped, 29
borrowable, 243 with a cause, 254 held back for Rust; fixtures 771, 418, 290, 353, 481.

### 1.3 Held back, by cause

cfacts' closed list of causes (`ptr-causes`, `arbace/kernel/cfacts.ae:1026` at `f30c66f18`), each parameter counted under its
first (the census's order), in five groups: the **type** (function pointer, `void *`, an incomplete or variable-size target, a
volatile one), the **callers** (`main`, an external or address-taken function, calls unseen, varargs, attributes), the
function's own **use** of the pointer (`:retyped`, `:reassigned`, `:stored`, `:passed-out`, ...), what the **call** gives
(`:source`, `:from-parameter`, `:misaligned`, `:past-end`, ...), and Rust's **borrow**.

| group | corpus | fixtures | all |
| --- | ---: | ---: | ---: |
| type | 17 | 67 | 84 |
| callers | 44 | 83 | 127 |
| use | 123 | 144 | 267 |
| call | 59 | 59 | 118 |
| borrow (Rust only) | 11 | 128 | 139 |
| **held back for Rust** | **254** | **481** | **735** |

The causes with ten or more, corpus / fixtures: `:source` 34 / 24; `:main` 43 / 8; `:retyped` 39 / 5; `:reassigned` 23 / 13;
`:void-target` 16 / 17; `:pass-builtin` 17 / 4; `:passed-out` 15 / 33; `:stored` 14 / 5; `:from-parameter` 13 / 3; `:misaligned`
12 / 8; `:copied` 8 / 6; `:passed-to` 7 / 4; `:address-kept` (borrow) 11 / 48; and in the fixtures alone `:two-names` (borrow) 59,
`:function-pointer` 30 (1 in the corpus), `:may-go-back` 24, `:call-unseen` 18, `:external` 17, `:named-by-callee` 16, `:volatile`
15, `:address-taken` 13, `:symbol-attribute` 13, `:returned` 11, `:use-unseen` 11. Every other cause has fewer than ten.

**The printers decline more** on top of cfacts' answer, not counted here (it needs each printer run over the lists): c2r keeps
raw a parameter of musl's names, a volatile object, a union's member and a member written through a Cell (§15.7.2, RR6;
`arbace/kernel/c2r/refs.ae:75` `plan` at `d48acba731`; refs-rust-1222's report gives the per-program counts, fasta.c's raw
pointers 31 to 24, bisect.c's 29 to 26); cgo's step 1 prints `:ref` and `:ref-mut` to a structure only
(`arbace/kernel/cgo/refs.ae:19` `step-shapes`), which is **4** parameters of the corpus and 117 of the fixtures; its step 2
(`9c4374fcfb`) adds `:out` and scalars.

### 1.4 Held back, by origin

A parameter is counted under its hardest origin over all its calls, in the table's order; the last column counts it under every
origin some call gives. Held back for Rust (cause or `:borrow`):

| origin | corpus | fixtures | all | corpus, any call |
| --- | ---: | ---: | ---: | ---: |
| a list's or tree's links (`p->next` where `next` points at its own structure) | 8 | 5 | 13 | 8 |
| stored in a struct member (another member, or a callee's) | 10 | 0 | 10 | 11 |
| malloc'd here, freed there (a callee returns it to its owner; freed later, or never: lists.c) | 24 | 2 | 26 | 35 |
| malloc'd in the owner or through its out-parameter, never freed (the process's end frees it) | 19 | 0 | 19 | 19 |
| malloc'd and freed in one function | 8 | 1 | 9 | 8 |
| an arena (one allocation carved by arithmetic) | 0 | 0 | 0 | 0 |
| a static (a pointer read from a static or a static's table) | 8 | 3 | 11 | 8 |
| `argv` | 43 | 8 | 51 | 43 |
| an object cfacts names (a local 51, a static 30, a string 15, mixed 8) | 104 | 381 | 485 | 106 |
| other: no call at all 28, a function 1, null alone 1 (corpus) | 30 | 81 | 111 | 43 |
| **total** | **254** | **481** | **735** | |

The fixtures' "other" is mostly a function pointer (29), an external function (16) and an address-taken one (13): no object
to follow. The heap-and-memory rows, the Box rung's ground, are **69 of the corpus's 254** (27%) and 8 of the fixtures' 481.
The shaped parameters come almost all from named objects (305 of 319 borrowable), with 1 from a heap allocation.

**Cause by origin, the corpus** (held back for Rust):

| origin | type | callers | use | call | borrow |
| --- | ---: | ---: | ---: | ---: | ---: |
| links | 0 | 0 | 5 (`:retyped` at `free`) | 3 (`:source`) | 0 |
| struct member | 0 | 0 | 3 | 7 (`:source` 5) | 0 |
| malloc'd here, freed there | 0 | 0 | 11 (`:stored` 6, `:reassigned` 4) | 13 (`:source` 11) | 0 |
| malloc'd, never freed | 0 | 0 | 4 (`:stored`) | 15 (`:source` 10, `:from-parameter` 5) | 0 |
| malloc'd and freed in one function | 0 | 0 | 6 (`:reassigned` 3, `:passed-to` 2) | 2 (`:source`) | 0 |
| a static | 0 | 0 | 7 (`:passed-out` 4, `:retyped` 3) | 1 | 0 |
| `argv` | 0 | 43 (`:main`) | 0 | 0 | 0 |
| an object cfacts names | 10 | 1 | 64 | 18 (`:misaligned` 12) | 11 |
| other | 7 | 0 | 23 | 0 | 0 |

### 1.5 The heap's parameters, program by program (corpus)

| program | held back | origins | causes | what owns the objects |
| --- | ---: | --- | --- | --- |
| compcert/chomp.c | 20 | callee's heap 10, member 8, links 2 | `:source` 13, `:reassigned` 3, `:retyped` 2, `:from-parameter` 2 | `int *data` arrays in list cells, lists of cells (chomp.c:4-19, :85-102) |
| compcert/bisect.c | 9 | never freed (out-parameter) 9 | `:source` 6, `:from-parameter` 3 | `dallocvector(n, &D)` (bisect.c:34) into `main`'s locals |
| compcert/knucleotide.c | 8 | callee's heap 5, one function 3 | `:source` 3, `:passed-to` 2, ... | a hash table of chains (knucleotide.c:27-42), a growing buffer |
| compcert/spectral.c | 6 | never freed 4, one function 2 | `:source` 4, `:from-parameter` 2 | `main`'s `u`, `v`; `eval_AtA_times_u`'s `v` (spectral.c:37-49) |
| compcert/binarytrees.c, benchmarksgame binary-trees.c, binary-trees-5.c | 4 each | callee's heap 2, links 2 | `:stored` 2, `:source` 1, `:retyped` 1 | a tree of nodes (binarytrees.c:22-67) |
| compcert/lists.c | 3 | callee's heap 3 | `:reassigned` 3 | a list, reversed in place and returned (lists.c:31-43) |
| compcert/fft.c, fftsp.c | 2 each | never freed 2 | `:stored` 2 | `calloc(np, sizeof(double))` (fft.c:159-160) |
| benchmarksgame reverse-complement-5.c, -6.c | 2, 1 | one function | `:reassigned` | `malloc` and `realloc` of a buffer |
| compcert/sha3.c | 2 | member 2 | `:reassigned`, `:from-parameter` | a static table's member (not the heap) |
| compcert/qsort.c, benchmarksgame fasta-8.c | 1 each | never freed | `:source` | `main`'s array |
| benchmarksgame fasta.c, fasta-3.c, -8.c, -9.c | 1-3 | a static | `:passed-out`, `:retyped` | static strings, read from a static table |

Seven parameters of the corpus are a function's **give-back**: `DeleteTree.tree` (×2), `delete_tree.tree`, `dump_list.list`,
`dump_play.play`, `ht_destroy.ht`, all held back by `:retyped` (the conversion to `void *` at `free`, cfacts.ae:1183/:1199),
and reverse-complement-6.c's `process_Sequence.sequence` (`:reassigned`). Under the Box rung each takes its object **by value**.

**The programs' heap at large** (the corpus's 69, the probe's per-program row): 65 allocation calls, 45 frees, 28 programs
that allocate; 176 pointer members in all (every program has at least 2, the headers'), 17 self-linked ones; no arena.

### 1.6 What one rule frees

Run 3 asked cfacts again over the corpus with one cause turned off by `*ptr-rule-off*` (cfacts.ae:1042, the mutants'
switch): an upper bound on what a fact standing for the rule would free, not a claim that the rule may go.

| over the corpus's 283 | shaped | borrowable |
| --- | ---: | ---: |
| cfacts as it is | 40 | 29 |
| `:source` off (a pointer read from memory taken as an object of its own) | **84** | **73** |
| `:retyped` off | 66 | 52 |

**33 of the 34** `:source` parameters take a shape with the rule off (the 34th takes `:passed-to`): bisect.c 6, chomp.c 13,
knucleotide.c's `ht` 3, spectral.c 4, qsort.c 1, the three `ItemCheck.tree`, aes.c 2, fasta-8.c 1; and 11 behind them
(`:from-parameter` 8, `:passed-to` 3) take one too: 44 in all, every one borrowable. Every one is a heap object or a static table
the caller reads from a local or a member. Of the 39 `:retyped`, the 26 that take a shape are sha1.c's, sha3.c's and fasta's casts
and musl's `__CPU_*_S` (`<sched.h>`), not the heap; the six give-backs (§1.5) take `:source` next. So **the Box rung's first fact
is the owner of a pointer read from memory** (OWN-F2, §3), and with it the lending of heap objects is the larger gain, the owned
fields the smaller.

## 2. Forms per origin

### 2.1 The table

| origin | Rust (by hand, as the rung would print) | Go (unchanged by the ruling; how it would read) | facts (§3) |
| --- | --- | --- | --- |
| malloc'd and freed in one function, one `T` | `let p: Box<T> = Box::new(init)`, `drop(p)` at C's `free` | `p := new(T)` or `&T{...}`; `free` nothing | F1, F2, F3 |
| the same, `n` of `T` (`n * sizeof(T)`, `calloc(n, sizeof(T))`) | `Vec<T>` of length `n` (`vec![T::default(); n]`, calloc's zero), `Box<[T]>` when never grown; borrowed `&v[..]`, `&mut v[..]` | `make([]T, n)`; the callee's slice | F1-F3 |
| `realloc` of it | `v.resize(m, 0)`; a pointer into it recomputed after (`&mut v[k..]`) | `append` or a new `make` and `copy` | F5, F6 |
| malloc'd here, freed there | the owner moved: `-> Box<T>` from the allocator's function, `fn free_it(p: Box<T>)` by value; borrows `&T`, `&mut T` between | `*T`; the give-back keeps its walk, frees nothing | F2, F3, F7 |
| malloc'd, never freed | as above; Rust drops it at its owner's end (`main`'s return or the last use), the output unchanged | as above | F2, F7 |
| an out-parameter's allocation (`*V = malloc(...)`) | the result `-> Vec<T>`, or `&mut Vec<T>` when the function returns something else | `*V = make([]T, n)` through `*[]T`, or a result | F7 (`:out-fresh`) |
| a list's or tree's links | `Option<Box<Node>>` fields; a walk borrows `Option<&Node>`; reversal by `take()`; a printed iterative `Drop` for a self-linked type | `*node` fields | F8 (`:owns`), F3 |
| stored in a struct member, owned | `Vec<T>` or `Box<T>` field (chomp's `data`, knucleotide's `tbl: Vec<Option<Box<HtNode>>>`) | `[]T` or `*T` field | F8 |
| stored in a member, not owned (a cursor, a back pointer) | raw `*mut T` kept (OWN-D3), or an index into the owner | `*T` | F8 (`:borrows`) |
| an arena | an index into one `Vec<T>` (OWN-D3), else raw | an index, else crt memory | F6 |
| a static | `static`/`static mut` as today (RR5); a static table of strings `&'static [u8]` | a Go package variable | none new |
| `argv` | `&[*mut c_char]` from `main`'s `argc`/`argv` (`core::slice::from_raw_parts` once), or kept raw | `os.Args` | none (a printer's) |
| shared by two holders (a DAG) | raw; `Rc` never unless a program shows it is needed | `*T` | F8 (`:shares`) |

`Rc` and `RefCell` appear nowhere in the table: no program of the corpus has a node with two owners, and the one cursor field
(knucleotide.c:37 `iter_next`) is a borrow of a chain the table owns, which `Rc` would turn into a second owner.

### 2.2 One real program written both ways: binarytrees.c

**The C** (CompCert-3.6 `test/c/binarytrees.c`, ccorpus2 v1.6.0; benchmarksgame's binary-trees.c has the same four functions):
`NewTreeNode` (:22) mallocs a node and stores its two children, `ItemCheck` (:36) walks it, `BottomUpTree` (:45) builds it,
`DeleteTree` (:59) frees the children and then the node (:67); `main` builds, checks and deletes 2^n trees, and never frees its
long-lived tree. cfacts holds back every tree parameter: `NewTreeNode.left`/`.right` `:stored`, `ItemCheck.tree` `:source
:loaded`, `DeleteTree.tree` `:retyped` (§1.5).

**Rust** (the whole program: Appendix A). The owner is explicit: a node owns its children, `main`'s locals own the roots.

```rust
struct TreeNode { left: Option<Box<TreeNode>>, right: Option<Box<TreeNode>>, item: i64 }
fn new_tree_node(left: Option<Box<TreeNode>>, right: Option<Box<TreeNode>>, item: i64) -> Box<TreeNode> {
    Box::new(TreeNode { left, right, item })               // the children moved in: C's caller never reads them again
}
fn item_check(tree: &TreeNode) -> i64 {                    // a borrow
    match &tree.left {
        None => tree.item,
        Some(left) => tree.item + item_check(left) - item_check(tree.right.as_deref().unwrap()),
    }
}
fn delete_tree(tree: Box<TreeNode>) { drop(tree); }        // by value; drop glue: left, right, then the node: C's order
```

`tree.right.as_deref().unwrap()` is where C reads `tree->right` without a test (ItemCheck reads `right` only when `left` is
not NULL): a NULL there is C's undefined behaviour, a panic in Rust. The rung needs the fact "left and right are null
together" to drop the `unwrap`, or keeps it (it costs a test; it never fires on a C program with defined behaviour).

**Go** (the whole program: Appendix B): `type treeNode struct{ left, right *treeNode; item int64 }`, `newTreeNode` returns
`&treeNode{...}`, `itemCheck` takes `*treeNode`, `deleteTree` keeps C's walk and frees nothing; `main` drops its last pointer
(`stretchTree = nil`) where C frees. Go needs none of §3's facts.

**Run.** The Go, with the pinned Go (`ARBACE_GOROOT=/root/tamago-go`, go1.27.1, `CGO_ENABLED=0`, `GOPROXY=off`,
`GOTOOLCHAIN=local`, `taskset -c 0-3`, `-p 2`): `go vet` clean, `gofmt -l` empty, built 21:10:52-21:11:06 rc 0; run with no
argument (n = 12, as the records): status 0, 0.02 s, 254 bytes, sha256
`a5814ed8f8e2a878b707e810b46e0979cfbcc369cc1960d51d5b2efa70d375f4`, **gcc 15's record** (`test/c/ref-gcc15.edn:84`), which ci's
AOT run passes (`test/c/check-aot-linux-amd64.edn:106`; ci's interpreter times out, `test/c/check-linux-amd64.edn:105`). The
Rust: neither `bin/rsi` nor rust-front can run it on the VM (both need rustc 1.99.1 at its pin for the program's IR or std's
packs), so it waits for main's host in the slice's `.tmp/own/for-main/binarytrees/` (Appendix A's text, `binarytrees.rs`, and
the negative `n_shared.rs`): `rustc --edition 2021 -O` and with `-C debug-assertions -C overflow-checks=on`, each run must
print the same 254 bytes with status 0; `n_shared.rs` (one node given to two parents, `new_tree_node(Some(t), Some(t), 0)`,
legal C) must be refused with E0382. The rung must refuse that C by OWN-F2 before rustc sees it.

## 3. The facts cfacts lacks

cfacts answers per parameter, from the callee's uses and its calls' arguments (§15.7.1). Ownership is about allocations and
places over the whole run. Each fact below is named for §5's slices; each says whether one unit suffices.

- **OWN-F1, the allocation site.** Each call of an allocator (`malloc`, `calloc`, `realloc`, `aligned_alloc`, `strdup`, and a
  function whose summary is `:returns-fresh`, F7) with its **element type and count** from the size expression: `sizeof(T)` or
  `sizeof *p` is one `T` (`Box<T>`); `n * sizeof(T)`, `sizeof(T) * n`, `calloc(n, sizeof(T))` are `n` of `T` (`Vec<T>`); a size
  not naming a type (knucleotide.c:295 `malloc(256)` into a `char *`) is a count of the target's elements when the target is
  one byte, else unknown; `sizeof(T) + n` (a header and its payload) is unknown. The type must be the destination's
  (`(T *) malloc(sizeof(T))` and `T *p = malloc(sizeof *p)` agree; `malloc(sizeof(U))` into a `T *` is unknown). Per
  function: sound per unit.
- **OWN-F2, the owner.** At each point, the one place that owns each allocation: a local, a member of an owned object, the
  function's result, or none (given back). A copy of an owner to another place is a **move** when the source is dead after it
  (not read again before it is overwritten or its scope ends); any other copy makes two holders (`:shares`, OWN-D3). This is
  the fact `:source` lacks: a pointer read from an owning local or member is the owner's object, lent for the call. Per
  function given F7 of the callees; across functions through F7.
- **OWN-F3, given back exactly once.** On every path from the allocation, the object is freed once (by `free`, by `realloc`'s
  success, or by a callee whose summary `:frees` it), or its owner reaches the program's end (a `return` from `main`, `exit`):
  that is a leak C allows and Rust's drop at the owner's end makes harmless (§4.6). Never twice, never read after. The
  conversion to `void *` at `free`'s argument is the give-back, not cfacts' `:retyped` (cfacts.ae:1199). Per function with F7;
  the program's end needs the whole program.
- **OWN-F4, no alias outlives its owner.** Every pointer derived from an owner (a parameter lent, a local copy, `&a[i]`, `p +
  k`) is dead before the owner is moved, given back or reallocated: Rust's borrow check over C's paths, a liveness question per
  function. The calls' borrows are cfacts' shapes (a shaped parameter keeps nothing past the call, §15.7.1); a local cursor is
  F6. Per function, sound per unit when the callees are summarised.
- **OWN-F5, `realloc`.** On success the old pointer is dead, and so is every pointer derived from it (knucleotide.c:335
  recomputes `x = &(buffer[seqlen])` after the call); on failure (NULL) the old is still owned, and the new is not used on
  that path: knucleotide.c:331-334 `tmp = realloc(buffer, ...); if (tmp == NULL) return 2; buffer = tmp`. Per function.
- **OWN-F6, interior pointers.** A pointer into an owned object (`p + k`, `&a[i]`, fft.c:27 `px = x - 1`, bisect.c:365
  `&S[-1]`) is a borrow at an offset: an index pair (object, offset) when every use stays in the object (fft's `px[i]` for `i
  >= 1`), else raw. An arena (one allocation carved into objects of several types) is a set of interior pointers of several
  types: raw or indices (OWN-D3). Per function, with cfacts' `:offset` and `:extent` (§15.7.1) at the calls.
- **OWN-F7, the per-function summary, joined over the program.** For each pointer parameter and the result: `:lends` (today's
  shapes), `:keeps` (stored where it outlives the call: a member, a static, the result), `:frees` (given back on every path),
  `:returns-fresh` (a new allocation, or NULL, that the caller owns), `:returns-param` (RUNGS-BY-HAND §10's F16: lists.c's
  `reverse_inplace`), `:out-fresh` (an allocation stored through an out-parameter: bisect.c's `dallocvector`). libc's
  functions by a table (malloc's family fresh; `free` frees; `memcpy`, `strlen`, `printf` lend; `setvbuf` and `putenv`
  **keep**, §4.6). A fixpoint over the call graph (BottomUpTree and DeleteTree recurse). Per unit when every callee is in the
  unit or the table; else the whole program.
- **OWN-F8, the field's role, program-wide.** For each pointer member of a structure: `:owns` (every store into it is a fresh
  allocation, a moved owner or NULL; read out only as a borrow or a move; given back through it or when its holder is):
  RUNGS-BY-HAND §10's F12 (`doc/core/RUNGS-BY-HAND.md:297`, at the field :144); `:borrows` (a cursor into an owned structure:
  knucleotide.c:37 `iter_next`); `:shares` (two holders). A structure's fields can be `Box` only when every function that
  stores into them is seen: **the whole program**, or a type the unit alone can name (defined in the `.c`, never reached from
  a function of external linkage).

| fact | per unit | needs the whole program when |
| --- | --- | --- |
| F1 allocation site | yes | never |
| F2 owner | yes, given F7 | a callee is outside the unit |
| F3 given back once | yes, given F7 | the owner reaches `main`'s end or `exit` |
| F4 no alias outlives | yes, given F7 | a callee keeps (`:keeps`) |
| F5 realloc | yes | never |
| F6 interior pointers | yes | never |
| F7 summary | for the unit's functions | a callee is defined elsewhere |
| F8 field's role | a unit-local type | the type is in a header or reaches an external function |

c2r prints one crate a program, a module a unit (§15.1, line 3475), so the whole program is the crate's: a summary joins
across modules. The border is a unit outside the crate (the TU shape, K3-S1: the kernel calls in): there every field and
parameter of external reach stays raw.

## 4. What breaks

Each with a small C program and what each form does.

**4.1 A free in another unit.**

```c
/* lib.c */ struct buf *buf_new(int n) { struct buf *b = malloc(sizeof *b); b->n = n; return b; }
            void buf_free(struct buf *b) { free(b); }
/* main.c */ int main(void) { struct buf *b = buf_new(8); printf("%d\n", b->n); buf_free(b); return 0; }
```

Inside one crate the summaries join (`buf_new` `:returns-fresh`, `buf_free` `:frees`): `-> Box<Buf>` and `fn buf_free(b:
Box<Buf>)`. At a border the crate does not hold (another program's object file, the kernel), a `Box` crosses as
`Box::into_raw` going out and `Box::from_raw` coming back, which is sound only if both sides use **one heap** (OWN-D1). Go: a
Go object handed to C is the crt-memory question refs-go settled for step 1 (objects must be Go variables, not crt memory);
nothing new.

**4.2 Pointer arithmetic out of the object.**

```c
void four1(double *data, int n) { double *x = data - 1; for (int i = 1; i <= n; i++) x[i] *= 2; }   /* fft.c:27's shape */
```

`data - 1` points before the object (C's undefined behaviour strictly, common in Numerical Recipes code: fft.c, bisect.c:365
`&S[-1]`). An index form rewrites `x[i]` as `data[i - 1]` when every use of `x` is an index `>= 1` (OWN-F6); otherwise raw. Go
is the same (a slice and the rewritten index, or crt memory).

**4.3 Unions.**

```c
union cell { struct node *next; long tag; };
struct node { union cell c; int v; };
```

Whether `next` owns depends on which member is live, which only the program's run knows. Rust: no `Box` in a union (it would
need `ManuallyDrop`, and nobody would drop it): raw, as RR6 keeps a union's member raw today. Go: a pointer kept in a union's
bytes is invisible to the collector, so the object it names cannot be a Go object: it stays in crt memory, as every object
cgo's references do not make a Go variable.

**4.4 Casts.**

```c
struct hdr { int n; };
struct hdr *h = malloc(sizeof *h + n); char *payload = (char *)(h + 1);      /* a header and its payload */
struct node *n = (struct node *)((char *)link - offsetof(struct node, link));  /* container_of */
int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }  /* qsort's callback, qsort.c */
```

The first two have no `Box` form (one allocation, two types; a pointer to the whole recovered from a member): raw, or a
rewrite to a structure with a trailing `Vec<u8>` (not proposed). The third is a borrow through `void *` that `qsort` makes:
raw at the callback, the array itself still a `Vec<i32>` whose `as_mut_ptr()` is given to `qsort`. The cast at `free`'s
argument is not a cast for this purpose (OWN-F3).

**4.5 Malloc's failure paths.**

```c
double *v = malloc(n * sizeof *v);
if (v == NULL) { fprintf(stderr, "Error: couldn't allocate\n"); exit(2); }      /* bisect.c:26-28's shape */
```

`Box::new` and `vec!` never return NULL: on failure Rust calls its allocation error handler (an abort, status 134), where C
prints and exits 2. The branch is dead in every run the checks make, but it is C's text. `Vec::try_reserve_exact` returns an
error instead, so the branch can be kept: `let mut v = Vec::new(); if v.try_reserve_exact(n).is_err() { ...; exit(2) }`
(OWN-D5). A C program that does not test (binarytrees.c:26) loses nothing: its NULL would be undefined behaviour at the next
store. Go: `make` of a huge length panics, an exhausted heap is fatal; Go is unchanged.

**4.6 The order of drops and the printed output.**

```c
int main(void) { char *buf = malloc(BUFSIZ); setvbuf(stdout, buf, _IOFBF, BUFSIZ); printf("hi\n"); return 0; }
```

C never frees `buf`; musl flushes stdout from it at `exit`, after `main` returns. A `Vec<u8>` owned by `main`'s local is
dropped when `main` returns, **before** that flush: musl then reads freed memory. So a pointer given to a libc function that
keeps it (`setvbuf`, `putenv`) is not owned (OWN-F7's table: `:keeps`), and stays raw. The other drop hazards: a list C
frees in a loop (`while (l) { n = l->next; free(l); l = n; }`), dropped by Rust's recursive drop glue, overflows the stack when
it is long (lists.c's n = 1000 is safe; a million is not): the rung prints an iterative `Drop` for every self-linked type (`while
let Some(mut n) = self.next.take() { self.next = n.next.take(); }`); and a drop at a scope's end instead of at C's `free`
changes only the time memory is reused, which is visible only in printed addresses (§15.4's `c2r-address` class) and in peak
memory (OWN-D4 prints `drop(x)` where C frees). Go: no free, so none of this; the collector runs when it runs.

## 5. Slices and decisions

### 5.1 What the reference slices took

Times are the commits' (`git log --format=%cd`), each step from the previous step's last commit (or the brief, `q
1b5b762a00`, 18:41:19) to its own last commit.

| slice | step | commits | from - to | took |
| --- | --- | --- | --- | --- |
| refs-rust | 1: `&T`, `&mut T`, slices from the shapes | `617a2c127` | 18:41:19-19:00:34 | 0:19 |
| refs-rust | 2: the check, fixtures, mutants | `6a48e40c0` | 19:00:34-19:19:03 | 0:18 |
| refs-rust | 3: null-able, unions, SPEC §15.7.2 | `465c42192`, `f4d2f75e0` | 19:19:03-19:33:41 | 0:15 |
| refs-rust | 4: `&Cell<T>` | `d79e9c8a0` | 19:33:41-19:57:18 | 0:24 |
| refs-rust | the review's cures | `e65086ad0`, `f5e637f64`, `b4bf6c913` | 19:57:18-20:49:27 | 0:52 |
| refs-go | 1: `:ref`, `:ref-mut` to a structure | `13a72c80e` | 18:41:19-19:17:14 | 0:36 |
| refs-go | the review's cure (H1, H2, M2) | `bd300c506` | 19:17:14-20:35:05 | 1:18 |
| refs-go | 2: `:out`, scalars | `9c4374fcf` | 20:35:05-21:05:32 | 0:30 |
| cfacts | steps 1-4 (the analysis, its check, F17), from its merge of main `3414fbb46` | `4d5d5b8ab` .. `49142db2f` | 18:28:05-18:57:36 | 0:29 |
| cfacts | the review's cures | `7debf50ac`, `6b37acf16`, `f39eba663` | review 19:12:07-20:39:37 | 1:27 |
| rungs-by-hand | eight rungs by hand, Rust and Go | `8dd84dc59`, `20c68296a` | 18:06:07-18:39:15 | 0:33 |

A printer's step takes 15 to 35 minutes; a slice's review and its cures take 50 minutes to an hour and a half. A slice of
two or three steps with its review is about **2 to 3 hours**. The Box rung's steps are heavier than the references' (a
whole-program fact, rewritten function signatures, new statements), so each slice below is judged at the upper end.

### 5.2 The slices, in order

Rust alone (Go unchanged, by the ruling). Each behind a switch (`C2R_OWN=1`), off until reviewed, as `C2R_REFS` is.

**OWN-S1, the facts: allocation sites, give-backs and summaries (cfacts, no printer). About 3 hours.** F1, F3's frees, F7 with
libc's table, joined by a fixpoint; a verb that prints them (`ptrs`' neighbour, `own`), the origin counts of §1.4 from
cfacts itself (replacing the scratch probe). *First failing fixture*: `test/core/kernel/own/own-facts.c`, with a node
allocated and freed in one function, one returned and freed by a callee, one never freed, and an out-parameter's
allocation, each line's expected summary pinned beside it as c2r-refs.c pins its words; and the corpus's
`compcert/binarytrees.c`, whose expected `own` rows are `NewTreeNode` `:returns-fresh` (`treeNode`, one), `DeleteTree.tree`
`:frees`, `BottomUpTree` `:returns-fresh`, `ItemCheck.tree` `:lends`. Mutants: a `free` dropped from one path (F3 must fail),
a second `free` (must fail), a size naming another type (F1 unknown).

**OWN-S2, the owning local and the heap's lending. About 2.5 hours.** F2 and F4 within one function: a local whose every store
is a fresh allocation (or NULL) and whose object is given back in the function, or reaches `main`'s end, is printed
`Box<T>`/`Vec<T>`; cfacts gains a root kind for it (`[:heap SITE]`, with the object's count from F1), so a call lending the
local's object gives it a shape instead of `:source`. This is §1.6's gain for the corpus's locals: spectral.c's 6, qsort.c's
1, fasta-8.c's 1, and the root half of bisect.c's. *First failing*: `test/core/kernel/own/own-local.c`:

```c
static double dot(const double *a, const double *b, int n) {
    double s = 0;
    for (int i = 0; i < n; i++) s += a[i] * b[i];
    return s;
}
int main(void) {
    int n = 8;
    double *u = malloc(n * sizeof *u);
    for (int i = 0; i < n; i++) u[i] = i;
    printf("%g\n", dot(u, u, n));
    free(u);
    return 0;
}
```

today `dot.a` and `.b` are `:source` (asked on the VM, 21:39:23-21:39:56; with `:source` off both are `:slice`); expected
`:slice`, both, and `let mut u: Vec<f64> = vec![0.0; n as usize]` in `main`. Then spectral.c from the corpus.

**OWN-S3, counted allocations that grow: `Vec` and `realloc`. About 2 hours.** F5 and F6: `realloc` as `resize` (its NULL path
by OWN-D5), interior pointers recomputed as indices, out-of-object offsets as rewritten indices (§4.2). *First failing*:
`test/core/kernel/own/own-grow.c`, knucleotide.c's buffer loop cut down (malloc, a loop that reallocs by a step and keeps `x =
&buffer[len]`, the uppercase pass, `free`); then benchmarksgame reverse-complement-5.c and -6.c (3 parameters), knucleotide.c's
`write_frequencies` and `write_count` (2), fft.c and fftsp.c (`px = x - 1`, 4).

**OWN-S4, owners across functions and owned fields: `Box` returned, taken by value, `Option<Box<T>>` fields. About 3.5
hours.** F2 and F3 across functions by F7; F8 `:owns` for self-linked structures; the printed iterative `Drop`; the give-back
functions by value. *First failing*: `compcert/binarytrees.c` itself: c2r's text has `*mut TreeNode` fields; expected Appendix
A's signatures, its run 254 bytes as gcc's record; then `test/core/kernel/rungs/c/r4_struct.c` (the rung's fixture), lists.c
(`reverse_inplace` `:returns-param` with `take()`), the two benchmarksgame binary-trees. The negative: a node given to two
parents (`n_shared.rs`'s C) must stay raw.

**OWN-S5, the rest of the heap: owned members that are not links, out-parameters, the borders. About 2 hours.** F8 for
members (`Vec<i32>` for chomp.c's `data`, `Vec<Option<Box<HtNode>>>` for knucleotide.c's `tbl`), `:borrows` fields kept raw,
`:out-fresh` as a result (bisect.c's `dallocvector` as `-> Vec<f64>`), `Box::into_raw`/`from_raw` at a border the crate does
not hold (OWN-D1, OWN-D2). *First failing*: `compcert/chomp.c` (20 parameters, the corpus's largest); then bisect.c's 9 and
knucleotide.c's `ht` 5.

**About 13 hours in all**, each slice with its review; §1.6's bound says S2 to S5 can move the corpus's borrowable parameters
from 29 toward 73, and give the seven give-back functions their parameter by value and the six programs with self-linked
structures their `Option<Box<T>>` fields.

### 5.3 Decisions for the user (not ruled)

- **OWN-D1, the heap beneath `Box`.** (a) `extern crate alloc` with a printed `#[global_allocator]` over musl's `malloc`,
  `free`, `realloc` and `aligned_alloc`: one heap, so a `Box` and C's `free` (at a border, §4.1) agree, and a pointer from
  libc (`strdup`) can become a `Box`; (b) a crate-local owning type over musl (`c2r_rt::Own<T>`, `OwnSlice<T>`): no `alloc`
  crate, no allocator shim, but not `Box`; (c) `std` instead of `no_std` (§15.1, K2-Q7, taken: a reversal). *Recommended:
  (a).* Its cost: rust-front's allocator shim describes the default allocator alone, and a source with a
  `#[global_allocator]` (or `no_std`) keeps rustc's pack shim (`arbace/rust/back/shim.ae:66` `refusal`), so on the VM the rung's
  checks run with rustc at its pin (as c2r-refs's do) until rust-front learns the shim's `__rg_` route.
- **OWN-D2, the scope of ownership.** (a) The whole crate: summaries joined over every unit of the program, fields owned when
  every store is seen; (b) one unit at a time, every function of external linkage a border. *Recommended: (a)*, with (b)'s
  border kept for the TU shape (K3-S1), whose external functions stay raw; it matches c2r's one crate a program.
- **OWN-D3, the shapes that are not one owner** (two holders, back pointers, cycles, cursor fields, arenas). (a) Raw pointers,
  as today; (b) indices into one `Vec` per type (an arena form: sound, a large rewrite of every use); (c) `Rc<RefCell<T>>` and
  `Weak`. *Recommended: (a)* now, (b) when a corpus program needs it (none does: §1.4's arena row is 0), (c) never unless a
  program shows it is needed (the slice's brief).
- **OWN-D4, where memory is given back.** (a) `drop(x)` printed where C frees, the rest at the owner's end, and an iterative
  `Drop` for every self-linked type; (b) Rust's drops at scope ends only. *Recommended: (a)*: the same peak memory as C, the
  same order of `free` calls (§2.2's `delete_tree`), and no stack overflow C did not have (§4.6).
- **OWN-D5, malloc's failure path.** (a) `Box::new`/`vec!` where C does not test the result or the size is a constant
  `sizeof(T)`; `try_reserve_exact` keeping C's branch where C tests a computed size; (b) always a raw pointer where C tests the
  result; (c) always `Box::new`/`vec!`, C's branch dropped. *Recommended: (a)*: C's text kept where it says something, the
  idiom elsewhere; every run of the checks is the same under (a), (b) and (c).

## 6. Reproduction

- The lists: `.tmp/own/all.tsv` = the refs-go review's sample list (23 ids, with its directories and standards) and the rest
  of CompCert-3.6's `test/c` and benchmarksgame's C programs (47 by `test/c`'s ids, `-std=c99`, no options), and the 286
  fixtures by path (`-std=gnu23`); the corpus as ccorpus2 v1.6.0 in the module cache `GOMODCACHE`.
- Run 1: `CGO_CENSUS_FNS=OUT.tsv ARBACE_PATH=OVERLAY:ROOT:OVERLAY/test STAGE0 -m arbace.kernel.cgo.census ptrs ROOT all.tsv 2`
  (the census at `f30c66f18`, `arbace/kernel/cgo/census.ae`), the overlay `git archive d48acba731 arbace test/core`.
- Run 3: cfacts' `pointer-params` per program three times, plainly and under `(binding [facts/*ptr-rule-off* :source] ...)` and
  `:retyped` (cfacts.ae:1042), with `:whole?` when the unit defines `main`.
- The probe's rules are §1.1's; OWN-S1 makes them cfacts' own, checked, so the counts can be made again from the tree.

## Appendix A. binarytrees.c in Rust, by hand

```rust
// CompCert-3.6 test/c/binarytrees.c (ccorpus2 v1.6.0), written by hand in Rust as the Box rung would print it
// (refs-own-design-1222, doc/core/REFS-OWNERSHIP.md §2). Every node is owned by exactly one parent or by one local of
// main: Option<Box<TreeNode>> in the struct, Box<TreeNode> where C's pointer is never null.

struct TreeNode {
    left: Option<Box<TreeNode>>,
    right: Option<Box<TreeNode>>,
    item: i64,
}

// NewTreeNode: malloc and three stores. The children are moved in: C's caller never reads them again.
fn new_tree_node(left: Option<Box<TreeNode>>, right: Option<Box<TreeNode>>, item: i64) -> Box<TreeNode> {
    Box::new(TreeNode { left, right, item })
}

// ItemCheck: a shared borrow. C reads tree->right only when tree->left is not NULL; a NULL right there would be C's
// undefined *NULL, a panic at unwrap here.
fn item_check(tree: &TreeNode) -> i64 {
    match &tree.left {
        None => tree.item,
        Some(left) => tree.item + item_check(left) - item_check(tree.right.as_deref().unwrap()),
    }
}

fn bottom_up_tree(item: i64, depth: u32) -> Box<TreeNode> {
    if depth > 0 {
        new_tree_node(Some(bottom_up_tree(2 * item - 1, depth - 1)), Some(bottom_up_tree(2 * item, depth - 1)), item)
    } else {
        new_tree_node(None, None, item)
    }
}

// DeleteTree: the owner gives the tree up, by value. C frees the left subtree, the right, then the node; Box's drop
// glue drops the fields in their declared order (left, right) and then frees the node: the same order.
fn delete_tree(tree: Box<TreeNode>) {
    drop(tree);
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    // atol, for a well-formed argument
    let n: u32 = if args.len() < 2 { 12 } else { args[1].trim().parse::<i64>().unwrap_or(0) as u32 };
    let min_depth: u32 = 4;
    let max_depth: u32 = if min_depth + 2 > n { min_depth + 2 } else { n };
    let stretch_depth = max_depth + 1;

    let stretch_tree = bottom_up_tree(0, stretch_depth);
    println!("stretch tree of depth {}\t check: {}", stretch_depth, item_check(&stretch_tree));
    delete_tree(stretch_tree);

    let long_lived_tree = bottom_up_tree(0, max_depth);

    let mut depth = min_depth;
    while depth <= max_depth {
        let iterations = 2f64.powf((max_depth - depth + min_depth) as f64) as i64;
        let mut check: i64 = 0;
        let mut i: i64 = 1;
        while i <= iterations {
            let temp_tree = bottom_up_tree(i, depth);
            check += item_check(&temp_tree);
            delete_tree(temp_tree);

            let temp_tree = bottom_up_tree(-i, depth);
            check += item_check(&temp_tree);
            delete_tree(temp_tree);
            i += 1;
        }
        println!("{}\t trees of depth {}\t check: {}", iterations * 2, depth, check);
        depth += 2;
    }

    println!("long lived tree of depth {}\t check: {}", max_depth, item_check(&long_lived_tree));
    // C never frees longLivedTree: the process ends with it. Rust drops it here, after the last line is printed.
}
```

This is hosted Rust (`std`, `println!`) to be run by rustc as it stands; the rung's print is c2r's `no_std` crate with musl's
`printf`, the same functions and signatures. The negative, `n_shared.rs`: the same `TreeNode` and `new_tree_node`, and `fn
main() { let t = new_tree_node(None, None, 1); let d = new_tree_node(Some(t), Some(t), 0); println!("{}", d.item); }`, refused
with E0382 (use of moved value `t`).

## Appendix B. binarytrees.c in Go, by hand

```go
// CompCert-3.6 test/c/binarytrees.c (ccorpus2 v1.6.0), written by hand in Go as the Box rung's Go side would print it:
// every treeNode a Go value the collector owns; free(tree) has no Go form, so DeleteTree keeps only the walk C makes.
package main

import (
	"fmt"
	"math"
	"os"
	"strconv"
)

type treeNode struct {
	left  *treeNode
	right *treeNode
	item  int64
}

// NewTreeNode: malloc and three stores; the children are given to the new node (C's caller never uses them again).
func newTreeNode(left, right *treeNode, item int64) *treeNode {
	return &treeNode{left: left, right: right, item: item}
}

// ItemCheck: a borrow; tree is never nil here (C reads tree->left first), tree.right nil would be C's undefined *NULL.
func itemCheck(tree *treeNode) int64 {
	if tree.left == nil {
		return tree.item
	}
	return tree.item + itemCheck(tree.left) - itemCheck(tree.right)
}

func bottomUpTree(item int64, depth uint32) *treeNode {
	if depth > 0 {
		return newTreeNode(bottomUpTree(2*item-1, depth-1), bottomUpTree(2*item, depth-1), item)
	}
	return newTreeNode(nil, nil, item)
}

// DeleteTree: the owner gives the tree up. Go has no free: the function keeps C's reads (a nil tree is C's undefined
// tree->left, a panic here as there) and frees nothing; the nodes are the collector's once main drops its pointer.
func deleteTree(tree *treeNode) {
	if tree.left != nil {
		deleteTree(tree.left)
		deleteTree(tree.right)
	}
}

func main() {
	var n, depth, minDepth, maxDepth, stretchDepth uint32
	var stretchTree, longLivedTree, tempTree *treeNode

	if len(os.Args) < 2 {
		n = 12
	} else {
		v, _ := strconv.ParseInt(os.Args[1], 10, 64) // atol, for a well-formed argument
		n = uint32(v)
	}
	minDepth = 4
	if minDepth+2 > n {
		maxDepth = minDepth + 2
	} else {
		maxDepth = n
	}
	stretchDepth = maxDepth + 1

	stretchTree = bottomUpTree(0, stretchDepth)
	fmt.Printf("stretch tree of depth %d\t check: %d\n", stretchDepth, itemCheck(stretchTree))
	deleteTree(stretchTree)
	stretchTree = nil // the one Go form of free: the last pointer dropped

	longLivedTree = bottomUpTree(0, maxDepth)

	for depth = minDepth; depth <= maxDepth; depth += 2 {
		var i, iterations, check int64
		iterations = int64(math.Pow(2, float64(maxDepth-depth+minDepth)))
		check = 0
		for i = 1; i <= iterations; i++ {
			tempTree = bottomUpTree(i, depth)
			check += itemCheck(tempTree)
			deleteTree(tempTree)

			tempTree = bottomUpTree(-i, depth)
			check += itemCheck(tempTree)
			deleteTree(tempTree)
		}
		fmt.Printf("%d\t trees of depth %d\t check: %d\n", iterations*2, depth, check)
	}
	_ = stretchTree
	fmt.Printf("long lived tree of depth %d\t check: %d\n", maxDepth, itemCheck(longLivedTree))
}
```

With `go.mod` `module binarytrees` / `go 1.27`; output: `stretch tree of depth 13\t check: -1`, then `8192\t trees of depth 4\t
check: -8192` through depth 12, then `long lived tree of depth 12\t check: -1`.
