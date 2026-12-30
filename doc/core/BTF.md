# BTF: the kernel's types from the C text (kbtf-1226)

2026-12-26, for the kernel demo (github.com/arbace/kernel-demo). A kernel configured with DEBUG_INFO_BTF carries a description of its own types and
functions, in the format BTF. Its build makes it with the tool `pahole` from the DWARF debug information gcc writes, and passes over what a Rust compiler
wrote (`--lang_exclude=rust`). So a unit of the demo that becomes Rust would lose its functions and types there. We have the unit's C text, whatever
compiler its object comes from; this document says how its BTF is made from that text, how it is judged, and what is owed. The decisions KB-D1 to KB-D7
are recommendations; **none was ruled by itself**. What was built by them the user confirmed as built on 2026-12-27, with all of the kernel's tools. KB-D8 is newer: the user ruled it, (a), as built, on 2026-12-28 at 20:31 UTC. No text of the kernel stands here.

## 1. The survey

### 1.1 What Alpine's kernel has

Linux 7.3.11, `linux-virt`, measured in our build of it:

| | bytes | |
|---|---|---|
| `.BTF` of `vmlinux` | 4,706,994 | 107,494 types: 46,978 functions, 25,075 prototypes, 13,169 pointers, 9,287 structures, 1,777 unions, 2,132 enumerations, 402 per-CPU variables |
| `.BTF_ids` of `vmlinux` | 8,876 | 1,298 functions and 611 structures by name, 15 sets, 32 sets with flags |
| `.BTF` of the 889 modules | 9,596,731 | "split": each only what `vmlinux` has not; the median 2,438 bytes, the largest 622,310 |
| `.BTF_ids` of the modules | 10,368 | in 56 of them |

The demo's minimal configuration (K0) has neither debug information nor the BPF system call: it needs no BTF to boot, and none of this is on its path.

### 1.2 What the configuration asks for

DEBUG_INFO_BTF and DEBUG_INFO_BTF_MODULES; BPF_SYSCALL, BPF_JIT_ALWAYS_ON, BPF_LSM, CGROUP_BPF, BPF_EVENTS; PROBE_EVENTS_BTF_ARGS; PAHOLE_HAS_LANG_EXCLUDE.
MODULE_ALLOW_BTF_MISMATCH is not set: a module whose split BTF does not fit `vmlinux`'s is refused, so **the BTF of `vmlinux` and the modules' are one thing**:
whoever replaces the first makes the others again.

The build runs, over the linked kernel, `pahole` with the features var, float, enum64, decl_tag, type_tag, optimized_func, consistent_func and layout; then
`resolve_btfids`, which adds the kernel's own changes for functions BPF programs may call (kfuncs) and writes the ids of `.BTF_ids`.

### 1.3 What a user loses without it

