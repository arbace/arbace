# The kernel's objtool, done by our own tools (kobjtool-1226)

2026-12-26, for the kernel demo (github.com/arbace/kernel-demo). The kernel's build runs a tool of its own, objtool, over every object after the
compiler and the assembler. Some of its work is checking, some is rewriting: tables of places in the code that the running kernel patches or looks
up. An image made by our tools alone needs that part done by us. What it does in the demo's minimal configuration (K0, Linux 7.3.11, 568 objects) and
in Alpine's `linux-virt` (2,284 units of `vmlinux` and 889 modules), what of it a boot needs, and what is built. No text of the kernel stands here. The decisions KO-D1 to
KO-D11 are recommendations; **none was ruled by itself**. What was built by them the user confirmed as built on 2026-12-27, with all of the kernel's tools. KO-D12 to KO-D14 are newer: the user ruled them, each (a), as built, on 2026-12-28 at 20:31 UTC.

## 1. How these facts were obtained

objtool's source is GPL 2, and nothing here is ported from it. But the author of this survey is not free of it, and the record says how far:

- **Read, in the source**: when this work began its task said to read `tools/objtool`, and in `check.c` were read a list of its functions' names, the order of
  its actions, and about 150 lines, among them the whole of what makes the `__pfx_` symbols. The line was drawn afterwards: the source is not
  opened again, and the pass that followed from those lines (`--prefix`) was taken out. It was written since by another agent (korc-1226), which has
  opened no source of the tool, from the tool's answers alone (section 5.2). In detail, by the author's transcript: the functions' heads; one search for the option's name; 158 lines, in which `create_prefix_symbol`, `create_prefix_symbols`,
  `grow_cfi_symbols` and `validate_symbol` are defined; and of some 200 lines those that name an option or call an action. None of the names of sections, annotations or thunks that the passes
  here know stands in what was read. The order of the passes was read first and shown by outputs afterwards.
- **Read, as an interface**: the build's own files that say which options an object gets (`scripts/Makefile.lib`), objtool's documentation, and the kernel's headers that
  describe the tables to the kernel's own code: `static_call_types.h`, `jump_label.h`, `orc_types.h` (layouts and numbers), and `objtool_types.h` (the
  annotations' numbers alone).
- **Asked of the tool**: everything else. Each unit of K0 was compiled again without the tool and compared with what the tool makes of it; Alpine's units,
  which the tool has not touched one by one, were run through it one option at a time; and files of our own (`test/asm/objtool/`) put one question each: which
  symbols count, which branches, which sections' places do not count as taking a function's address (some 90 section names, one function each),
  which calls `--hacks=noinstr` changes.
- **The order of the passes** was read, but its outputs show it alone (`test/asm/objtool/order.s`, the options given in three orders, one output): the
  tables' sections stand as static calls, retpolines, returns, calls, seals; the section symbols the object lacked stand in
  the order in which the first four tables, so ordered, first name them, which another order of the four would change; and a jump that
  `--hacks=jump_label` makes a no-op is in no table, so that pass comes before them. Where `--hacks=noinstr` and the checks stand cannot be shown by outputs; ours follows its own reasons there (section 3).

## 2. What it does, option by option

"K0" and "Alpine" say whether the configuration asks for it. Alpine's links all objects into one first (`vmlinux.o`, 860 MB with its debug sections) and runs the
tool once over that (`--link`), since IBT is on; K0 runs it over each object.

| option | what it writes | K0 | Alpine | needed for a boot? | here |
|---|---|---|---|---|---|
| `--static-call` | `.static_call_sites`: 8 bytes a direct call or jump to a static call's trampoline: its place, its key's, +1 for a jump | yes: 21 objects, 208 rows | 8,069 rows | no, booted without it (section 4): the call goes through the trampoline, which is patched too | **built** |
| `--hacks=jump_label` | bytes: a jump marked 2 in `__jump_table` becomes a no-op of its length, its relocation NONE | asked, nothing to do (no jump labels) | 8,082 rows in the table | **yes** by reading (no configuration with jump labels was booted): a branch that should be off is taken until its key is first patched | **built** |
| `--hacks=noinstr` | bytes: calls of a coverage compiler in sections that must not be instrumented become no-ops | asked, nothing to do | same | no (no coverage) | an object that has one is refused |
| `--retpoline` | `.retpoline_sites`: 4 bytes a branch to an indirect thunk | no | 8,459 rows | no: the calls keep the thunk | **built**, section 5 |
| `--rethunk` | `.return_sites`: 4 bytes a jump to the return thunk | no | 57,777 rows | no: the returns keep the thunk | **built**, section 5 |
| `--hacks=skylake` | `.call_sites`: 4 bytes any other direct call outside `.init*` | no | 185,103 rows | no: read for one mitigation's call depths | **built**, section 5 |
| `--ibt` | `.ibt_endbr_seal`: 4 bytes a function that begins with `endbr64` and whose address nothing takes | no | 12,287 rows | no: hardening | **built**, section 5 |
| `--prefix=16` | symbols `__pfx_NAME` for the padding before functions | no | yes | no: names in traces | done (section 5.2) |
| `--orc` | `.orc_unwind_ip`, `.orc_unwind`: 4 and 6 bytes a place where the way to the caller's frame changes; `.orc_header` | no (the guessing unwinder) | 396,250 rows, 4.0 MB | no by reading: the kernel warns and unwinds nothing | **built** but for the header, section 6 |
| `--uaccess` | nothing: it checks | yes | yes | no | **made**, section 7a |
| `--noinstr` | nothing: it checks | no | no | no | **made**, section 7a |
| `--noabs` | nothing: it checks | yes | yes | no | refused, by reason |
| `--mcount`, `--cfi`, `--fineibt`, `--sls`, `--stackval`, `--unret` | | no | no | | refused, by reason |

In K0, then, the tool changes 21 of 568 objects, and only by one new section in each, sometimes with a section's symbol.

## 3. How it is computed

