# A kernel unit through Arbace's own native back end (knative-1226)

2026-12-25, for the kernel demo (github.com/arbace/kernel-demo): what an object of the kernel needs that the core's native code (doc/core/BACKEND-PILOT.md §17
to §35) does not give, what of it Arbace has elsewhere, in which order to build it. Read off the reference build of Linux 7.3.11 in its minimal configuration
(539 C units, gcc 15.2.0; the counts are readelf's over its objects). No text of the kernel stands here. The decisions KN-D1 to KN-D9 are recommendations; **none is ruled**.

## 1. What an object of the kernel is

| what | the reference's 539 objects | the native code today | what it takes |
|---|---|---|---|
| **a unit alone** | each unit an object, its other side gcc's | whole programs only (`native-exe`: every address known when the file is laid out) | the fragment unit (SPEC.md §13.5) is one translation unit of the flat dialect: names, internal and external, sections, weak marks, initializers. It is the input |
| **the calling convention** | System V's integer half: six registers, the stack, RAX; RBX, RBP, R12 to R15 kept | its own: a context in RBX, slots on an arena at RSI, the C stack apart (CR12-P61) | System V at every function (KN-D2). The kernel has no place for an arena or a context: a function may be interrupted anywhere and run on many stacks |
| **what a register holds past a type's width** | undefined: caller and callee each extend what they read | canonical: a slot holds the whole 64-bit value of its type | parameters extended at the entry, results at the call. `_Bool` is one byte, and the builder converts no `_Bool` result |
| **the stack's bound** | 16 KiB for the whole depth; a warning past 2048 bytes a frame | no concern: a slot for every value of a function | slots shared by values that never live together (KN-D4); a frame past the bound refused by name |
| **no red zone** | an interrupt writes below RSP | nothing is written below it (§29.1) | nothing; the finished text is checked |
| **no SSE, no x87** | `-mno-sse -mno-80387`: the registers are the user's | integer templates name none; floats do | a function that names one is refused by name |
| **relocations** | five kinds: `PC32` 22,644, `PLT32` 21,074, `64` 14,919, `32S` 10,570, and no other; the kernel's code model: a symbol is a signed 32-bit constant | constants | the assembler's own (§2) |
| **symbols** | global 7,194, weak 400 in 39 objects, local 12,250, undefined 10,858; none hidden in any of the 539 | one global a function | the assembler's directives; the fragment holds weak, alias and section, not visibility |
| **sections** | 71 names; code outside `.text` in 10 of them (`.init.text` in 236 objects), data in `.data..*`, `.init.*`, tables of pointers (`.initcallN.init`, `.init.setup`), merged strings | four fixed ones | flags and kind by name and by what the object is |
| **data** | initial bytes and 64-bit relocations | initializers run at the program's start | each initializer evaluated when the object is written: bytes and `symbol + offset`; anything else refused by name |
| **assembler at file scope** | 344 objects by exported symbols alone, more by static calls, initcalls | refused where it has data or relocations | handed to the same assembler in one text (KN-D1) |
| **assembler in a function** | bits, atomics, per-cpu, flags, user access, alternatives, `asm goto`: 119 objects with alternatives, 80 with exception entries | the C builder refuses the function | an operation of the flat dialect that keeps the statement; its text in our own instructions' stream (KN-D6) |
| **code gcc's optimizer removes** | calls of functions that exist nowhere, guarded by constants (compile-time assertions); static inline functions nobody calls | everything built | constants folded and dead arms dropped before the reach is taken (KN-D5); an undefined symbol gcc's object has not is an error of the build |
| **variadic functions** | the printk and vsnprintf family; not counted | ci's own area and `va_list` | System V's register save area; `va_list` already has its layout |
| **structures by value** | small ones in one or two registers, often | ci's convention: always memory | the classes are known (`arbace.c.bridge`); a marshalling at entries and calls |
| **helpers of ours** | gcc calls `memcpy`, `memset`, `memmove`, `memcmp`, nothing else | `rt.*` routines, called with their own registers | the three routines the templates call (a copy, a fill, a wide division) as local functions of the object: they call nothing |
| **jump tables** | gcc writes them here: a jump through a table in 53 objects | a switch is a run of comparisons | nothing for correctness; a balanced search first, for speed |
| **thread-locals, exceptions, floating environment, setjmp** | none | built | not needed |
| **objtool** | reads each object: static calls' sites, user access and noinstr rules | | our objects pass through the unit's own step until klink-1226's KL6 |

## 2. What exists and is used as it is

- **The object writer: none is written here.** `arbace.asm.amd64.obj/assemble` takes the asm crop's forms (instructions and GNU as's directives) to the bytes of a
  relocatable object, relaxes jumps, chooses relocations, and `arbace.asm.elf/write-object` writes it. The native templates emit the *same* forms. So a unit's native code
  becomes a list of the asm crop's forms, printable as a `.s` file, and the back end ends there. kasm-1226 and klink-1226 widen the assembler and the linker; this slice takes what they join.
- **The templates** (`arbace.kernel.native.amd64`) in their executable form: an address is the machine's, no windows, no polls, no steps.
- **The allocator** over them (§30) works on the same slots and can be switched on.
- **The reader, the checker, the builder**: `unit-fragment` builds the kernel's units a function at a time, a function it cannot build an exception kept with its name.
- **The demo's rung** (`bin/run-k3 rung`): an object in the place of gcc's, Kbuild's relink, kdvmm's boot, `bin/judge-boot`; and its harness.

## 3. The slices

Sizes in an author's sessions of about four hours.