- Programs compiled once for every kernel (CO-RE: most of today's BPF tools) do not load: their field offsets are found by it.
- fentry, fexit, struct_ops, BPF LSM programs, iterators and every kfunc: the verifier takes their arguments' types from it.
- Probe events by argument name; tools that print the kernel's structures from `/sys/kernel/btf`.
- With units in Rust and pahole as it is: all of this for those units alone. Their functions are absent, silently; a kfunc defined in one is an id that
  is not found; a structure only they use is absent.

## 2. How these facts were obtained

- **Read**: `Documentation/bpf/btf.rst` and `kfuncs.rst`, `include/uapi/linux/btf.h`, `include/linux/btf.h` (the kfuncs' flags), `include/linux/btf_ids.h`, and the
  build's scripts that call the tools, all of Linux 7.3.11.
- **Not opened**: the source of pahole, of libbpf (also the copy in the kernel's `tools/`), of `resolve_btfids`.
- **Asked of the tools**: pahole 1.32 on objects gcc 15.2 made with `-gdwarf-5`, of files of our own (`test/core/kernel/btf/`, one question a declaration) and of K0's
  units; and Alpine's finished kernel, read as data, for what its link adds.
- **A Rust object's functions** were read from the five of the demo's K3 build (`lib/` ctype, sort, cmdline, hexdump, string).
- **Known beforehand**: that gcc's C front end keeps, for the next variable, the types spelled outside every function, was suspected from general knowledge of gcc;
  the rule in 4.2 is what its answers to our files show.

## 3. The format (`arbace.asm.btf`, `bin/repr-asm btf`)

`print FILE [BASE]`, `compare A B`, `same FILE...`, `merge OUT [--ids=ELF] FILE[=OBJECT]...`, `ids ELF TYPES [WANT]`. FILE is raw BTF or an ELF file with a section `.BTF`; BASE what a split BTF
refers to. `same` reads and writes the same bytes, Alpine's 4.7 MB too. Two things the documents do not say, both read from pahole's output: the header has 32 bytes and
a section "layout" with the sizes of 23 kinds, three more than the kernel's header names, which is kept as data; and an array of arrays is a chain of arrays, where btf.rst says one
of the product.

**Comparing.** Types have numbers, and two BTFs of the same types number them otherwise. Each type is said without numbers, what it refers to by name, or spelled out when it has none;
two BTFs are equal when each kind and name has the same definitions, as often. The qualifiers of one type are compared as a set (class 1 in section 5).

## 4. The writer (`arbace.c.btf`, `bin/core-kernel btf-unit OUT OBJECT|- DIR FILE OPTION...`)

The unit is read and checked by c2r's reader. OBJECT is any object of the unit, gcc's or one made of our Rust: it says which functions and per-CPU variables there are, the C text says
their types.

### 4.1 How a type is said

As gcc says it to pahole, which is not always as C has it: the typedef of an array is lost as an array's element, under a qualifier and behind a pointer to a qualified one (behind a plain
pointer it stays, and an array written there keeps its elements' qualifiers); a function's result has no qualifiers, nor a typedef that brings one; a definition `f() { }` has no parameters
where a declaration `f()` has any; a function the unit defines has its definition's words, not an earlier declaration's; the qualifiers in a parameter's brackets (`int a[const 2]`) are its pointer's; an enumeration of 64 bits is signed as its type is, a smaller one when a value is below zero; the
parameters of a function's pointer have no names; every array's index is `int`; a bit-field keeps its declared type; a structure without a name or tag is one with every other of the same
members in the unit.

### 4.2 Which types a unit uses

gcc drops most of what the headers declare. Kept is what these reach:

- the results, parameters and local variables of each function in the object and of each inline function it calls, calls through calls too; the variables and called functions of
  other units it names, where the text can run: what stands behind a constant condition, after a return, or as an operand only the type is asked of names nothing, though a cast's type
  counts there too. A `__builtin_constant_p` is open, since gcc asks it again after it has inlined, unless its operand does something beside its value (an assignment, a statement
  expression of several statements), of which gcc says 0 at once. A call and a volatile object's reading are such too; those stay open here, which keeps a type too many and none too few;
- inside those: a cast's type, a compound literal's, the enumeration of each enumerator; **not** what only `sizeof`, `offsetof` or `_Alignof` names;
- each `static` or global variable the unit defines; an array declared without its size and defined with it is there twice;
- every base type (`int`, `long`) spelled in a typedef, a structure or a variable of the text, dropped ones too, but not one only a function's prototype spells;
- **outside every function**, an enumerator or a cast belongs to the next variable defined at file scope, whatever spells it: a structure's array size, an assertion, another
  enumerator's value, an initializer in braces, a compound literal and its array. It is kept when that variable is in the object. An `extern` declaration and a function's own variables take nothing.

The last two rules need the whole text in its order, of which c2r's reduction (`arbace.kernel.c2r.reach`) leaves nine tenths out. The reduction finds both on the tokens before it cuts
(`*types*`, off for c2r, whose texts stay the same).

**Functions.** A function a BPF program is attached to has its arguments read from the registers its declaration says. Two sorts are left out, by name in the result's `:left`: those that return a
structure in memory (its address takes the first register), as pahole leaves them: one of more than 16 bytes, one with a field that isn't at a place its type may have (a packed one of 9 bytes, or of 8:
read-landing-4; the processor's ABI, and pahole's answers for nine such structures, `test/core/kernel/btf/results.c`), a `long double` beside something else; and those of which the object has only a clone gcc made for its own calls (`.isra`, `.constprop`).
pahole tells by the debug information which clones still take their arguments where declared (class 2); the C text does not tell, and a wrong signature is worse than none. **A Rust object** has neither
sort: its exported functions have the C names and the C calling convention, and its private ones have mangled names and Rust's own convention, so those get no type.

`btf-unit` says on stderr what the table has no word of: these functions, those the C text doesn't define (`:unknown`), and a per-CPU variable defined inside a function (`:unsaid`), which pahole leaves out too.

### 4.3 Many units, and what the link adds

`merge` makes many units' types one: a definition stands once; a name with one definition is that definition everywhere, also for a unit that only declares it; a name the units define
differently is as many types, and what refers to one is not what refers to another. With the units' OBJECTs, only the functions stay that a name finds: one that is `static` in several units is
at several addresses and goes; of a weak definition and a strong one the strong stays. The declaration tags on a function that goes go with it; a type that goes while anything else names it is refused
(before 2026-12-28 the tag fell to whatever type took the number). `--ids=ELF` then does the link's part, from the sets in the `.BTF_ids` of ELF, which must be as the
linker left it (a finished one is in the ids' order and no longer says whose flags are whose): the tag `bpf_kfunc` on each kfunc, `bpf_fastcall` by its flag, an arena's
pointers, and for implicit arguments a second function `NAME_impl`. A tag the table has already is not written again. `ids` writes the ids: a name, a set (its count, then the ids in order), a set with flags.

`fill FILE` writes them into the linked file, in their place, over its own `.BTF` (kernel-btfids-1226): the last step of the link, after which the exception table and the ids are the image's.
`--base=vmlinux` for a module, whose numbers follow the base's; of several types of one kind and name the first has it, so the base's before the module's. A name without a type stays 0 and is
told, as the kernel's tool warns; `--strict` ends there, as the tool's `--fatal_warnings` does for CONFIG_WERROR. Refused: a section with ids in it already, a kind other than the four, a kfunc whose
flags differ between two sets (the tool ends too; until 2026-12-28 `merge` alone asked, and a table that is given goes through no merge), a section with bytes that no symbol `__BTF_ID__` names. Judged by
`bin/repr-asm btfids-check`: thirteen sections of our own against what 7.3.11's `resolve_btfids` left of them, over tables of 15 and of 70,015 types, with the names missing and the refusals' words, eight controls; and, by hand,
the arm64 `vmlinux` of 7.3.11 and the 52 modules of that build that have the section: all 53 sections byte for byte (4,563 words). Not built: `.BTF.base` (`--distill_base`), which only
modules built outside the kernel's tree have.

**The types' order.** `merge` writes the types without a name first and the others in the bytes' order of their names, equal names as they stood (`by-names`), as the tool leaves them. The kernel needs
it: 7.3.11 looks a name up in `vmlinux`'s table by halving, from the first type with a name on, and takes the order for granted (`btf_check_sorted` in `kernel/bpf/btf.c` returns for `vmlinux` before
it compares; a module's table and a program's it does test, and goes through one by one when it isn't sorted). In another order names are not found, and nothing says why; so `fill` refuses such a
table. The tool also leaves out of a module's table a function equal to one of the base's; one kept would do no harm: a lookup asks the base first.

**By parts.** `--parts=DIR` merges N units at a time (`--width`, 64) and then the parts, each kept in DIR, so that thousands of units need little memory and a run goes on where one stopped. A name
with several definitions must be known as such in every part, or a unit that only declares it is bound to the one its part has: the parts are made again with the names found until none is new.
K0's 541 units: the same bytes as at once.

**A module's types** (split BTF): `merge --base=vmlinux` writes only what the base has not, numbered behind it and sorted among themselves, a name the base has as a string by the base's offset.
Nothing of the base changes; a structure the base only declares and the module defines is the module's own, beside the base's declaration.

**Per-CPU variables.** A unit's section says where a variable is in the unit alone, and a reader of the kernel's BTF finds one section by its name. So units with more than one are merged
with `--link=ELF`, the linked kernel, whose symbols say each variable's place; without it such a merge is refused. The unit's own sections beside `.data..percpu` (`.data..percpu..read_mostly`),
which the kernel's link puts into it, are written under their names and go there too (class 3).

**What the kernel tests.** At its start 7.3.11 tests of `vmlinux`'s table the header, the strings and each type by itself. A type id is refused only past the format's most (0xfffff); one that names no type, or
another type than meant, it takes without a word, and so it does a table out of order. Booted as controls: with the units' order it finds 0 of the 300 names; with one pointer to
a type that isn't there it goes on as if nothing were wrong; with one past the most it says `Invalid type_id` of that type, has no table for its probes and refuses the modules. So `fill` refuses both, before an image is made of the file.

**The reader** refuses by name what is no BTF: another byte order, a section or a type past its end, a kind unknown, a name or a reference to nothing. The writer refuses a member past 2 MiB
in a structure with bit-fields, for whose place BTF has 24 bits, as pahole does; a size, a place or a number of elements past 32 bits, which was cut; and more than 0xfffff types, the most the kernel takes (`fill` too).

### 4.4 A kernel with units in Rust (krbtf-1226)

A unit's Rust object has no debug information, and the build's pahole passes over Rust. What the kernel needs of the table is a name with a type: a `struct_ops` finds its stub functions by the
name `kallsyms` has for their address, `.BTF_ids` names the kfuncs, a program's external variable is a name in the table and in `kallsyms`. The questions, and the answers built:

| Question | Answer |
|---|---|
| Where does a Rust unit's entry come from? | From our maker over the C text the print was made of, beside the Rust object, which says what is there (`btf-unit OUT RUST.o DIR UNIT.i ...`). Not from a section in the Rust object: c2r and its prints stay as they are, and the types' names are the C's |
| The symbols | The object's own must be C's: rustc's mangled name of a `static` function or variable is one that no table has. The build renames them before the link |
| Types both sides have | One, by `merge`: by name and members, whatever the unit. pahole's finished table of the C units is one more input |
| Order and numbers | `merge` sorts by name, so every number moves: the modules' split tables are made again over it, and `.BTF_ids` filled after it |
| `.BTF_ids`, kfunc sets | By name, over the merged table. The Rust of a unit has the same ids as its C |
| Functions inlined or split by one compiler alone | The linked kernel decides: `merge --once=ELF` keeps those at one address there. A function that Rust inlined is not in the table; one that only Rust kept is |

**A table that is reused.** Beside a kernel wholly in C the table can be that kernel's: the source is the same, so the types and the numbers hold, and with them the C modules' tables. What does not
hold is what the compilers decide. `btf place TYPES OUT --link=ELF` writes the per-CPU variables' places as the kernel ELF has them, no number moved, and tells the functions that
ELF has not. Refused by name: a variable that ELF lacks (one under a mangled name too), or has another number of times; one with fewer bytes than its type; several of one name and size but of several types.
More bytes are allowed: rustc rounds a variable up to its alignment.

## 5. The judge, and the classes of what differs

The judge is pahole 1.32 over gcc 15.2's object of the same unit with `-g`, compared as sets of definitions whatever their numbers (`btf compare`). Measured on 2026-12-26:

| | |
|---|---|
| The format | Alpine's `.BTF` and every unit's read and written: the same bytes |
| One unit from its C text | 28 of K0's 541 units (nine chosen, the others drawn at random): 21,085 definitions the same; 24 units without a difference, four with classes 1 and 2 alone |
| Many units, `merge` | K0's 541 units, 561,091 types, become 27,022; the inputs here were **pahole's own** units, so this judges the merge and not the reader. Against pahole over the linked object: 11,193 functions the same, 10 lines of difference (class 4) |
| Per-CPU variables | K0 has none (one processor), so its merge has no such section, with `--link` or without, as pahole's has none. Alpine's 402, cut by a program of ours into 58 units with places of their own, came back from `vmlinux`'s symbols as pahole has them, 0 differences |
| The link's part | Alpine's 228 kfuncs, 230 tags and 6 `NAME_impl` made again; `.BTF_ids`: 2,219 of 2,219 words the same |
| Alpine by parts | 2,278 units of `vmlinux.o`, **pahole's own** again, become 107,793 types (about 25 minutes at 2.1 GB): every structure, union, enumeration, typedef, variable and tag as in the reference image's table (107,494 types); functions differ (class 5) |
| A module's types | `mbcache`, `ext2` and `virtio_blk` of Alpine over pahole's base: 17, 151 and 30 functions and every other type as pahole's split tables have them, 0 differences |
| A running kernel | Alpine's 7.3.11 linked again with our table in place of pahole's, booted on 2026-12-26: `/sys/kernel/btf/vmlinux` is ours byte for byte (4,717,216), the three modules load with our split tables, `ext2` with its ids over them; of 300 functions the kernel is asked for by name (a probe's `$arg*`) it finds the 260 it finds with pahole's table |
| In `kernel-build` | Alpine's table given, the per-CPU places and `.BTF_ids` by `place` and `fill-ids`: 8,876 of 8,876 bytes as the reference's; its three modules' tables given, `ext2`'s ids filled over them (KERNEL-HOST-SURVEY.md §7, "The types") |
| A Rust object | five units of `lib/`: each of the 42 functions they export gets the type we give it under gcc's object; three private functions of `sort` have none |
| A reused table (§4.4) | Alpine's own table against 110 units in Rust, 2026-12-27: 1,768 functions compared by the registers their Rust takes (rustc's optimized IR). Two differ from the declared type, both `static`, and in both the print has the C's signature: of `__sme_early_map_unmap_mem` rustc drops a parameter that is the same constant in every call, so the next one stands a register lower; of `print_wakeup_source_stats` it drops a result nobody reads (gcc's clone too). A planted parameter less is found. 64 of the table's functions have no symbol in the Rust objects (inlined there, all 64 in the prints); the 88 ids are the C's. The per-CPU variables of three units of seven stand in another order |
| `place` | Over Alpine's own kernel: the same bytes, no function missing. Over that kernel with ten units in Rust: no variable moved, five functions told |
| Our tables merged into pahole's | The 28 functions and per-CPU variables of three units (`io_uring/bpf-ops`, `xen/spinlock`, `ipv4/proc`) taken out of Alpine's table, our tables of the Rust objects merged in: the reference's again, every type the same, but for one function that Rust inlined. Control: with rustc's names left in the objects, 18 functions and the 3 variables are missing |

`arch/x86/kernel/alternative.o`, whose one pointer of ours alone stood here as not explained, has no difference any more (2,019 the same): the operand of its `__builtin_constant_p` acts (§4.2). **Not measured:** the other 513 units through our reader; interpreted, that is some 15 to 20 hours, so it waits for a compiled reader.

Classes:

1. **Qualifiers' order.** `const volatile T` is const around volatile or volatile around const as the unit's text first needed one or the other. Both say the same type. We write
   const innermost.

2. **Clones.** A function of which only gcc's `.isra` or `.constprop` clone is in the object: pahole has 279 of K0's 531 (counted by unit), we none (section 4.2, KB-D6). No Rust object has one.
3. **A unit's other per-CPU sections.** pahole passes over `.data..percpu..read_mostly` and its like in a unit's object, where they are sections of their own; we write them, for the merge.
4. **A name's other uses** (merged only). pahole takes a weak definition's parameter names over the strong one's for 3 functions; we take the strong one's. It drops 2 functions whose name is
   also a `static` of another shape in a unit that inlined it everywhere; we keep them.
5. **Functions of a merge of pahole's own units** (Alpine). 14 weak system calls' stubs differ by a parameter's name (class 4). 223 stand in ours alone: 196 are in the image as a clone only, which pahole
   gives a type in the unit and none over the link (why is not established; no symbol has the name, so nothing is attached to it), the others are of class 4. The test that would tell: one such function
   (`bpf_trampoline_lookup`), pahole over its unit, over that unit alone after `ld -r` and after a final link, and over it joined with a second unit. Lost at the first join, it is what the link makes of the debug
   information's addresses; lost at the final link, the places of the parameters; lost only with the second unit, pahole's merging of units. 44 stood in pahole's alone: 35 by a fault of ours, now
   repaired (the cold part of a clone, `f.isra.0.cold`, was taken for a second function), and 9 of the units `*.pi.o`, whose symbols the build renames, so that pahole over the unit finds no
   symbol of the name; the linker's script gives the names back.

`bin/core-kernel cstruct-sample` runs the check: our files' BTF, reduced and whole, against pahole's records, made with the pinned gcc 15.2 (gcc 16.2 for arm64 gave the same bytes for `forms.c` as first written, 2026-12-26); the units merged against pahole's of the linked object; the link's part on
an object of our own; and a control for each rule of section 4 (the rule left out, a file must differ).

## 6. Limits

- **Judged on K0's units and our files.** Alpine's units have what K0's lack (kfuncs, BPF). The link's part was judged on Alpine's finished BTF alone: its tags and second functions
  taken away by a program of ours and made again. For the seven kfuncs whose `NAME_impl` is a function of its own, what the text declares had to be put back by hand.
- A tag only declared, never defined, in a cast at file scope is left out, not refused.
- An enumerator used inside the definition of its own enumeration's structure is not counted as a use.
- `_Complex`, `_BitInt`, decimal and `_Atomic` types are refused by name; pahole refuses the first and the last too. So is a text with `btf_type_tag` or `btf_decl_tag`: gcc 16 keeps them
  (gcc 15 ignores both, and the kernel then writes neither; its function `btf_decl_tag` is not the attribute), and the writer has no rule for them yet.
- A structure that one unit defines over a declaration `struct x;` stays apart from the same structure of units that define x, when the units define several x: more types than pahole's, none wrong.
- The pointer to an array in a cast outside every function (`(struct z (*)[3])`) keeps nothing; a typedef of a qualified array typedef, under one more qualifier, keeps one too many.
- The registers are x86-64's; another architecture's rule for results in memory is not written.
- The table that was booted is our merge of pahole's units, not our C reader's; no BPF program was loaded over it.
- Functions of the object without a C definition (an assembler's) have no type; they are given as `:unknown`, and `btf-unit` says them on stderr.
- **Met by a kernel at hand** (2026-12-28): none of the faults above. Of Alpine's 228 tagged functions none is at two addresses; 55 of its structures of 16 bytes or less have a field off its place, and no
  function and no pointer to one returns any; of 3,050 objects none has a per-CPU variable inside a function; its table has 107,494 types, a tenth of the most.
- `.BTF.base` is not written.
- A function whose parameters rustc changed keeps its declared type in the table, reused or made: nothing in a Rust object says so, where pahole reads it from gcc's debug information. One was found in 110 units. A probe
  that takes the table's word reads a wrong register there.
- A table reused names functions the kernel no longer has: an attachment is refused by the kernel for want of the address. `place` tells them and takes none out, since that would move numbers.
- `merge` of pahole's table with a Rust unit's own is judged on three units, each about two minutes in our interpreted reader; no kernel was booted with such a table. The kernel with 110 units in Rust and `place`'s table is not booted either.

## 7. Decisions, not ruled

- **KB-D1. Where the types come from.** (a) The C text, for every unit; built. (b) pahole for C units, ours for Rust's, then merged. **Recommendation: (b) for a first kernel, (a) when all 539
  are read**: (b) changes nothing for the units that stay C.
- **KB-D2. A Rust unit's functions.** (a) The C text's types under the Rust object's symbols; built. (b) The Rust types as they are. **Recommendation: (a)**: BPF programs are written against the C names.
- **KB-D3. Qualifiers' order** (class 1): (a) const innermost always; built. (b) gcc's, which needs the order in which its front end met the variants. **Recommendation: (a).**
- **KB-D4. The numbers of the types.** (a) Our own, in the order of the types' names, which the kernel needs (§4.3), and `.BTF_ids` resolved over them; built. (b) pahole's order. **Recommendation: (a)**: nothing outside the image keeps a number, except the modules, made with it.
- **KB-D5. Modules.** (a) Written as split BTF by us; built (§4.3). (b) MODULE_ALLOW_BTF_MISMATCH set. **Recommendation: (a)**; (b) loses their types without a word to the user.
- **KB-D6. Functions the compiler changed** (clones, parameters passed otherwise than declared): (a) as pahole decides, by the object; what we have of it is in section 5. (b) all by the C text.
  **Recommendation: (a)**: a BPF program attached to a function reads its arguments from registers.
- **KB-D7. The table of a kernel with some units in Rust.** (a) That of the same source's kernel wholly in C, with `place`; built. (b) pahole over the kernel at hand, our tables of the Rust units merged in; built, judged on three units. **Recommendation: (a) while
  the C kernel is at hand**, since the modules' tables stay valid; (b) for a kernel without it.
- **KB-D8. What a unit's table leaves out.** (a) Said on stderr; built. (b) Refused: K0's own units have functions with results in memory, so no table of it could be made. **Ruled: (a)** (the user, 2026-12-28).