`arbace.asm.objtool` (`bin/repr-asm objtool PASS... IN OUT`, or `--list FILE`) reads an amd64 relocatable object with `arbace.asm.elf/read-object`, decodes the
sections of code with `arbace.asm.amd64.decode`, adds, and writes with `arbace.asm.elf/write-object`. What it writes is read again; if a section,
relocation or symbol that was there is not as it was, the object is refused. An object no pass changes is copied. A section of code that names nothing a
pass asks for is not decoded.

**Refused, not left out** (kernel-objtool-read-1226; `test/asm/objtool-refused/`, each rule left out by `ARBACE_OBJTOOL_FAULT`). A place missing from a table is silent at the build, so an
object is refused by name when a relocation to a trampoline or a thunk stands as a call's or a jump's and the decoded instructions have no such branch (data in the code before it, a
16-bit form); when a branch goes to a *local* trampoline or thunk by its place, its relocation naming the section or none written; when a static call has a prefix (the kernel writes the bare
instruction over the place); when two symbols have the key's name. For `--ibt` a function named within 16 bytes after bytes that are no instruction counts as taken: a seal too few is
hardening lost, one too many a fault. The real tool, asked: for a static call with a prefix it lists the prefix's place, for a local
trampoline or thunk it writes no row, and it says nothing of either; so ours is the stricter one, on purpose.
Of `--ibt` it was asked too: a function without a size is not sealed (nor by ours); one named only through the global offset table is (not by ours: its address is taken); one named only as a distance from a table's
own base (`.long f-base`) is sealed by both, the tool with a warning, and would fault if it were called so: no unit of Alpine's has one.

**The order of the passes**, and why ours has it:

1. `--hacks=jump_label`, which changes code: the others are to list and follow the code as it will run. A jump that becomes a no-op is in no table.
2. What only refuses: `--hacks=noinstr` (ours makes no no-op, it refuses the object that would need one) and `--refuse-bare` (section 9). They need the decoded branches and nothing else, so they come before any table is made. (`--hacks=noinstr` stood among the tables, where the tool has it;
   it was moved, since nothing there depends on it.)
3. The tables. None reads what another writes, so for the kernel, which finds each by its section's name, any order would do. Theirs is the order of the sections in the object, and of the section symbols they add; it is the tool's, as `order.s` shows, so that a whole object can be held
   to the tool's. That comparison is the reason, and the only one: with another order each table would be as right and none could be judged without sorting.
4. `--prefix`: its symbols stand after those the tables add, by the same comparison; the rows of `--orc` ask for the places, which are known before, not for the symbols.

The checks (`--uaccess` and the rest of the validation) follow every path of a function. They say nothing about the bytes, and a compiler that is ours, or
gcc's objects that passed once, gain little from them. They were refused at first, never passed over in silence; since 2026-12-26 `--uaccess` and `--noinstr` are
made (section 7a), and the others are refused by name (section 9).

## 4. What stands

- K0: 568 of 568 objects equal to the real tool's: sections, their order, bytes, relocations, symbols and their order.
- `bin/repr-asm limits`: the files of `test/asm/objtool/` against the real tool's recorded answers, with altered records. 33 of 34 mutants of the
  passes caught (the one left writes an unchanged object again, which gives the same object).
- The kernel's link by our own tools (`bin/lib/kernel-link`'s steps) with our 568 objects in the place of the build's: `bzImage` is the reference's byte for
  byte (sha256 4de78354).
- The same link with the 568 objects **no** tool has touched: another image, without the table; it boots in kdvmm to K0's end with K0's 129 lines, one clock
  number apart. K0 needs nothing of objtool to boot; the table makes the image the reference's and the static calls direct.

## 5. Alpine's tables

- `--static-call`, `--retpoline`, `--rethunk`, `--hacks=skylake`: the direct branches, sorted by the symbol they name. In each table the jumps of all sections of
  code come first, then the calls. A static call is in its own table only; a call to an indirect thunk is in no table of calls; a call to the return thunk is; a call the
  annotations mark as staying within its function (`.discard.annotate_insn`, 7) is not. Nor is a call to one of
  three names: of a call to each of the 61,517 function names of Alpine's kernel, the tool leaves out `srso_safe_ret`, `srso_alias_safe_ret` and
  `retbleed_return_thunk`, and the indirect thunks. Position-independent code's `__pi_` names count as the names behind them.
- `--ibt`: a function that begins with `endbr64` is listed when nothing takes its address: a branch to it does not count, any other instruction with a relocation does,
  a 64-bit `lea` even when the assembler resolved it (other instructions so resolved do not), and so does a relocation of any other section but the tables of places in code (`arbace.asm.objtool`'s `not-taken`), `.debug*` and `.discard*` (of these
  `.discard.ibt_endbr_noseal` does: it is how the kernel keeps one).

- All 2,284 units of Alpine's `vmlinux`, each taken as a whole program, through these passes and `--hacks=jump_label --hacks=noinstr`: 2,284 equal to the real
  tool's. A first round found two differences the samples had not (the three names; the `lea`), both then asked of the tool with files of our own.
- The tool's one call over `vmlinux.o`: section 6.4.

`--ibt` is a fact about a whole program: it is made only with `--link`, for an object that holds all of it. `vmlinux.o` has 860 MB with its debug sections, of which the passes need
50 (joined without them, section 6.4). The seal's two halves (functions that begin with `endbr64`; places whose address is taken) can be collected object by object and joined at the link.

### 5.1 Modules (kbtf-1226)

The build calls the tool once for each module, over its joined object, with `--link --module` beside the options of `vmlinux.o`. `--module` changes two things in the tables, both asked of the tool:

- a static call whose key the module does not see (the kernel exports its trampoline alone) is listed by the trampoline, and the kernel finds the key at the load; without `--module` such an object is refused, by the tool and by ours;
- `.call_sites` holds the calls of `.init*` sections too.

