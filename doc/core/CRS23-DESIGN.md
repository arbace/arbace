# The assembly crops and the class files on the core (CRS23): the design

CRS23 (a), ruled 2026-12-17, puts the assembly crops last on the core; doc/JOURNAL.md puts them and the JVM's class files after
the present goal, as the plan's next stage. This document prepares that stage. **The user approved it on 2026-12-22 (21:29 UTC), D1 to
D5 as recommended, and made it part of the present goal**; what is built is told in SPEC.md, a section a slice. Measured on 2026-12-22, on the amd64 host with stage 0, on main at a762fd571; a time is one run on a
shared host.

## 1. The recommendation

**Two levels, as Wasm and MLIR were done (SPEC §22.1 then §22.10; §35):**

1. **The machine level, lossless.** One operation, `mach.insn`, an instruction by its record's name in the crop's own table,
   with its operands as the table lists them. The text's order is the layout. Bytes to unit to bytes, identical. For class files
   the same level is the bytecode with its operand stack as values (§4).
2. **The meaning, by lowering.** A table, as data, gives each instruction as a template of the flat dialect's operations over
   the machine's state (registers and flags as slots of the function's frame). The result is an ordinary flat unit. CR3's
   evaluator, its compiler, the passes and the own native back end (CR12) take it as it is. Each operation's `:from` names its
   instruction, so the machine level stays the text to print.

What each choice alone would give:

| | machine dialect alone | raised to `num`/`mem` alone | two levels |
|---|---|---|---|
| bytes back | yes | no: many encodings, one meaning | yes, from level 1 |
| evaluated | only by a machine of its own, as today's emulators | yes | yes, from level 2 |
| analysed with other crops' code | no | yes | yes, tied back by `:from` |
| cost | one operation, a table that exists | the meaning table | both, each checked alone |

The emulators (x86i, a64i, rv64i) stay. They are the judges, and they keep what a function-level lift cannot hold: whole
processes, system calls, signals, code that is written while it runs. `mach.fetch` already gives the core x86-64 code by x86i.

## 2. What was tried

Scripts and outputs are in the worktree's `.tmp/exp/`, not in git.

**Do a table's record and its operands determine the bytes?** Each instruction decoded by the crop's decoder and encoded again by
its encoder, a relative displacement left to the layout:

| | instructions | not decoded | same bytes | records used | records covering 99% |
|---|---:|---:|---:|---:|---:|
| amd64: busybox's `.text` | 176,144 | 0 | 176,055 | 368 | 162 |
| amd64: musl's libc `.text` | 92,457 | 0 | 91,096 | 449 | 237 |
| riscv64: newlib's libc.a (rv64gc), its 143 members over 3,000 bytes | 76,062 | 0 | 76,062 | 124 | not counted |

- RISC-V needs nothing beside the record: a compressed instruction (38,323 of them) is a record of its own.
- amd64 differs in 1,450 of 268,601 (0.5%), all of two kinds: 1,369 padding NOPs (a zero displacement written in 1 or 4 bytes,
  repeated `66` and `2e` prefixes, prefix order) and 81 calls with an `addr32` prefix, which the decoder reports and the encoder
  drops. One attribute for the encoding's choice covers both.
- arm64 was not measured: **Arbace has no arm64 decoder from bytes to forms**, only a64i's Go one to its `Inst`. Its encoder's
  tables hold the masks and fields an inverse needs.

**A function carried through both levels by hand.** A 128-bit sum of 64-bit words (10 instructions, 26 bytes: `add` with a
memory operand, `adc`, `dec`, two conditional branches):

- Level 1: 3 blocks. Read, printed back byte for byte and accepted by the kernel's check, among the repository's samples (64
  samples, 46 controls, 0 failed). Encoded again from the unit: the same 26 bytes.
- Level 2: 79 operations when only the flags read later are computed, 317 when all six are.
- Run on 1,000 words, 200,000 times (10^9 instructions), every row with the right sum:

| | all six flags | flags read later only |
|---|---:|---:|
| CR3's evaluator | not run at this size (2.4 s for a 1/100 run) | 62.8 s (0.7 s for the 1/100 run) |
| own native back end, `--regs off` | 8.3 s | 3.4 s |
| own native back end, `--regs loop` | 3.3 s | 1.0 s |
| the bytes themselves on the hardware | | 0.4 s |

  The control, the carry read as 0, gives a wrong sum in both the evaluator and native code.
- So flags need no design of their own at level 2 beyond a liveness pass; that pass is what makes the level usable. It was the
  prototype's own. Whether CR12's existing passes would drop the dead slots is not established.

**How flags are used** (the first 200,000 bytes of each `.text`, straight-line order within a block, instructions classed by
name):

| | instructions | that write flags | read in the block | overwritten unread | live or unknown at its end |
|---|---:|---:|---:|---:|---:|
| busybox | 54,362 | 11,907 | 5,828 | 3,135 | 2,944 |
| musl's libc | 49,660 | 12,611 | 5,831 | 4,694 | 2,086 |

**Class files already reach the core one way.** b2j lifts bytecode to Java forms, and the Java crop's lowering (CR9b) takes
those. The four programs of test/bytecode run through b2j with the core installed all pass their stated output (hello, t2,
plain49, jsr). The census of two of them: 2,137 and 3,452 nodes lowered, none refused. What is missing is the lossless level and
the way back.

## 3. The three instruction sets