| slice | what | size | proof |
|---|---|---|---|
| **KN1** | `arbace.kernel.native.obj`: a fragment unit to asm forms to an object. System V for integers and pointers, relocations, sections, weak and alias, data, strings, file-scope assembler, slots shared. One small unit of the kernel linked, booted, judged, a mutant refused | 1 | a fixture of our own against gcc's object under one harness; the `.s` assembled by the pinned binutils to the same bytes; the boot |
| **KN2** | constants folded and dead arms dropped over a fragment, `__builtin_constant_p` kept false as today; every unit without assembler of the first ten | 1/2 | no undefined symbol that gcc's object has not; the demo's harness on lib's units |
| **KN3** | an extended asm statement kept by the C builder as an operation, and its text laid into the function: operands to registers and memory, flag outputs, tied operands, section changes inside the text, then `asm goto` | 1 to 2 | asm1-1226's own programs, against gcc |
| **KN4** | structures by value, variadic functions | 1 | the ABI's fixtures (test/c's), against gcc on either side of a call |
| **KN5** | the 23 units of K3 by our own objects, then lib and kernel by the demo's ladder | 1 to 2 | boots, the harness |
| **KN6** | visibility and position-independent units (`arch/x86/boot/startup`) | 1/2 | the boot |
| **KN7** | code quality: arguments and values in registers across blocks (a linear scan, P100 (b)), compares joined to branches, switches by search | 2 | size and time against gcc -Os; the frame bound without exceptions |
| **KN8** | every unit; with kasm, klink, kpp: no foreign tool between the sources and the image | 2 or more | the boot of an image no byte of which gcc wrote |

KN3 is where the kernel begins: without it only units pass whose functions reach no assembler (not counted: 76 of lib's 86 objects show no
alternative, exception entry or annotation, but plain bit operations leave no such trace). It is easier here than for Rust: the statement's text goes to our own assembler
in the function's own stream, so a jump out of it, a section entry written from it and a symbol with an offset need no rule of their own.

## 4. Decisions, with recommendations (none ruled)

- **KN-D1, what the back end writes.** (a) The asm crop's forms, assembled by `arbace.asm.amd64.obj`, printable as text; (b) ELF bytes by a writer of its own. Recommended **(a)**: one object writer in
  the tree, file-scope and inline assembler in the same stream, and a judge for free: the pinned `as` must give the same object from the same text.
- **KN-D2, the convention.** (a) System V at every function, the frame on the machine's stack, slots relative to RBP; (b) the emitter's convention inside a unit, System V at external entries. Recommended **(a)**:
  (b) needs the arena the kernel has not, and any function's address may be taken.
- **KN-D3, the input.** (a) The fragment unit; (b) a linked program of one unit. Recommended **(a)**: (b) fixes addresses and needs a `main`.
- **KN-D4, the frame.** (a) Slots coloured by their liveness over the emitted code; (b) a slot a value, as the executables have; (c) wait for register allocation. Recommended **(a)**: (b) gives frames of kilobytes, and
  (a) stays useful under (c). Past 2048 bytes: refused by name, no switch.
- **KN-D5, dead code.** (a) A fold of constant conditions over the fragment, before the reach; (b) stubs for the names gcc drops. Recommended **(a)**: a stub hides a failed assertion.
- **KN-D6, inline assembler.** (a) One operation that holds the statement with its operands typed, emitted by the back end; (b) such functions compiled by gcc beside ours, as c2r's shim. Recommended **(a)** for KN3; until
  then the unit is refused by its functions' names, not mixed.