`--hacks=skylake` makes its table only when `--rethunk` is asked as well; ours refuses it alone, by name. `test/asm/objtool/module.s` keeps these answers.

- **Three modules before and after the tool** (`mbcache`, `ext2`, `virtio_blk` of the demo's build, made again without it; their `.mod.o` and `.module-common.o` too): the seven objects equal as a whole, `--orc`
  included, by all options but `--prefix` and `--uaccess`; the five tables equal those in the build's own objects, made with `--prefix` (1,515 entries).
  "Equal" is sections, their order, attributes and bytes, relocations and symbols, not the file's bytes: ours keeps the sections' names in `.strtab`, the tool writes a `.shstrtab` for them (the four small objects, which get no table, are the same bytes).
- **Alpine's 889 shipped modules**: the kernel's own, already through the tool and the final link. Their five tables were taken out and made again from the code by ours (2026-12-26; interpreted, eleven light runs, 1.75 to 2.3 GB each) and compared by
  the places they name: none of the 889 refused, and **all 441,557 entries of the tool's are among ours** (static calls 11,366, retpolines 11,251, returns 69,610, calls 335,023, seals 14,307). In 676 modules the tables are the same; the others differ by what
  a shipped module no longer shows:
  - 2,696 seals more in 49 modules, all of `__probestub_` functions. The annotation that exempts them (`.discard.ibt_endbr_noseal`; 789 of its 796 in `vmlinux.o` are such functions) is gone from a shipped module.
  - 6 calls more in `kvm-amd` and `kvm-intel`: calls to just behind the next byte in `.altinstr_replacement`, whose annotation (7) is gone likewise.
  - Another order in 198 tables, the order within each section being the same: the final link has made one `.text` of several sections `.text.*`, between which the tool still had `.init.text`.

  This run says nothing of `--orc` or `--hacks=jump_label`: a shipped module's rows were made with `--prefix`, and its jumps are changed already. The comparison was a script's, not a check of the gate; one altered entry was caught by it.
- **`--orc` depends on `--prefix`**: with it the tool writes 1,551 rows for `ext2`, without 1,583 (`mbcache` 111 and 113, `virtio_blk` 329 and 333). With korc-1226's `--prefix=16`, by the build's whole command line in one call each, the seven objects are equal to the tool's again.

### 5.2 The symbols of the room before a function (korc-1226)

Alpine's compiler leaves 16 bytes before each function for the mitigations' code; `--prefix=16` gives them a name of their own, `__pfx_NAME`. Asked of the tool with 50 small texts, and read off Alpine's 48,767 such symbols:

- A function gets one when a row of `__patchable_function_entries` names the place exactly N bytes before it (N as given, any number). What the bytes are is not asked: 16 no-ops without a row give none (130 of Alpine's functions, from assembler files), and
  other bytes with a row do.
- Of several functions at one place it is the last of those of the first one's size, in the order of the symbols (all 117 orders of two to four functions of three sizes).
- The symbol is a function of N bytes, bound as the function is, never hidden. They are made in the order of the table's rows, after every other pass; a row that comes twice gives two.
- With `--orc` in the same call the N bytes have the row of the function's first instruction, whatever was found there, and none when that has none. An object that already has the symbols is judged as it is: they are functions like others.
- `test/asm/objtool/prefix.s`, `prefix-sizes.s`: recorded; 16 mutants, each caught. In the kernel: section 6.4.

### 5.3 In the tool's place (kbtf-1226)

`bin/lib/kernel-objtool OPTION... FILE.o` takes the tool's own command line and works in place, or into `-o OUT`; `arbace.asm.objtool/tool` is the same within a process, `--commands FILE` many command lines in one. An object that is refused stays as it was, and the exit is 1, by which
make stops. Every option that isn't done ends by its name. A check that isn't made (`--noabs`) does too, unless the caller names it as one to go without: `ARBACE_OBJTOOL_UNCHECKED="--noabs"` (KO-D11).
What a check that is made finds (section 7a) is said on stderr as the tool says it; the object is written all the same, and the exit is 0.

- **What is asked:** K0's build calls the tool for 568 objects: 566 with `--hacks=jump_label --hacks=noinstr --static-call --uaccess`, 2 with `--noabs` more. Alpine's calls it for `vmlinux.o`, for 7 objects of the three modules (`--module`), and 4 times with `--dry-run --noabs`, a check alone.
- **K0:** all 568 recorded command lines, done in place on the objects as gcc left them: 568 equal to the build's own, 547 of them the same bytes (the tool changes 21). 73 s and 1.68 GB, in two processes.
- **Alpine's modules:** their 7 command lines, by ours in place: equal to the tool's.
- One call takes some 13 s of a processor's time on stage 0, most of it for loading the program, where the tool takes a hundredth; for a whole build many command lines in one process are the way until it is compiled.
- **Inside `make`** (korc-1226, 2026-12-26): `make objtool=/ABS/bin/lib/kernel-objtool`, which the kernel's makefiles take as it is. `kernel-objtool --serve DIR N` is one process that answers every recipe, N at once, told through a
  pipe, until `--end DIR`; DIR must not have served before; `DIR/ours.tsv` has each call it did, `DIR/refused.tsv` each one it refused and the kernel's own tool did instead, with the reason, `DIR/warned.tsv` what the checks said. K0's whole `make bzImage` that way: 568 calls, **none refused**, `vmlinux`, `System.map` and `bzImage`
  the reference's byte for byte, 2 min 38 s. Alpine's, from a finished tree in which make did again all that names the tool: `vmlinux.o` with its debugging sections (860 MB) in one call, `.vmlinux.export.o`, and four checks with `--dry-run`:
  6 calls, **none refused**, `vmlinux.unstripped`, `vmlinux`, `System.map` and `bzImage` the reference's byte for byte, in 10 minutes and 11.4 GB. The file `vmlinux.o` itself is laid out otherwise than the tool's (its section headers stand elsewhere); what is linked from it is the same. In both runs `--uaccess` was
  named as not checked: over the whole `vmlinux.o` that check hasn't run.

**Booted** (2026-12-26, kdvmm): Alpine's 7.3.11 with our `.BTF`, and the three modules linked by the build's recorded command from objects after our step, with our split `.BTF` and its ids. They load; an Alpine disk is mounted through `virtio_blk` and `ext2`, 621 names listed and a program read (their sums the
tool's), a file of 200 lines written, renamed and read back past the cache; unmounted; all three unloaded; the host's `e2fsck` finds the disk clean. At each of the first requests to the disk (as many as fit 400 lines) the kernel's own trace shows the stack through the module's functions
to the system call: for that it reads the module's `.orc_unwind`. Every line is the one with the tool's modules, times apart.
**Control:** the same with objects no step was made on: the modules load and read the disk too, but every stack ends at the first function of the module, and the kernel says `Unpatched return thunk in use. This should not happen!`, which it says in neither of the others.

### 5.4 A kernel with these tables, and a stack through Rust (korc-1226)

**The kernel** (2026-12-26): Alpine's 7.3.11 with ten units of `lib/` as c2r and rustc made them (the kernel demo's `alp-1`: find_bit, rbtree, lockref, flex_proportions, extable, plist, siphash, refcount, once, timerqueue). Its `vmlinux.o`, joined without debug sections, 49.9 MB, by
`bin/lib/kernel-objtool` with the build's own command line (`--uaccess` named as not checked): equal to the tool's object, 426 s and 4.5 GB. Linked by the source's own script, once from each object: **the same `vmlinux` and the same `bzImage`, byte for byte**, 395,592 sorted rows. (`make` ran both links; the
object was put in the tool's place ready made; computed inside `make` since, section 5.3.) Beside the demo's own `alp-1` only debug sections, symbol table and build id differ.
**Control:** the same object with the 17 rows of the Rust `__rb_insert_augmented` 8 bytes too deep: the kernel's loaded bytes differ in those 17 and in the build id.

**The stacks** (kdvmm, a RAM disk and a module of our own, its tables by ours too; C's kernel beside it). Four traces the kernel prints, **each the same frames in the same order as C's, and no frame of C's is a `?`**:

| what | through | frames |
|---|---|---|
| a callback of the module's asks for its stack, in the middle of an insertion | `__rb_insert_augmented` | 12 |
| the same at the insertion's end, where both compilers jump to the callback: neither has a frame for the function | (left by a jump) | 11 |
| a warning, `refcount_t: addition on 0` | `refcount_warn_saturate`, where it stands | 9 |
| a fault, a tree with a broken pointer | `rb_next`, where it stands | 9 |

- The other `?` lines, old words left on the stack, differ in number between two boots of one kernel, C's own too.
- With the control's kernel the first trace has 3 frames: after `__rb_insert_augmented` every frame is a `?`. The other three stay whole.
- Kprobes at `rb_insert_color`, `rb_erase`, `rb_next` with a stack at each: Rust functions in the middle too (`rb_erase` < `rb_erase_linked`, `rb_insert_color` < `timerqueue_linked_add`), whole to the system call, the interrupt or the thread's start. Not comparable line by line: two boots of C's kernel
  share about 50 of their 70 to 100 different stacks, as many as C's and ours do.
- **One stack is shorter than C's:** a kprobe at the entry of `search_extable` gives one frame, C's the whole way through the page fault. It isn't the tables (they are the tool's). At a kprobe the kernel looks one byte past the probed address; rustc's function begins with a `push` of one byte, so the row found is the one after
  it, gcc's begins with a `sub` of four. The explanation was tested: gcc's `ksys_read`, a one-byte `push` first, is cut the same way in C's kernel, `kernel_clone`, a two-byte one, isn't; and with the probe 4 bytes further `search_extable` has the whole stack in both, 13 frames.

## 6. ORC (korc-1226)

`--orc` is **built**: `arbace.asm.orc` finds the rows, `arbace.asm.objtool` writes them. For every place in the code where it changes, a row says where the
caller's stack pointer and frame pointer are; the kernel's unwinder walks a stack by them. A Rust unit needs them as a C unit does: a trace through a function without
rows stops there.

**How these facts were obtained.** No source file of `tools/objtool` was opened for this section; of that directory only its documentation (`Documentation/objtool.txt`) was read. The sources are three:

- documents: that one and `Documentation/arch/x86/orc-unwinder.rst`;
- the kernel's headers that describe the tables and annotations to the kernel's own code (`orc_types.h`, `orc_header.h`, `unwind_hints.h`, `alternative.h`, `emulate_prefix.h`, `linux/objtool.h`, `objtool_types.h`,
  `annotate.h`), and `scripts/orc_hash.sh`, which makes the header's hash;
- the built tool's answers (7.3.11's): the rows it writes (`--dump=orc`), its messages, on the kernel's objects and on files of our own, a function or a section a question. `test/asm/objtool/orc-*.s` keep the answers.

Section 1 says that its author had read parts of the source before that line was drawn; the author of this section read section 1 and `arbace.asm.objtool`, which hold nothing about ORC's rules.

### 6.1 The analysis

From a function's first instruction every path is followed, with what is known of the stack at each instruction: which registers and which cells of the stack hold the caller's stack
pointer or frame pointer, as a distance. The decoder is `arbace.asm.amd64.decode`; what an instruction writes comes from its table. After a call nothing is known of the registers a call may change, but for one thing: a stack pointer put back from such a register (`mov %r9,%rsp`) has the value it had before
the call, since the compiler that writes so knows the function called.

| rule, as the tool answers | asked by |
|---|---|
| A row stands where it differs from the last one, also across functions; code that is nobody's or that no path reaches has a row of zeroes; so has the section's end. A section where nothing is known has none | `orc-paths.s` |
| A function is a symbol of type FUNC with a size. `NAME.cold` is a part of `NAME`; one listed in `.discard.func_stack_frame_non_standard` is not followed | `orc-paths.s` |
| The frame is given from the stack pointer until `mov %rsp,%rbp` (or `lea`) with the caller's frame pointer in the cell on top; then from the frame pointer until that gets another value | `orc-frames.s`: `frame`, `not_a_frame` |
| The caller's frame pointer is named by the first cell it was put in, until it is loaded back from there | `pointer_saved_twice` |
| A realigned stack is given from the register that keeps the caller's (R10, R13), once that is put in a cell of the frame, from the cell, and from the register again when it is loaded back | `realigned`, `realigned_kept`, `realigned_loaded` |
| A stack that begins where the old stack pointer was stored is given by that cell | `another_stack` |
| A stack pointer that gets a value nobody follows (another task's) keeps its distance | `another_task` |
| A call does not come back when the called name is one of 44, or a panic of Rust's core library, or a function of the object that holds no return, no jump out and no unknown jump. A call by a weak name does, whatever stands there | `ends` to `after_weak`; `orc-aliases.s`; `orc-rust.s` |
| Jump tables, `__ex_table`, `__jump_table`, `.altinstructions` add paths; a replacement's own rows stand between the original's instructions | `orc-paths.s`, `orc-alternatives.s` |
| Annotations (`.discard.unwind_hints`) set, save and restore the state | `orc-hints.s` |
| `.discard.annotate_insn`: 6, of an alternative only the replacements are followed; 7, a call within the function, which pushes 8 bytes; 8, a trap or a call goes on all the same. Others change no row | `marked`, `within`, `traps`, `comes_back_all_the_same` |
| `ud2` with the letters `xen` or `kvm` is a prefix of the next instruction (the kernel's `emulate_prefix.h`), no trap | `asks_the_hypervisor` |

The 44 names were found by a call to each of the 115,456 names of Alpine's kernel and to 1,043,051 identifiers of the kernel's sources outside `tools/`; Rust's by 1,090 names.
The list is what the tool answered; a name in neither set is not known to be missing.

**Where the tool warns and writes a row all the same, ours refuses by name**: two paths with other stacks at one place, a return or a jump out with a frame on the stack, a realigned stack with nothing that keeps the caller's, a jump into another function's middle, a
restore without a save, alternatives that leave other stacks, a system call in a function without an annotation (`test/asm/objtool/orc-refused.txt`). Four the tool gets wrong in silence: a frame of 36,864 bytes does not fit a row's 16 bits
and is written as -28,672 (ours refuses it); a push of 16 bits counts as 8 bytes, where the processor moves the stack pointer by 2 (run on one, 2026-12-26), as ours does; and it goes on believing a register that was
overwritten (`mov %rsp,%rax`, `xor %eax,%eax`, `mov %rax,%rsp`), which ours does not; and of a realigned stack's register it says so on any load of its cell, whatever register gets the value. No object of the kernel shows one of them. **What is taken on trust is said on stderr**: a stack pointer whose value is not followed, a path that runs into the next function.

**What no object of the kernel shows** (kernel-orc-read-1226: a reading of the pass with small texts of its own, by the headers, `objtool.txt` and LLVM's lists of what an instruction changes; `test/asm/objtool/orc-rules.txt`,
each with its rule left out as the control, `ARBACE_ORC_FAULT`). Each of these gave a wrong row, or none, without a word:

| input | now |
|---|---|
| an annotation of a type or signal no header has (type 8 was written as type 0 with the signal); two that differ at one place; a row of a table that names no place, or none in code | refused |
| a section that speaks of code and is not read: a table's name with something after it, a `.discard.` section not listed as silent (`.discard.reachable`) | refused |
| a second row of `__ex_table` or `__jump_table` for one instruction; the place `xbegin` goes to | followed |
| a call into a function's middle without annotation 7 (`objtool.txt`, warning 11); a branch of 16 bits; a replacement whose size ends within an instruction | refused |
| the cell of the caller's frame pointer popped into another register, freed or written over | named no more; refused where the pointer is in no register either |
| a register that kept the stack pointer, changed by `vmcall`, `rdpkru`, `int`, `movabs` | not believed |
| code of no function that two functions come to with other registers | both followed |
| a jump through a table of label addresses in `.data.rel.ro.c_jump_table`, where the kernel puts a C unit's own (`goto *`; `orc-labels.s`, gcc's text of our C); it was refused, as a jump out with a frame on the stack | followed; other constants' addresses between the table's and the jump, a string's, are gone past, as the kernel's tool does (lm-goto-1231) |
| code of a function no path comes to (warning 2): behind a jump table of distances, a `.cold` part without its function | said on stderr, a sentence an object |

What the tool answers to 66 such texts (2026-12-26): 23 as ours. Where ours refuses, the tool stops with an error for 15 and warns for 15; the other 5 it takes. It does not follow `xbegin`'s target, and says so as code no path reaches. None of our rules was
changed for it yet. Not changed either: a function within another, whose later part is taken for nobody's code.

**Silent faults cured** (orc-cures-1228; read-landing-4 and 13 of 2026-12-28). In each a wrong row was written, or none, and nobody was told. No row of a kernel object at hand changes by it (6.4). Each has a text in `orc-rules.txt`, which must not hold with its rule left out:

| input | now | rule |
|---|---|---|
| `xchg %rax,REG`, whose %rax the instruction doesn't name; `xchg %ax`, `fnstsw %ax` | followed | `exchange` |
| the cell of the caller's frame pointer written over by any instruction that stores, by the operands of LLVM's table (a vector's store, an `xadd`, a `mov` that covers a part of the cell) | named no more, so refused where no register has the pointer | `stores` |
| the frame pointer saved below a stack that was realigned, then used for something else: no row can say where it is | refused, "the caller's frame pointer is lost" | `below` |
| the frame pointer loaded back by `mov` on one path of two and used once more, while its cell still holds the caller's | the cell is named again | `again` |
| a call of five bytes against another instruction's push at the same bytes: the return address in a trace is the call's last byte, where the row was the replacement's | refused, "leave other stacks at the last byte of a call" | `callers` |
| code of no function: a symbol without `.type` or `.size`, or none | said on stderr, a sentence an object; by `--uaccess` and `--noinstr` too, as not checked | `nobody's` |
| a frame pointer changed and never saved: the rows go on giving it as the caller's | said on stderr, a sentence for each function | `never` |
| an annotation that restores, reached before the save nearest to it: which save it took turned on the order of the paths | waits for that save; refused when no path comes to it | `nearest` |
| `syscall`, which changes RCX and R11, and `loop`, which changes RCX: a register that kept the stack pointer was believed after them | not believed | a mutant each |

Not seen still: a store over the cell through a pointer that is no known distance from the stack, or with an index; a `.cold` part whose function has another name.

**What a wrong rule of ours would change** (`orc-answers.txt`, 23 texts of read-landing-13): the reader put 21 plausible wrong rules in and the check passed each; now each is a mutant that one text tells. Beside each stands what the kernel's
tool does with the text (run, its source not read). For 16 the tool agrees: the same rows, or its warning where ours refuses. Five times ours differs on purpose: `cpuid` changes RBX, which the tool
doesn't see; the 16-bit `push`; `push2` and `pop2`, which it doesn't follow; `inc` of a register that keeps the stack pointer. For the two texts of a stack realigned over RDX it has no row, which ours can say. The number of texts in each file is part of what the check wants.

### 6.2 The sections, the header, the link

- `.orc_unwind` (6 bytes a row) and `.orc_unwind_ip` (4 bytes, a distance to the place, by a relocation to its section's symbol) stand last in the object, alignment 1.
- `.orc_header`, 20 bytes, is **not** the tool's: a C file carries it by a macro of `orc_header.h`, one for the kernel and one for each module, so a Rust unit needs none. It is the SHA-1 of the text of `orc_types.h`'s `#define ORC_REG_*`, `ORC_TYPE_*` lines
  and its `struct orc_entry`; the kernel compares a module's with its own. **On Alpine it is the SHA-1 of nothing** (da39a3ee...): busybox's awk refuses the script's pattern, the build goes on, and the build here and
  Alpine's own shipped modules have the same value. There the comparison checks nothing.
- The link joins all objects' tables (396,250 rows before and after); `sorttable` then sorts both tables together by place, and at one place puts the row of zeroes (where a section's code ended) first, since the unwinder takes the last row not after an
  address. `.orc_lookup` has no bytes in the file: the linker script reserves it by the size of the code and the kernel fills it at its start. `arbace.asm.linux`'s `sort-orc`, which `sort-exceptions` now also runs, gives sorttable's bytes (`test/asm/gld-orc/`).

### 6.3 What Alpine's 396,250 rows are

| rows | what | from |
|---|---|---|
| 336,807 (85.0%) | the frame found from the stack pointer, 115 different distances | pushes, pops, additions |
| 50,939 (12.9%) | nothing known: padding, data in code, code no path reaches | the paths |
| 7,035 (1.8%) | the frame found from the frame pointer | `mov %rsp,%rbp`, `leave` |
| 381 (0.1%) | realigned stacks (R10, R13) and stacks switched | few fixed shapes of the compiler |
| 1,088 (0.3%) | interrupted registers, the end of a stack | annotations only |

### 6.4 What stands

- K0: 567 of 567 objects with code, 66,084 rows, and Alpine's 2,284 units of `vmlinux`, 404,028 rows, through `--orc`: every object equal to the real tool's as a whole: sections, their order, bytes, relocations, symbols. None refused. (11 of
  Alpine's have no symbols once their debug sections are gone; the tool refuses them, ours copies them.) The joined `vmlinux` has 396,250, since equal rows of neighbours become one.
- The other passes and this one together, over the same objects: 2,851 of 2,851 equal, none refused (Alpine's with
  `--hacks=jump_label --hacks=noinstr --static-call --retpoline --rethunk --hacks=skylake --ibt --orc --link`, K0's with its own options and `--orc`), with the refusals of section 3 in place.
- 15 objects rustc made of units c2r printed: equal, 4,354 rows (section 7).
- After the cures of 2026-12-28 (6.1), the rules before and after over the same 4,488 objects, 769,305 rows: Alpine's 2,284 units, K0's 568 and 1,636 objects of kernels with units in Rust. **No row, no refusal and no sentence of before changed.**
  Four objects are told something new: `entry_64.o` of both kernels and `wakeup_64.o` change a frame pointer they never saved, and `retpoline.o` and Alpine's `entry_64.o` have code of no function (`__x86_indirect_call_thunk_rax`, `xen_failsafe_callback`).
- `bin/repr-asm limits`: `orc-*.s` against the real tool's recorded answers, 16 refusals by their words, 44 rules and 23 answers more (6.1). 99 mutants of the rules, each caught by one of them. The texts whose macros had followed the kernel's headers (`orc-alternatives.s`, `orc-hints.s`,
  `orc-paths.s`, parts of `orc-rules.txt` and `orc-refused.txt`, `gld-orc/link.lds`) were written anew by an agent that had opened neither, and recorded again. `bin/repr-asm gld-check`: the tables sorted as sorttable sorts them.
- The first rounds over all units found what the fixtures had not: a cold part named after a function's other name, annotations on calls and alternatives, the hypervisors' prefix, what a call leaves of the registers. Each is a fixture now.
- **The whole `vmlinux.o`**: Alpine's 2,284 units joined by the pinned ld without debug sections, 50.5 MB, in one call with its options but `--uaccess`. A first run (2026-12-26), without `--prefix`, took it whole and refused nothing: 16 min 18 s and
  4.6 GB on 16 threads, interpreted, against the tool's 7.6 s and 845 MB; everything equal but one row of 401,734, a cold part that only a replacement jumps to, cured since with a text of its own. The second, with the
  cure and `--prefix=16` in the same call: **equal to the tool's object for the same input and options**, sections, bytes, relocations, symbols and their order, 396,250 rows and 48,767 `__pfx_` symbols; 412 s and 4.55 GB. What the size asked for: functions followed by several threads, only the rows kept of a function that is done, the code read in parts that must meet
- The tool's own answer depends on the order its options are asked in: with `--prefix=16` in the same call as the rest it writes 396,250 rows for this object (Alpine's own number), with `--prefix=16 --hacks=jump_label` in a call
  before the rest 396,254. The 4 more are at `machine_real_restart` and `__crash_kexec`: a row for the 16 bytes of each one's `__pfx_` symbol, and one of nothing known where the function itself begins.
- `--prefix=16` in the one call with all of Alpine's options but `--uaccess`: every one of the 2,273 units that have symbols: equal, 397,990 rows; a tenth of the units joined: equal, 40,345 rows and 4,876 symbols; the whole object: above.
- Two functions of different sizes at one place: past the end of the shorter one the tool has no rows and warns that it falls through; ours goes on in the longer one. No object of the 2,851 shows it.
- In a joined object functions of several files have one name (34 of Alpine's 3,421 cold parts): a cold part's function is the one of its own file, by the file's symbol before it (`check-joined` in test/asm/gas_check.ae).
- Rust: 94 objects of 59 units that c2r printed and rustc compiled, with their C shims, by the options of their configuration: equal, 9,909 rows, and one unit each of the 59 joined into one object: equal, 7,640 rows. The tool warns there of instructions no path reaches, and so does ours.
- Three modules: section 5.1, booted: 5.3. `vmlinux`'s tables booted, and real stacks through Rust functions: 5.4.

## 7. rustc's objects, and our own compiler's

- The tool runs on any object, whoever compiled it, and so does ours. Rust code that uses static calls or jump labels needs the same tables. Of the
  demo's rustc objects kept in its store (11 of K3) none has a static call or a jump label, and the real tool changes none: 7 it leaves as they are, 4 it refuses as linked (ours copies them).
- **ORC on rustc's objects** (korc-1226): 15 units printed by c2r and compiled by rustc, 4,354 rows: ours writes the real tool's objects, all 15. The real tool takes all of them; on 4 it warns nine times of an
  instruction no path reaches (a `ret` after `ud2` in the small C functions beside the Rust), which changes no row. So a Rust unit gets its tables from the same step as a C unit, and a
  stack trace goes through it. Its panics are the one thing of its own: rustc's calls to the core library's panics do not come back, which the tool knows by name for some and not for others
  (not for a division by zero, `panic_cannot_unwind` or a cell's failures); after such a call it goes on into whatever follows. Neither those names nor ours were added (KO-D9).
- knative-1226's objects have no static call today. A native back end that emits a call to `__SCT__NAME` need not know the table: the pass over its object makes it.

## 7a. The two checks that are made: `--uaccess` and `--noinstr` (korc-1226)

`arbace.asm.regions` walks every path of every function, over the model the unwinder's tables are made from (section 6.1), and says where one breaks a rule: a call, a return or a string instruction's direction with the user's memory open (between
`stac` and `clac`), open twice or closed twice; a call out of `.noinstr.text`, `.entry.text` or `.cpuidle.text` where instrumentation wasn't allowed by an annotation. A sentence each, in the tool's words: `FUNCTION+0xOFFSET: WHAT`. Its rules, with
the names that are allowed (168 patterns of functions safe while the memory is open), are from the tool's documentation and from its answers to some 190 texts of our own and 81,077 names asked; the source was not opened.

- **What a translation can get wrong:** a function C inlines and rustc doesn't, called from inside such a region: no compiler says a word and the kernel runs.
- **The real tool's word over the Rust units printed so far**, first: 412 different objects of 221 units, each beside gcc's object of the unit (the demo's batches as they stood in its trees on 2026-12-26; the assembler agents' own units had no object to ask).
  `--noinstr`: two of the units, the system call's and the interrupt controller's, have `.noinstr.text`; the same functions call out of it, as often as in C (10 and 32 calls). `--uaccess`: one sentence C hasn't, `check_zeroed_user` of `lib/usercopy`, `redundant UACCESS disable`:
  a loop of the C printed as a loop over states whose jump table the tool can't follow back into the region. The machine code opens and closes the memory once each way. Of 44 of the units asked as linked objects none has a sentence of either check.
- **Ours beside the tool**, 1,331 objects: 845 of units (gcc's and rustc's), 347 of K0, and 139 with names changed so that both must speak. Every sentence of the tool's is among ours. Ours has more, for two reasons: the tool stops at the first in a function, ours names each place; and asked for both checks at
  once the tool says nothing of `--noinstr` in entry code that is in no function (`entry_64.S`: none with both, 29 with `--noinstr` alone; ours 33 either way).
- **Not done:** a frame that isn't as it was where the memory is closed; `--noinstr` without `--link`, which the tool refuses too.
- **The check:** `bin/repr-asm gas-check` with `test/asm/objtool/regions.txt`: 160 texts, each with the tool's words and, marked, what ours says beyond them and what it did not look at; 13 rules left out one at a time, each of which a text must see; 24 mutants (`objtool-mutants`).

## 8. Decisions (KO-D12 to KO-D14 ruled; the others confirmed as built, not ruled by themselves)

- **KO-D1** a pass after the assembler, on finished objects, not rows written by the compiler: (a), since gcc's, rustc's and our objects are treated alike.
- **KO-D2** the checks are not made and are refused by name: (a). Section 9 lists them. `--uaccess` and `--noinstr` are made since (section 7a); the others stay so.
- **KO-D3** what is written is held to the real tool's object, order included: (a).
- **KO-D4** `--ibt` only over a whole program, as the tool: (a).
- **KO-D5** ORC as a slice of its own, not before the demo turns to Alpine's configuration: (a). Done, korc-1226.
- **KO-D7** where the tool warns that a stack does not fit and writes a row, ours refuses the object: (a), since a wrong row misleads a trace without a word.
- **KO-D8** a stack pointer that gets an unknown value keeps its distance, as the tool has it, and is said on stderr: (a); refusing would refuse the kernel's own `__switch_to_asm`. On stderr and not in the build's
  `warned.tsv` (also under `--serve`, where it is the server's stderr): that file has what `--uaccess` and
  `--noinstr` find wrong, in the real tool's words, and these sentences find nothing wrong: they say what was taken on trust.
- **KO-D9** the names that do not come back are the tool's, also where it lacks one (`panic_const_div_by_zero`): (a), so that rows stay comparable. The cost is a path that goes on
  after such a call: said when it runs into the next function, refused when it reaches code with another stack.
- **KO-D10** a function named only as a distance from a table's base is sealed, as the tool does it (section 3): (a) while no unit has one; (b) taking every relocation into a function as taking its address.
- **KO-D11** in the tool's place a check that isn't made is refused unless the caller names it: (a); (b) said on stderr at every object and passed, 568 lines a build nobody reads; (c) passed without a word.
- **KO-D12** code of no function gets no rows, as the tool has it, and is said on stderr (orc-cures-1228): (a); (b) rows from each such symbol on, which would make other tables than the tool's; (c) refused,
  which would refuse Alpine's own `retpoline.o`.
- **KO-D13** a call whose last byte has another stack in the replacement is refused where the tool writes the last one's row: (a); (b) said and written.
- **KO-D14** a frame pointer changed and never saved is said, not refused: (a), since the kernel's entry code does it where no caller is.
- **KO-D6** `--prefix` by somebody who has not read the tool's code: (a). Done, korc-1226.

## 9. The checks, and what each would take

From `Documentation/objtool.txt` and the tool's help alone. A check writes nothing: it says at the build that the code breaks a rule. `arbace.asm.orc` already follows every path of a function (alternatives, jump
tables, exception tables, annotations) with what is known of the stack; "the walk" is that. **Uses it** says which of our configurations ask for the check.

| check | says | uses it | what it would take |
|---|---|---|---|
| `--uaccess` (made, section 7a) | a call, or a return, while the processor may touch user memory (between `stac` and `clac`) | all | the walk with one more bit of state, set and cleared by two instructions and by the alternatives that hold them; the list of functions that may be called so, which stands in the tool's code alone and would have to be asked of it by name, as the 44 names of section 6.1 were |
| `--retpoline` | an indirect call or jump that goes through no thunk | Alpine | no walk: each indirect branch of the code but the annotated ones. The least of all |
| `--rethunk` | a bare `ret` | Alpine | the same for `ret` |
| `--ibt` | an address taken of a place that is no `endbr64` | Alpine | built with `--refuse-bare` (below); the places whose address is taken are `ibt-seal`'s, the exceptions were asked |
| `--orc`, `--stackval` | other stacks at a join, a return with a frame, code nothing reaches, a function that runs into the next | `--orc`: Alpine, B3, B4 | with `--orc` most are made: ours refuses the object by name (section 6.1). Not said: an instruction nothing reaches. Frame pointers (`--stackval`): one rule at each call |
| `--noabs` | an absolute address in the code that runs before the kernel has its place | all, on two objects | no walk: the types of the relocations in those objects |
| `--noinstr` (made, section 7a) | a call out of code that must not be instrumented into code that may be | none | the walk with a depth counted by two annotations; the sections' names; what it says of a call through a pointer, to be asked |
| `--unret` | a way from the kernel's entry to a return before the processor's return predictor is cleaned | none | a walk through calls, from the entries on, over the whole program |
| `--sls` | a `ret` or an indirect jump without a trap after it | none | no walk: the next instruction |

What they are worth here: over gcc's code they repeat what the reference build has said. Over rustc's and our own compiler's objects they are news, and there the real tool can still be asked as the judge: K3's units
were cured of calls after which nothing follows by its words. **Recommendation:** `--retpoline` and `--rethunk` as refusals inside the passes that already decode every branch, since a bare `ret` in a kernel that relies on thunks is a hole
nobody else reports; `--uaccess` and `--noinstr` were made since, for the Rust units (section 7a); the others not. Not ruled (KO-D2).

**Built, off until that is ruled:** `--refuse-bare` (`bin/repr-asm objtool`; `ARBACE_OBJTOOL_REFUSE_BARE=1` in the tool's place). With `--retpoline` an object is refused by the place of the first indirect call or jump that goes through no thunk, with `--rethunk` by that of the first bare
return. The tool was asked which it means: near returns, near indirect calls and jumps, a far call, in any section of code, but not a far jump or return; not one annotated as safe (2); none in `.init*`, unless of a module. It warns and goes on; ours refuses. `test/asm/objtool-refused/bare-call.s`,
`bare-return.s`, `bare-init.s`, each taken without the rule. Alpine's 2,284 units of `vmlinux`, each alone: none refused, as the build's log has no such warning. 13 minutes, 2.07 GB at most.

**With `--ibt --link --refuse-bare`** (guard-ways-1231, 2026-12-31) an object is refused by the first address it takes of a place in its code where no `endbr64` stands, by an instruction or by its data: a call by it stops the
machine on a processor that checks the marks, and none here does. Asked of the tool, some 90 places in texts of our own: it says nothing of a call or jump itself, of a call through memory, of a place annotated as having no
mark (1), of a function's own places and those of its `.cold` part, of a place that is no instruction's beginning (`runtime_ptr_NAME` names the number within one) or behind the last, and of the tables `not-taken` lists and
`.debug*`, `.discard*`. It warns once a function; ours names the first. `test/asm/objtool-refused/unmarked.s`, `unmarked-code.s`, `unmarked-own.s`. 14 objects of Alpine's build by gcc, among them `fork`, `slub`, `verifier`, `entry_64`: none
refused, and none warned of. Not run over the others nor over `vmlinux.o`. The same questions showed that the tool seals a function that only `_error_injection_whitelist` names, where ours left it unsealed: cured (`injected.s`).
