# A kernel unit through Arbace's own native back end (knative-1226)

2026-12-25, for the kernel demo (github.com/arbace/kernel-demo): what an object of the kernel needs that the core's native code (doc/core/BACKEND-PILOT.md §17
to §35) does not give, what of it Arbace has elsewhere, in which order to build it. Read off the reference build of Linux 7.3.11 in its minimal configuration
(539 C units, gcc 15.2.0; the counts are readelf's over its objects). No text of the kernel stands here. The decisions KN-D1 to KN-D10 are recommendations; **none is ruled** but KN-D10 (the user, 2026-12-31).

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
  beside it (the kernel's fortified string functions) stops nothing in our object where it stops in gcc's (`bytes`). Not ruled whether a unit may be ours before that is closed. *Since closed*: §11, and §20 for a size that only the running program knows.
- **Options that ask other code** (krev-1226): `-fPIC`, `-mcmodel=large`, `-fcf-protection=full`, `-mharden-sls=`, a stack protector (but -strong, §13), cleared registers (but used-gpr, §13), marks, thunks and room before a function in other words than x86-64's of §19, a fixed register and the like are refused by name; before,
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
  is refused. One `#pragma GCC visibility push(hidden)` before every external name hides them all, those the compiler calls
  itself too; any other says it of the names declared while it is on, a header's and `_Pragma`'s as well, and the first word said of a name holds, an attribute's or a pragma's (gcc's rule; fixture `shown`). Not ruled.
- **A bit-field's access** (krev-1226's fault; silent, every mode of the allocator) read and wrote the declared type's whole unit: a member beside the field, which another processor may be storing, and in a packed structure bytes past the
  object. It lies now in the bytes of the field's own run of bit-fields: the declared unit where all of it is the run's, else the narrowest window of 1, 2, 4 or 8 bytes, else several accesses. A volatile field keeps the declared unit where only
  the run and its padding fill it. Since small-c-1231 a program ci builds has it too, for an executable's threads run at once and lost a store beside the field (test/c/run/bit-beside.c); it keeps the declared unit over the run's padding. That padding ends at a `:0` (small-c2-1231): the bit-field behind one is a memory location of its own (C11 3.14), and a store wrote it back too; test/c/judge/bits-behind-zero.c holds the bytes of twelve stores to gcc's, the fault behind-zero. The fixture `bits` runs each access one instruction at a time and counts the members beside it up in between.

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
before a line is written: every scalar stands at a multiple of its size (at most 8, a pair of registers asks no more). A unit where one doesn't is refused by name: a packed record's member, a bit-field, a type whose attribute lowers
its alignment, `__builtin_memcpy` and its kin of a few bytes. What an asm statement or a cast of the source's own does is the source's, as with gcc. Fixtures a64/stands and a64/refused-strict-*, planted fault strict-any.

What is written, copied or cleared whole was refused where it stands at a multiple of less than 8; since 31 December 2026 two rules take it. An object of a function has a place at a multiple of 8 whatever its type asks, so it is
cleared, lent and handed over by whole words. And a copy or a fill of the unit goes by accesses no wider than the least multiple at which something copied, assigned, or written by an initializer inside an object stands (4, 2 or 1;
`aligned/asked`, `native/*widest*`), one width for the unit: gcc has one for each copy, so ours is slower in such a unit and not otherwise. The object's own `rt.memmove` and `rt.memset` go by bytes there where an address is no multiple of 8. A
structure aligned to less than 8 that is fetched by an address and handed over or returned in registers is still refused, as is a volatile one: its words are fetched by loads of 8. The judge runs such a fixture an
instruction at a time on an arm64 host and asks of each load and store of the object whether its address is a multiple of its width (`aligned/widths-arm64.c`); a user's program can't have the processor ask. (A program with an
exclusive load can't be stepped so, nor one of minutes: `nobj-no-widths`.)

That width is reckoned from the text's forms, and a form may be missed: `p[i] = v` was, whose place has no form of its own (a value of the function's own or of a call, stored by accesses too wide for an element: 54 of a reader's 358 objects). So the builder looks a second time, at what
it writes: every copy and fill of a whole, and every aggregate fetched by words to be handed over, goes past `build/bears!`, which knows the place in the frame, or the type's alignment, and refuses by name an access wider than
that. It, and a look at strings beside it, found two more at once: the rest of an array of characters behind the string it begins with is filled in pieces that its place allows, and a string whose bytes are read by words stands at a multiple of 8.
Fixtures a64/slabs, a64/tiles, a64/spans, a64/shelves and a64/placards; planted faults strict-wide, strict-loose, strict-string and strict-rest, which the steps find, strict-place and table-room, which the builder finds.

**The byte of a fill** is C's: the value an int first, then an unsigned char, so `__builtin_memset (a, -3.0, 8)` writes 253. In one step it was 0 on arm64 and by chance 253 on x86-64, where
70000.0L was 0 and not 112 (fixture hosted-spill, planted faults fill-straight and fill-truth).

**A static object's initializer** takes three more kinds of constant (refused by name before): a `_Bool` from a floating number or one of 16 bytes (whether it is not zero, `0.25` is 1 and `-0.0` 0), a narrower integer from
one of 16 bytes (its low bits), and a `long double` from a double that is an infinity, a NaN (its payload kept) or below the normal ones. Fixture hosted-settings, planted faults init-truth-cut, wide-truth-low,
init-wide-high and init-nan-bare.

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
refused by name (LIMITS); x86-64's part writes the table since then, arm64's since 31 December 2026 (`arbace/kernel/native/unwind.ae`; i386's doesn't), as `.cfi_` lines in the text, of which our assembler makes the .eh_frame that GNU as makes.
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
- **AArch64's** is after the DWARF for the Arm 64-bit Architecture: the CFA is sp as the function was entered, the code in units of 4, the way back in register 30. A leaf keeps no record and has
  sp's row alone. Under `-mbranch-protection=pac-ret` the address in x30, and in its cell, bears a signature from behind `paciasp` to behind `autiasp`: `.cfi_negate_ra_state` stands at both, and a
  way out in the middle has the state brought back with the rows. d8 to d15 need no row: no code here uses them.
- Its judge (`a64/gantry`, and any fixture whose options ask it) is the same walk, and `unwind/steps-arm64.c`, which runs the program from outside, by ptrace, since a program there can't step itself:
  it takes the signature off by the mask that the kernel tells, and asks besides that a function gave back what it was given. The table is compared with GNU as's byte for byte on an arm64 host, and
  with llvm-mc's by what readelf says of it, whose bytes lie otherwise. The same six faults, and a seventh: the state of the signature not told.
- **`-finline-stringops=memset`**, which the vDSO asks beside the table, for it is linked with no `memset`: `__builtin_memset` of a size that only the running program knows, or of more than 64 bytes,
  is a loop in place (`build/fill-here`; `a64/flood`, planted fault fill-called). A structure cleared whole calls `rt.memset`, a function in the object itself. That the same word for another
  function of strings is refused was built as recommended and confirmed by the user on 2026-12-31.
- **On the kernel's own units** (a 7.3.11 built for arm64, 31 December 2026): the vDSO's two C units go through as wholes and leave no name undefined that gcc's don't; the walk takes their tables (37 and
  8 functions). Its linker's script throws the tables away, gcc's too. Linked by the build's own line, ours and gcc's vDSO were run beside each other as a program's memory over a copy of the running
  kernel's data pages: the same status and time for clocks -9 to 25, the zone, the resolutions, no reading before the last of three million; 2,000 calls of its random numbers, none written past
  its end. The six units of the code that runs before the MMU is on, which ask `-mstrict-align`, go through as wholes once the words of a compiler's plugin are left out, which are refused by name
  (`-fplugin=`, and `-fplugin-arg-..-disable`, which says the plugin does nothing); the build's own check of their relocations takes them.

## 15. A label's address (2026-12-30)

GNU's `&&L` gave, in an object's code, the number the core has for it (0x600000 and the label's own), where gcc gives the address, and nobody was told: a five-line function shows it, for x86-64 and for
arm64. In a static object it was refused by name, for i386 both. No unit of the kernel is known to have met it: its macro for the place where it stands is an asm statement on both machines, and its
interpreter, which has a table of labels, has `goto *` too and is refused by that.

- **Now it is the label's symbol**, in the code by the instructions any address has, in data as a word with a relocation. The core's form and its number stay as they are; only this back end reads it so.
- **A label to which nothing jumps** keeps its place among the instructions. One whose code was dropped stands at the beginning of the function, behind its entry: gcc too keeps an address in the function.
- **A function whose static objects have its labels stands apart**, though `--place` would put it in its caller: there its labels were others. gcc does the same.
- **Two bodies of one function**, made for the constants its asm statements ask, share its static objects; the labels in them could be one body's alone. Refused by name.
- **Refused by name as before**: the distance of two labels in a static object, and `goto *`, which §16 has since. A distance in the code is right, being taken when it runs.
- The judge's fixtures are `labels` (both machines), `refused-labels`, `refused-labels-shared`, `i386/refused-label`; seven planted faults, each caught.

## 16. `goto *` (2026-12-30)

An interpreter's jump through its table of labels, which one unit of the kernel has (the interpreter of its packet filters; a kernel with sockets always has it), is a jump to the address in a register,
on x86-64 and arm64. i386 refuses it by name, as any label's address.

**KN-D10, a recommendation, confirmed as built by the user on 2026-12-31: real addresses in the table and a real indirect jump.** The other way was the executables': a number for each label, compared one after another.

| | addresses (built) | numbers |
|---|---|---|
| `&&L` seen outside `goto *` | right, as gcc's (§15) | another value than gcc's, without a word |
| a step of an interpreter | a load and a jump | a compare for each label, or eight by halves |
| what looks at the object (objtool, a debugger) | sees what gcc's shows it | sees nothing of a table |
| protections against jumps by a register | their marks and thunks are owed with it | none needed |

- **The labels a jump may go to** are those whose address the function's code or a static object of its own takes. The jump's item carries them (`:tos`, as an asm statement's labels are carried), so everything
  that asks where control goes has them: what is reached, what is live, the last look at the instructions, the table of the ways out (.eh_frame), which until now had to guess. A `goto *` in a function that
  takes no label's address is refused by name.
- **The registers** (`--regs loop`, `body`). One jump can't suit the registers to each label. So a loop that has some of these jumps and labels and not all of them has no registers of its own but those
  of what is around it, and the same slots are in the same registers at every label and at the jump. That is asked again where the jump is written; where it isn't so, the function is refused by name.
- **arm64** jumps by x16. With `-mbranch-protection=bti`, `pac-ret+bti` or `standard`, refused until now, `bti j` stands at each label whose address is taken and `bti c` where a function begins without
  `paciasp`, both written as hints, and the file has the note that says so. Neither a64i nor any other judge here has a processor that faults without the marks: what is judged is that they stand there.
- **Our objtool** takes the table before a jump that its walk back meets first; another constant's address between the two, a string's, hid it. Now it is gone past, as the kernel's tool does.

**The kernel's unit** (7.3.11, options of a configuration with sockets, `--regs body --place-always --known-calls`; not linked into a kernel, not booted): 156 functions, 47 objects, 47 KB of code where
gcc has 26; gcc's global names; one name asked beyond gcc's, `memset`. The table has 256 rows and 129 targets, gcc's 131: the source puts four labels at one place, which gcc wrote three times, and every other
row shares its target with the same rows as gcc's. Both objtools make the same tables of the ways out, byte for byte. Both objects, linked into a program of ours that writes random filters (RFC 9669)
and runs them, gave the same results for 20,000 of them; 119 of the codes were met. The unit took 20 minutes on a loaded host.

What no check of the object sees is a wrong entry: with two entries of this table exchanged the kernel's objtool says nothing more than before, and 1,593 of the 20,000 programs give another result.
Only a program that runs the interpreter can say so.

Judged by the fixtures `machine` (a table of 256, two machines in one unit), `gotos` (a table on the stack, an address as a parameter and kept in memory, loops left and entered, out of a statement
expression), `a64/marked`, `refused-goto-none`, and `test/asm/objtool/orc-labels.s`. Planted faults: label-next (each entry the next label), label-number, goto-no-targets (the jump told to go
nowhere), goto-loop (a loop left by the jump keeps registers of its own), bti-none, bti-label, and for objtool the walk that stops at the first constant.

## 17. A program's objects: `--hosted` (2026-12-31)

A kernel's unit has no floating value, no caller that passes one and no function that returns twice, and `native-obj` refused all three by name. A program of the userland has them: a shell, its applets
and the parts of musl they reach. With `--hosted` its units become objects as the kernel's do, for x86-64; `bin/core-kernel native-link` makes a static executable of them.

**KN-D11, a choice of this work, not ruled by the user: an option, not a guess.** Without `--hosted` every refusal stands and every object is the same bytes as before. With it, a unit under `-mno-sse` or
`-mgeneral-regs-only` is refused, and so is any machine but x86-64 and arm64 (below). The option also takes a frame of up to 1 MiB for granted, where a kernel's limit is 2 KiB.

- **Floating values** use the templates of the executables, with four differences. A float slot is a slot of the function's frame behind the integers', so liveness and shared places see it. No vector
  register keeps a value over a call, since System V gives none back. The zero that the templates compare with is made where it is read, for a call may change that register. The rounding and the exceptions are
  the machine's own: nothing is or'd into a word of the runtime's, and no flag is cleared to be read apart, so `fesetround` and `fetestexcept` say what they say under gcc.
- **`-frounding-math`** (musl is built with it): an operation of constants that rounds is left to the running program, whose rounding mode decides it: neither the checker nor the passes fold it. What is exact, what a
  comparison says of two constants and a static object's first value are known before, as gcc 15.2 has it at `-O0` to `-O2`. The fixture: 48 functions in the four modes.
- **A `long double`'s two bytes of sign and exponent** are read as two bytes. Until 2026-12-31 a copy read eight, of which the instruction that stored it had just written two, and the processor
  waits for such a read until the store is done.
- **The convention** stays the builder's (`object-convention`, §7), which now gives each eight bytes a class. A floating one has a place among eight vector registers, counted apart. A `float` travels as its
  own 32 bits, which the back end moves as a double's: it knows one kind. An x87 value goes by the stack, 16-byte aligned, and comes back in st(0). AL has the number of vector registers a call used.
- **Variadic definitions** save all fourteen registers, the vector ones whatever AL says, and `va_arg` reads both areas; an aggregate that lies in both is put together in a place of its own.
- **`setjmp` and `vfork`** return twice. The way back is an edge from each later call of the function to the place behind the first, so whatever is needed there keeps a slot that nothing else is put
  in. Such a function has no registers of its own from `--regs`.
- **A local without an initializer** begins as nothing in particular, as C has it and gcc does; KN-D7's zeros are what a kernel's options ask. **Not ruled either.** The compiler's own temporaries keep their
  zeros, and the entry clears the runs of words that need it, not the frame around them: musl's `strtod` has 8 KiB of digits there. `sort -n` over 60,000 lines came from 3.3 times gcc's time to 2.8 by it.
- **Thread-local objects** of every size and alignment. One of the unit's own is a distance from the thread's pointer, known at the link (local-exec); another unit's is read through a word
  of the linker's (initial-exec), which our linker turns into the distance itself, as GNU ld does. `-fPIE`, `tls_model` and `-ftls-model` are obeyed. Under `-fPIC` a loader's `__tls_get_addr` finds it, by the name's own
  pair of words or, for one the library keeps to itself, by the library's (general and local dynamic), in the instructions gcc writes. That call is one like any other: what lives across it is kept.
- **A shared library's file** (`-fPIC`): a name that another file of the running program may define too is asked of the linker's table, a hidden, protected or static one by its distance, as gcc does; a protected
  object's address too is asked of the table. No function that others may replace is written into its callers. `-fvisibility=hidden` is obeyed for what the file defines. Under `-fPIE` the address of another
  file's function is a word of the table.
- **A weak name that may stand nowhere**, asked for from code made with `-fPIE`, is read from a word of the linker's table, as gcc does it; our linker makes the address or 0 of it. (Without `--hosted` it stays refused.)
- **Constructors and destructors** are listed in `.init_array` and `.fini_array`, those with a number in sections of their own, which the linker sorts.
- **Vectors by value** of 16 bytes and fewer. One of 16 takes one register whole; the builder counts it as two words, the second the upper half of the first's register. Of a structure or a union what stands beside
  that half decides, as System V says: an integer or another floating member takes it out of the register. Asked of gcc: 8 bytes go in a vector register whatever the lanes, fewer as an integer (`_Float16`'s
  not), a vector of one `float` or `double` in memory.
- **Big static tables.** 32 constant stores in a row, and more, of a static initializer are one copy of a literal of their bytes, which is then no object of the unit's; the images are byte arrays. The object
  is the same, byte for byte. A table of 16,000 numbers takes 13 seconds on stage 0, once 42; most of what is left is reading and checking the text.
- **asm statements** may have operands in vector registers and in the two on top of the x87 stack (`x`, `v`, `t`, `u`); a register variable has its own register, and no other operand gets it.
- **Builtins.** The classes and signs of floating values are read from their bits in place; those that name a function of the library call it. `__int128` to and from floating values is done in
  place, rounded once in the mode that is set: gcc calls libgcc, which a program linked of our objects alone hasn't (**not ruled**). C's atomics are an executable's instructions.
- **What returns twice** is known by its name, by the attribute, and through a constant pointer; a `vfork` child may leave by a system call of its own.
- **Refused by name:** LIMITS.md has the rows. The commonest in the C corpora are nested functions.

**The link.** `native-link OUT FILE...` takes objects, archives and `.s` files. Our assembler makes objects of the last, our linker (`arbace.asm.gld`) the program, under
`bin/lib/core/static-amd64.lds`: the headers lie in the first segment, for musl's start code finds the program's thread-local template by them.
**An ordinary program** (the user, 2026-12-31: compiled the way our kernel is). `bin/core-kernel native-build OUT [OPTION...] FILE.c...` makes a program of its C files and musl's: by `objects`, each file and
each unit of musl it comes to need an object of `native-obj --hosted --regs body --place-always`, then the link; or by `nodes`, `bin/ci nodes` and `native-exe`, as before. Which units of musl those are
`arbace.kernel.native.program` says from the names the objects want, round by round, as an archive's members would come in; their objects are kept by a key of the compiler's sources, musl's and the
options. A program is of one road whole, since the two have runtimes of their own. **What the object road refuses it falls back for, by name**: a line `native-build: refused: UNIT: WHY`, then the other road; a
fault that is no refusal falls back to nothing and ends the build. The road is `native_road` in `bin/lib/core/native-program`, `objects`; `--road` and `NATIVE_ROAD` name one. It takes: `bin/lib/kernel-xz`. By `nodes` alone, as before: `native-exe-sample` and `native-diff`, whose subject is that road; `tools/litmus`, for arm64;
`bin/ci aot`, whose executables are Go's. No record holds a program's bytes, so none moves with the switch. Tried by objects on 2026-12-31: the kernel's
compressor (`kernel-xz`, 5 minutes to build), the host `xz`'s very bytes of 17.9 MB of text in 18.6 s, gcc's build of `xz` 11.4 s. Checked by `native-build-check` (`test/core/native-build/`: a program by objects, one with a
thread-local, one with a nested function that falls back; three controls).
`native-link-check` builds a program of our own writing that way and runs it against its recorded output (`test/core/native-link/`); its controls: a script without the headers, a name nobody defines, a constructor in
`.ctors`, a file of another kind. A second program there has thread-local objects.
With `--pie` the program runs wherever the kernel puts it: objects made with `-fPIE`, `bin/lib/core/static-pie-amd64.lds`, and a start that corrects the addresses in the data by the rows of `.rela.dyn`
(musl's `rcrt1`). With `--shared` it makes a shared library, and with `--loader PATH` a program that names its loader and its libraries (KERNEL-LINK-SURVEY.md §13); the check runs one library and
two programs of ours by the host's own loader, against their recorded output. By hand once (2026-12-31): a program with four threads, thread-locals, a constructor, `setjmp`, `qsort`, `printf` of floating values, over the 101 files of musl 1.2.6 it needs, all
built this way and linked with `--pie`, says what gcc's says. The check's controls: a start that corrects nothing, an object made without `-fPIE`.

**Measured** (2026-12-31, a loaded host, processor time against `gcc -Os` of the same sources; the programs' road in brackets): a shell with 16 applets and the 335 files of musl it reaches, 621,216 bytes
(380,680 by gcc). The shell's loops 1.5 to 1.7 times (7.0 to 7.7), start-up 1.0 (2.1), `grep` 1.8 (7.2), `sed` 1.6 (8.1), `sort -n` 2.8 (10.6), a plain `sort` 1.6.

**Judged** by `native-obj-judge`, both ways against gcc's objects: `hosted-calls` (random signatures and variadic ones over 36 types, written by `test/core/native-obj/hosted/calls.py`; each function is
called by gcc's code and calls gcc's), `hosted-floats` (arithmetic, orders, conversions, the four roundings, the exceptions) and `hosted-twice`. Every fixture runs with `--regs body` too.
Planted faults: aggr-integer (a floating word in an integer register), aggr-split, aggr-pair, float-as-double, call-al, va-floats (the vector registers not saved), va-first, va-float-step, va-stack, va-save,
twice-held, thread-other, thread-plain, thread-data, wide-half, x87-hidden, va-half, no-elements, no-elements-far, ctor-none, ctor-unnumbered, twice-calls, bits-double, asm-swapped, asm-left,
float-named, float-old, atomic-nolock, wide-sticky, strict-first, nowhere-near, vector-apart, vector-low, zero-kept, far-near (a replaceable name by its distance), far-inner (a function's own static object by the table), shut-open (`-fvisibility=hidden` passed over), thread-base, fclex-kept, whole-frame (the entry clears it all), keep-rooms, x87-wide-read (the two bytes of sign and exponent read as eight), rounds-known (an operation that rounds folded under `-frounding-math`), held-xmm (a vector register's name taken for every register's), twice-once (no way back to a `setjmp`).

### 17.1 The same for arm64 (2026-12-31)

`--hosted` and `native-link` make a program's objects and the program for AArch64 under Linux too. What is the same isn't said again; what differs:

- **Values.** `float` and `double` in the vector registers by the arm64 executables' templates, conversions to integers as gcc has them (fcvtzs and fcvtzu, which stop at the type's ends). `long double` is binary128:
  a value of 16 bytes in a place of its own, and every operation, comparison and conversion a call of libgcc's function (`__addtf3`, `__letf2`, `__fixtfdi`, ...), as in gcc's code. The link needs a libgcc.a then.
- **The convention**, AAPCS64's: the builder gives a value its registers (`aapcs-words`, `aapcs-places`). A homogeneous aggregate of one to four floating members has a vector register each, and with
  too few left stands on the stack, at a multiple of 16 where its elements or a member's own alignment ask it (`a64/hosted-ballast`); others up to 16
  bytes go by x registers, in an even pair where a member is aligned to 16; bigger ones by the address of a copy; a result through x8. What gcc 15.2 does beside the standard's text was asked of it: an array of no
  elements, of whatever type, or a flexible one makes an aggregate none, unless the whole of it is one complex value; an empty structure and a bit-field of no width change nothing (`a64/hosted-empties`).
- **Variadic definitions** save x0 to x7 and v0 to v7, all 16 bytes of each, in one area of 192 bytes; `va_list` is AAPCS64's of five members, `va_arg` puts an aggregate of floats together from its registers.
- **Second returns** as on x86-64. The edge comes from each later call and each asm statement (a vfork child that leaves by `svc`).
- **An asm operand of the class `w`**, float or double, in v0 to v7 and v16 to v31; a register variable in its own, which the text may name; a register a caller keeps (v8 to v15) refused by name.
- **C's atomic operations** are the static executables' templates: `ldaxr` and `stlxr` in a loop, `ldar` and `stlr` for a load and a store, whatever weaker order the program names; `dmb ish` behind `__sync_`'s
  and for a fence. gcc has a call of libgcc's in their place unless told `-mno-outline-atomics`. An object of 16 bytes is refused by name.
- **An old-style definition's float** arrives as a double, in the whole of its register.
- **A static object's initializer** rounds once, to the object's own format, from a whole number of up to 128 bits, an x87 value or binary128 (`nearest`, both machines).
- **No contraction.** `a * b + c` is a product and a sum, each rounded; gcc in a GNU mode, at -Os or -O2, makes it one `fmadd` (`-ffp-contract=fast`), so a last digit may differ from gcc's there. Both are what C allows.
- **The link.** `gld -static` takes AArch64 objects and a linker script: the same layout as x86-64's program, the relocations its shared mode has, a weak name nobody defines as AArch64's rules have it.
  `static-arm64.lds` is the script. `native-link` takes the machine from the objects' headers; two machines, or none and no `--arch`, are refused. **Built as recommended, not ruled by the user:** the
  machine found from the objects, not an option that must be given.
- **Two programs over musl 1.2.6**, `test/core/native-link/figures.c` (printf and scanf with floats and binary128, qsort, files, setjmp, fork) and `leap.c` (signals, sigsetjmp, vfork and exec, popen, glob,
  directories, times), with every part of musl they reach (136 and 165 sources, musl's own aarch64 `.s` files by our assembler), linked by `native-link` with the pinned gcc's libgcc.a. Both say what the same
  sources built by gcc 15.2 -Os say. Text beside gcc's: 149,370 bytes to 81,370, and 124,476 to 78,876. Run by hand on 2026-12-31; `memcpy.S` and `memset.S` went through gcc's preprocessor. `native-build`
  is x86-64's alone: for arm64 it wants musl's tree prepared for aarch64, those two files through our preprocessor, and binary128's functions without a libgcc.a.
- **Refused by name:** thread-local objects (in our objects and in the link), a program that moves itself (`--pie`), an entry of `.got`, a `long double` or a vector in an asm statement, an atomic object of 16 bytes.
- **Judged** by `native-obj-judge --arch arm64` on an arm64 host (`test/core/native-obj/a64/ids-hosted`): both objects run by the machine itself, each beside gcc's, both ways. On another host these fixtures are
  left out, and the judge says so.

## 18. Small functions in the place of their calls (2026-12-31; off, not switched on)

`native-obj --place-small[=N]`, off everywhere without the option. The user allowed it on 29 December 2026 to be built and measured ("After the merge, measured"), not to be switched on.
It takes what `--place-always` takes, and besides a static function of the unit whose body has at most N operations of the flat dialect (12 without a number), or 7 N / 12 with a call or an asm
statement in it, however often it is called. The body is counted after the passes and with what was laid into it. The laying in is `--place-always`'s own (`inline-untraced`). It differs from the wide
`--place` in this: a function with one call isn't taken for that alone, and the list below is longer. The two options together are refused.

**The number.** gcc's manual says of `-finline-small-functions`: functions whose body is smaller than the code of a call, so that the program gets smaller. So N is where the units' code is smallest.
Six units of Alpine's kernel, x86-64, `--regs body --known-calls --skip-rax-setup` (before the asm statements' part below; off is `--place-always`):

| N | bytes of code | functions | instructions | calls |
|---|---|---|---|---|
| off | 15,198 | 91 | 3,984 | 239 |
| 6 | 15,039 | 86 | 3,931 | 233 |
| 9 | 14,895 | 78 | 3,883 | 218 |
| 12 | 14,604 | 73 | 3,798 | 205 |
| 16 | 14,556 | 70 | 3,778 | 201 |
| 24 | 14,652 | 67 | 3,786 | 197 |
| gcc 15.2.0 -O2, its own objects | 8,040 | 46 | 1,986 | 160 |

The bytes are flat from 12 to 24, so the smallest of them is taken.

**What stays a function**, each with a planted fault that the fixture `lodgers` catches (both machines but where said):

| what | why | fault |
|---|---|---|
| `noinline`, `noclone`, `noipa`, `cold`, `naked`, `used`, `retain`, `noreturn`, `returns_twice`, `error`, `warning`, a constructor or a destructor | C or the kernel asks for its own body | `small-attrs` |
| one of whom caller and function say otherwise: traced or not, patchable entry, stack guard, sanitizers, cleared registers, `target`, `optimize` | in the other's body it would be traced, guarded or checked as the other is | `small-agree` |
| another section than its caller's, one of them without a section too | `.init.text`, `.noinstr.text` and their like are borders | `small-section` |
| a table in a section of its own names it (probes', initcalls'), an asm statement, or an alias | what looks for it by its name or address looks at a body that calls don't reach | `small-named` |
| it asks its own frame or return address | it would be the caller's | `small-frame` (x86-64; on arm64 the next reason holds it too) |
| it reads the stack pointer or another register of its frame | the same | `small-stack` |
| its asm statement defines a name | two copies would define it twice | `small-asm-label` |
| it reaches itself through calls | gcc doesn't lay such a one in either for its size | `small-turns` |
| too large | | `small-size` |
| it takes a label's address (`_THIS_IP_` and its like) | the address would lie in the caller | `once-label` |
| it takes room on the stack, or has variable arguments | the room is given back when it returns | `once-stack` |

- A kernel's headers write `no_instrument_function` into every function that says `inline`. So a function that says `inline` and has it goes into a traced caller; one that only has the attribute doesn't, and no traced
  one goes into a caller that isn't.
- `-fno-inline` and `-fno-inline-small-functions` among a unit's options switch it off for the unit; the fixture's other side is compiled so, and ours says `-finline` behind it.
- **What an asm statement reads** (`arbace.kernel.native.peep/*asm-reads*`, on with the option alone). To the last look at the instructions such a statement read every register and the flags. So a test before
  one was made a number and that tested again: `if (!ok) hlt`, musl's `a_crash` or a kernel's trap, cost more in its caller than its call had. With the option it reads what it holds (operands, what it says it
  changes, what its text names) and the stack's and frame's registers. What it writes stays unknown. Fault: `peep-asm-reads`, on both machines. Without the option nothing changes, so no object of today's does;
  it would serve every unit with asm statements in it, and whether it goes on for all isn't ruled.
- A call without a value inside an expression stayed a call until 2027-01-01 (§24).
- A kernel's build (`arbace.asm.kbuild`) takes the option in its file of options (since 2027-01-01, §24).

**Measured** (2026-12-31, x86-64, a shared host).

*Objects*, `--regs body --known-calls --skip-rax-setup`, units of all sizes; none has more instructions with the option but one, by one:

| 30 units of Alpine's list | bytes of code | functions | instructions | calls | the compiler's time but for reading, s |
|---|---|---|---|---|---|
| off (`--place-always`) | 184,333 | 955 | 48,335 | 2,807 | 867 |
| 12 | 174,023 (-5.6 %) | 826 | 45,396 (-6.1 %) | 2,568 (-8.5 %) | 890 (+2.6 %) |
| gcc 15.2.0, the units' own options | 84,320 | 456 | 20,066 | 1,385 | |

The host was shared, so the times say no more than that it costs a few parts in a hundred.

*Programs*: busybox's ash, grep, sort, wc and the hot files of musl, 32 files by this compiler as objects, all else (coreutils' sort.c with its doubles among it) gcc's -Os, linked with gcc. In ash.c
`setjmp` and `vfork`, refused by name, were called by other names. Millions of instructions a run (counted by the processor), and processor time:

| script | off | 12 | gcc | off to gcc | 12 to gcc |
|---|---|---|---|---|---|
| counting to 100,000 | 2,573, 293 ms | 2,553, 278 ms | 1,578, 198 ms | 1.63, 1.5 | 1.62, 1.4 |
| strings | 855, 93 | 849, 91 | 550, 67 | 1.56, 1.4 | 1.54, 1.4 |
| a function's calls | 3,297, 391 | 3,267, 368 | 1,958, 243 | 1.68, 1.6 | 1.67, 1.5 |
| sort | 11,773, 1,160 | 11,629, 1,111 | 7,328, 730 | 1.61, 1.6 | 1.59, 1.5 |
| grep | 1,159, 118 | 1,153, 113 | 587, 61 | 1.97, 1.9 | 1.96, 1.9 |
| wc | 121, 12 | 121, 9 | 57, 7 | 2.10, 1.7 | 2.10, 1.3 |

The 32 files: 155,994 bytes of code off, 156,168 with 12, gcc's 78,449. So **laying in small functions brings 0.5 to 1.2 % of the instructions there, and nothing in bytes**. Without the asm statements' part it cost up to
2.3 % (sort). wc's times are too short to tell apart.

*What it doesn't cure.* Each instruction counted by single steps, ten turns of each of the three shell loops, and grep over 40 lines; the share of what the object road has more than gcc (off):

| kind | loops: ours, gcc's (thousands) | share of the excess | grep: ours, gcc's | share |
|---|---|---|---|---|
| all | 1,234, 762 | | 746, 379 | |
| locals in the frame, loaded and stored | 157, 49 | 23 % | 171, 37 | 37 % |
| addition, multiplication, shift left: mostly addresses | 164, 62 | 21 % | 131, 38 | 25 % |
| memory of the program | 208, 124 | 18 % | 111, 82 | 8 % |
| register to register | 115, 73 | 9 % | 65, 28 | 10 % |
| other arithmetic | 116, 79 | 8 % | 45, 33 | 3 % |
| constants put into registers | 53, 16 | 8 % | 13, 4 | 3 % |
| comparisons, and those made a number | 113, 81 | 7 % | 65, 42 | 6 % |
| widenings | 36, 16 | 4 % | 21, 8 | 4 % |
| jumps | 160, 147 | 3 % | 85, 84 | 0 % |
| calls, entries, ways back | 112, 114 | 0 % | 40, 24 | 4 % |

So calls are gcc's already. What comes next by these numbers is more locals in registers, then the address in the access itself (base, index, scale).

**Held to**: `lodgers` on both machines with its planted faults. The other fixtures that don't ask `--place` themselves, with `--place-small=40` and without their faults: 95 of 96 on x86-64 and 80 of 81 on
arm64 as gcc's or clang's; the one is `laundry`, which asks that a small function that C doesn't call always_inline stay apart. 36 programs drawn for this (26 small static functions each, calling one another, with pointers,
statics, loops and asm statements; defined behaviour only; the drawing isn't kept in the tree) at 12 and 60, 35 of them with `--small-frames` too: the output of gcc -O0 and -O2. With the planted faults, at 40: `regs`, `peeps`, `asm`, `granary`, `moved`, `literal`, each fault caught that has a place there.
The programs above ran 30 shell scripts as gcc's build does. Not run: a kernel's boot, the C crop's run lists, i386.

**Not ruled**: the option's name; N, and 7 N / 12 with a call; that it implies `--place-always`; that sections must be equal; that a function with one call obeys N as well; the asm statements' part only with the option;
whether any of it is switched on.

## 19. Guarded ways in and out (guard-ways-1231, 2026-12-31; x86-64)

What Alpine's kernel configuration asks of the compiler beside §13's two hardenings, by its options alone (`ways-of`, `way?` in obj.ae; fixture thunks, its look `thunks.py`):

| option | what the code has |
|---|---|
| `-fcf-protection=branch` | `endbr64` first in each function a pointer may come to, behind a call of what returns twice too (`--hosted`), and the note `.note.gnu.property` that says so of the file |
| `-mindirect-branch=thunk-extern` | a call by a register is `call __x86_indirect_thunk_r11`; with `-mindirect-branch-cs-prefix` a `cs` before it, so that the kernel can write a call of the function itself over it |
| `-mfunction-return=thunk-extern` | a return is `jmp __x86_return_thunk`, the registers cleared before it |
| `-fpatchable-function-entry=N,N` | N one-byte no-ops before each function, routines of the runtime too, and their place in `__patchable_function_entries`. As with gcc the room stands at the function's alignment, not the function |

- *Marked* is a function that another file knows, whose address something has (code, an object, an asm statement), that has a second name or says `used`; not one that C calls `nocf_check`, nor one that calls alone reach.
  This is gcc's rule over what our object holds: where gcc has laid a function in its callers or made it anew, the two objects' functions differ, not the rule.
- *Our own forms alone* go through `leave-by`, before the asm statements' lines are put among them. An asm statement's `retq` stays as it is written, and nothing is cleared before it. **Until this day** the
  registers were cleared before it too: a statement with a way back of its own lost what it carried there, without a word (`tagged`; fault clear-statement). On arm64 a text that says `ret` is refused.
- *The word of one function*: `indirect_branch` and `function_return` take `keep` and `thunk-extern`, with the options or without; `thunk` and `thunk-inline` are refused by name, where they were read past before.
- *Refused by name*: `=full`, room behind the entry (`N,M` with N not M) or of no multiple of 16, `goto *` with marks or thunks, `-mmanual-endbr` with marks, `-mforce-indirect-call` with either, `-mharden-sls=`; on arm64 and i386 all four.
- *Held to*: gcc's object of the same text (the marks by name, the thunks' use counted while both run), 10 planted faults, our objtool with `--retpoline --rethunk --refuse-bare`. No processor here has IBT: that a missing
  mark stops a program was not seen, only that the marks are gcc's.
- *Two units of Alpine's kernel* by their recorded commands, beside gcc's recorded objects: `fs/pipe` (46 functions of one name in both, 42 marked) and `arch/x86/kernel/alternative` (43, 32 marked, the `nocf_check` ones
  not): the same marks, room and a row for each function of C, nothing bare; the kernel's objtool with the options of its own link takes `pipe` with all its tables. Both only with `-D__NO_FORTIFY` until §20.

DECISIONS, not ruled: the note is written as gcc writes it (a linker keeps it when all files have it); the attributes' two words are built, not refused.

## 20. Sizes only the running program knows (guard-sizes-0101, 2026-12-31)

`__builtin_dynamic_object_size (p, T)` of a block that `alloc_size` describes, or of an array with `counted_by`, is a value and no constant. SPEC.md §15.83 has what c2r does; here the same analysis (`sites/run`) answers and
`arbace.c.build` builds what c2r prints: `run-size` is `left-e`, `size-notes` is `size-notes`, `said-size` is `os-arg`. Until this day such a question ended in an internal error's text, then in a refusal by name.

- **Beside a pointer that is asked about** stand two slots, its block's bytes and where the block begins, written after each store into it (`size-stored`, `size-notes`); a call's argument that says the size is kept as it is
  handed (`size-caught`). The answer is the bytes less the way from the start to the address asked about.
- **A pointer handed to an inline function**: the copy that §11 makes for a constant size takes a running one as a parameter more, behind its own (`run-sizes`); a constant stays a constant of the copy, so its checks still fold.
  Not with variable arguments or without a prototype: refused by name.
- **A function that says `always_inline` and neither `static` nor `inline`** has a symbol, and gcc 15.2 lays it into its callers all the same (with a warning), so it knows the size there. Here such a call takes a copy too
  (`takes?` with :copying), and the symbol's own body has the unknown, as gcc's. Before, a constant size was the unknown without a word. Fixture sizes-loud.c, fault size-loud. c2r's Rust, one body for symbol and calls, doesn't have it: LIMITS.
- **An address reckoned again** is built from the checked form that the raised value came of (`cs/*form-of*`), or from what C does without a word (a load, a decay, a conversion). One that has neither is refused by name.
- **Where gcc may know better.** The analysis says of each question whether gcc may have a number where it has none (`lost`) or less than it has (`wide`); a check there may be looser than gcc's. native-obj names the functions in
  the unit's line and writes the record OUT/ID.sizes.tsv; `--sizes-sure` refuses the unit. `lost` is said too readily: of a pointer that memory holds where the function also stores a sized one into such a member, gcc says unknown
  as well (`pipe_resize_ring`).
- *Held to* gcc 15.2 -O2, types 0 to 3 of both builtins (sizes-run.c, 38 functions of the unit; six planted faults): a counted array, `alloc_size` of one argument and of two, an open array, a member, a pointer moved by a running number, forth
  and back, in a loop, one of two objects, inlined, twice inlined, not inlined, behind eight arguments, beside a structure by value and an argument that writes. Type 3 of a part is the part's own bytes though the block may end in
  it, gcc's answer; the analysis said the unknown, and c2r has it now too. What differs stands in sizes-told.c to the letter (`nobj-differs`, a seventh fault), and refused-run-size.c names it. Of c2r's 43 fixtures object-bytes-*.c 39 are equal, two are refused
  for an attribute that is no matter of sizes (`zero_call_used_regs` by another word), and `bytes-product` and `bytes-stowed` differ in one answer each, a row `lost` (c2r asks gcc's object there); the judge excepts the two by their exact lines.
- *Two units of Alpine's kernel by their recorded commands, no define left out*, held beside gcc's recorded objects by the calls of `__fortify_panic` in each function, those in a copy counted for its caller: `fs/pipe` and `arch/x86/kernel/alternative` are made, and no function has
  fewer than gcc's. More have some (`pipe_resize_ring` 6 for 3; in `alternative` eight functions, six of which gcc has none in): gcc proves a check away where ours runs it. The count doesn't say that a check is as tight as gcc's: the
  functions where it may not be are named, one in `pipe`, five in `alternative`. Neither object was linked or booted.

- **`__builtin_unreachable ()` is a `ud2`** (§6), so a BUG_ON has two, the asm statement's and this one, and the kernel's objtool warns of an unreachable instruction (`pipe_double_lock`). gcc writes nothing. Left as it is: LIMITS.

DECISION, not ruled: a function whose size gcc may know better is named, not refused. With `--sizes-sure` as the default both units above would be refused; without it a check in such a function may let through what gcc's stops, and only
the name in the unit's line says so.


## 21. Two causes Alpine's units showed (alp-cures-0102, 2026-12-31)

A sample of 40 of the 2,229 C units of Alpine's x86-64 kernel, drawn at random, had three refused: one for a size only the running program knows, and these two.

- **A structure or a union in a register** (`arch/x86/mm/pgtable`: an entry of a page table exchanged with the one in memory): of 4 or 8 bytes of integers, under `r` alone, x86-64. It is c2r's rule (SPEC §15.70, `whole` and `whole-alone!`), refused
  here until this day. The operand is read as one integer of its size before the statement and stored as one after it, its address reckoned once. What §15.70 refuses stays refused by name, and so do all of them on arm64 and i386.
  Fixture `satchel`, planted fault `asm-half` (half the bytes read and stored); `refused-satchel`, one that lies in another operand's memory.
- **An assertion over a local that was given one of two constants** (`arch/x86/mm/kaslr`: `base = feature ? A : B`, then an assertion on `base`). The fold pass asked such a condition only where the choice stood in it (`choice`). The forward
  pass now keeps with a slot the constants it may hold (`:among`, at most 16) and gives them to each read (`:may`), which `possible` reads. A store takes them away, a loop that writes the slot and a join of two ways with other values too: `if (c) x = 1; else x = 2;`
  is not followed. Fixture `either`, on both machines, planted faults `may-one` (the first of the values alone) and `may-kept` (they outlive a store); `refused-either`: one that a value breaks stays an error. The passes are every core's, as `choice`'s.


## 22. What is known where it stands: asked by function, and turned round (next-build-0101, 2026-12-31)

`arbace.c.build` goes through a function for the values its locals hold at each place (fixture `flow`, since 27 December), so that an arm no way comes to isn't made. A review on the
day of this section found it wrong in silence in everyday shapes: it knew a value until it was told to forget it. Two things changed.

- **It is asked by function** (`walk-asked`). Every function is first gone through without it. It is asked where a call of a name with the attribute `error` or `warning` is still alive in the
  function, which gcc has proved away, or where `__builtin_constant_p` asks of something made of a parameter that the call being copied gives, in a name that is written, so that nobody
  knows it otherwise. An object of any other function is the same whatever the walk says: fixture `flow-unasked`, built with nonsense in the walk's place (`walk-nonsense`), and with the
  nonsense asked of every function (`walk-unasked`), which the judge must find. `--walk-always` asks it everywhere: for the walk's own tests. A call of a plain name that nobody defines
  is no reason to ask; the link names it.
- **And where a condition reads a local that is given constants alone** (one-cures-0102, 2027-01-01): `bool odd = false; if (c) odd = true; ... if (odd)`, or a parameter after `p &= 0`. Without this reason a small kernel of our own stopped
  at its last link: `arch/x86/kernel/fpu/signal` kept its call of `convert_to_fxsr` and `kernel/dma/direct` that of `arch_dma_set_uncached`, which no object of that configuration defines and which the compiler had left out while the
  walk was asked everywhere. The reason only says that the walk is worth its time; what is known is the walk's to find, as careful as before. Fixture `steamer`, planted faults `ask-constants` (not a reason) and `walk-nonsense`.
  Recommended and built, not ruled by the user.
- **It forgets first.** What an expression, a condition or a loop writes in any part is forgotten before the first part and again behind it; a head nobody knows counts as writing each name in
  it; at a label nothing is known. What an arm writes is still known in the condition before it, which runs first. A name counts if it is the function's own, an integer, not volatile, its
  address not taken, by no asm statement's operand in memory either, and no nested function's. What an asm statement gives in a register is a write like another (until 2026-12-31 such a name
  was unknown in the whole function, and an assertion before the statement was refused; fixture `flow-asm`). What is known is an integer of the name's type, or a least one by its signedness, set when the write is done: an
  initializer that reads a written name is not worked out again later. The walk checks itself in every object (`flow-enter!`, `flow-watch!`): an error, and no object.

- **What a form writes** (`arbace.kernel.cstruct`'s `written-names`, which the asm statements' constants read too): a place that is neither a name nor in memory (`__real__ k`, an int's own real
  part) writes each name in it, whatever it is; it was missed before. A member or an element names no object there, as before: no integer is known of one.

- **A local is its declaration, not its name.** How many bits a value has at the most (`bits-of`) and which constant pointer holds vfork (`vfork-held`) were kept by name, so an inner local took an
  outer one's answer; both go by the declaration's id now (`bits-names`, `held-names`). What still asks by name asks whether anything of that name is written, which only makes it know less.

Fixtures `flow-heads` and `flow-kept`, their planted faults beside them.

**The sets** (`test/core/native-obj/sets/`, its README): 40,803 small functions written by a program of ours, in each of which a value the walk knows stands in an object, something may write it, and a test asks it.
They found what this section says was wrong, and more like it. `bin/core-kernel native-obj-sets`, the oracle tier's, asks them all beside gcc at two levels on each machine's own host, with `--walk-always` but for `edges`.
`bin/core-kernel native-obj-sample` asks 40 of each of the seven sets, among them functions that were wrong once, against recorded answers, without a host's compiler or library (`native-link`'s linker and start); its controls are the
walk's planted faults, each at the function that tells it (`sample/faults`). The answers are gcc's, written by `native-obj-sets --sample --record` alone, and one file serves both machines.
In the gate the whole is the oracle tier's step `core-native-obj-sets` and the sample the essential gate's `core-native-obj-sample`, run whenever the C compiler changes (the user, 2026-12-31, relayed by main). The one file of answers for both machines is as recommended, not ruled by the user. On one core of arm64 (31 December 2026) the sample
takes 80 s and 3.2 GiB; `held`, the largest set, 23 min, and all seven about 80 min, estimated from 600 functions of each.

## 23. A program's ordinary code, at most a few times gcc's time (fast-code-0102, 2026-12-31; x86-64, `--hosted` alone)

A mixing round over sixteen words, a product of numbers of six words and OpenSSL's blake2b, SHA-2 and P-384 ran 5 to 20 times as long as gcc 15.2's at -O2; a loop over a table of bytes, a comparison by a callback and
zlib 1 to 3 times. The machine code of the hot loops said why:

1. **Values went through memory.** Every variable has a slot of the frame, and where there are more variables than the allocator's registers each step stores what the next one loads: a chain of additions waits for the store
   buffer at every link. Half of the instructions of a mixing round were such moves. Rotates written out in the program's own registers changed the time by nothing as long as this stood.
2. **An array of the function's own was asked by an address reckoned each time** from a cell that holds the frame's beginning, a small loop's number and, in blake2b, a table of which word comes next: so its words could be in no register.
3. **An integer of 128 bits lay in memory as two words and a count,** each operation with a copy, and a product was the general one of any length, with four multiplications and their carries.
4. Beside them: 32-bit arithmetic was done in 64 bits and cut after each step (half of SHA-256), a rotate was four instructions, and an `asm` statement was taken to change every register.

What is done about them is in the last look (arbace.kernel.native.peep's `more`: frames, indexes, operands, narrow, rotates, seats), in the passes (`unroll`, `table`) and in the templates of two limbs. **It is on for `--hosted` and off
for everything else: an object of a kernel's is byte for byte what it was.** Each rule, with the condition it rests on and the fault planted in it:

| rule | what it does | holds because | faults |
|---|---|---|---|
| `frames` | an address of the frame is a distance from RBP | System V gives a function a stack at a multiple of 16, and every caller here keeps it, as gcc's code relies on; `-mpreferred-stack-boundary`, `-mincoming-stack-boundary` and `force_align_arg_pointer` keep the cell and the mask | |
| `frames` | the limbs of a wide integer, and the frame's own words, are slots | no address of them is left in a register, takes an index or is an asm statement's; every access is to a whole word; for the frame's own words nothing in the function is volatile and no call returns twice | `frame-loose` `frame-part` |
| `seats` | each life of a slot (from its stores to its last reads, joined where ways meet) stands in a register that is free over all of it, the most asked first, by uses and depth of loops | a slot has no address; a register is taken where it is read later or written, at a call where the call changes it, at an asm statement where the statement names it (operands, results, what it says it changes, its text); one a function gives back is saved as the allocator's are; none in a function that comes back twice | `peep-seat-taken` `peep-seat-call` |
| `indexes` | base and index in the access | both registers still hold what the sum was made of | `peep-scale` `peep-sum-live` |
| `operands` | a load and its one use are one instruction; constants reckoned; 0 added, a product with 0 | the register is read no more; the flags are asked by nobody | `peep-operand-live` `peep-reckoned` |
| `narrow` | 32 bits made in 32; a mask that takes nothing is dropped | a carry, a borrow, a product and a shift to the left go upwards alone; the value's bounds are known | `peep-narrow-live` `peep-mask` |
| `rotates` | `x >> c \| x << 64 - c` | both halves are of one value; of 32 bits, only where its upper half is known to be 0 | `peep-rotate-other` `peep-rotate-upper` |
| two limbs | one multiplication and two half ones; a shift by a constant without tests | the carries of the cross products are above 2^128 | `regs-short-cross` `regs-short-count` |
| `unroll` | a counted loop of at most 16 turns and 1,500 operations, 3,000 in a function, written out where its number makes an address of the frame or of a static | the turns are reckoned by the loop's own condition and step; the body doesn't write the number, nobody jumps in or out | `unroll-written` `unroll-short` |
| `table` | a load from a constant table at a known place is its value | the object is `const`, this file's own (not weak, not a shared library's to be replaced, no section of its own), the access not volatile, no address in it | `table-sign` `table-changed` |

`kept-order` stands as before over all of it: no access to memory that is no slot's may be lost, doubled, widened or moved. It found one fault of the rules' own on the way (a store taken for a register's move, in zlib's inflate).

Fixtures `hosted-seats`, `hosted-limbs`, `hosted-turns`, `hosted-narrow`, beside gcc 15.2. That a function whose frame's words become slots has no volatile access is seen by no
run: what would go is the accesses alone. So `hosted-volatile` and `hosted-volatile-small` (one of a static function's, laid into its caller) say of each function what C has it do to memory, in number, width and order (`nobj-volatile`), and the judge
holds gcc's object and ours to it; planted fault `frame-volatile`. It found one difference that is older than this section and every object's, a kernel's too: the frame begins as zero where nobody sees that it is written first, and
a volatile object's place with it, one write before the object's own (`crossed`, `nobj-volatile-ours`; LIMITS.md). Another width than the instruction's for a slot's register (`peep-seat-width-4` and `-8`,
fixture `hosted-seats`) is no wrong value but no object: the assembler has no such instruction. Widths of 1 and 2 came up in none of 13 units counted (five fixtures in two modes, sha256 and two of zlib's): `peep-seat-width-1` and `-2` are held
to have no place.

**The time, over gcc 15.2's at -O2** (two runs of 40 and 29 rounds in turn on a busy host; each pair is the least and the median, over both runs; gcc against a copy of itself: 0.92 to 1.04 by the least, 0.79 to 1.02 by the median). Before: `--regs body
--place-always` with the old rules and passes. Now: `--regs body --place-small`. The last three columns: now, without one group (the median): the groups work on each other, so these don't add up.

| program | before | now | without `seats` | without `frames`, two limbs, `unroll`, `table` | without `narrow`, `rotates` |
|---|---|---|---|---|---|
| P-384 (OpenSSL's C, no assembler) | 11 to 17 | 2.1 to 2.7 | 5.0 | 11 | 2.2 |
| blake2b | 14 to 18 | 1.8 to 2.2 | 2.9 | 8.0 | 3.0 |
| sha256 | 4.0 to 4.8 | 1.3 to 1.6 | 2.2 | 1.5 | 2.9 |
| sha512 | 2.2 to 3.5 | 1.2 to 1.7 | | | |
| zlib's deflate, level 1 | 2.1 to 2.2 | 1.5 to 1.6 | | | |
| zlib's deflate, level 6 | 1.2 to 1.4 | 1.1 to 1.3 | | | |
| zlib's inflate | 1.9 to 2.3 | 1.0 to 1.2 | | | |

Small programs of our own, before and now (the same least and median, one run of 40 rounds): a mixing round over sixteen words 15 to 22 and 1.3 to 1.5 (without `--place-small` 5.3 to 5.9); a product of six words 12 and 1.3 to 1.5;
one of seven columns of 128 bits 7.4 to 8.2 and 0.9 to 1.1, its folding 6.4 and 0.9 to 1.0; a sum over a table of bytes 1.2 and 0.9 to 1.0; **a sort's comparison loop 1.4 to 1.5 and 1.3 to 1.4, hardly better.** A search for a match of bytes is 1.0 or
2.1 with the same object, by where the link puts it: a loop of a few instructions says no more than that.

What is left, by the instructions that name the frame, now (before; gcc's): P-384's `felem_reduce_ref` 721 of 1,257 (961 of 5,715; 75 of 642), blake2b's compression 530 of 2,315 (3,315 of 11,145; 338 of 1,589), sha256's block 174 of 1,894 (1,036 of 4,879; 144 of 1,250). So the frame is still the largest cause in P-384.

DECISIONS, the first two the user's of 2027-01-01, the third not ruled:
- The rules are on by default under `--hosted`; `--peep` and `--passes` with the old lists (`--peep all`, `--passes fold,truth,forward,dead,promote,dead,forward,fold,truth,dead`) give the code as it was.
- `--place-small` is not on by default: a program with small static functions (blake2b's rotate) needs it, at about 7 to 20 % more text.
- A kernel's objects could have `seats`, `narrow`, `operands` and `rotates` too, not `frames` (its stack may stand on 8). It isn't done: every object of a kernel would change.

## 24. What C calls always_inline is no function (always-inline-0102, 2027-01-01; x86-64 and arm64)

**The cause.** objtool warned of `lass_stac`, a function that Alpine's kernel has only with our `fs/pipe.o` and `arch/x86/kernel/alternative.o`: a call and a return while the guard on a program's memory is open.
C calls it always_inline, and nothing of ours kept it from its callers: `bin/lib/kernel-objects` made the two objects without `--place-always`, which only a kernel's whole build was asked for, by its
file of options (`--cc-with`). Neither its asm statement nor its callers' sections matter.

**The rule.** In a kernel's object a function that C calls always_inline stands in each of its callers. Where it can't, the unit's row names it with the reason (`always_inline but called: NAME (WHY)`, the last
column of objects.tsv, and the build's words); never silently. `kernel-objects` asks `--regs body --place-always`, and a build by `kernel-build` asks `--place-always` of each unit whose options have no `--place...`
(`arbace.kernel.native.unit/object`; not i386's). `--place-small` is an option of `--cc-with` too.

**What stayed a call under `--place-always`, and goes in now** (gcc lays in all of them; fixture `tenants`, each with a planted fault):

| what | fault |
|---|---|
| a call without a value on the left of a comma, or in a loop's condition or step: a statement expression stands for it there | `once-comma` |
| one that gives a structure or an integer of two words: the back end writes that call whole, so nobody saw that it was one. The two words go to the place the caller has for them; arm64's larger structures are written where its x8 would point | `always-pair`, `once-pair` |
| one that takes the address of its own label: each copy has a label of its own (`--place-small` still keeps such a small one apart) | `once-address` |
| one with a section of its own, or `cold` | `always-apart` |
| one that isn't static: external, or GNU's `extern inline` (the kernel's checked string functions), whose attributes were looked for under another key | `always-static`, `always-copy` |
| a variadic one that never asks for its further arguments (a check of a format): they are evaluated | `once-further` |
| one that gives a number and never returns | `once-never` |
| one with an integer of 128 bits in it | (no fault: nothing was needed but to allow it) |

**What stays a function, by name**: one with room of its own size on the stack (`alloca`, a variable-length array) or that asks for its further arguments; one that jumps by an address (gcc refuses it); one whose
label's address an object of its own holds; one that counts frames (`__builtin_return_address` and its like, §12); one that calls itself; `noinline`, `noipa`, `naked` or `optimize` beside it; one whose caller is too large with it
in, and so is made alone. Fault `always-silent`: they aren't named, and the fixture asks for the name.

**Beside it**: `memchr` and `strncat` are among the functions a kernel has (`arbace.c.build/object-calls`). The kernel's checked `memchr` ends in `__builtin_memchr`, which was refused by name, so that
each unit that calls it was refused: `fs/readdir.c` for one.

**Measured** (2027-01-01, x86-64, a shared host): 21 units of Alpine's kernel, `--regs body --known-calls --skip-rax-setup`. Off: no function laid in, by the compiler before. objtool: the warnings of our
objtool with `--uaccess` and Alpine's other options. Seconds: the compiler's own, added up; the units ran beside other work, so a difference of a few parts in a hundred says nothing.

| | bytes of code | functions | calls | objtool | seconds |
|---|---|---|---|---|---|
| off | 248,078 | 1,659 | 3,921 | 10 | 2,390 |
| always_inline laid in | 231,666 (-6.6 %) | 1,089 | 3,035 | 72 | 2,615 |
| and `--place-small=12` | 212,823 (-14.2 %) | 881 | 2,613 | 69 | 2,588 |
| gcc 15.2.0 | 98,698 | 443 | 1,717 | 0 | |

| unit (bytes, functions, warnings) | off | always_inline laid in | and 12 | gcc |
|---|---|---|---|---|
| fs/pipe | 22,345, 177, 0 | 20,220, 125, 0 | 18,572, 100, 0 | 12,019, 48, 0 |
| arch/x86/kernel/alternative | 36,357, 183, 2 | 35,132, 104, 0 | 33,713, 95, 0 | 12,290, 50, 0 |
| lib/strncpy_from_user | 1,461, 12, 2 | 1,242, 6, 3 | 1,103, 3, 1 | 322, 1, 0 |
| lib/strnlen_user | 1,157, 9, 2 | 1,039, 5, 2 | 911, 3, 1 | 244, 1, 0 |
| arch/x86/lib/csum-wrappers_64 | 637, 8, 2 | 564, 4, 4 | 529, 4, 4 | 337, 3, 0 |
| fs/readdir | 15,897, 68, 2 | 16,681, 51, 63 | 14,329, 39, 63 | 5,079, 16, 0 |
| the other fifteen | 0 warnings | 0 | 0 | 0 |

- No unit but `kernel/smp` has an always_inline function that is called: two there that count frames, named in its row.
- **More warnings, not fewer, where the window is opened and closed in the function itself.** Off, objtool sees the function that opens it (`stac`, `lass_stac`) return and looks no further: the two warnings of each of the five units are its. Laid in, it
  walks the window's ways: 62 of the 72 are a window closed twice, opened twice or open at a return, the shape of a constant written and asked by the next thing done, of which an earlier look at a whole kernel found that
  such ways can't be gone. That wasn't looked at again for these units. The cure is that jump's, not this rule's.
- **Ten calls in the open window are left by always_inline alone**, all of functions C calls `inline`: `mask_user_address` five times in `fs/readdir` (before the window, on such a way; read in `filldir64` alone), and
  `has_zero`, `prep_zero_mask` and `zero_bytemask` in `strncpy_from_user` and `strnlen_user`. The rule below takes them.

**Where user memory is open** (x86's `stac`, till its `clac`; both found as words in an asm statement's text), a `static inline` function is laid into its caller whatever its size, with `--place-always` and with
`--place-small`: gcc does it, and objtool lets no function be called there. `p/calls-while-open` goes every way of the function with the always_inline ones in it: into both arms, round a loop, to a label, from an
asm statement's jump; what it can't tell it takes for open. Then the function is looked at again, for what came in may call others. What is called there all the same is named in the unit's row with the reason: C doesn't say
inline of it, it calls itself, its attributes, room of its own size on the stack, more than 1,024 bytes of frame together. arm64 has no such words, and nothing changes there. An asm statement that opens the window by writing the flags back (`popf`) isn't seen.
20 random units of 18 functions, opening and shutting at random, run as gcc's.
Fixture `window.c`; faults `open-apart` (they stay), `open-ways` (a label has the state of what stands before it), `open-round` (a loop is gone once), `open-shut` (`clac` isn't seen: what stands behind it goes in too),
`open-silent` (not named).

| unit (bytes, functions, warnings) | always_inline alone | and the open window | calls in the window |
|---|---|---|---|
| lib/strncpy_from_user | 1,242, 6, 3 | 1,020, 2, 0 | 3, now 0 |
| lib/strnlen_user | 1,039, 5, 2 | 844, 2, 0 | 2, now 0 |
| fs/readdir | 16,681, 51, 63 | 15,497, 50, 58 | 5, now 0 |
| csum-wrappers_64, alternative, pipe | 4, 0 and 0 warnings | the same bytes and warnings | 0 |

What is left, 62 warnings in readdir and csum-wrappers, is the shape named above.

**Chosen by the session, not ruled by the user**: that `kernel-objects` asks the allocator too (`--regs body`), as a kernel's whole build does; that `kernel-build` asks `--place-always` of every unit unasked; that the row names
what stays and the unit is made, where it could be refused; the rule of the open window; `--place-small` off for a kernel. **Not run**: a kernel, i386's units, `kernel-build` whole.