- **KN-D7, initial zeros.** The configuration asks every automatic object to begin as zero (`-ftrivial-auto-var-init=zero`). (a) The frame's memory zeroed at the entry; (b) nothing, as in C; (c) a store of
  zero over the object wherever its declaration without an initializer is reached. Built **(c)** over (a) (not ruled; the survey's first text had (a) alone): gcc does so, and under (a) an object of a block entered twice keeps its last value.
  An array whose length is known only there is zeroed there too (`granary`; until 30 December it began with what the stack held, without a word); `alloca`'s memory is not, as gcc 15.2 has it.
- **KN-D8, where a unit is not whole.** (a) No object, every refused function named with its reason; (b) an object without them. Recommended **(a)**.
- **KN-D9, objtool.** (a) Our object goes through the unit's own objtool step in the demo until KL6; (b) skipped where the unit has no static call. Recommended **(a)**: it is also a judge.

## 5. KN1 as built (2026-12-26)

`bin/core-kernel native-obj LIST OUT` compiles each unit of LIST into `ID.o` and its text `ID.s` (`arbace/kernel/native/obj.ae`). No program of the host takes part.

- **The road.** The unit is read and checked, `unit-fragment` builds the functions the unit's exports reach, `arbace.kernel.passes` folds constants, forwards stores and drops dead arms, the amd64 templates emit in their
  executable form, and the result is rewritten: unreached code and dead stores dropped, slots coloured, each slot a place relative to RBP, every register checked against a list (RAX to RDX, RDI, R8 to R11, and R14 and R15 saved where a deep expression needs them). `arbace.asm.amd64.obj` assembles it. So most of KN2 is here already.
- **C's front end** does the rest under `arbace.c.build/*object*` alone: attributes of declarations, integer types whole in signatures, narrow results of calls converted, initial zeros (KN-D7), `__builtin_isdigit` folded. Without it each text is as before.
- **Integers past 64 bits** and the products gcc's builtins check by them live in an area of the function's own frame.
- **`__builtin_return_address (0)`** is the machine's, read above the frame. The builder's stand-in for hosted programs, a constant, had come through: c2r's fixture found it, no unit booted here held it. In an inline
  function it is its caller's or refused (§12), and `__builtin_frame_address` is refused.
- **An inline definition that makes no symbol:** a call takes the unit's copy (`NAME.inline`, local), its address is the other unit's.
- **Refused by name, no object written** (after §6 and §7): floats and vectors, a C11 atomic operation, a constructor, ms_abi (at a call or a definition; its type in a header is taken since 27 December), -pg, a call that returns twice, an initializer that is no constant, a frame past
  the bound, a compile-time assertion that is still reached, `__builtin_frame_address`, `__builtin_return_address` in some inline functions (§12), an asm's constant that no caller gives, RBP as a clobber.
- **The judge** (`bin/core-kernel native-obj-judge`, the oracle tier): eight programs of our own beside gcc's objects of the same text (output, global symbols, sections), our text assembled again by GNU as to the same sections, bytes,
  symbols and relocations, no SSE and nothing below RSP; twelve planted faults and nine refusals. A fault that has no place in the unit is refused itself. Over c2r-objects' 183 fixtures as they
  stand (`--c2r`, 2026-12-26, after §7): 89 equal, 82 refused by name (one of them, `refused-call`, by an internal error's text), 9 that gcc refuses, that do not link or that define nothing, and three that differ for what
  gcc's inlining finds, excepted by name: `asm-stack`, `label-refused` and `bytes`.
- **An object's size gcc knows by inlining alone** (`__builtin_object_size` of an always_inline function's parameter) is unknown in ours, `(size_t)-1` as gcc answers where it does not know: right, but a run-time check
  beside it (the kernel's fortified string functions) stops nothing in our object where it stops in gcc's (`bytes`). Not ruled whether a unit may be ours before that is closed.
- **Options that ask other code** (krev-1226): `-fPIC`, `-mcmodel=large`, `-fcf-protection=branch`, `-fpatchable-function-entry=`, thunks, a stack protector (but -strong, §13), cleared registers (but used-gpr, §13), a fixed register and the like are refused by name; before,
  each gave the object of no option, and `bin/lib/kernel-objects` dropped what it did not know (`-m16`, `-pg`, `arch/x86/boot/startup`'s `-fPIC`). DECISION, not ruled: a hardening option is refused, not taken and said.
  On arm64 (native-options-1228): **`-mcmodel=tiny` is taken**, since it only promises that the program and its objects lie within 1 MB of one another, and the small model's `adrp` and `:lo12:` reach
  them too; **`-mstrict-align` is kept** (§13); `-march=armv8-a+crypto` stays refused by name: it only permits instructions, but the one unit that asks it (`lib/crc/crc64-neon`) is written in NEON's vector types and intrinsics, which aren't built.
- **`-fmin-function-alignment=N`** (fn-align-1228) is kept on every machine, for each function whatever its section or its own attribute: the largest power of 2 in N, as gcc 15.2 has it, and never less than the
  16 bytes that are the rule without it (1 for i386). Before, 32 and 64 were taken and the functions stood at 16 (`berths`, mutant `fn-align`).
- **A weak name that may be undefined, under -fPIE and -fPIC** (weak-pie-1228): on arm64 its address is read from the linker's table (`:got:`), as gcc 15.2 reads it. Before, it was the word in .rodata that an
  object at a fixed place has, which `gcc -pie` linked with a relocation of read-only memory, so the program died at its start (`a64/lanterns`, mutant `weak-word`). x86-64 refuses it by name (`refused-pic-weak`).
- **`.note.gnu.property`** is not written: with one object without it the linker drops the note of the whole output (khost-1226).
- **In the kernel** (Linux 7.3.11, the demo's `bin/run-k3 native`): `lib/ctype.c`, `sort.c`, `hexdump.c`, `cmdline.c` and `kstrtox.c` define the names gcc's objects do and need no other
  (`memcpy` aside), pass objtool, link, and the kernel boots to the reference's transcript. `string.c` and `bitmap.c` were refused then for their inline assembler, and are taken since §6.

**What it costs** (KN1's five; the thirteen of §9 are 6.0 times). The code is five to six times gcc -Os's (`sort.c` 4,170 bytes against 837, `cmdline.c` 5,139 against 863), the largest frame 536 bytes; a unit takes 10 s to five minutes on a loaded host, nearly all of it
reading and building the headers' inline functions. Size and speed are KN7's.

## 6. KN3 as built (2026-12-26): inline assembler

An extended asm statement is a **call of a function that is none**: the key `[:asm N]`, whose record stands in `*object*`'s `:asms`. The passes know nothing of it, so they treat it as code that reads and writes all
memory; no operation and no table entry was added. An engine without the record would meet an undefined function, not a wrong value.

- **The operands** are read by c2r's layer (`arbace.kernel.c2r.asm`, `asmtext`), which got a mode for a caller that writes the function itself: every operand in a named register, none exchanged, the outputs of an
  `asm goto` in cells as the others. The checker's facts of an operand (`arbace.kernel.c2r.operand/facts`) moved out of `c2r.ae` for it.
- **The builder** evaluates the operands in C's order into slots, gives each result eight bytes of the frame, calls, and stores the results into their places. An `asm goto`'s call gives back the label's number, 0 when it fell through.
- **The back end** (`arbace.kernel.native.asmrun`) loads the registers, writes the text into the same stream of forms, stores the results (a flag output by its `setcc` first), and a stub a label does the same for the way out by that label.
  A register the statement changes and the caller owns is saved with the function's others.
- **An immediate that is a parameter** of an `always_inline` function: a copy of the function for the call's constants, `NAME.constprop.N`, through as many inline calls as it takes; so for a static key's address.
- **An assertion of the source's over parameters** (`if (n > 16) no_index ();`, the callee declared an error) is decided by such a copy too: a constant argument stands in the parameter's slot from the start and the passes fold it. A call that is an
  error and is still reached refuses the unit by its name, as gcc reports it; nothing is left to the linker.
- **An access in `__seg_gs` or `__seg_fs`** is one instruction. An aggregate or a bit-field read or written whole there is refused. The global register variable of the stack pointer is read; a write of it is refused.
- **A statement expression left by a jump** (`goto`, `break`, `return` out of it, a label of its own): a jump of the machine, since an object's state is all in slots (`:value-control`). The other targets still refuse it.
- **A switch over a constant** keeps its one way (`settled`), so an asm statement for another size is not written, as gcc drops it.
- `barrier ()` keeps the order for the passes and writes no instruction. `__builtin_unreachable ()` is a `ud2`.
- **Refused by name:** x87 and vector operands and clobbers, an `asm goto` out of the scope of a cleanup.
- The assembler, as GNU as does, keeps a merged string's own name under a PC-relative relocation: `asm-section` found our object with the section's.

## 7. KN4 as built (2026-12-26): aggregates by value, variadic definitions

Written out in the builder, so that the back end keeps one rule (six registers, then the stack in order): a call or a definition with an aggregate becomes one of integer words in System V's order (`object-convention`). An aggregate goes whole to
the registers or whole to the stack; a register it left unused, and eight bytes of alignment on the stack, are words of their own, 0. Its classes are gcc's own, asked of it where the document and the compiler part: a bit-field with no name counts,
an eightbyte of padding alone takes no register, and of an array the first element's alignment alone is looked at. A result over 16 bytes stands at a hidden first parameter's address, which comes back;
one of two words comes back in RAX and RDX, which the back end writes (`{:pair}`, `{:return2}`), since a call's result is one value everywhere else.

A variadic definition has all six registers as parameters and stores the unnamed ones into its save area; `va_arg` reads System V's list, so it can be given to another compiler's `vsnprintf`. **Refused:** members of floating or
vector type, an alignment past 16, and a variadic definition without `-mno-sse`, whose caller may pass a floating argument the save area would not hold.

## 8. Where the bytes go, and what would bring them down (2026-12-26; nothing switched on)

Measured over the text of seven units (`sort`, `hexdump`, `cmdline`, `kstrtox`, `string`, `bitmap`, `ctype`): 54,662 bytes of ours, 9,759 of gcc -Os's, 5.6 times. Each instruction of ours was put into one class by its form:

| what the bytes do | share |
|---|---|
| the work itself (arithmetic, compares, the unit's own loads and stores) | 20.3 % |
| values copied from register to register | 16.4 % |
| a slot of the frame read | 14.5 % |
| a slot of the frame written | 10.7 % |
| jumps, calls, frames | 9.9 % |
| a condition made a value, then tested | 7.0 % |
| a constant loaded into a register | 7.0 % |
| the address of the frame's memory taken from a cell | 6.6 % |
| widths converted | 2.9 % |
| memory zeroed | 2.4 % |
| alignment | 2.0 % |
| other | 0.4 % |

The register allocator that the hosted programs may use (`emit --regs`) is off in an object, so each value lives in a slot of the frame: reading, writing and copying them is 41.6 % of the bytes. Three units and a sample of six
small functions of our own (string length, copy, CRC, insertion sort, recursion, a number read), compiled under other settings, the front end's work the same in all:

| bytes of .text | no pass | as built | + cse | + cse, sink | as built, allocator in loops | gcc -Os |
|---|---|---|---|---|---|---|
| `cmdline.c` | 5,767 | 5,139 | 5,011 | 4,979 | 3,811 | 863 |
| `hexdump.c` | refused (1) | 5,483 | 5,483 | 5,435 | 4,059 | 1,213 |
| `sort.c` | 4,426 | 4,170 | 4,147 | not taken | not taken | 837 |
| the sample | 1,535 | 1,451 | 1,451 | 1,451 | 1,054 | 257 |
| the sample's time, gcc -Os = 1 (2) | 3.8 | 3.5 | 3.2 | 3.1 | 2.2 | 1 |

(1) without the passes an assertion stays reached. (2) The geometric mean of six functions' processor times, the best of five runs each on a loaded host: good for the order, not for the second digit. As built the single functions lie
between 1.4 (length) and 7.7 (insertion sort); with the allocator between 0.7 and 4.7. All variants gave gcc's results.

- **The passes that exist bring little:** `cse` 0 to 2.5 % of the size, `sink` 1 % more, `promote` nothing here. What a pass removes is an operation; what fills the text is where the operations' values live.
- **The allocator brings a quarter** (26 to 27 % in each of the three texts it was tried on), with the two registers its amd64 table offers in loops, R15 and RDI. It was measured before any fixture was judged with it, and was not
  safe: §10, which also corrects what stood here, that a jump out of a statement expression breaks it.
- **After it, by the first table's shares** (upper bounds, not measured): a compare that a branch uses directly instead of a value made and tested (7 %), a constant as the instruction's own operand (7 %), the frame's memory
  addressed from RBP without a cell (7 %), a copy that a better choice of the target register saves (part of 16 %).
- **So** missing register allocation is the larger part, three smaller matters of instruction choice come next, and the optimizing passes last. Nothing was switched on.

## 9. Thirteen units in the kernel (2026-12-26)

With §6 and §7 the five units became thirteen: `lib/ctype.c`, `sort.c`, `hexdump.c`, `cmdline.c`, `kstrtox.c`, `string.c`, `bitmap.c`, `find_bit.c`, `llist.c`, `refcount.c`, `rbtree.c`, `list_sort.c` and `ratelimit.c`. Each defines
the names gcc's object defines, needs no other (`memcpy` in `string.c` and `memset` in `bitmap.c` aside), and passes objtool. Linked in place of gcc's they are 306 functions, 83,614 bytes of vmlinux; their text is 85,791 bytes against gcc
-Os's 14,392, 6.0 times, and more where a unit is little but inline functions of the headers (`refcount.c` 19 times, `ratelimit.c` 20): gcc inlines them and drops the rest; ours stay functions with a frame each. That belongs to KN7 beside the registers. The kernel boots at both command lines and its judge finds no
problem (127 of 134 lines and 131 of 138 byte for byte, the rest in classes checked against their source). The hosted harness calls seven of the thirteen (`ctype` to `bitmap`) beside gcc's objects: 100 functions, none differs, and a turned
branch in `strcmp` and one in `__bitmap_equal` are both refused. The other six have the boot alone for a witness.

What stops the next ones is not known unit by unit: `kernel/panic.c` did not end within ten minutes of compile time, which says nothing of what it asks for. A unit takes ten seconds to five minutes, nearly all of it the headers' inline
functions.

## 10. The register allocator in an object (KN7, 2026-12-26): what broke it, and the cure

BACKEND-PILOT.md §30's allocator gives a loop a mapping, slot to register, and holds a value within a block. `native-obj --regs MODE` asks for it: `off` (the default), `block`, `loop`, and `body`, where a whole
function is one region more, whatever loops it has.

**The smallest C that failed** with the allocator as a program has it:

    extern int seen (int);
    int f (int n) { int s = 1; for (int i = 0; i < n; i++) { s = s * 3 + i; if (i == 3) s += seen (s); } return s; }

From n = 4 on it gave one stale value: `seen` was given what `s` was before the loop, and what was added after it was lost.

**The invariant.** While a region's mapping holds, a mapped slot's word in the frame is old. Whatever reads or writes the frame, or changes registers, therefore has the mapped slots stored before it and loaded after it (§30.4, G1 and
G2). A program's emitter keeps this at each place that leaves the native code. An object's functions leave it at places of their own, and three of those did not know of it, with two more that took a register for what it is in a program:

| place | what broke | cure |
|---|---|---|
| a call by System V's convention, and an asm statement | arguments read from, results written to the frame directly; registers not loaded after | an asm statement has the whole mapping in memory around it. For a call only what lives in a register the callee may change: RBX, R12, R13 and R15 stay, and the call's arguments and result are read and written there |
| the address of an object, `own!` | written to the slot of a mapped variable | written to its register |
| a loop's end | R12, the arena's top in a program, "loaded back" from the context at RBX, which an object has not: a crash | nothing is loaded: R12 is a register as the others |
| the frame's two cells | written by the templates as `144(%rbx)`, the context's, and replaced by a cell at RBP. With a pointer of the program's in RBX its member at that offset was replaced too, **without a word** (found by krev-1226) | the cells have a base no register's name is; one not known is refused by name |

**Not the cause:** a jump out of a statement expression, which §8 had named by reading alone. Such a jump goes to its region's own labels under the same mapping, or by `transition!` from one mapping to the other. A fixture leaves by `goto`, `break` and
`return` from a value in two loops; it was equal as soon as the call was cured.

The registers a callee gives back come first, to the slots that gain most by not being moved around calls; RDI last. Fixture `test/core/native-obj/regs.c`, judged with `block`, `loop` and `body`. Ten planted faults of the allocator are refused there (a call's stores and
loads, a kept register taken for any, two slots in one register, a jump out, flags, the saves, the cells' base, a result's register). Four have no place in an object: `no-store`, `no-reload` and `edge` leave out what an evaluator's step or a
yield needs, and an object has neither; `no-leaf` is of a register that this table does not have. Three found none in this fixture nor in five more functions written for them: `own-past`, `alias`, `fuse-far`. The hosted samples hold the
last two (BACKEND-PILOT.md §30.4); for `own-past`, an address written to a mapped variable's word, nothing says yet that the judge would see it.

**In the kernel.** The thirteen units of §9 with `--regs body`: 72,001 bytes of text against 85,791, 16 % less, 5.0 times gcc -Os's instead of 6.0; 306 functions, 69,724 bytes of vmlinux. It is less than the quarter §8 measured, since
that was of functions with loops and a call costs a register its worth. Both boots are clean as in §9. The generated harness of the ladder (`bin/run-kh native`), which draws its own inputs and calls each function of a unit, its
statics too, holds each unit against gcc's object on the inputs its Rust was held on: the third voice beside gcc's and rustc's.

## 11. The bytes behind a pointer (2026-12-26)

`__builtin_object_size (p, T)` in an inline function is what gcc knows once it has inlined the call. The builder answered "unknown" wherever the object did not stand in the same function, so that a check of a write's length beside it
stopped nothing. c2r answers the same question over the whole raised unit (`arbace.kernel.c2r.sites`, SPEC.md §15.56), and this back end now reads those answers: one analysis, two printers.

- The unit is raised beside the build, only when its text asks a size, and `sites/run` answers. `cs/*op-of*` keeps which operation came of which checked form, so an answer finds its call.
- A number is the builtin's value. The bytes behind a parameter are a parameter more in the Rust; here they are a constant of the copy that §6's inline functions already have for their asm statements' immediates (`asm-copy`), so a function
  has one copy for each size it is called with, and the check folds in it.
- Where the analysis knows nothing the answer is gcc's for the unknown, (size_t)-1 or 0 by T.

The reference configuration sets neither CONFIG_FORTIFY_SOURCE nor CONFIG_HARDENED_USERCOPY, so none of §9's units had such a check to lose.

## 12. What a census of the kernel's units asked (2026-12-26)

khost-1226 gave this back end every C unit of the configuration, the smallest first. What it refused there, and what was made of it:

- **An initializer that copies a compound literal** (`static T x = (T) { .. };`, a static lock's usual form): the literal is an object of its own to the builder, with an initializer and a copy. The copy takes its bytes and its addresses, a
  literal without a byte to store is zero, and one whose address nothing holds is no object of the unit's.
- **Initializers that choose, compare, negate and measure**, and those that hold a double or a float. The branch not taken names nothing in the object, as gcc drops it.
- **An immediate that is an integer by itself** asks no constant of the call: a `sizeof` over a parameter doesn't read it.
- **`__builtin_return_address (0)` in an always_inline function** is what the function returns to that gcc lays it into. Here it is a function, so the address stands above the frame of the caller as many levels up as it is laid in, reached by
  the saved frame pointers; every function of an object has one. Refused by name where the ways to the function have different lengths, where its address is taken and where it calls itself. `__builtin_frame_address (0)` is the frame itself, in
  gcc's layout: the saved RBP, the return address above. A function that says `inline` alone stands by itself and has its own, as gcc may have it too; where gcc lays it into its caller the two answers differ (c2r's `retaddr-inplace` and
  `retaddr-once`, excepted by name in the judge). Not ruled.
- **An object of an empty structure** has size 0, as gcc's. The judge compares the sizes of the global objects.
- **An assertion that gcc's passes answer** (a call that its declaration makes an error, behind a condition): the condition is worked out from the locals that hold one value, `__builtin_constant_p` of what is so known, and calls of the unit's
  own functions whose way to a return is blocks, conditions and assignments of their own names. The code itself keeps 0 for `__builtin_constant_p`. One that is false, or that nothing here answers, is refused as before.
- **Position-independent code** (`-fPIC`, `-fpic`, `-fPIE`, `-fpie`), refused until then: an address of a name is written in one place, and is `leaq SYM(%rip)`. There is no GOT, so the address of an undefined weak name, which may be nowhere,
  is refused. One `#pragma GCC visibility push(hidden)` before every external name hides them all; any other pragma that hides is refused. Not ruled.
- **A bit-field's access** (krev-1226's fault; silent, every mode of the allocator) read and wrote the declared type's whole unit: a member beside the field, which another processor may be storing, and in a packed structure bytes past the
  object. It lies now in the bytes of the field's own run of bit-fields: the declared unit where all of it is the run's, else the narrowest window of 1, 2, 4 or 8 bytes, else several accesses. A volatile field keeps the declared unit where only
  the run and its padding fill it. For objects alone: a program ci builds for its own runtime keeps its text, and the whole unit. The fixture `bits` runs each access one instruction at a time and counts the members beside it up in between.

## 13. Objects for arm64 (2026-12-26)

The arm64 kernel can take K0's road when a C unit becomes an ELF object for AArch64 without a compiler of the host's. What stands already: the native images' arm64 templates (`arbace.kernel.native.arm64`,
BACKEND-PILOT.md §16 to §18: every integer operation, 128 bits too), the executable's reading of them without windows, exits and polls (`exe-arm64`), the object assembler with GNU as's form (`arbace.asm.arm64.obj`:
relocations by access size, mapping symbols), the C read for the machine (`arbace.c.target`), the asm statements' operands (`arbace.kernel.c2r.asm64`), and a processor to run it on (a64i, a64m).

**What is the ISA's own.** Of obj.ae's 919 lines about 420 are x86-64's: the convention (prologue, call, return, a two-word result), an address, the reading of an emitted form's slots, the placing of slots on the stack,
the runtime's two routines, the asm statement's lines. The other half knows no machine: which definitions stay, sections, symbols, visibility, aliases, copies of inline definitions, images, strings, the
slots' liveness and their sharing of places. unit.ae and the passes know none either. build.ae's object road has x86-64 in four places: the words of an aggregate, their places, the save area of a variadic
definition and its va_list, the bytes of a va_arg.

| what an object asks | x86-64 | AArch64 |
|---|---|---|
| words in registers | 6, then the stack; a later word may still take a register | x0 to x7; once an aggregate has gone to the stack, so does all after it |
| bits past a narrow type | the receiver's to make | the same |
| an aggregate past 16 bytes | its bytes on the stack | the address of a copy the caller makes |
| its result | through a hidden first argument, which comes back | through x8, which is no argument and does not come back |
| aligned to 16, `__int128` | registers any, the stack even | registers from an even one, the stack even |
| floating members (HFA) | refused | refused (`-mgeneral-regs-only`: gcc has none either), of any size: one to four alike go in v registers past 16 bytes too, a `long double`, a short vector and a union of them counted; any other mixture as an integer's (`a64/refused-doubles`, `a64/refused-quad`, mutant `aggr-floats`) |
| a variadic definition | va_list of 24 bytes, an array | of 32 bytes, a structure: `__gr_offs` from -8 x the registers left to 0, `__vr_offs` 0; a va_arg that finds it below 0 rounds it (a 16-aligned argument), moves it past the argument and stores it before asking whether the registers held it, so a register passed over is lost to the next (`a64/moorings`, mutant `va-skip`) |
| an address | `movq $SYM` (32S), `leaq` | `adrp`, `add :lo12:` (ADR_PREL_PG_HI21, ADD_ABS_LO12_NC); one text for `-fPIC` too |
| a call; data | PLT32; 64 | CALL26 (the linker makes veneers); ABS64. JUMP26 only in asm; MOVW and PREL32 nowhere in our code, both in asm text, the assembler's |
| a call's arguments | evaluated from right to left | from left to right, the callee first (`:args` of the target, SPEC.md §15.69) |
| the frame | RBP, slots under it | x29 at the bottom, [x29] the caller's, [x29, #8] the way back, as `__builtin_return_address` reads on both |
| division by 0 | the instruction traps | gives 0, and gcc tests nothing: no test here either |
| what the register allocator holds | RBX, R12, R13, R15, RDI | x22 to x28, all given back by a call |
| registers left alone | none | x18 (a system's, `-ffixed-x18` or not); sp_el0 (the kernel's `current`) is asm's alone |

**What the arm64 K0's options ask** (read off its build's commands): `-mgeneral-regs-only`, `-mabi=lp64`, `-mlittle-endian`, `-fno-omit-frame-pointer` as built here; `-mbranch-protection=pac-ret` without BTI (KA-D4); `-fstack-protector-strong` by sp_el0 at 2112 and
`-fzero-call-used-regs=used-gpr`: hardening, built since 27 December for both machines and switched on by these options alone (below); every other choice of the two families is refused by name. gcc's outline atomics never arise: a kernel's atomics are asm, and C's own are refused.

**`-mstrict-align`** (native-options-1228, `arbace.kernel.native.aligned`): no access of a width at an address that isn't a multiple of it, for code that runs before the MMU is on, where one faults. The templates
write a scalar's access in its size and a copy or a fill in words of 8 from its start, and know no alignment; the slots, the saved registers and `pairs` stand at multiples of 8 anyway. So the checker's types are asked
before a line is written: every scalar stands at a multiple of its size (at most 8, a pair of registers asks no more), everything written or copied whole at one of 8. A unit where something doesn't is refused by name: a packed
record's member, a bit-field, a structure or a local array aligned to less than 8, a type whose attribute lowers its alignment, `__builtin_memcpy` and its kin of a few bytes. Nothing is written in smaller pieces, and more is refused than need be. What an asm
statement or a cast of the source's own does is the source's, as with gcc. Fixtures a64/stands and a64/refused-strict-*, planted fault strict-any.

**A builtin written in place** (`__builtin_clzl`) leaves no undefined name in a unit whose names are hidden: the `.hidden` line alone had made one, which nothing referred to (`leading`, planted fault hidden-idle).

**The two hardenings** (`finish` of each machine's part, behind every pass and the look, so that no rule sees them; fixtures harden and harden-own):
- *A guard word* (`-fstack-protector-strong`) in each function that has memory in its frame when the passes are done (an array, a local whose address is given away, an aggregate, a volatile) or takes some while it runs. gcc's manual
  names arrays and references to a local's address (**as remembered: the manual isn't on this host, and gcc's source wasn't read**); ours has it in a few more, a volatile's or an aggregate's. The proof is the count against gcc's
  objects of the same texts: a function gcc guards and ours doesn't is a fault. The word stands right above that memory, below what a write past its end comes to: on arm64 the caller's frame, on x86-64
  this function's own slots, saved registers and way back. It is written after the entry and compared before each return, by `__stack_chk_fail`. Its value: arm64 `-mstack-protector-guard=sysreg` with a register and a distance (a
  kernel's is the task's), else the one word `__stack_chk_guard`; x86-64 the segment's, %fs:40 unless told (a kernel's is the processor's, by %gs and a distance or a symbol), or `global`.
  None where `no_stack_protector` says so, nor in an always_inline function that such a one reaches: gcc has its body in the caller's. *Not as gcc:* arrays aren't put next to the word, objects stand as declared, so an array's overrun may
  change a local above it before it comes to the word. On arm64 memory taken while a function runs lies below its own saved x29 and x30, so an overrun of it reaches them first, and is noticed only when it reaches the word too.
- *Registers cleared* (`-fzero-call-used-regs=used-gpr`): before each return those a call may change and the function's text names, its result's aside (none, one or two: what its returns give back). The attribute
  `zero_call_used_regs` takes `skip` and `used-gpr`. Used is also what an asm statement holds or says it changes, named in its text or not (gcc's object of harden.c on x86-64), and on arm64
  x16 and x17 in each function with a call, which the linker's way to a far callee may change: gcc's objects of the 45 units clear both at all 1,948 clearing returns of functions that call and at none of the 346 of those that don't.
  On x86-64 a call adds nothing, as gcc's objects show, thunks for indirect calls included. Ours left the two until 28 December. clang has neither rule, so a program of its object isn't asked for these. The back end's own routines (a long copy or fill, `rt.memmove`, `rt.memset`) clear nothing
  themselves: their callers clear what they change, on arm64 x5 beside x16 and x17. Nothing stays behind so, for the routines are
  local names of their unit whose address nothing takes, and each caller has the unit's option (read in set 18: all 84 callers clear the three); only a caller C lets off by
  `zero_call_used_regs("skip")` leaves them, as it leaves its own.

**Decisions, not ruled; (a) is built.**
- **KA-D1.** (a) A second namespace, `obj-arm64`, gives obj.ae a table of the machine's part; x86-64's stays in obj.ae as its first table. (b) A second obj.ae. By (a) a cure of the unit half is both machines'.
- **KA-D2, the frame.** (a) x29 and sp at its bottom, every place at a positive offset known when the function is laid out, so no cell holds an address of the frame. (b) As x86-64's, from the top: AArch64's scaled offsets are positive.
- **KA-D3, a weak name that may be nowhere.** `adrp` can't reach address 0. (a) Read from a word of the object's own in .rodata, as gcc does (from memory; to be asked of the pinned gcc); (b) a GOT entry, clang's way, for which the kernel's link has no room.
- **KA-D4, pac-ret.** (a) `paciasp` and `autiasp` around every function when the option asks it: both are no-ops on a processor without the feature. `__builtin_return_address` is stripped of a signature in every unit (`xpaclri`): the caller may be another's. (b) Left out, as rustc's objects lack it.
- **KA-D5, division.** (a) No test, as gcc. (b) A trap: what C leaves undefined would stop a kernel that gcc's keeps running.

**The judge.** `native-obj-judge --arch arm64`: the fixtures of test/core/native-obj that hold no x86 code, each compiled by ours and by the pinned clang (`--target=aarch64-linux-gnu`), linked with a small library of our own by lld, run on **a64i**, the processor under a64m, as a
Linux program: the outputs equal, the global symbols, sizes and sections' promises as on x86-64, no vector register, no access below sp, x18 nowhere, and llvm-mc's object of our text the same as ours. Its planted faults with it. gcc for arm64 has not been asked here.

**Slices:** 1. scalars, control, calls, data. 2. Aggregates, `__int128`, variadics. 3. Asm statements. 4. The register allocator (x22 to x28). 5. Units of lib/, then the kernel's by the census's road. 1 to 4 are built (2026-12-26):
test/core/native-obj/a64/ids names the fixtures, each with its planted faults; those of its own are `a64/statements` (asm), `a64/turns` (the order of a call's arguments), `a64/signed` (pac-ret), `a64/product` and `places-of` (AAPCS64's places).
What isn't there yet: HFAs, x19 as an asm statement's register, an object read through a GOT.

**What running found that names did not (2026-12-27).** A unit of the kernel's is judged twice: its names beside those of the pinned clang's object, and a run of both under a harness of our own on a64m, at EL1 with no system below. Five faults
of the back end came out after the fixtures of slices 1 to 4 had passed; each has its own now:

| fault | what showed it | fixture |
|---|---|---|
| `__builtin_ffs` was a call of `ffs`, which nobody defines in a kernel; an undefined name links as nothing in the harness, and a loop never ended | the run of `kernel/time/hrtimer.c` | `counts` |
| a 128-bit division past 32 bits of divisor and 64 of dividend stopped: a program's step, which an object has not | kread2-1226, by programs of its own | `a64/divided` |
| what a structure has past its last whole 8 bytes was copied byte by byte, one of 2 or 4 whole: another processor could see half of it | kread2-1226, by reading | `a64/copied`, `moved` |
| a call behind an inline function that always says no stayed, and asked a name that this kernel has nowhere | the arm64 kernel's link of `kernel/time/timekeeping.c` | `nowhere` |
| what stands behind `if (!__builtin_constant_p (n)) wrong ();` was not built, wrong a call that doesn't return: gcc -O0's answer, 0, made it the only way, a copy with the constant has 1 | by programs of our own; on x86-64 too | `asserted` |

The last showed in no unit's run: the kernel's own assertion of that shape gave the right answer by what the register held. A dead-code rule taken from gcc -O0 holds for an object only where
the condition has one answer in every copy. Where nothing asserts, our code still answers `__builtin_constant_p` of a parameter with 0, as the builtin allows; gcc -O2 says 1 there once it has inlined.

So an object that asks a name its own text never says is refused by both judges, and what it asks beyond clang's is printed.
Refused by name, so no fault, but in the way of the first units, and cured: a `switch` over what a caller's constant decides (`ways`), `alloca` (`room`), x30 as an asm statement's variable
(`a64/statements`), an address against the null pointer in an initializer (`chosen`), a function of more than 4,096 values (`almanac`: each value has a numbered place until the frame is laid,
and the number was held to a load's reach, which only the frame's own offsets have to keep; the refusal named a label that was missing for it, and names the reason now).

## 14. The ways out of a function, .eh_frame (2026-12-29)

The kernel's vDSO is built with `-fasynchronous-unwind-tables`: a program's debugger or unwinder that stops in it finds its caller by the table. The option, and `-funwind-tables`, was
refused by name (LIMITS); x86-64's part now writes the table (`arbace/kernel/native/unwind.ae`), as `.cfi_` lines in the text, of which our assembler makes the .eh_frame that GNU as makes.
Without the option not a byte changes. Written after DWARF 5 (6.4), System V's supplement for x86-64 and GNU as's manual.

- **The lines are found from the finished code, not written by the templates.** A function's forms are gone through along every way that the control takes; before each is known where the
  frame's end lies (from RSP, or from RBP while that is the frame's) and where the caller's registers are; a line stands wherever that changes. So a way out that a rule of `--peep` doubled,
  a shared one, a function that goes on behind a `ret` (`.cfi_remember_state`, `.cfi_restore_state`), a `leave`, the guard word's last call and the runtime's routines need no word of their own.
  What can't be known is refused by name.
- Memory taken while the function runs, and a statement that pushes and pops, need nothing: RBP is the frame's from the third instruction to the `leave`. A saved register is told as given
  back right behind its load, for what lies under RSP afterwards is anybody's; gcc's tables still name the cell there, true in a program, whose red zone keeps it.
- **The judge** (`gangway`, and any fixture whose options ask the table) has two looks, written apart from the back end and from each other. `unwind/walk.py` reckons from objdump's text what is
  true at each instruction, along every way, and compares the object's table with it: the CFA, the way back, each register. `unwind/steps.c`, linked into the program, runs it an instruction at
  a time and compares the table with what it saw at each function's entry. The walk takes gcc's own table of the same fixture, so that it isn't one that only knows ours; it doesn't take gcc's
  for a statement that pushes, whose table is false there, and the fixture says so (`nobj-unwind-gcc-not`).
- Six planted faults, each caught: a register's place 8 bytes off, the CFA 8 bytes off, no line where the frame is left, the row behind a way out not brought back, every line an instruction
  late, and no table at all. `NOBJ_OPTS=-fasynchronous-unwind-tables` puts every other fixture through both looks.

## 15. A label's address (2026-12-30)

GNU's `&&L` gave, in an object's code, the number the core has for it (0x600000 and the label's own), where gcc gives the address, and nobody was told: a five-line function shows it, for x86-64 and for
arm64. In a static object it was refused by name, for i386 both. No unit of the kernel is known to have met it: its macro for the place where it stands is an asm statement on both machines, and its
interpreter, which has a table of labels, has `goto *` too and is refused by that.

- **Now it is the label's symbol**, in the code by the instructions any address has, in data as a word with a relocation. The core's form and its number stay as they are; only this back end reads it so.
- **A label to which nothing jumps** keeps its place among the instructions. One whose code was dropped stands at the beginning of the function, behind its entry: gcc too keeps an address in the function.
- **A function whose static objects have its labels stands apart**, though `--place` would put it in its caller: there its labels were others. gcc does the same.
- **Two bodies of one function**, made for the constants its asm statements ask, share its static objects; the labels in them could be one body's alone. Refused by name.
- **Refused by name as before**: `goto *`, and the distance of two labels in a static object. A distance in the code is right, being taken when it runs.
- The judge's fixtures are `labels` (both machines), `refused-labels`, `refused-labels-shared`, `i386/refused-label`; seven planted faults, each caught.