Records of each table whose inventory row names a candidate operation (test/core/inventory/, doc/core/INVENTORY.md; a record may
name several; amd64's heads are mnemonics):

| | amd64 | arm64 | riscv64 | at level 2 |
|---|---:|---:|---:|---|
| heads | 2,591 | 7,484 | 3,122 | |
| `num/vector` | 1,251 | 5,959 | 1,837 | not in this stage (D4) |
| `num/int`, `cmp`, `conv`, `bits` | 1,225 | 3,511 | 1,353 | `num.*`, exact |
| `num/float`, `num/math` | 575 | 1,183 | 244 | `num.float`; min, max, NaN results as compositions, as Wasm's (§22.10) |
| `num/fp-env` | 93 | 1,339 | 251 | rounding mode and exception flags: the default mode only, else refused by name |
| `flat/load`, `store`, `copy` | 459 | 1,290 | 532 | `flat.load`, `flat.store`, `flat.copy`, exact |
| `conc/atomic`, `place/cas`, `swap` | 69 | 572 | 294 | `flat.atomic-*` with `:order`; the reservation pairs need an operation (below) |
| `mach/flags` | 597 | 431 | 0 | slots |
| `cf/*` | 52 | 59 | 33 | `cf.label`, `cf.br`, `scf.if`, `cf.indirect-br` |
| `mach/special`, `syscall` | 297 | 60 | 66 | refused by name; the emulators' |

The heads are the whole table. What programs use is far smaller: the two amd64 binaries together use 540 of the table's 20,718
records. **The meaning table grows by what the corpora use, and an instruction outside it is refused by name.**

| question | answer |
|---|---|
| Registers | Slots of the frame at level 2. At level 1 they are names in operands; the operation's effects are its table row's, on `:default` for memory and on two resources to add, `:reg` and `:flags` |
| Partial registers | A template's own operations. amd64: a 32-bit write clears the upper half; an 8- or 16-bit write keeps the rest (mask and or). arm64: `w` writes clear. RISC-V: `*W` results are sign-extended |
| Flags | One slot a flag (amd64 six, arm64 four, RISC-V none), only those live |
| Undefined results | x86's undefined flags and shifts, by the rule x86i's `Undef` mask records: a read of one is refused, never given a value |
| Memory order | `flat.atomic-*` says C's orders. x86's `lock` is `seq_cst`. arm64's acquire and release and RISC-V's `aq`, `rl` have their C names. **Plain accesses are the gap**: x86's plain load is an acquire in effect; the flat dialect's plain load promises nothing. Single-threaded code is exact; code for several threads lifts x86's plain accesses as acquire and release, or is refused |
| Reservation pairs (`ldxr`/`stxr`, `lr`/`sc`) | The one new operation level 2 needs, `mach.reserve` (`:op :load` or `:store`). A recognised loop may later become `flat.atomic-cas` |
| Traps | A trapping instruction is a statement of its own that tests first, as Wasm's: x86's division error is `core.trap`; RISC-V's division by zero is a defined value. A bad address stays the machine's fault |
| Calls, returns | A direct call is `core.call` to the lifted function, with the registers the convention names as arguments and results. A call through a register is `core.call-indirect` where the target has a lifted record. Code that reads or changes its return address is refused by name |
| Branches to labels | Level 1: the operation's successors are blocks; the displacement comes back from the layout. Level 2: `cf.label` and `cf.br` |
| Tables | busybox has 264 indirect jumps, libc 48. A jump through a table whose bounds and base are recognised is a `cf.indirect-br` with its targets as successors; any other is refused by name |
| Text sources (`.s`) | The same operation. A symbolic operand is `{:sym S :add N :reloc R}`; directives and sections are items (`unit.asm {:item ...}`, as `unit.wasm`) |

## 4. Class files

| question | answer |
|---|---|
| Operand stack | Values. A block's arguments are the stack at its entry (in the frozen jar the stack is not empty at 15,985 of 33,489 merge points, in 3,295 of 24,565 methods; at most 39 deep). `dup` and `swap` are renamings kept as `core.nop {:copy N}` and `{:swap N}`, as Python's (§26) |
| Locals | Places: `place.get` and `place.set {:local I}`, as Python's. They are untyped slots reused at several types, so they are not block arguments |
| Verification types | The block arguments' types are the frame's stack; its locals are an attribute of the block. The frame's form (same, chop, full) is an encoding choice beside it |
| Exception tables | `dc.prompt` regions where ranges nest. In the jar none of 637 entries overlaps without nesting, but 321 start and 465 end inside a block, so blocks are cut there. A table that does not nest is kept as an item and refused at evaluation |
| `invokedynamic`, dynamic constants | One operation of its own (`obj.call-site`: bootstrap, name, descriptor), a candidate of `disp/link`. All 8,455 sites counted name a bootstrap method already known |
| Monitors | `monitorenter` and `monitorexit` kept at level 1. `obj.monitor` is a region, so level 2 uses it where they pair, which holds in all 13 methods of the jar |
| `jsr`, `ret` | `cf.br` and `cf.indirect-br`; one method |
| The class itself | `unit.java`'s `:classes` declaration (§24.22). Clojure's deftype and reify are `unit.class` and `obj.object` (CR9-9, §24.28), made another way. Shared are the operations on classes (`obj.new`, `obj.get`, `obj.set`, `obj.call`, `obj.cast`, `obj.is`), not the declaration |
| What the producer chose | The symbolic layer's choices (method order, pool pins, widths, frame kinds) as attributes, so the file comes back byte for byte |

The bytecode is 187 opcodes over 918,157 instructions in the jar: constants 24%, locals 19%, invokes 18%, stack 10%, fields 8%,
objects 6%, arrays 6%, branches 4%, returns 3%, arithmetic under 1%. Every opcode but the stack's and the locals' already maps to
an existing candidate.

A hand-made method (one stack value held across a branch, two at the merge, a call site, a `dup`) was read, printed back byte for
byte and accepted by the kernel's check. That check judges a unit's shape and identities, not that an operation's name is in the
tables; `obj.call-site` is in none yet.

**Evaluation.** From CR9b come classes, dispatch, fields, exceptions and monitors on the managed evaluator. So level 2 for class
files is a second lowering onto the same operations, with b2j's route as its judge beside the JVM crop's own runner. What it adds
over b2j: the unit is the class file's own, so a change made in the core prints back as a class file.

## 5. The native emitter's templates

**Yes, as a check beside the emitter, not as its path.** The templates are already instruction forms (amd64 882 forms at 253
sites; arm64 16,887 at 548 sites). They use a small vocabulary: 123 amd64 records and 20 of the x87, and 83 arm64 names. 116 of
the 123 occur in the two binaries of §2.

| what is shown | today | with the templates as units |
|---|---|---|
| the bytes are the form that was meant | yes: the loader's check | the same |
| only allowed instructions, only known boundaries | yes | the same |
| the template computes its operation | by the samples run natively against the evaluator | each template alone, on chosen edge operands, against its operation |
| an arm64 template on an amd64 host | under a64i, a whole program | the template alone, evaluated |
| what a template changes beside its result | only if a sample notices | stated: the registers and flags the unit writes, against those the emitter declares |
| a finished executable's code | its bytes compared, nothing decoded | could be lifted and compared with its source unit; not planned here |

It is evidence at the operands tried, not a proof. It is also only as good as the meaning table, which one hand may get wrong in
the same way as a template: hence the table's own judges are the emulator and the hardware (§6), never the templates.

## 6. The slices

Hours are an agent's, with the author's and the review's apart. They are judged from the briefs' and reports' times and the
commits of 2026-12-17 to 22:

| like this | took |
|---|---|
| CR11's round trips, base commit to commit | Haskell 1 h 20, Go 2 h (others shorter, but a base commit is not the start) |
| a dialect lowered to the flat hub, with its review rounds | Wasm 2 h 10, then 2 h 30; MLIR 4 h 40 |
| CR9b's classes, then its Java printing | 3 h 25; 6 h |
| the compilers of the managed dialects (SPEC §32) | Scheme 1 h, OCaml 2 h 20, Python 2 h 40 |
| CR12: the first amd64 back end; arm64 after it | 18 h 30 with its checks; 3 h |
| CR12: x87, the executable, the passes | 45 min, 1 h 30 to 2 h 40, 1 h 15 |

| | slice | first failing fixture | judge | author | review | after |
|---|---|---|---|---:|---:|---|
| A1 | The machine dialect; RISC-V's round trip | `sum128` of §7 | bytes identical: test/asm/rv64i's programs, newlib's libc.a | 2-4 | 1 | |
| A2 | amd64's round trip, the encoding's choice | `66 90`, then `67 e8 rel32` | bytes identical: busybox, musl's libc | 2-3 | 1 | A1 |
| A3 | arm64: bytes to forms, then its round trip | one word of each encoding class decoded and encoded | bytes identical; each form's `Inst` equal to a64i's `Decode` | 3-5 | 1 | A1 |
| A4 | Class files' round trip | §4's hand-made method, from its class file | the class file identical: the frozen jar's 5,781 | 3-5 | 1 | |
| A5 | RISC-V's meaning: integer, atomics, compressed | `sum128` evaluated | rv64i: registers and memory after each function; then its programs | 4-6 | 1.5 | A1 |
| A6 | RISC-V's scalar floats | `fp-arith-d.s` | rv64i's `fp-*` programs, NaN bits included | 2-4 | 1 | A5 |
| A7 | amd64's meaning: flags and their liveness, partial registers, scalar floats | §2's function | x86i **and the hardware** (its lockstep), flags included, undefined ones masked | 5-8 | 1.5 | A2, A5 |
| A8 | arm64's meaning | the same function in arm64 | a64i on this host; the hardware on the arm64 host | 3-5 | 1 | A3, A5 |
| A9 | The templates as units | one integer template with its result register changed: must be named | each template against its operation at edge operands; the emitter's declared clobbers | 3-5 | 1 | A7; A8 for arm64 |
| A10 | Class files evaluated | test/bytecode's `hello` | b2j's route and the JVM crop's runner, per program; then the stated mutants | 5-8 | 1.5 | A4 |

- **Sum**: 32-53 hours of authors and about 12 of reviews.
- **In parallel**: A1 and A4 start together. Then three lanes: A5, A6; A2, A7, A9; A3, A8. A10 follows A4 alone. A7 and A8 also
  wait for A5, which fixes the table's form.
- **The longest chain**, A1, A5, A7, A9: 14-23 hours and 5 of review.
- **Least certain**: A7 (the first back end's 18 h 30 is the warning) and A10.
- Every slice carries controls: a changed register, a dropped flag, a swapped successor, a wrong width, each of which must fail by
  name.

## 7. The first slice, A1

**Files.** `test/core/mach.edn` (the dialect's operations), `arbace/kernel/asm.ae` (the lowering and the way back),
`bin/core-kernel asm-sample`, `test/core/kernel/asm_sample/` and a section of SPEC.md. No operation of another dialect changes.

**The operations.**
- `mach.insn`: `{:insn RECORD :ops [...]}`; `:enc` only when the encoder's own choice would differ; `:succ` for a branch, the
  target first and the next block second; `:loc [SECTION OFFSET]`. Its effects come from the record's class, and are unknown when
  the class is.
- `unit.asm`: a section's item that is not an instruction: data, alignment, a symbol, a relocation.

**The way in.** Decode the section in order; a branch's target and the instruction after a branch each start a block; a
function's symbol starts a `core.func`. A target inside an instruction is refused by name.
**The way back.** The blocks in the text's order; each instruction encoded (`encode-mc`); then the displacements filled from the
blocks' places. A record of the wrong size is an error, never relaxed: the compressed form is the record's, not the encoder's
choice.

**The fixture**, failing first because the verb does not exist: this function's bytes, given in hex, must come back identical, the
unit between holding 3 blocks.

```
    li   a2, 0            # b0
    li   a3, 0
    beqz a1, 2f
1:  ld   a4, 0(a0)        # b1
    add  a2, a2, a4
    sltu a4, a2, a4
    add  a3, a3, a4
    addi a0, a0, 8
    addi a1, a1, -1
    bnez a1, 1b
2:  xor  a0, a2, a3       # b2
    ret
```

**Then**, in order: the same function without compression (`add` and `c.add` stay two records); test/asm/rv64i's programs; the 143
members of newlib's libc.a. **Controls**: a register changed; `C_ADD` made `ADD` (the size); the successors swapped; an
instruction left out; a branch into the middle of an instruction. **Done** when every byte of these comes back and each control
fails by name.

## 8. Decisions (each ruled as recommended, the user, 2026-12-22)

**D1. What "on the core" means for a machine.**
- (a) Two levels: a lossless machine dialect, and its meaning by lowering to the flat dialect.
- (b) The machine dialect alone, run by today's emulators.
- (c) The flat dialect alone, the instructions raised.
- *Recommended: (a).* (b) shares nothing with the other crops; (c) cannot print the bytes back. §2 shows both levels working on one
  function.

**D2. Where an instruction's meaning is written.**
- (a) A table of templates over flat operations, as data, read by the lowering.
- (b) A twin evaluator over the emulators' machines, as CR11's first evaluators.
- (c) Taken from the emulators' source by a tool.
- *Recommended: (a).* It is the only one the compiler, the passes and the native back end get for nothing, and the emulators stay an
  independent judge. (c) would make the judge and the judged one text.

**D3. Which goes first.**
- (a) RISC-V, with class files beside it.
- (b) amd64: the hardware is here, and the templates need it.
- (c) Class files alone.
- *Recommended: (a).* RISC-V has no flags and its bytes came back whole, so it settles the dialect cheaply; amd64 follows at once.
  Its cost: no RISC-V hardware, so rv64i is A5's only judge until A7.

**D4. How much of each instruction set gets a meaning in this stage.** The round trip covers every instruction in any case.
- (a) User-mode integer, scalar floats and atomics, as the corpora use them; vectors, special registers and system calls refused by
  name and left to the emulators.
- (b) Vectors too.
- (c) Only what the native emitter's templates use (about 230 records).
- *Recommended: (a).* Vectors are about half of amd64's heads and four fifths of arm64's; no hours are given for (b), since
  no earlier slice measures it.

**D5. How class files are evaluated.**
- (a) Their own lowering onto the managed operations (A10), b2j's route the judge.
- (b) b2j's route alone, which runs today; the core keeps only the round trip (A4), and 5-8 hours are saved.
- *Recommended: (a), after A4.* With (b) the unit that is evaluated is not the one that prints back. (b) is a sound place to stop if
  hours are short.

## 9. Not established

- arm64's share of bytes that come back: no decoder to measure with (A3).
- Whether CR12's passes remove dead register and flag slots unaided.
- How the lift behaves on whole programs: one function was tried.
- Whether b2j's route on the core holds beyond the four programs of test/bytecode.
- Prior art here is from general knowledge, no source read or vendored: LLVM's MCInst records (level 1); P-code, VEX, BIL, Sail and
  Remill (level 2: an instruction's meaning in a smaller language).
