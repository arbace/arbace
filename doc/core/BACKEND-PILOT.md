# CR12's pilot: the flat dialect's integer subset to arm64 machine code, loaded in process (queue 682)

Status: research pilot, 2026-12-17, branch `cr12-pilot-682-1217` from `cr6-cr4a-1217` (c3dfc96ca). The survey (§1-§7) was
written before the pilot; its open choices are DECISION blocks (§8), ruled since (P1-P8 as carried, P9 (a), the user, 2026-12-17): what the pilot builds carries the
recommendations, marked with their names. The pilot's record follows (§9 to §13, written with the pilot; §14 after the review, §14.1 P9 (a) as built). The branch was to merge only
on the user's ruling; it is on main.

The stage (doc/core/PLAN.md §5, CR12; §5.1, "the own native-ISA back end", the user 2026-12-11): machine code for the flat dialect
(SPEC.md §10) from the assembly crops' encoders, loaded in process (wazero's method), judged per test against CR3's evaluator
(SPEC.md §12). With staged definitions it is a third template set over the same operations, not a third implementation (the
survey's "Futamura's lessons"; SPEC.md §12.1, "the own back end's (CR12): a third reading of the same bodies"; FL1 (c), FL7 (c)).

## 1. What the pilot is for

One question per part, each answered by a run on this host (arm64, Alpine Linux, the pinned go1.27.1 of TamaGo, `CGO_ENABLED=0`):

1. Can Arbace put machine code in its own process and call it, with no cgo and with what its Go forms can carry?
2. Can the code come from the asm crop's encoder, each word checked by the crop's own decoder?
3. Can the templates be a reading of CR3's bodies (`arbace.kernel.flat/bodies`), not a new definition of each operation?
4. Can the native code be judged per test against CR3's evaluator, with every trap the evaluator's error, and every unit it
   cannot take run by the evaluator?
5. What does it buy, measured against the evaluator and the compiler's Go (SPEC.md §12.5)?

The scope is the task's: the flat dialect's integer and control operations (arithmetic, compare, branch, call, load and store on
the unit's frame and a byte array), one unit at a time (CR6's unit, SPEC.md §16.8: one command; here a `core.code`), arm64 on
Linux only. Anything else is refused by name and the unit runs on CR3's evaluator.

## 2. Prior art: wazero's method

Read at https://github.com/tetratelabs/wazero, commit 403749ff39e0dfbbee107d16f784595c16dfcae2 (2026-12-07), cloned into
`.ref/wazero` (a reading; nothing vendored). Its optimizing compiler `wazevo` has an amd64 and an arm64 back end
(`internal/engine/wazevo/backend/isa/{amd64,arm64}`).

- **The code region** (`internal/platform/mmap_linux.go`, `mmapCodeSegment`; `mmap_unix.go`, `MprotectCodeSegment`): an anonymous
  private mapping, `PROT_READ|PROT_WRITE` (huge pages when the size matches one), the code copied in, then `mprotect` to
  `PROT_READ|PROT_EXEC`. No cgo: `golang.org/x/sys/unix`'s `Mmap` and `Mprotect`, which are Go's raw system calls. **No
  instruction-cache maintenance** anywhere in the engine or the platform layer (searched: no `ic ivau`, no `dc cvau`, no flush):
  it relies on Linux, whose arm64 `set_pte_at` path makes the caches coherent (`__sync_icache_dcache`) when a user page first
  becomes executable, which the `mprotect` of a freshly written mapping is.
- **Go to native** (`backend/isa/arm64/abi_entry_arm64.s`, `entrypoint`; `abi_entry_arm64.go`): an assembly trampoline in Go's
  ABI0 (arguments on the stack): it loads the preamble's and the function's addresses, the execution context and the module
  context into registers and jumps to a compiled preamble (`abi_entry_preamble.go`, `CompileEntryPreamble`), which moves the
  parameters from a `[]uint64` into the function's registers, switches to a Go-allocated stack, and calls the function. amd64 the
  same (`backend/isa/amd64/abi_entry_amd64.s`).
- **Native to Go and back** (`wazevoapi/exitcode.go`; `call_engine.go`, `callWithStack`): the native code never calls Go. It
  stores an exit code (`ExitCodeCallGoFunction`, `ExitCodeGrowStack`, `ExitCodeIntegerDivisionByZero`, ...) and the return address
  in its execution context and returns to the trampoline; Go's loop switches on the code, does the work (a host function, the
  stack's growth, a trap's error), and re-enters at the saved address by a second trampoline, `afterGoFunctionCallEntrypoint`.
- **Traps** (`backend/isa/arm64/lower_instr.go`, `exitIfNot`, `lowerExitWithCode`): every trap is an explicit test and an exit
  with its code (a division's zero divisor, its overflow, a bounds check, an unreachable), never a hardware fault, so no signal
  handler of Go's ever sees a PC outside Go's code.
- **The encoder** (`backend/isa/arm64/instr_encoding.go`): wazero's own, tested against expected words
  (`instr_encoding_test.go`); no decoder.
- License: Apache-2.0 (its `LICENSE`).

## 3. What Arbace already has

- **The asm crop's arm64 encoder** (`arbace.repr.asm.arm64.enc`, doc/asm/SPEC.md §12; AR2): an instruction form of arm64's GNU
  syntax (`(add (reg x9) (reg x9) (imm 4))`, `(ldr (reg x9) (mem (reg x20) (imm 16)))`) to its 32-bit word by the table generated
  from Go's `golang.org/x/arch/arm64/arm64asm`, judged against llvm-mc's encodings (`test/asm/encode-results-arm64.edn`). A
  symbolic operand is a fixup (its field left zero); a numeric PC-relative operand (`(b (imm -8))`, `(cbz (reg x9) (imm 12))`,
  `(adr (reg x17) (imm -40))`) is encoded as the offset from the instruction, so one function's code needs no relocation when its
  branches are numeric. Measured on stage 0: the 23 instructions the pilot needs encode (the table loads in 0.35 s).
- **Its decoder and its form lowering** (go/arbace/a64i: `Decode(word, pc)`, `FromForm(text, pc)`, `Inst.Key`): the two inputs of
  a64i's one machine, which `arbace.asm.arm64.objrt` already compares word for word (an object's word decoded, its source form
  lowered, the same `Key`). The pilot's check of every word is that comparison.
- **The linker** (`arbace.asm.link`, ELF, Mach-O, COFF): not needed for a unit loaded in process. A function's code here is
  position independent (PC-relative branches inside it, no other reference), and what it reaches of the program (its frame's
  slots, the frame's base, the statics' table, the memory) comes through one context pointer.
- **CR3's evaluator** (go/arbace/coreflat): a value is a register, which is a slot of the frame (`ci.Frame.I` past the function's
  own); each operation is a step: an effect closure (`ci.E`) or a statement (`ci.Stmt`). A native unit can keep the same frame
  and, wherever it cannot go on, hand one operation to the evaluator's own step for it, then go on.
- **CR3's bodies** (`arbace.kernel.flat/bodies`): each value and effect kind's Go forms with staged choices; `expand` and
  `resolve-statics` give, for one operation's attributes, a body whose holes are the operands (`($i 0)`), the frame's parts
  (`($slot :i :slot)`, `($base)`, `($global :static)`, `($M)`) and Go's operators and crt's and ci's helpers
  (`(conv int64 (conv int32 (+ ($i 0) ($i 1))))`, `(ci/SDiv ($i 0) ($i 1) -2147483648)`, `(.Load32 ($M) (conv uint64 ($i 0)))`).
  The compiler (`arbace.kernel.flatc`) reads them as Go; the evaluator's generator stages them into closures. A third reading
  translates the same resolved forms into arm64 instructions: Go's operators and the named helpers each a small template; a head
  the reading does not know is a refusal by name.

**What Arbace's Go forms cannot carry: an assembly file.** A package's forms (`go/package ... :files [...]`) list `.go` files only,
`bin/repr-go print` writes `.go` files only, and goi refuses assembly (`arbace/go/run.ae`, `no-assembly!`: "assembly ... out of
scope"). Go's own runtime's `.s` files come from TamaGo's GOROOT, never through the forms (`overlay/go` patches `.go` files only).
So a wazero-style trampoline could only live outside the forms: in a plain Go directory such as `tools/flatrun` (built by `go
build`, which would assemble a `.s` beside `main.go`), not in Arbace's printed packages. CR12-P2 below.

**Go's register convention** (the pinned toolchain's `src/cmd/compile/abi-internal.md`, "arm64 architecture"): R0-R15 carry
arguments and results; R16-R17 and R19-R25 are permanent scratch registers, R27 scratch, R26 the closure context (scratch after the
call); R18 is reserved and never used; R28 is the goroutine, R29 the frame pointer, R30 the link register, RSP the stack pointer,
all four the callee's to keep. A Go call through a function value whose code pointer is the native code therefore needs nothing
from the code but: take its one argument in R0, give its result in R0, keep R18, R28, R29, R30 and RSP, never touch the Go
stack, and return by `ret`. Such a leaf needs no assembly on Go's side.

## 4. The calling convention (the leaf)

- **Go calls a native function** through a Go function value of type `func(env uintptr) uint64`, built over the code's address
  (a funcval whose first word is the entry), one argument: the address of the call's context, a `[]uint64` on Go's heap.
- **The context** (`env`, 16 words): the frame's slots (`&fr.I[0]`), the frame's base (`fr.Base`), the statics' table
  (`&P.Statics[0]`), four memory windows (the stack's slab, the data's, the heap's, the read-only data's: each its guest base, its
  limit, and the host's delta so that a guest address plus the delta is the host's), and the resume offset. Go fills it at every
  entry, so a window moved by Go between two entries (the heap grown by a call) is seen.
- **The native code is a leaf**: it calls nothing, keeps nothing on the stack, uses x0-x17 and x19-x25 (x18, x26-x30 and SP
  untouched), and keeps no value in a register across an exit: every value lives in its frame slot, CR3's register (SPEC.md
  §12.2).
- **Exits**: the code returns an exit code in x0: 0 the body's end (ci's `CNext`), 1 a return of no value or a jump to the return
  (`CReturn`), N ≥ 2 the exit table's entry N: the operation (by its index in the function's operations in pre-order) whose
  evaluator step Go runs, and for a step that is not a return, the offset at which the code resumes. Go's loop: run the step,
  store the resume offset, call the code again; its prologue reloads the context and branches to the offset.
- **A call** (`core.call`, `core.call-indirect`) is an exit: Go runs the evaluator's call step (the arguments read from their
  registers, ci's `Call`, the result written to the call's register), then resumes the native code. So a native function calls
  any function, native or evaluated, recursion included, and a `longjmp`, an `exit`, a fault or a signal of the callee unwinds
  through Go frames only: no native frame is ever on the stack while Go runs.

## 5. Traps

The native code never faults: every trap of CR3's numerics (SPEC.md §12.4) is a test and an exit to the evaluator's step of the
same operation, which raises the evaluator's error exactly as the evaluator does (its fault, its message, its signal handler).

- **Division** (`ci/SDiv`, `ci/SRem`, `ci/UDiv`, `ci/URem`): a zero divisor (after the width's mask), or the width's minimum
  divided by -1, exits; the evaluator's step then raises SIGFPE ("integer division by zero", "integer overflow").
- **Memory**: a load or a store whose address falls outside the windows (the stack's, the data's, the heap's; a load also the
  read-only data's), or within 7 bytes of a window's end, exits; the evaluator's step does the access through crt, which raises
  SIGSEGV where crt does, or simply does it (an address of another slab, a mapped file). A store never goes to the read-only
  window natively (crt's rule: it faults, or it is the initializers' write before `Seal`).
- **The rest**: anything the evaluator would trap on that the pilot cannot test is outside the subset (refused).

### 5.1 A known place: its window's test alone (native-known-window-1223)

A load or a store whose place the emitter knows is tested in its own window alone: no chain of the others, no read-only test
after them. The window's test stays, and it is the run-time window's; a miss is the operation's step, as any access outside the
windows (§5). So a known place decides only which test is emitted, never a result.

- **Known** (`arbace.kernel.native/known-accesses`, a pass over a function's operations): the address is one SSA value made by
  `flat.frame {:offset K}` (this activation's frame: the stack's window) or `flat.global` of a plain static (`flat.static`, not
  placed at an address, no alias, not thread-local: the data's window, or for a load of a read-only one the read-only data's),
  offset by `flat.offset`s by constants; its offset and offset plus width within [0, the frame's or the static's size] as exact
  integers, so that no sum wraps. Widths of 1, 2, 4 and 8 bytes (`ld`, `st`, `fld`, `fst`); the wide ones keep the chain.
- **Never known**: an address through a variable (`place.get`: a parameter, which may be another activation's frame, or a value
  set from two origins), a loaded value, a region's argument or a call's result; a store into a read-only static (its step
  traps, or is the initializers' write).
- **The data's two windows**: a static's slab is the data window's to begin with, but `cover` may give a slab of statics past the
  first one the heap's window (§25.3), so a known static is tested in the data's window, then the heap's.
- **mprotect and munmap**: crt's `Protect` makes a slab whose protection changes a new one, and after every call's step
  (`memWindows.set`) a window whose slab the memory no longer has is set again, a read-only slab never a writable window. So a
  store into a plain static whose page was made read-only misses its window and is the step, which raises SIGSEGV
  (native-known.c's run m).
- **Proofs** (`bin/core-kernel native-sample --only known`): native-known.c's known accesses, either ISA's and with the
  allocator, against their record; each image smaller than the chain's (`emit --no-known`); the runs native as the evaluator (m:
  mprotect; r: the read-only static; h: a page mapped first, so that `cover` moves the data's slab to the heap's window and the
  known stores land through the second test, read back by the chain; u: a page of the static unmapped and mapped fresh at its
  place, a known load reading its 0); and a control for each rule: `--known-any-offset`, `--known-wrap`, `--known-params`,
  `--known-slots`, `--known-any-static` (each a list not the record's), `--known-size-only` (no run-time window: m's store lands,
  u's load reads the old byte), `--known-ro-store` (r's store lands), `--known-delta-skew` and `--known-delta-skew1` (a data
  window's test with the other's delta: h's run, and the run with no argument, fault) and `--known-one-data` (no second test: h's
  stores step).
- **Measured** (2026-12-23, arm64, the host's load average about 25, `--no-known` against the default, the same unit and the
  same emitter): C's kept unit (c-diff-kept.c's, SPEC §50: 379 functions, 1236 accesses known) 256,975 words to 237,255 (-7.7%)
  without the allocator, 274,324 to 235,670 (-14.1%) with it (`--regs loop`); its run, each output compared with kept.out's 1809
  bytes and 14 steps in each image (no known access missed), best and median of 11 interleaved runs, the unit's reading
  included: without the allocator 889 and 1218 ms to 823 and 1086, with it 1143 and 1567 ms to 851 and 1224. A managed unit,
  WebAssembly's array_copy.wast as wasm-flat raises it (532 functions, 363 accesses known: its linear memory's through computed addresses, never
  known): 231,453 words to 226,326 (-2.2%), 8 steps each; its run prints nothing, so no time is compared by its output.
- **Threads, a limit**: a program that starts a thread runs its calls as their steps (native calls off), and no proof here runs a
  known access on a second thread's stack (its first window, §25.3). The window test there is the run-time one too, so a miss is
  the step, but the known path is not measured in a threaded program.

## 6. Where the templates come from

Each table operation's code is its body read a third time: the kind's body (`flat/bodies`) expanded (`flat/expand`), its static
choices taken by the operation's attributes (`flat/resolve-statics`, the compiler's way, attributes constants), and the resolved
Go forms translated by a fixed reading of Go's integer operators and the helpers they name, with Go's types tracked (a value is
held in an x register canonically for its Go type: an `int32` sign-extended, a `uint32` zero-extended, ...):

| body form | arm64 |
|---|---|
| `($i N)`, `($slot :i :K)`, `($n :K)`, `($base)`, `($global :K)` | `ldr` from the slots (x20), a constant (`movz`/`movn`/`movk`), x21, `ldr` from the statics (x22) |
| `+ - * bit-and bit-or bit-xor bit-not`, unary `-` | `add sub mul and orr eor mvn neg`, then the result's type made canonical |
| `<< >>` | `lsl`, `asr` (a signed type) or `lsr` (unsigned), by register or immediate |
| `conv T` | `sxtb sxth sxtw`, `uxtb uxth`, `mov w, w` (to uint32), nothing to a 64-bit type |
| `== != < <= > >=`, `ci/B`, `ci/Bool` | `cmp` and `cset` (signed or unsigned conditions by the operands' type) |
| `ci/SDiv ci/SRem ci/UDiv ci/URem`, `/ %` by a constant | the trap's tests and the exit (§5), `sdiv`/`udiv`, `msub` |
| `.Load8/16/32/64 ($M) A`, `.Store8/16/32/64 ($M) A V` | the windows' tests (§5), `ldrb ldrh ldr`/`strb strh str` with the window's delta as a register offset |
| `let-stable let-bind then effect set!` | a temporary, the statements in order, `str` to the slot |

The control operations (`scf.*`, `cf.label`, `cf.br`, `core.return`, the calls) are the back end's own, as they are the
evaluator's and the compiler's own (SPEC.md §12.1, "what the bodies do not hold"): `flatc`'s rules (a loop's top, continue and
break labels; a switch's dispatch; jump codes 0-3 and labels from 16) as branches.

## 7. Per-unit fallback

A unit (one `core.code`) is accepted whole or refused whole. The emitter refuses it with the first operation it cannot take, by
the operation's name and kind (`flat.copy (copy)`, `num.float (fbin)`, `cf.indirect-br`, `core.return of class f`, `cf.br out of
a value region`, ...), and records it; the loader runs a refused unit on CR3's evaluator, so a program is always run whole, its
accepted units natively and the rest evaluated, all over one frame layout. The loader also refuses a unit whose words its decoder
does not take back to the intended forms, and runs it evaluated.

## 8. Decisions (CR12-P1 to CR12-P8; ruled as carried, the user, 2026-12-17; CR12-P9 in §14)

> **CR12-P1. The code region.** (a) `syscall.Mmap` anonymous RW, the code copied, `syscall.Mprotect` to RX, nothing more:
> wazero's method, relying on Linux's coherence when a user page first becomes executable; (b) as (a), plus the architecture's
> maintenance (`dc cvau`, `dsb ish`, `ic ivau`, `dsb ish`, `isb` over the code's lines) run once by a small routine at the region's
> start before the first call; (c) a region kept writable and executable (W^X broken; refused by hardened kernels).
> **Recommendation: (a)**, with (b) added the day a region is written twice (a redefinition at the REPL, a code cache), where
> the kernel's first-exec coherence no longer covers it. **Carried: (a).**

> **CR12-P2. The calling convention.** (a) a restricted leaf called through a Go function value (§4): no assembly, Go's
> ABIInternal on arm64 as the pinned toolchain documents it, one argument and one result in R0; checked at load by a self-test
> (a two-instruction function that returns its argument plus one); (b) a wazero-style trampoline in a `.s` file, which Arbace's
> Go forms cannot carry (§3): it would live in `tools/flatrun` beside `main.go`, outside the printed packages; (c) extend
> Arbace's Go forms to carry assembly (`go/package :s-files`, printed by repr/go, refused by goi as now), then (b) inside the
> forms. **Recommendation: (a) for the pilot and while the code is a leaf**; (c) when the back end needs its own stack frames
> (native calls between native functions, register arguments), since the ABIInternal dependency then grows beyond R0.
> **Carried: (a).**

> **CR12-P3. Where the templates come from.** (a) a third reading of CR3's resolved bodies (§6): Go's operators and named
> helpers translated to arm64, a head it does not know refused by name; (b) a third column of `defnode`'s table, written by
> hand per kind in arm64 forms; (c) the bodies rewritten in the kernel's own forms (FL1 (c)), all three readings generated from
> them. **Recommendation: (a)** (one definition, F7's lesson; the reading is ~30 Go heads, not 60 kinds), (c) as the horizon
> named by FL1 and FL7. **Carried: (a).**

> **CR12-P4. The encoder.** (a) the asm crop's (`arbace.repr.asm.arm64.enc`), on the tools' host, ahead of time: the emitter
> writes a native image (words and their forms) that the loader maps; each word checked at load by a64i's decoder against the
> form's own lowering; (b) a new encoder in Go inside the loader (wazero's way: a JIT at load time, no tools' host needed);
> (c) the crop's encoder ported to Go forms. **Recommendation: (a)** (the encoder judged by llvm-mc's records, the decoder by its
> own, no third copy of A64's encodings); (b) or (c) when emission must happen at the REPL without the tools' host.
> **Carried: (a).**

> **CR12-P5. Traps.** (a) no hardware trap: explicit tests and an exit to the evaluator's step of the same operation, which
> raises the evaluator's error (§5); (b) let the hardware fault (a load from an unmapped host address) and turn the signal into
> the evaluator's error in a handler: Go's handler throws on a fault at a PC outside Go's code, so it needs `signal.Notify`
> tricks or cgo, and a guest address is not a host address here anyway. **Recommendation: (a).** **Carried: (a).**

> **CR12-P6. Per-unit fallback, or per operation.** (a) a unit is native whole or evaluated whole (the task's); (b) every
> operation outside the subset an exit to its evaluator step, so every unit runs natively with holes; (c) (a) now, (b) once the
> exits are counted per test and their cost known. **Recommendation: (c)**: the exit to an evaluator step is already the
> pilot's mechanism for calls and traps, so (b) is a small change; counted first. **Carried: (a).**

> **CR12-P7. Values: slots or registers.** (a) every value in its frame slot (CR3's register), loaded and stored around each
> operation: an exit needs nothing saved; (b) values in machine registers within an operation's tree (the single-use values of
> §10.3, as flatc rebuilds trees), spilled to their slots only before an exit. **Recommendation: (a) for the pilot**, (b) as
> the first speed step after it. **Carried: (a).**

> **CR12-P8. Where the pilot lives.** (a) the emitter `arbace.kernel.native` (Clojure, the tools' host), the loader and runner
> in `go/arbace/coreflat` (its `native` files, linux/arm64 only, a stub elsewhere), `tools/flatrun --native IMAGE`, the verbs
> `bin/core-kernel native-sample` and `native`; (b) a package of its own (`go/arbace/corenative`) beside coreflat. **Recommendation:
> (a)** (the native body is a coreflat body: it reuses the evaluator's steps and frame), (b) once it has a second ISA.
> **Carried: (a).**

## 9. As built

The pilot is commit dbe2ca87a's (on cr12-pilot-682-1217); its parts:

- **The emitter**, `arbace/kernel/native.ae` (`arbace.kernel.native`, the tools' host). For each `core.code` command of a unit it
  reads CR3's resolved bodies (`flat/expand`, `flat/resolve-statics`: the third reading of CR12-P3) and compiles them as typed
  expression trees into A64 forms. The forms are encoded by the asm crop's `arbace.repr.asm.arm64.enc/encode` ahead of time
  (CR12-P4). The image is text: a header `arbace-native 1 arm64` (3 since queue 819, §20.1), then a function's `fn FID nI
  NWORDS BODYOFF NEXITS NAME`, its words `w HEX FORM` and its exits `x CODE KIND OPIDX RESUME OPNAME`. A refused unit is
  written `refused FID NAME WHY`.
  `IMAGE.tsv` holds a row a unit: native, or refused with its operation and reason. Verbs: `emit UNIT IMAGE [--without
  KIND,...]`, `emit-list DIR LIST`, and `mutate word|semantic IMAGE OUT` (the controls).
- **The loader and runner**, `go/arbace/coreflat/native.ae` (platform-neutral) with `native_linux_arm64.ae` (mmap, mprotect and
  the func value) and `native_other.ae` (stubs: everything is refused, so the evaluator runs it). `coreflat/load.ae` records
  each op's step while it builds a unit that has native code, then wraps that unit's body in `nativeBody`. The words are
  checked by a64i's decoder when the function is first entered: `Decode(word, pc)` must equal `FromForm(form, pc)` by `Key()`.
  This departs from CR12-P4's "at load": a program's library units (musl's, about 140 a program) are never entered, so
  checking them at load would cost time for nothing. A function that fails the check runs on the evaluator, and the report
  says why.
- **The call.** `Prepare` maps every function's words in one region (rounded up to 64 KiB, written RW, then mprotect RX; no
  icache flush, as wazero, CR12-P1). Before any function is called, a self-test `add x0, x0, #1; ret` must return 42 for 41.
  A function is entered through `func(uintptr) uint64` over a funcval whose pc is the code's address (CR12-P2): no cgo and no
  assembly. The argument (x0) is the context, 16 words on the Go stack: frame slots, frame Base, statics, the four memory
  windows (stack, data, heap: read and write; read-only data: loads only), and word 15, the resume offset. The result (x0) is
  the exit code: 0 is the evaluator's CNext, 1 is CReturn, N ≥ 2 is exit N-2. The prologue loads the context into
  registers: x19 to x25 and x5 to x7, x12 to x14. x16 and x17 are scratch, and the temporaries come from x1 to x4, x8 to x11
  and x15. In native-sample's image the registers are x0, x5 to x14, x16, x17 and x19 to x25 and nothing else. The code never
  touches x18, x26 to x30 or sp, and every register it does touch is scratch under ABIInternal (abi-internal.md, arm64), so
  nothing needs saving and the function returns by `ret` through the caller's x30.
- **Exits.** An exit is an op whose step the evaluator runs: a call, a trap test that failed, or an access outside a window.
  The runner calls the step's `E` (or, for a return of class i, its `S`), then re-enters at the exit's resume offset. Because
  every value lives in its frame slot (CR12-P7 (a)), nothing needs saving. After a call, the windows are set again (the heap
  may have moved).
- **flatrun.** `--native IMAGE [--native-report FILE]`. The report has a row a function: native, refused, or refused-load,
  with its words, exits, entries, and exit counts by op.
- **bin/core-kernel.** `native-sample` (the samples and the controls, §11) and `native [--only LIST] [--corpus C,...]` (C's run
  corpora, built and raised by `arbace.kernel.flat units`, emitted, each program run on the evaluator and natively under four
  times its budget). The second writes `native.tsv` and `refused.tsv` (refused units by operation and reason). Two threads by
  default.
- `bin/lib/core/flat-build` adds a64i to flatrun's packages.

**What it accepts.** Class i values only (int64 slots; sub-word types by canonical conversions). Kinds: `i il is fp g fa labaddr
ld st adds pdiff cv bin neg bnot cmp lnot nop`. That covers constants, locals' and globals' addresses, loads and stores of 1, 2,
4 and 8 bytes through the windows, pointer arithmetic, conversions, `+ - * & | ^ << >>` signed and unsigned, division and
remainder (a zero divisor, or MIN / -1 for signed, exits to the evaluator's step, which raises the trap), comparisons and
logical not. Control: `scf.scope if and or elvis seq stmt-expr loop switch`, `cf.label`, `cf.br` (jump codes 0 to 3 and labels),
`core.return` (of class i or void), and `core.call` / `core.call-indirect` as exits.

**What it refuses, by name.** Operations outside the template set (`flat.zero`, `flat.copy`, `flat.load-bits`, `flat.store-bits`,
`flat.vla-mark`, `core.va-start`, `core.va-arg`, ...). Values of class f or w (floats, long doubles, wide). `cf.indirect-br`,
`dc.capture`, `dc.prompt`, TLS statics, aggregate returns, and control inside a value region. A refused unit runs on CR3's
evaluator (CR12-P6 (a)).

## 10. Results

Every native run is judged against CR3's evaluator on the same unit: status, the sha256 of stdout, its length, and the fault
line must all be equal.

- **The samples** (`bin/core-kernel native-sample`, 13:41:01 UTC): 15 judged, 0 failed.
  - c-sample: 1 of 4 units native (`twice`); `main`, `make` and `sum` refused (flat.vla-mark, flat.zero, core.va-start); status
    18, as the evaluator's.
  - native-sample: 13 of 13 units native (3991 words), with status 72 and no argument. Each trap argument matches the
    evaluator's fault line: d, division by zero, 136; o, INT_MIN / -1, 136; s, a store through null, 139; l, a load from
    0x7f00000000, 139. The benchmarks match too: k, 39; b, 12. In each trap run, `trap` was entered natively and its trap was
    the evaluator's step (num.int, num.int, flat.store, flat.load).
- **CR2's eight programs** (§10.5's: benchmarksgame/binary-trees.c, ci-run/atomic-gcc.c, compcert/fft.c,
  gcc-bitint-run/gcc.dg/bitint-122.c, gcc-c23-run/gcc.dg/c23-float-7a.c, mir/lacc/long-double-load.c,
  tcc-tests2/85_asm-outside-function.c, torture-execute/20000112-1.c), 13:29:51 to 13:31:02 UTC: 8 of 8 as the evaluator.
  binary-trees exits 139, as on the evaluator; the others exit 0. 1597 units native, 1152 refused. In fft, musl's `memset` ran
  natively 1028 times and `memcpy`, `__fwritex` and `out` 8 times each.
- **torture-execute, a sample** (every 25th of ref-gcc15.edn's, 62 programs), 13:34:16 to 13:38:43 UTC: 62 of 62 as the
  evaluator. 8490 units native, 207 refused. 894 units were entered natively, 148,811 entries and 223,253 exits in all; none
  was refused at load.
- **CR4a's programs** (after the review, `bin/core-kernel native --cstruct --corpus ci-run`, 13:47:05 to 13:51:33 UTC, two
  threads). These are SPEC.md §11.8's: `test/c/run`'s 23 programs.
  - Each is judged by cstruct's judge, linked with musl. Its lowered node program is raised by CR2 (`arbace.kernel.cstruct
    lowered`, added for this), so the flat unit run is the one CR4a's lowering gives, not the one ci's builder gives (the
    two are equal only after the static names are normalized).
  - 23 of 23 pass the judge, and all 23 run natively with the evaluator's status, output and fault line: 20 exit 0;
    ptr-sub-unsigned.c 3, signal-sync.c 136, thread-abort.c 134, as the evaluator.
  - 4909 units native, 3512 refused: place.get of class f 2298, flat.load of class w 913, flat.zero 180, core.va-arg 44,
    core.va-start 30, flat.vla-mark 27, core.const of class f 8, core.const of class w 2, flat.load of class f 2, num.conv of
    class w 2, core.call of class f 1, core.va-pack-len 1. musl's units are counted once a program.
  - 684 units entered natively: 53,506 entries and 56,844 exits. None was refused at load.
  - CR4a's sample, c-sample.c, is in `native-sample` above. cstruct-sample proves its lowering gives the committed
    `c-sample.core` byte for byte.
  - CR4a's regression cases, `cstruct-cases.c`, have no `main` (a library unit judged by its fragment), so there is nothing of
    theirs to run.
- **Units refused, by operation.** The eight programs: place.get of class f 753, flat.load of class w 295, flat.zero 56,
  flat.load-bits 11, core.va-arg 10, core.va-start 5, flat.vla-mark 5, core.const of class f 4, num.conv of class w 4,
  flat.load of class f 2, flat.store-bits 2, num.conv of class f 2, scf.if of class f 2, scf.seq of class f 1. The refusals of
  musl's float helpers (`__DOUBLE_BITS`, `__isless`, ...) are counted once a program. torture-execute's 62: flat.zero 132,
  place.get of class f 40, flat.load of class w 12, flat.load-bits 7, core.const of class f 4, flat.store-bits 3,
  core.va-arg 2, core.va-start 2, cf.indirect-br 1, core.call of class f 1, core.return of an aggregate 1, flat.copy 1.
  `flat.zero` (a local aggregate's zeroing) is the first template to add; floats are the second.

## 11. Controls

All three are in `bin/core-kernel native-sample`.

- **An unsupported op.** `emit --without bin` removes num.int from the template set. 12 of the 13 units are refused, each by
  `num.int (bin)` and by nothing else; the run is the evaluator's (status 72).
- **A wrong encoding.** `mutate word` flips bit 0 of the first function's second word (the prologue's `ldr x20, [x19]` becomes
  `ldr x21, [x19]`) and keeps the form. The decoder refuses it: `classify refused-load decode: word 1 f9400275 is not its form
  (ldr (reg x20) (mem (reg x19) (imm 0)))`, with both Keys. classify runs on the evaluator, the rest natively, and the status
  is the evaluator's.
- **A wrong but well-formed encoding.** `mutate semantic` makes the first `mul` an `add`, both its word and its form, so the
  decoder takes it. The judge must reject the run: status 108 against the evaluator's 72. This shows that the decoder
  catches only a word that does not match its form; meaning is the judge's.
- **A trap is the evaluator's error.** The four trap runs of §10 have the evaluator's fault lines, and the report shows each
  trap went through the native function's exit.

## 12. Speed

native-sample's two benchmarks: `k`, `kernel(4000)` (sieve and hash loops, no call), and `b`, `bench(2000)` (the same loops with a
`mix` call in the innermost and `fib(12)` every round). Each was run 7 times by `.tmp/n682/bench.sh` in four ways: ci's
interpreter over the nodes, CR3's evaluator over the unit, the evaluator with `--native`, and flatc's compiled Go
(`arbace.kernel.flatc compile`, built with the pinned go1.27.1, CGO_ENABLED=0). Wall seconds, 2026-12-17 13:39:52 to 13:40:40
UTC, on 8 cores with load 11.85 to 7.99 (other agents' work):

| benchmark | ci | the evaluator | native | compiled Go |
|---|---|---|---|---|
| k: median (min to max) | 1.39 (1.31 to 1.78) | 2.31 (1.84 to 2.73) | **0.20** (0.19 to 0.20) | 0.06 (0.06 to 0.07) |
| b: median (min to max) | 0.77 (0.74 to 1.16) | 1.34 (1.31 to 1.36) | **0.52** (0.51 to 0.53) | 0.07 (0.07 to 0.07) |

An earlier set (13:31:18 to 13:32:04 UTC, load 5.17 to 4.28) agrees: k 1.88 / 0.22 / 0.08, b 1.57 / 0.56 / 0.07 (the
evaluator, native and Go). Each figure includes the start: about 0.02 s to load the unit, and 0.04 s with the image.

- Without calls (k), native code is about 10 times the evaluator's speed and about 3 times slower than compiled Go. The gap to
  Go is CR12-P7 (a): every value goes through its slot.
- With a call in the innermost loop (b), it is only 2.6 times the evaluator's speed. Each call is an exit: about 2 million
  `mix` calls, each a return to Go, the evaluator's call step, a frame, and a native re-entry. Native calls within the unit
  (a frame of the pilot's own) are the step that closes this gap.

## 13. What I recommend keeping

- Keep the convention (CR12-P2 (a)): a leaf through a Go func value, the context in x0, the exit code in x0, and every
  irregular case exiting to the evaluator's own step. It needs no cgo and no assembly, and it made every trap the evaluator's
  error without a signal handler. The garbage collector is safe with it: the context is on the goroutine's stack and holds
  only addresses of memory the Go side keeps alive. But **native code cannot be preempted**: a loop with no exit holds up
  every stop-the-world, and so the whole program, until it ends (§14, CR12-P9). P9 (a), ruled and built (§14.1), adds a
  poll on every back edge: native code yields to Go every 16384 back edges, and a GC beside it waits as it would beside Go
  code. This sentence corrects the first version of
  §13, which said the convention "survives Go's GC" and stopped there.
- Keep the encoder ahead of time with the decoder's check at first entry (CR12-P4, amended in §9). The mutation controls show
  what it catches and what it cannot.
- Keep the third reading of CR3's bodies (CR12-P3). The templates come from the same table as the evaluator and flatc; the
  pilot added no op's semantics of its own.
- Next, in this order: `flat.zero` and `flat.copy` as templates; native calls within the unit; values in registers within a
  tree (CR12-P7 (b)); floats (class f). Per-operation fallback (CR12-P6 (b)) once refusals by operation are this table's size.
- Do not vendor wazero: its method is what was used, but none of its code is needed.

## 14. After the review: preemption (CR12-P9)

The review's point (the coordinator, 2026-12-17) holds. I read the runtime at the pin, TamaGo's go1.27.1
(`/root/tamago-go`, pinned by `seed/goroot.sha256`):

- `runtime/preempt.go`, `isAsyncSafePoint`: `f := findfunc(pc); if !f.valid() { // Not Go code. return false, 0 }`. Code
  the program mapped itself has no entry in the module's function table, so no PC inside it is a safe point.
- `runtime/signal_unix.go`, `doSigPreempt`: injects `asyncPreempt` only when `isAsyncSafePoint` says so. Otherwise it only
  acknowledges the signal (`preemptGen`, `signalPending`), and the goroutine runs on.
- `runtime/proc.go`, `stopTheWorldWithSema`: waits for every P to stop, `notetsleep` of 100 µs then `preemptall()` again,
  with no bound. A P running native code never stops, so the GC's stop-the-world, and with it every other goroutine, waits
  until the native code returns to Go. The pilot's code returns to Go only at an exit (a call, a trap, a window miss, the
  return), so a native loop with none of them inside runs to its end unpreemptible.

**The probe**, `tools/nativeprobe/main.go` (stdlib only, CGO_ENABLED=0, built with the pinned go). One goroutine runs a
countdown of 8×10⁹ iterations (`subs x0, x0, #1; b.ne; ret`), mapped as the pilot maps its code and called through a func
value. The main goroutine allocates 1 MiB and calls `runtime.GC()` every 20 ms, timing each call. A third goroutine ticks every
millisecond and records its longest gap. The control runs the same countdown as a Go loop. Three runs of each, 2026-12-17
13:48:09 to 13:48:24 UTC, 8 cores, load 3.91 to 4.32:

| mode | the loop | GCs during it | the longest GC | the ticker's longest gap |
|---|---|---|---|---|
| native | 2.555, 2.549, 2.554 s | 1, 1, 1 | 2.535, 2.529, 2.533 s | 2.534, 2.530, 2.533 s |
| go (control) | 2.542, 2.615, 2.558 s | 115, 114, 115 | 0.011, 0.021, 0.018 s | 0.005, 0.010, 0.006 s |

With native code running, the one `runtime.GC()` begun during the loop lasts as long as the loop, and the ticker stands still
for the same time: the whole program stops. The Go loop is preempted by signal and nothing waits more than about 20 ms.

Today no unit is at risk inside flatrun: it is a process of its own, run under the judge's budget (`timeout`), and a hung
run is a timeout like the evaluator's. In-process use by anything else (a REPL, a server, the tools' host) is a different
case.

> **CR12-P9. Preemption of native code.** (a) **A back-edge poll**: a countdown in a register (or a context word), decremented
> on each loop's back edge. At zero it exits to Go with a yield code; the runner calls `runtime.Gosched()` (a safe point) and
> resumes at the back edge. This is Go's own behaviour before 1.14. wazero does the same when asked: with
> `WithCloseOnContextDone` (`ensureTermination`), `internal/engine/wazevo/frontend/lower.go` (at 403749ff39e0, the `loop`
> opcode) inserts at each loop header a call that exits to Go with `ExitCodeCheckModuleExitCode`. `call_engine.go` handles that
> code in Go, "not native code ... because native code cannot be preempted". RATIONALE.md, "Why it's safe to execute
> runtime-generated machine codes against async Goroutine preemption", states the same unpreemptibility. wazero exits at every
> iteration; a countdown exits every N-th. Cost: a `subs` and a `b.eq` a back edge, plus one exit code. (b) **As first built**: native code only in processes of
> its own (flatrun), under an outside deadline, with the stall accepted there. **Recommendation: (a)**, before native code runs
> anywhere but a process of its own. **Ruled (the user, 2026-12-17): (a), required before native code runs outside a process
> of its own; built (§14.1).**

### 14.1 P9 (a) as built

The user ruled CR12-P1 to P8 as carried, with P6 (b) and P7 (b) as the next steps and wazero not vendored, and CR12-P9 (a). It
is built in five commits after 35ad4551f: 720646e8b (the templates), 7dafbd825 (the Go side), a199ef283 (native-sample's rows),
79562e036 (the budget), and this record.

- **The templates** (`arbace.kernel.native`). A branch to a label already laid out is a back edge. This covers scf.loop's
  `b top` and its `cbnz r, top`, and a `cf.br` (a goto) or a switch's case jumping backwards. Every back edge goes through
  `back-edge!`:

  ```
  subs x26, x26, #1
  b.ne TARGET            ; the back edge, taken while the countdown is not zero
  movz x0, #YIELD        ; zero: a yield exit, its table entry `x YIELD yield -1 TARGET yield`
  ret
  ```

  A conditional back edge becomes its inverse condition branching over that sequence. So every backward branch of a function
  is a poll's `b.ne`. The prologue loads x26 from the context's new word 16. x26 is scratch under ABIInternal (the closure
  context on a call, scratch in a body). native-sample's image grew from 4119 to 4223 words (2.5 %).
- **The Go side** (`go/arbace/coreflat/native.ae`). `pollBudget` is a constant in one place (16384, below), and
  `PollBudget` is the variable each entry sets the context's word 16 from. A yield exit runs no step: Go counts it, calls
  `runtime.Gosched()`, and re-enters at the exit's resume offset (the back edge's target). Values live in their slots
  (P7 (a)), so the prologue's reload is all a resume needs. A call's exit resets the countdown: a loop with a call in it
  returns to Go every iteration anyway.
- **runtime.Gosched is needed.** Returning to Go alone is not enough. Between the yield and the re-entry, Go runs a few
  instructions and calls no function with a stack check, so neither the synchronous check (`stackguard0`) nor a preemption
  signal finds the goroutine there: the signal lands in the native code almost every time. `--native-yield return`
  (Gosched left out) stalls like the code without the poll (below).
- **The loader's check** (`checkPolls`, after the decoder's `checkWords`, at a function's first entry). Every direct branch
  with an offset ≤ 0 must be a `b.ne`: preceded by `subs x26, x26, #1`, followed by `movz x0, #CODE` and `ret`, CODE a yield
  exit resuming at the branch's target. The decoder alone cannot catch a missing poll, because a bare backward branch is a
  well-formed word that matches its form. But the forms are the words (checkWords ran first), so a check over the forms is a
  check over the words. A function that fails the check is refused at load and runs on the evaluator.
- **flatrun:**
  - `--gc-probe` runs, beside the program, a goroutine allocating 1 MiB and calling `runtime.GC()` every 20 ms (timing
    each), and a 1 ms ticker (keeping its longest gap); it writes them on the standard error.
  - `--native-poll-budget N` sets `PollBudget`. 2^64-1 never reaches zero: the same code with no yield, the control.
  - `--native-yield return|gosched` selects how a yield returns (the comparison above).
- **native-sample.c's `p`.** `kernel(300000)` (first 50000): the sieve and hash loops, no call, about 3 s natively under `--regs loop`, 7 s under `off`. It is run natively
  only (the evaluator took about 25 s for the 50000).

**The budget, by measurement** (`.tmp/n682/budget.txt`, `budget-p.txt`; 2026-12-17 14:07:34 to 14:09:50 UTC, load 2.86 to
4.41). The kernel's loop runs about 9 ns per back edge natively (k: 1209 yields in about 0.17 s at 16384).

| budget | a yield every | k (ms, median of 9) | p beside GC: mean GC (3 runs) | the longest GC |
|---|---|---|---|---|
| 4096 | 35 µs | 240 (10 ms resolution, 9 runs) | 1.0 ms | 0.002 s |
| 16384 | 140 µs | 219 | 1.7 ms | 0.008 s |
| 65536 | 560 µs | 217 | 4.4 ms | 0.009 s |
| 262144 | 2.3 ms | 210 (10 ms resolution, 5 runs) | 14 ms | 0.022 s |
| no yield (2^64-1) | never | 215 | (stall) | 2.4 s |
| before the poll (35ad4551f) | | 210 | (stall) | |

The mean GC beside the loop is about 8 intervals, since `runtime.GC()` meets the goroutine several times (its stop-the-worlds
and the stack scan, which suspends the goroutine). **16384** gives a yield every 140 µs at this loop (about 35 µs at a 2 ns
back edge), inside the 10 µs to 1 ms aimed at. Its mean GC (1.7 ms) is at the Go control's (ci, the same `p` interpreted:
1.0 to 1.5 ms). Its cost is within 2 % of 65536's.

**The probe with the poll** (`.tmp/n682/probe-p9.txt`, 14:10:07 to 14:10:38 UTC, load 2.94 to 3.03; three runs each):

| mode | GCs during the run | the longest GC | the ticker's longest gap |
|---|---|---|---|
| native, poll at 16384 | 115, 117, 118 | 0.009, 0.013, 0.012 s | 0.006, 0.004, 0.005 s |
| native, yield without Gosched | 2, 2, 2 | 2.403, 2.287, 2.480 s | 2.403, 1.343, 2.220 s |
| native, the countdown never at zero (the control) | 2, 2, 2 | 2.415, 2.424, 2.401 s | 2.413, 2.424, 2.400 s |
| Go loop (nativeprobe go) | 122, 121, 119 | 0.018, 0.015, 0.016 s | 0.008, 0.006, 0.007 s |

With the poll, the longest GC and the ticker's gap are those of the Go control. Without it, the stall is the loop's length.
native-sample runs the first and the third as its `probe poll` row (with the poll the longest GC under 0.25 s, without it
over 1 s).

**The cost** (native-sample's benchmarks, before = 35ad4551f's emitter and loader, after = HEAD's, 9 runs each interleaved,
milliseconds by `date +%s%N`, 14:10:56 to 14:11:12 UTC, load 3.21 to 3.57):

| benchmark | before: median (min to max) | after: median (min to max) |
|---|---|---|
| k (loops, no call) | 208 (202 to 211) | 219 (216 to 223), +5 % |
| b (a call in the innermost loop) | 666 (638 to 705) | 666 (614 to 710), 0 % |

`/usr/bin/time`'s 7 runs (14:10:38 to 14:10:50 UTC, load 2.87 to 2.95) agree: k 0.20 against 0.22 s, b 0.61 against
0.65 s, within its spread.

**The proof:**
- **native-sample** (14:11:18 UTC): 17 judged, 0 failed. The 15 rows of §10 and §11, plus two:
  - `control no-poll`: `emit --no-poll` writes the back edges bare. The loader refuses the 6 functions with loops (main,
    loops, gotos, arrays, bench, kernel: `poll: word 612 (b (imm -224)), a back edge to 2224, without its poll`), and the run
    is the evaluator's.
  - `probe poll`: with the poll, 118 GCs, the longest 0.003 s; without, 2 GCs, the longest 2.512 s.
- **The torture slice** (the 62, every 25th) and **CR4a's 23** were rerun with the poll at 65536 (13:58:34 to 14:07:00
  UTC): 62 of 62 and 23 of 23 as the evaluator, the rows of §10 unchanged, none refused at load, no yield (no loop there
  reaches 65536 back edges in one entry). Both were rerun at 16384 (14:11:44 to 14:19:37 UTC): 62 of 62 and 23 of 23 again,
the rows (status, native and refused units) identical to §10's, none refused at load, no yield.
- **check** (8 samples, 46 controls), **enc** (60 checks) and **flat-sample** (5 judged): 0 failed (14:11:15 to 14:11:35
  UTC).

> **CR12-P10. The countdown across exits.** (a) Each entry sets the countdown again (as built). A loop with a call or another
> exit in each iteration returns to Go every iteration, so it needs no yield, and the counter is reset by each exit. (b) The
> countdown carried in the context across exits, so yields count back edges per stint in Go. **Recommendation: (a)**: every
> exit is already a return to Go, and a call's step runs Go code with stack checks, so it is a safe point of its own.
> **Carried: (a).**

## 15. Phase 2 (queue 686): templates, native calls, per-operation fallback, registers, floats

Queue 686 took the pilot on in four steps, each committed and proved before the next, on cr12-p2-686-1217 from 4b81bd312:
a34ca6f5c (step 1a), 46ff763ff (step 1b), d9ef1d681 (step 2), 1835a010c (step 3), b4f63a7f7 and c0333feaf (step 4). The
proof of each is the same as §10's and §14.1's: every native run equal to CR3's evaluator (status, the sha256 of stdout,
its length, the fault line) on native-sample, CR2's eight programs, the torture slice (every 25th, 62 programs) and CR4a's
23 (`native --cstruct --corpus ci-run`), two threads. The corpus runs ran from a snapshot of each commit (`git archive`),
so the worktree could change meanwhile.

### 15.1 Step 1a: flat.copy and flat.zero

- **Templates.** A copy or a zeroing of a constant size up to `max-inline` (256 bytes) is emitted inline, unrolled, in pieces
  of 16 (ldp and stp), 8, 4, 2 and 1 bytes. There is no loop, so there is nothing to poll.
- **The address checks.** Each range is checked whole against one window (`host-range!`: the window that holds its first
  byte must hold its last). A copy's source may also be in the read-only window.
- **The slow path.** A larger size, a range that crosses windows, or a copy whose destination overlaps its source forward
  (`d - s - 1 < n - 1`, unsigned) exits to the operation's evaluator step.
- **native-sample.c's `aggs`** zeroes 16, 40, 320 and 21 bytes and copies 16 and 40 bytes (one from read-only data), 21 bytes
  to a global, and 320 bytes. It also copies with overlap both ways: `buf+5 ← buf` is the step, `buf+30 ← buf+39` is inline.
- **Controls.** A wrong `stp` and a wrong `ldp` (the word changed, its form kept) are each refused by the decoder.
- **The proof** (15:20 to 15:34 UTC):

  | run | as the evaluator | units native | refused (§10 before) |
  |---|---|---|---|
  | native-sample | 20 judged, 0 failed | | |
  | the eight | 8 of 8 | 1621 | 1128 (1152) |
  | torture's 62 | 62 of 62 | 8618 | 79 (207) |
  | CR4a's 23 | 23 of 23 | 4989 | 3432 (3512) |

### 15.2 Step 1b: native calls within a unit

A `core.call` to a function of the same unit can branch to that function's native entry instead of exiting to Go for the
evaluator's call step.

- **The arena.** Native frames live in an arena of 1<<20 words (8 MiB) that Go allocates once (`arenaTop`, global). Each
  frame is a record of 6 words followed by the callee's integer slots. The record holds the return address, the caller's x20
  (slots) and x21 (base), the caller's fid, the caller's C stack pointer, and a spare word.
- **x27 is the arena's top.** x27 is scratch under ABIInternal (the assembler's temporary). The context grows to 26 words:
  - 17 to 19: the current frame's slots, base and fid;
  - 20 and 21: the arena's top and limit;
  - 22 and 23: the C stack's pointer and its lowest address;
  - 24: the address of `fntab`, the native entries by function;
  - 25: the float slots, added by step 4.
- **The call.** The caller checks three things and takes the slow path (the evaluator's call step, nothing changed) if any
  fails:
  - the arena has room for the callee (limit 0, or no room);
  - the C stack has room for the callee's frame;
  - the callee's entry in `fntab` is not 0.

  Then it writes the arguments and the record above the top, sets the context's words 17 to 22 to the callee's, and branches
  (`br x16`).
- **When fntab gets an entry.** Go fills a function's entry only after its first entry from Go has passed `checkWords` (the
  decoder) and `checkPolls`. So no word runs unchecked: a function is always entered from Go first.
- **The native entry** begins with a poll (below). It then zeroes the locals that are not parameters and falls into the body.
- **Returns.** `return!` compares x20 with the context's word 0, the slots of the frame Go entered. Equal means a return to
  Go, as before. Otherwise it is a native return: the result in x0, the caller's registers restored from the record, and a
  branch to the return address.
- **Which functions are callable natively.** A function with a value of class f or w, float slots or an aggregate return gets
  no native entry: a natively called frame has integer slots only. A call to such a function is the evaluator's call step.
- **Exits from a nested frame** (a trap, a step, a yield). The Go side builds the nested ci.Frames over the arena
  (`nativeFrames`: I over the arena's words, Base, VA, and the caller chain up to the frame Go entered). Then the step's
  fault trace and its effects are the evaluator's: `trap < main` in the trap rows. Before a step, t.Top and t.SP are the
  nested frame's; after it, the context's SP is t's.
- **Threads.** Native calls are off once the program starts a thread (`Sched != nil`: the arena is global). A call exit
  then sets the context's word 21 to 0, and every later call takes the slow path.
- **Recursion depth.** A natively called frame counts against ci's MaxDepth, as the evaluator's frame does (cr12-depth-1222, §33:
  the context's depth budget, word 35, which each native call tests and counts down and each native return counts up; a step
  in a natively called frame has the native frames above Go's in `t.Depth`). Past it, the evaluator's fault, "stack overflow"
  (139), at the same depth (Go's stack limit raised to its ceiling; §33 names the shape that still meets Go's first). *Before §33 this line read: a natively called frame does not count in `t.Depth`, and deep recursion
  runs out of the arena or of the C stack first. It did not: past about 296,000 frames Go's stack of a gigabyte ran out first.*
- **Flags.** `flatrun --native-calls off` turns native calls off (the calls-off rows). `emit --no-ncall` emits the calls as
  before. `emit --no-entry-poll` leaves out the entry's poll, a control.
- **native-sample.** `trap` is called twice in each trap run: the first call is Go's (it checks the function), so the trap is
  met in a natively called frame (`1 nested`, the fault line the evaluator's). In `b`, `mix` and `fib` are entered from Go
  once each and called natively from then on.
- **Controls:**
  - `sub (reg x27) (reg x20)` (the native return's arena pop) and `str (reg x27) (mem (reg x19) (imm 160))` (the context's
    store) wrong: each refused by the decoder;
  - `emit --no-entry-poll`: 12 functions refused by `checkPolls` (the native entry without its poll);
  - calls-off: `-` and `b` with every call the evaluator's step, as the evaluator.
- **The proof** (15:30 to 15:47 UTC): native-sample 26 judged, 0 failed. The eight, 8 of 8 (1621 native, 1128 refused);
  torture's 62, 62 of 62 (8618, 79); CR4a's 23, 23 of 23 (4989, 3432). The units are step 1a's, since a native call changes
  how a unit runs, not whether it is native.

> **CR12-P11. The poll's guarantee across a native call.** A loop that calls a function natively makes no exit, so P10 (a)'s
> reset at each exit no longer covers it, and a recursion with no loop has no back edge at all. (a) Each native entry begins
> with a poll (`subs x26; b.ne; movz x0, #YIELD; ret`, the yield resuming just after it), checked by `checkPolls` like a back
> edge: recursion and call-heavy loops yield. (b) The countdown carried in x26 into the callee and back, never reset by a
> native call: a loop with a call in it counts its back edges and its callees' together. (c) Both. **Recommendation: (c)**: (a)
> alone would reset nothing and (b) alone leaves recursion without a poll, and each costs one `subs` and one `b.ne` per call.
> The guarantee is then the same as P9 (a)'s: at most `PollBudget` back edges or native entries between two polls that reach
> Go. **Carried: (c).**

> **CR12-P12. The arena and threads.** (a) One arena for the process, native calls off once a thread starts (as built). (b) An
> arena per thread (ci's T), carried in the context, so threaded programs call natively too. (c) Native frames on the C stack
> (ci's, the guest's), with no arena. **Recommendation: (a)** while no threaded program in the corpora needs the speed; (b) is
> small once the threads' corpora are measured. (c) would mix host words into the guest's memory, which the windows' checks
> keep apart. **Carried: (a).**

**Speed** (native-sample's k and b, `.tmp/p2/bench/step1.txt`, 9 runs each interleaved, medians in ms, 15:32 UTC, load 4.6
to 5.2):

| benchmark | the evaluator | native, calls as steps (`--no-ncall`) | native, calls native | flatc's Go |
|---|---|---|---|---|
| k (loops, no call) | 1864 | 220 | 225 | 73 |
| b (a call in the innermost loop) | 1531 | 680 | 133 | 77 |

b's call is now a branch and a record: 5.1 times faster, within 1.7 times of Go.

### 15.3 Step 2: per-operation fallback (CR12-P6 (b))

- **A refused table operation becomes its step.** A table operation the templates refuse (outside the template set, an
  attribute not handled, or a value of class f or w) becomes an exit to its evaluator step. The function stays native. The
  operation's partial code is rolled back first: the items, the exits, the free temporaries and the defined labels are
  restored. A call of class f or w is its call step.
- **A return of class f or w, or of an aggregate,** is the return step. Such functions are never callable natively, so the
  frame is always Go's.
- **What is still refused whole:** control (scf.if, scf.seq or a switch whose value is of class f or w), cf.indirect-br, and
  the ops of §9's special set with a value outside the subset.
- **The loader.** `nF` and `nW` are no longer refused in a frame Go entered (only a function with a native entry must have
  none). The wide registers are held through wbody's enter and leave, as the evaluator holds them.
- **Reports.** `IMAGE.tsv` gets a row `FID NAME step WHY` per operation run as its step. `bin/core-kernel native` writes
  `steps.tsv` and prints the steps by operation.
- **Controls.** `emit --no-fallback` restores P6 (a): the `unsupported` control (`--without bin`) refuses its units whole
  again. The new `fallback` row: the same `--without bin` with the fallback on leaves every unit native, its 193 num.int
  operations their steps, as the evaluator.
- **The refusals shrink:**

  | run | units native | refused, P6 (a) (step 1b) | refused, P6 (b) | steps in native units | still refused, by operation |
  |---|---|---|---|---|---|
  | c-sample | 4 | 3 of 4 | 0 | 25 | |
  | the eight | 2731 | 1128 | 18 | 15472 | scf.seq of class f 7, of class w 6, scf.if of class f 5 |
  | torture's 62 | 8686 | 79 | 11 | 930 | scf.if of class f 8, scf.seq of class f 2, cf.indirect-br 1 |
  | CR4a's 23 | 8366 | 3432 | 55 | 47490 | scf.seq of class w 26, of class f 24, scf.if of class f 2, of class w 2, dc.prompt 1 |

  The steps by operation, the eight's: place.get of class f 4844, core.call of class f 2804, flat.load of class w 2225,
  num.conv of class f 1434, core.call of class w 1400, num.conv of class w 932, num.cmp of class f 485, place.set of class f
  303, num.float 231, num.cmp of class w 230, flat.store of class f 132, flat.load of class f 114. Floats are most of them,
  which is why step 4 comes next.
- **The cost of a step.** The eight ran in 7.1 s natively against the evaluator's 5.3 (step 1b: 5.6 and 5.5), and CR4a's
  23 in 3.6 s against 1.6 (step 1b: 2.8 and 1.6). A unit that
  was evaluated whole is now native with many exits, and an exit costs more than the evaluator's own dispatch of the same
  operation (§15.5's f benchmark: the floats as steps take 490 ms, the evaluator 258). Per-operation fallback is what lets
  every unit enter; the templates are what make it pay.
- **The proof:** native-sample 27 judged, 0 failed (15:38 UTC). The eight, 8 of 8 (15:47 to 15:48 UTC); torture's 62, 62 of
  62 (16:06 to 16:10 UTC); CR4a's 23, 23 of 23 (16:10 to 16:16 UTC).

> **CR12-P13. What a step may stand for.** (a) Any table operation, and a call or a return of any class (as built): every
> unit runs, and the step counts say where the templates should go next. (b) As (a), with a threshold: a function whose
> steps, counted on a first run, exceed some share of its operations is refused whole, so the evaluator runs it without the
> exits' cost. (c) Control of class f or w as steps too (a value region evaluated by Go). **Recommendation: (a)** now, with
> (b) measured once the float and wide templates are in (most steps are theirs). (c) would split a value region between two
> executors and is not worth it while the floats' templates cover them. **Carried: (a).**

### 15.4 Step 3: values in registers within a block (CR12-P7 (b))

- **Which values are held.** A value is held in a register when it is defined by a table operation of class i and used once,
  by a table operation of the same block (`pendable`). Its defining operation leaves it in a register (`*pending*`), or as a
  constant folded into its user's immediate, instead of storing it to its slot. At most 4 registers are held at once (the
  temporaries are 9). An operation with a slow path never holds its own result: its step would write the slot.
- **Spills.** Held values go to their slots:
  - before a table operation whose code has an exit (its slow path, or its step: the step reads its operands' slots, and Go
    keeps no register across an exit); the spill is placed at the start of that operation's code;
  - before control (`spill-all!`), at a label, a call, a return, a block's end and a value region's end.

  So every exit still finds every value in its slot, P7 (a)'s invariant, and the resume needs nothing more than the
  prologue's reload.
- **Flags.** `emit --no-regs` keeps P7 (a). `emit --no-spill` leaves the spills out, a control.
- **Controls.** With `--no-spill`, native-sample's plain run and its `l` are both rejected by the judge. A step reads a stale
  slot, so the spills are load-bearing.
- **Speed** (`.tmp/p2/bench/step3.txt`, 9 runs interleaved, medians in ms, 15:41:35 to 15:42:14 UTC, load 3.2 to 4.5):

  | benchmark | the evaluator | P7 (a) | P7 (b) | flatc's Go |
  |---|---|---|---|---|
  | k | 1874 | 219 | 113 | 70 |
  | b | 1782 | 135 | 89 | 80 |

  native-sample's image shrank from 7632 to 6343 words. k is within 1.6 times of Go, b within 1.1.
- **The proof:** native-sample 28 judged, 0 failed (15:43 UTC). The corpora, 16:16:42 to 16:31:02 UTC: the eight 8 of 8, torture's 62 62 of
  62, CR4a's 23 23 of 23 as the evaluator, the units native and refused step 2's (2731 and 18, 8686 and 11, 8366 and 55).

> **CR12-P14. Values across exits.** (a) Held values spilled before any exit (as built): an exit's cost is unchanged and Go
> needs no map. (b) Values kept in registers across exits, each exit's table entry carrying a map (register → slot) that Go
> applies before the step and reverses after it, as a JIT's deoptimization map. (c) Values across blocks too (a register
> allocator over the function). **Recommendation: (a)**: k and b are already within 1.6 and 1.1 times of Go, and (b) and (c)
> pay off only where exits are rare inside hot blocks, which the templates of step 4 and the wide class decide first.
> **Carried: (a).**

### 15.5 Step 4: floats (class f)

- **Registers.** A float value lives in d16 to d23 (s16 to s23 for a float32 between two roundings). These are scratch under
  ABIInternal (abi-internal.md: F16 to F31). A constant is materialized through x16 and `fmov`.
- **Slots.** The frame's float slots (Go's `fr.F`) are reached through the context's word 25, the address of the frame Go
  entered. Only that frame can have float values (§15.2), so one word is enough.
- **Templates.** These are the resolved bodies of §6, read a third time with the float heads added:
  - kinds `f`, `fl`, `fs`, `fld`, `fst`, `i2f`, `f2i`, `r32`, `fbin`, `fneg`, `fcmp`, `ftest`;
  - instructions `fadd` and the like, `fneg`, `fcmp`, `fcvt` (both ways), `scvtf`, `ucvtf`, `fcvtzs`, `fmov`, and
    `ldr`/`str` of s and d registers through the same windows as the integer accesses.

  A table operation of class f runs its templates with the fallback on or off. Control of class f (scf.if, scf.seq) is
  still refused, and a value of class f is never held in a register across operations (P7 (b) holds class i only).
- **What stays the evaluator's.** Two cases are exits to the operation's step, so the evaluator's semantics are kept exactly:
  - **A NaN result** of an operation that crt looks at (`FAdd`, `FSub`, `FMul` and `FDiv`; `F32ToF64` and `F64ToF32`, which
    keep a signaling NaN signaling). The test is `fcmp d, d` then `b.vs`. The step does the operation again in Go, so
    crt's `FFlags` (FE_INVALID) and the NaN's bits are the evaluator's.
  - **A conversion to an integer out of the range where A64's `fcvtzs` and x86's `cvttsd2si` agree** (ci's F2I follows
    gcc's -O0 x86-64 code, SPEC §13.1). That range is [-2^63, 2^63) for the 64-bit types and u32, and (-2^31-1, 2^31) for
    the narrower ones. A NaN fails both tests (unordered). In range, `fcvtzs` truncates as Go's conversion does, and the
    narrowing is the integer templates' `canon!`. `_Bool` is `fcmp d, #0; cset ne` (a NaN gives 1, as Go's `x != 0`).
- **Comparisons** use the conditions that are false when the comparison is unordered: eq, ne, mi (<), ls (<=), gt, ge. Go's
  float comparisons, and C's, give the same results.
- **native-sample.c.** Two functions are added:
  - `flts(int n)`: double and float arithmetic, conversions both ways (i32, i16, u8, u32, u64, i64, `_Bool` from a
    double; i32 and i64 to float and double), comparisons, float and double arrays, a NaN (`zero / zero`), and conversions
    out of range. The last are reached by the loop's growing values and by `1e30` and `1e19`: 74 steps, all of them
    num.conv, plus the NaN's num.float.
  - `fbench(int n)`, argument `f`: a float loop with no call.

  native-sample's status is 26 with no argument, 40 with `f`.
- **Controls.** A wrong `fmul`, `fcvtzs`, `scvtf` and `fcvt` (each word changed, its form kept): each refused by a64i's
  decoder at its function's first entry, and the run is the evaluator's. `emit --no-poll` now refuses flts and fbench as well
  (9 functions).
- **Speed** (`.tmp/p2/bench/step4.txt`, 9 runs interleaved, medians in ms, 16:11:13 to 16:11:57 UTC, load 3.5 to 4.2). "Floats
  as steps" is the same emitter with the float kinds removed (`emit --without f,fl,fs,fld,fst,i2f,f2i,r32,fbin,fneg,fcmp,ftest`),
  that is step 3:

  | benchmark | the evaluator | floats as steps | float templates | flatc's Go |
  |---|---|---|---|---|
  | f (fbench(2000)) | 258 | 490 | 84 | 31 |
  | k | 1925 | 114 | 114 | 70 |
  | b | 1484 | 88 | 90 | 77 |

  f is 3.1 times faster than the evaluator and 2.7 times slower than Go. With no register held across float operations,
  each value goes through its slot. P7 (b) for class f is the next gain there.
- **The proof:** native-sample 34 judged, 0 failed (16:09 UTC). It has 16 of 16 units native, and c-sample's 4 of 4 with 20
  operations their steps (25 before). The corpora, 16:31:14 to 16:44:40 UTC: the eight 8 of 8, torture's 62 62 of
  62, CR4a's 23 23 of 23 as the evaluator. The units native and refused are step 2's. The operations run as steps in native
  units fall from 15472 to 8804 (the eight), 930 to 457 (torture's 62) and 47490 to 28204 (CR4a's 23). What remains is
  calls of class f and the wide class w (§15.6), plus num.conv of class f, the conversions between f and w. The eight ran
  in 6.4 s natively against the evaluator's 8.4 in the same run: native ahead of the evaluator again, where step 2 and 3
  were behind (7.1 against 5.3, 9.1 against 7.4). These are whole runs under a load of 3 to 6, so they show which way
  things go and are not a measurement.

> **CR12-P15. Floats' exceptional cases.** (a) A NaN result, and a conversion out of the range where A64 and x86 agree, are
> their operation's step (as built): no FFlags bookkeeping and no x86 emulation in the templates. (b) The templates update
> `FFlags` themselves (its address in the context) and emulate cvttsd2si's integer indefinite value (`0x8000...`) inline, so
> no float operation ever exits. **Recommendation: (a)**: both cases are rare in real programs, and their semantics stay
> written once, in crt and ci. **Carried: (a).**

### 15.6 What arm64's set still lacks, and amd64

After the four steps, the operations still run as steps or refused (the torture slice's and the eight's counts, step 2 and
then step 4 in §15.7) are:

- the wide class w (long double, `__int128`, `_BitInt` beyond 64): flat.load, num.conv, num.cmp, calls and returns;
- bit-fields (flat.load-bits, flat.store-bits), va_arg and va_start, and the VLAs;
- control of class f or w (scf.if, scf.seq), and cf.indirect-br;
- native entries for functions with float values (the callee's float slots in the arena), and calls with float arguments or
  results.

> **CR12-P16. amd64.** (a) Later, when arm64's set is complete (the list above), so that amd64's templates are written once,
> against a set that no longer moves. Its encoder (the asm crop's x86 encoder, judged by llvm-mc) and x86i's decoder are in
> place, as arm64's were. (b) Now, in step with arm64, each template written twice as it is added. (c) Never: the pilot's
> host is arm64, and the evaluator runs amd64. **Recommendation: (a)**: the conventions (the context, exits, the poll, native
> calls, the arena) are now settled on arm64 and carry over. The wide class and the bit-fields are the last moving parts.
> **Carried: (a).**

### 15.7 The proofs

Each run judges every program against CR3's evaluator (status, stdout's sha256 and length, the fault line). Two threads,
from a snapshot of the commit. "steps" counts the operations run as their evaluator steps in native units, as emitted.

| step (commit) | native-sample | the eight | torture's 62 | CR4a's 23 |
|---|---|---|---|---|
| §10 (before) | 15 judged | 8/8; 1597 native, 1152 refused | 62/62; 8490, 207 | 23/23; 4909, 3512 |
| 1a (a34ca6f5c) | 20, 0 failed | 8/8; 1621, 1128 | 62/62; 8618, 79 | 23/23; 4989, 3432 |
| 1b (46ff763ff) | 26, 0 failed | 8/8; 1621, 1128 | 62/62; 8618, 79 | 23/23; 4989, 3432 |
| 2 (d9ef1d681) | 27, 0 failed | 8/8; 2731, 18; 15472 steps | 62/62; 8686, 11; 930 | 23/23; 8366, 55; 47490 |
| 3 (1835a010c) | 28, 0 failed | 8/8; 2731, 18 | 62/62; 8686, 11 | 23/23; 8366, 55 |
| 4 (c0333feaf) | 34, 0 failed | 8/8; 2731, 18; 8804 steps | 62/62; 8686, 11; 457 | 23/23; 8366, 55; 28204 |

Times (UTC): 1a 15:25:15 to 15:34:25; 1b 15:37:04 to 15:46:56; 2 15:47 to 15:48 (the eight) and 16:06:44 to 16:16:17;
3 16:16:42 to 16:31:02; 4 16:31:14 to 16:44:40. The logs and the tables (`*-native.tsv`, `*-refused.tsv`, `*-steps.tsv`,
`*-reports.tsv`) are in the worktree's `.tmp/p2/proof-TAG/`.

The core's checks at c0333feaf (16:12:19 to 16:12:37 UTC, `.tmp/p2/checks-*.log`), 0 failed in each:

- check: 8 samples, 2 pairs, 46 controls;
- enc: 60 checks;
- units: 12 judged;
- c-sample: 20 judged;
- flat-sample: 5 judged;
- flat-compile-sample: 4 judged;
- cstruct-sample: 13 rows.

## 16. Phase 3 (queue 692): arm64's set completed, as built

Queue 692 completes §15.6's list on cr12-set-692-1217 from 38952e6bb (§15's tip), one commit an item, in the order of the
steps each removes, measured first. At 38952e6bb (the same counts as §15.7's step 4) the operations run as steps were
8804 (the eight), 457 (torture's 62) and 28204 (CR4a's 23): about 25,000 of the wide class w and of the conversions
between f and w, 11,655 calls of class f, 582 of va_arg and va_start (and one va_pack_len), 131 of the bit-fields and 17
of the VLAs and alloca. 82 units were refused by control of class f or w, one by cf.indirect-br and one by dc.prompt. The
proof of each item is §15's: native-sample, the eight, the torture slice and CR4a's 23 judged against CR3's evaluator, two
threads, from a snapshot of the commit; and the counts of refused units and steps before and after.

At 405ace641 every item is native or refused with its reason (§16.9): the steps are 333, 10 and 1793 (long double's and
`_Float128`'s arithmetic, wide types of more than 128 bits, two wide divisions, one va_pack_len), and the units refused 0,
0 and 6 (five wide yields of more than 128 bits or of no known type, one setjmp). The review's finding (a native call could
read past the entries' table) was fixed first, as its own commit (§16.3). The decisions are §16.11's, CR12-P17 to P24.

### 16.1 The wide class w (225e8d1bd)

- **Where a wide value lives.** crt's `Wide` is a Go slice (`[]uint64`), kept in coreflat's map `wfr` by frame; native code
  can neither make nor store one. So the frame Go entered gets a native area (the context's word 26): three words a wide
  register, its two limbs (the second 0 for one) and their count, 0 meaning that Go's register holds the value.
- **Exits.** An exit whose step reads a wide register (the image's `x` line's `wIN,.../OUT`) has Go make a fresh value from
  the area first (`wsyncIn`); one whose step writes one has Go copy it back after (`wsyncOut`; more than two limbs stay
  Go's, count 0). So every step is the evaluator's own, on Go's values. A natively called frame has no wide register (a
  function with one gets no native entry), so a nested exit with wide registers is a panic, never met. (Queue 819 revises
  this rule, CR12-P36 (b): every natively called frame has its own area, §20.1.)
- **Templates** (kinds `w wld wst wbin wsh wneg wnot wcmp wtest i2w w2i w2w f2w w2f`), for every wide type of at most 128
  bits: constants, loads and stores (ldp/stp or ldr/str by size, then crt's fix: the top limb's bits above N sign-extended
  or cleared, sbfx/ubfx), and, or, xor, not, a floating type's negation (the sign bit) and truth; for `__int128` and
  `_BitInt` up to 128 bits: add and sub (adds/adc, subs/sbc), mul (umulh and two madds), neg (negs/ngc), shifts by a value
  or a constant (crt's: N or more gives 0 or the sign's fill; below 64 the `(x >> 1) >> ~c` trick), compares (cmp, sbcs),
  conversions to and from the integers; long double's exact conversions (from an integer by clz; from a normal double, its
  exponent rebased; to a double or a float when no bit is dropped, else the step).
- **What stays the step.** The software floating formats' arithmetic, compares (crt's `CmpOp`) and roundings, division and
  remainder, the decimal types, and the types of more than 128 bits (crt's limbs beyond the area).
- **Calls of class w** are the call's exit, as a call of class i (their wide operands and result through the area): not
  counted as steps.
- **native-sample.c's `wides`**: `__int128` arithmetic, shifts, compares and conversions; `_BitInt(100)` and `unsigned
  _BitInt(70)`; long double from doubles (normal, zero, a subnormal, an infinity, a NaN), negation, truth, compares and the
  conversions both ways. It runs natively with 17 steps (division's, long double's arithmetic and compares, the conversions
  not exact).
- **Controls.** The wrong words of `adc`, `sbcs`, `umulh`, `sbfx`, `ngc`, `cneg` and `clz` (each refused by the decoder);
  `emit --no-wsync` (the exits' wide lists left out: the steps read stale values, the judge rejects the run, status 136
  against 32); `mutate semantic:adc` (a wide addition's `adc` made an `sbc`, word and form: the decoder takes it, the judge
  rejects the run).
- **Steps** (static, as emitted): the eight 8804 → 3208, torture's 62 457 → 220, CR4a's 23 28204 → 10593. The units native
  and refused are unchanged.

### 16.2 Native entries and calls with floats (a25717e5c)

- **Callable.** A function with float parameters, float values or a float result now gets a native entry (`callee-frame`):
  not variadic, no value of class w, no aggregate's return, its returns all of one class. Its float slots follow its
  integer slots in the arena; the image's `fn` line gives their number (a ninth field), and the loader refuses the function
  when its own count differs.
- **The call.** A call of class f is a native call when the callee's parameters take the operands' classes and its returns
  the result's. The caller copies the arguments into the callee's slots, a float from its own float slots into the callee's
  (a `float` parameter rounded as ci's Call rounds it: `crt.F32ToF64(crt.F64ToF32 x)`), saves its own float slots (the
  context's word 25) in the record's spare word and sets word 25 to the callee's. The callee's native entry zeroes its float
  slots that are not parameters. The return puts the result's bits in x0 (rounded the same way for a function of RetF32) and
  word 25 back from the record; the caller stores x0 into its result's float slot.
- **The rounding.** `fcvt` twice, except for a NaN, whose bits are crt's (the sign, the exponent's ones, the payload's top 23
  bits, the quiet bit when they are all 0): crt keeps a signaling NaN signaling, where `fcvt` would quiet it.
- **Nested exits.** `nativeFrames` gives a natively called frame its float slots (`F` over the arena after `I`), so a step
  in it reads and writes them as the evaluator does.
- **Every other call** of class f (or w) is the call's exit, as a call of class i: not counted as a step.
- **native-sample.c's `fcalls`**: `fmix(double, float, int)` calling `fhalf(float)` natively, `fq(double, double)` whose
  `0 / 0` is its step in a natively called frame, and `fbits(float)` given a signaling NaN double: the evaluator's float is
  `0x7f800001`, `fcvt`'s would be `0x7fc00001`.
- **Controls.** `emit --f32-fcvt` (the rounding by `fcvt` alone): the judge rejects the run (status 119 against 118). The
  wrong words of the record's float slots' store and load: each refused by the decoder.
- **Steps:** the eight 3208 → 404, torture's 62 220 → 49, CR4a's 23 10593 → 1913.

### 16.3 The review's finding: the native entries' table (ce57ec55e)

An independent review of the back end (cr6-cr4a-1217 to cr12-p2-686-1217) found one high bug, fixed here before the next
item, with a control.

- **The bug.** The callees (`*callees*`) are decided before emission: every code whose frame qualifies. A callee the
  emitter then refuses whole (cf.indirect-br, dc.prompt, a label outside the unit, an encoder's refusal; almost anything
  under `--no-fallback` or `--without`) has no `fn` line. The loader sized `fntab` to the largest function of the image plus
  one, and the call's sequence (`ldr x16, [x19, #192]; ldr x16, [x16, #8*fid]; cbz x16, slow; ... br x16`) has no bound: a
  callee above every function of the image read past the table's end and branched to whatever word followed.
- **The fix.** The image says how large the table must be: a `callees N` line after the header, N one more than the largest
  callee. `Prepare` sizes `fntab` to the larger of N and the largest function plus one; an image with no such line gets no
  table, so no native call (Run's arena limit stays 0). A callee refused whole keeps its entry 0, and every call to it takes
  the slow path, as a callee not yet checked does.
- **The alternatives.** (a) Size the table to the program's functions (`len(P.Funcs)`): the loader would need the program
  at `Prepare`, and a unit's image would depend on what else is loaded. (b) Limit the callees to the functions emitted,
  in two passes (emit, then emit again with the refused ones taken out): the calls to a refused callee would become plain
  call exits, without the slow path's few words, at twice the emission's time. The header line is one pass and keeps the
  image self-describing. The later items refuse fewer units but never none (a function can always be refused whole), so the
  line stays needed.
- **The control.** `test/core/kernel/native-oob.c`: `c0` calls 119 functions; `emit --refuse` (a new control flag: the
  functions named refused whole, after the callees were decided) refuses all of them, many with indices above `c0`'s 65.
  With the fix, `c0` runs natively, its 595 calls take the slow path, and the run is the evaluator's (status 80). The same
  image (its `callees` line taken out) on the loader before the fix crashes in each of three runs (`SIGBUS`, pc `0x1`: a
  word past the table).
- **Also from the review.** A float value met by an integer template (`reg!` or `slot-ld!` on `[:f K]`) threw a Java error
  out of the emitter; `op!` now makes it the operation's refusal. Natively called frames' value slots are not zeroed (§15.2:
  the entry zeroes the locals that are not parameters), where ci's Call zeroes all NI slots: this holds because every value
  register is written before it is read (coreflat's assign gives each value its own register, defined by its operation);
  the float value slots of §16.2 the same. `arenaTop` is not restored when a panic unwinds through `nativeBody.Run`: safe,
  it wastes arena until an outer activation returns (each sets `arenaTop` back to its base), and is left as is.

### 16.4 Control of class f and w (4ca56bac5)

- **As class i's.** scf.if, scf.seq and scf.stmt-expr with a result of class f or w are emitted as class i's (a branch on
  the condition, the value regions' operations), and the yield is copied into the result's register by its class: a
  float's slot through the context's word 25, a wide register's three words (its limbs and their count) through word 26.
- **A wide yield's type.** The native area holds a value of at most 128 bits once it is written, natively or by an exit's
  copy back; a value of more bits is Go's (its count 0), so copying the area's words would lose it. The emitter knows each
  wide value's type from the operation that made it (its `:ty`) or from the yield it copied; a yield of more than 128 bits,
  or of no known type (a call's result), is refused, its unit with it. scf.elvis of class f or w stays refused.
- **native-sample.c's `fctl`**: double, float, long double, `__int128` and `unsigned _BitInt(100)` in compound
  assignments (scf.seq) and conditionals (scf.if); long double's additions are steps, their yields copied after them.
- **Controls.** `emit --no-ycopy` (the copies of class f and w left out): the judge rejects the run (status 15 against 19; since 405ace641 on `ctl`'s
  XY, 0 against 3).
  fctl now holds the image's first `adc`, so it reads the high limbs, and `mutate semantic:adc` stays rejected.
- **Refused units:** the eight 18 → 0, torture's 62 11 → 1 (cf.indirect-br), CR4a's 23 55 → 6 (four yields of more than
  128 bits, one of no known type, dc.prompt). The steps rise with the units now native, their own steps counted: 404 → 510,
  49 → 49, 1913 → 2390.

### 16.5 va_start and va_arg (c19a3e166)

- **The varargs area.** ci's Call puts a variadic function's arguments above its frame: `fr.VA = base + the frame's size
  rounded to 16`, the same in `nativeFrames`. The size is the code's `:frame`, known at emission, so `$vaa` is one `add` to
  x21 (kinds `va` and `vastart`; va_start's store is the integer templates' `.Store64`).
- **va_arg** (ci's `VaArgAt`): the va_list's word read, advanced by the argument's size rounded to 8 and written back, the
  word read the argument's address: one window check for the 8 bytes (writable windows only; else the step), `ldr`, `add`,
  `str`.
- **What stays the step.** `core.va-pack-len` (`len(fr.VArgs)`, a Go slice's length: one in the three runs). A variadic
  function still has no native entry (§15.2).
- **native-sample.c's `vsum(int n, ...)`**: int, double and long long arguments read in a loop.
- **Controls.** `emit --no-va-store` (va_arg's store left out: the same argument read again): the judge rejects the run
  (status 13 against 45; since 405ace641 on `ctl`'s XV, 5 against 9). The wrong words of `$vaa`'s `add` and of va_arg's `str`: each refused by the decoder.

### 16.6 Bit-fields (6dd2156c0)

- **Templates** (kinds `bld` and `bst`, ci's `BitLoad` and `BitStore`) for a field inside its unit (offset plus width at
  most the unit's bits; the unit's type i8 to u64). A load is the integer templates' load of the unit, then `sbfx` (a
  signed field) or `ubfx` at the field's offset and width; a 64-bit field is the unit. A store checks the unit's bytes
  against one writable window (else the step), loads the unit, inserts the value's low bits (`bfi`), stores the unit, and
  gives the value stored as the field reads it (`sbfx` or `ubfx` at 0).
- **What stays the step.** A packed field past its 64-bit unit (CS290 (a): its last bits in the next byte); none in the
  three runs, since ci lays a packed field within its unit.
- **native-sample.c's `bits`**: signed and unsigned fields of char, short, int and long long units read, written,
  compared and assigned in expressions, a 64-bit field, a packed struct's fields.
- **Controls.** `emit --bits-unsigned` (`ubfx` for a signed field too): the judge rejects the run (status 34 against 38; since 405ace641 on
  `bitsneg`'s B, a field of -1 read as 15, against 127).
  The wrong words of `bfi`, `sbfx` and `ubfx`: each refused by the decoder.

### 16.7 VLAs and alloca (0bf335bd9)

- **The C stack's pointer** is the context's word 22: t.SP at every exit (Go copies it each way around a step, §15.2), the
  callee's base after a native call, the caller's back from the record. ci's `VlaMarkAt`, `VlaAllocAt`, `VlaRestore` and
  `AllocaT` (kinds `vlamark`, `vlalloc`, `vlarestore`, `alloca`) are written over it as ci writes them over t.SP, their
  slots the frame's.
- **An allocation** rounds the size up to 16 (`add`, `and #-16`), takes it from the pointer (after VlaAllocAt's freeing of
  the previous allocation when nothing was allocated since), and compares the result with the stack's lowest address
  (word 23); below it, the step, taken before anything is written (the step raises ci's stack overflow). Then the slots
  (start, end, latest) and word 22 are written.
- **native-sample.c's `vlas`**: an `int a[i]` each iteration of a loop, an alloca beside it, the array read after the
  alloca's bytes are written.
- **Controls.** `emit --no-vla-sp` (the pointer not moved by an allocation): the alloca overlaps the array, the judge
  rejects the run (status 119 against 8; since 405ace641 on `ctl`'s XS, 7 against 1). The wrong words of word 22's store and of the size's rounding: each refused by
  the decoder.

### 16.8 GNU's goto *e, and setjmp's prompt (405ace641)

- **cf.indirect-br** (ci's `IGoto`: the control code `e - crt.LabelBase`) compares the code with each label the function
  defines (its `cf.label` operations) and branches to the one it names, a backward one through its poll (§14.1). A code
  of no label of the function is the operation's evaluator step as a return: IGoto's control leaves the native body as it
  leaves the evaluator's (out of the function's body to ci's Call). A function with one gets no native entry, so that
  return is always to Go.
- **dc.prompt and dc.capture** (ci's `SjBody` and `SjStmt`: setjmp and longjmp) stay refused, with the reason in the
  image: a longjmp is a Go panic that `SjBody` recovers around its body, and a panic cannot pass the native code's frames
  (the leaf convention, CR12-P2 (a): Go's unwinder does not know them). Their units are the evaluator's (one in CR4a).
- **native-sample.c's `igo`**: three labels' addresses in an array, `goto *tab[i++ % 3]` and a goto back between.
- **Controls.** `emit --igoto-first` (every goto *e to the function's first label): the judge rejects the run (`ctl`'s
  XG, 0 against 111). The wrong word of the movz of crt.LabelBase, subtracted before the dispatch: refused by the decoder.

### 16.9 The proofs

As §15.7: every program judged against CR3's evaluator (status, stdout's sha256 and length, the fault line), two threads,
from a snapshot of the commit; "units" native and refused, "steps" the operations run as their evaluator steps in native
units, as emitted. Every run: 8/8, 62/62 and 23/23 as the evaluator, 0 differ.

| item (commit) | native-sample | the eight | torture's 62 | CR4a's 23 |
|---|---|---|---|---|
| before (38952e6bb) | 34 judged | 2731, 18; 8804 steps | 8686, 11; 457 | 8366, 55; 28204 |
| 1 class w (225e8d1bd) | 44, 0 failed | 2731, 18; 3208 | 8686, 11; 220 | 8366, 55; 10593 |
| 2 float calls (a25717e5c) | 48, 0 failed | 2731, 18; 404 | 8686, 11; 49 | 8366, 55; 1913 |
| the review's fix (ce57ec55e) | 49, 0 failed | 2731, 18; 404 | 8686, 11; 49 | 8366, 55; 1913 |
| 3 control f, w (4ca56bac5) | 51, 0 failed | 2749, 0; 510 | 8696, 1; 49 | 8415, 6; 2390 |
| 4 va (c19a3e166) | 55, 0 failed | 2749, 0; 405 | 8696, 1; 45 | 8415, 6; 1915 |
| 5 bit-fields (6dd2156c0) | 59, 0 failed | 2749, 0; 348 | 8696, 1; 10 | 8415, 6; 1876 |
| 6 VLAs, alloca (0bf335bd9) | 63, 0 failed | 2749, 0; 333 | 8696, 1; 10 | 8415, 6; 1793 |
| 7 goto *e, setjmp (405ace641) | 66, 0 failed | 2749, 0; 333 | 8697, 0; 10 | 8415, 6; 1793 |

Item 3 makes 73 units native that brought their own steps (so the steps rise before items 4 to 6 take them). Times (UTC):
1 17:47:54 to 18:02:49; 2 18:20:11 to 18:35:30; the fix 18:41:11 to 18:56:31; 3 19:11:12 to 19:26:58; 4 19:41:02 to
19:56:06; 5 20:08:10 to 20:23:32; 6 20:39:59 to 20:55:12; 7 21:20:35 to 21:36:11. The logs and tables are in the worktree's
`.tmp/p3/proof-TAG/`.

**What stays.** Refused: CR4a's 6 units, five by a wide yield of more than 128 bits or of no known type (CR12-P23) and one
by dc.prompt (CR12-P22). The steps left at 405ace641: CR4a's 1793 are long double's and `_Float128`'s arithmetic, compares
and conversions (1179: `.CmpOp` 796, mul 162, sub 89, add 88, to integer 44; CR12-P18), wide types of more than 128 bits
(611), `ci/WDiv` (2) and va_pack_len (1; CR12-P24); the eight's 333 and torture's 10 are of the same kinds.

The core's checks at 05429868c (21:44:35 to 21:44:55 UTC, the worktree's `.tmp/p3/checks-*.log`), 0 failed in each:
check: 9 samples, 2 pairs, 46 controls; enc: 61 checks; units: 12 judged; c-sample: 20 judged; flat-sample: 5 judged;
flat-compile-sample: 4 judged; cstruct-sample: 13 rows.

**The controls added** (`bin/core-kernel native-sample`, 66 judged at 405ace641, against §15's 34). Semantic, each an
`emit` flag that breaks one template and must be rejected by the judge: `--no-wsync` (the exits' wide registers),
`--f32-fcvt` (a float parameter rounded by fcvt alone), `--no-ycopy` (class f and w yields), `--no-va-store` (va_arg's
va_list), `--bits-unsigned` (signed fields), `--no-vla-sp` (the C stack's pointer), `--igoto-first` (goto *e), the
`adc-sbc` mutation (the carries) and `--refuse` with `native-oob` (§16.3); since 405ace641 each runs native-sample's
`ctl` (argument X and a letter) or `bitsneg` (B), so the judge sees one template's result and not the run's 7-bit checksum,
which a wrong value may collide with. Of the decoder, one changed word in each new template (adc, sbcs, umulh, sbfx, ngc,
cneg, clz; the record's float slots' store and load; va_start's area and va_arg's store; bfi and ubfx; the VLAs' pointer
store and rounding; crt.LabelBase's movz), each refused at load with its function run on the evaluator. checkPolls
covers every new function (the no-poll control lists 16 refused by the poll's check).

### 16.10 Speed

native-sample's five benchmarks at 05429868c: `k`, `b` and `f` as §15.5, and queue 692's `w` (`wbench(2000)`: `__int128`
multiplies, adds, shifts and compares) and `c` (`cbench(2000)`: two million calls of `fstep(double, float)`). Four ways,
interleaved, 7 runs each, by the worktree's `.tmp/p3/bench.sh`: CR3's evaluator; native with 38952e6bb's emitter (§15's
tip: its image given the loader's float counts and a `callees` line, so today's loader takes it as §15's took it);
native with 05429868c's; flatc's Go (`arbace.kernel.flatc compile`, built with the pinned go1.27.1, CGO_ENABLED=0).
Milliseconds, median (min to max), 2026-12-17 21:41:41 to 21:42:53 UTC, pinned to 4 cores, load 2.13 to 2.89:

| benchmark | the evaluator | native, 38952e6bb | native, 05429868c | flatc's Go |
|---|---|---|---|---|
| k | 1875 (1797 to 2392) | 127 (119 to 198) | **122** (120 to 174) | 69 (68 to 69) |
| b | 1343 (1330 to 1389) | 95 (92 to 96) | **97** (96 to 100) | 75 (74 to 76) |
| f | 249 (247 to 250) | 88 (86 to 88) | **91** (90 to 92) | 30 (30 to 32) |
| w | 1912 (1905 to 2155) | 1920 (1906 to 2058) | **85** (83 to 88) | 918 (903 to 1168) |
| c | 416 (409 to 432) | 339 (332 to 344) | **74** (73 to 75) | 36 (36 to 38) |

Two earlier sets the same hour agree (21:37:24 and 21:40:19 UTC, `.tmp/p3/bench/speed*.txt`).

- **w**: 22 times the evaluator's speed, and 11 times flatc's Go's, whose wide values are crt's slices, allocated by every
  operation; natively they are two registers' limbs in the area (§16.1). At 38952e6bb wbench was refused (class w).
- **c**: 5.6 times the evaluator's speed, 4.6 times 38952e6bb's, whose float calls were exits, each a return to Go; now
  each is a native call (§16.2), within 2.1 times of Go.
- **k, b, f**: within the noise to 3% of 38952e6bb's (b and f 2 and 3% slower, k as fast): probably the native call's added
  work (the float slots' word saved and restored) and the entries' zeroing of their float slots; not measured apart.

### 16.11 Decisions (CR12-P17 to CR12-P24; none ruled; each carried as recommended)

> **CR12-P17. Where a wide value lives natively.** (a) A native area per activation, three words a register (its two
> limbs and their count), Go's values made from it before a step that reads one and copied back after a step that writes
> one (the exits' lists), as built; (b) every wide operation its step, the values Go's only (as before, 25,000 steps in
> the three runs); (c) the native code calling crt's wide operations through Go (a call out of the leaf, which CR12-P2 (a)
> excludes). **Recommendation: (a)**: the area and its lists are data in the context and the image, the same on amd64
> (its templates read and write the same three words). **Carried: (a).**

> **CR12-P18. The software floating formats' arithmetic** (long double as x87's 80 bits, `_Float128`, the decimal types).
> (a) Their arithmetic, compares and roundings are their operation's step, crt's code once (as built; P15's rule: arm64
> has no instruction that computes them); (b) inline templates emulating crt's rounding and flags; (c) per ISA: on amd64
> the x87 instructions compute the 80-bit format natively, so P15 worded per ISA lets amd64 template what arm64 steps.
> **Recommendation: (a) on arm64, (c) left open for amd64**: arm64's choice closes nothing there. **Carried: (a).**

> **CR12-P19. A call's exit and the count of steps.** (a) A call that is not native (its callee has no native entry, or
> does not take the operands' classes) is the call's exit, not counted as a step: the callee runs its own native code when
> it has some, as a call of class i since §15.2 (as built for classes f and w); (b) such a call of class f or w counted as
> a step, as §15.5 counted them. **Recommendation: (a)**: a step is an operation whose own work the evaluator does; a
> call's work is the callee's. **Carried: (a).**

> **CR12-P20. The native entries' table's bound** (§16.3). (a) The image's `callees` line, one pass (as built); (b) the
> program's functions (`len(P.Funcs)`) at load; (c) two emission passes, the callees limited to the functions emitted.
> **Recommendation: (a)**: the image stays self-describing and its loader independent of what else is loaded.
> **Carried: (a).**

> **CR12-P21. Long double's conversions.** (a) Native only when exact (from an integer, from a normal double; to a double
> or a float when no bit is dropped), else the step (as built); (b) the rounding to nearest even written inline. **
> Recommendation: (a)**: the inexact cases are rare and crt's rounding stays written once. **Carried: (a).**

> **CR12-P22. setjmp and longjmp** (dc.prompt, dc.capture). (a) Refused, their units the evaluator's (as built); (b) a
> native setjmp saving the native state (the context's frame words, the arena's top, the registers held) in the jmp_buf,
> and longjmp an exit Go turns into a re-entry at the prompt; (c) as (a), but only the function with the prompt refused,
> the unit's other functions native (already so: a refusal is per function). **Recommendation: (a)** until a corpus
> needs (b) (one unit in CR4a). **Carried: (a).**

> **CR12-P23. A wide yield of more than 128 bits, or of no known type.** (a) Refused, its unit the evaluator's (as built;
> five units in CR4a); (b) a copy exit: Go copies the wide register (its value, of any size), counted as a step; (c) the
> area widened to the largest wide type of the function. **Recommendation: (b)** when amd64's set is written, since the
> exit is ISA-independent; (a) meanwhile. **Carried: (a).**

> **CR12-P24. va_pack_len** (`core.va-pack-len`, `len` of the frame's `VArgs`, a Go slice). (a) Its step (as built: one
> in CR4a's 23, none in the eight or torture); (b) the count stored in the native frame at a variadic function's entry
> (the context's word, or a slot of the frame), read inline. **Recommendation: (a)** while one step is all it costs; (b)
> is open to both ISAs alike, since the count is a word Go writes. **Carried: (a).**

### 16.12 What it leaves to amd64

arm64's set is complete as §15.6 listed it (A12 = P16 (a): amd64 may start), every item native or refused with its reason in
the image. What queue 692 added is ISA-independent in its data and closes none of the brief's options
(reports/691-cr12-amd64-brief.md, CR12-A1 to A12):

- **The image and the context**: the `callees` line, the `fn` line's float slots, the exits' wide lists, the context's words
  25 (float slots) and 26 (the wide area) and the record's sixth word are read by Go alone; amd64's templates use them as
  they are. The area's three words a register suit two 64-bit limbs on either ISA (amd64: `add`/`adc`, `mul`'s RDX:RAX).
- **Registers**: queue 692 adds no held value; P7 (b)'s cap stays 4 on arm64 and 3 on amd64.
- **Floats** (P15 per ISA): the float parameter's rounding keeps crt's NaN bits by a test and an integer path, since A64's
  fcvt quiets a signaling NaN; x86's cvtsd2ss quiets it too, so amd64 needs the same path. CR12-P18 leaves amd64 free to
  compute long double natively with the x87 unit.
- **What both refuse**: setjmp (CR12-P22) and the wide yields of more than 128 bits (CR12-P23) for the same reasons;
  va_pack_len is a step on both (CR12-P24).

## 17. CR12 on amd64 (queue 714): the shared split and the emitter, as built

The brief (reports/691-cr12-amd64-brief.md) and the user's rulings (CR12-A1 to A12 as recommended; A2 with P7 (b)'s cap at 3;
A7 (b) first; A12 = P16 (a)). Built on arm64 (the VM): everything amd64's code needs short of running it. What runs only on
amd64 is in §17.6.

### 17.1 The split (CR12-A11 (a); 6ec730841, b91a334d7)

`arbace.kernel.native` is the ISA-neutral half: the table's kinds, the context's words, the state of a function's emission, the
walk of the operations (control, the exits, P6 (b)'s fallback, P7 (b)'s held values, native calls' frames), the image's
writer, `emit --isa arm64|amd64` and `mutate` (dispatching on the image's header). It calls the ISA's half through its table
`isa` (`:b! :bcond! :cbz! :mov-imm! :slot-ld! :exit! :return! :table-body! :spill-forms :direct-call! :prologue! :igoto!
:copy-f! :copy-w! :assemble :code-lines :mutate`, the temporaries and the header), loaded on first use:
`arbace.kernel.native.arm64` (A64's templates, encoder and layout, moved unchanged) and `arbace.kernel.native.amd64`.

The loader: `check_a64.go` (a64i's checks, moved), `check_x86.go` (§17.3), `native.go` the neutral half (the image's ISA from
its header; `Prepare` refuses every function of an image of another ISA than GOARCH), `native_linux.go` for both ISAs
(`linux && (arm64 || amd64)`, CR12-A10 (a): bytes mapped, the region's rest the ISA's fill, int3 on amd64), `native_other.go`
elsewhere. The check files' names carry no GOARCH suffix, so both checks build on every host.

The proof: arm64's images byte-identical with 727c28cc8's (native-sample, c-sample, native-oob, and the eight's, torture's 62
and CR4a's 23 emit-list images: 96 images and their tables); native-sample 66 judged, 0 failed (23:02:06 to 23:03:41 UTC).
The split went in as two commits: 6ec730841 holds only the loader file's rename (its `git add` failed on the old path and the
commit went through with the staged rename alone), b91a334d7 the content.

### 17.2 The emitter (CR12-A1 to A10)

- **A1, the call.** Go's ABIInternal through a func value: the context in RAX, the exit code in RAX; RSP, RBP and R14 never
  named, X15 only read (ucomisd's zero), DF never set. The self-test is `48 ff c0 c3` (inc rax; ret: 41 gives 42).
- **A2, the registers.** RBX the context, RSI the slots, R13 the countdown, R12 the arena's top; RAX, RCX, RDX scratch (the
  exit code, division's and a shift's implicit operands, a window's offset, a float slot's base); R8-R11, RDI, R15 the six
  temporaries (R15 only in a `-buildmode=exe` executable: the check reads runtime/debug's build setting); X0-X7 the floats.
  The frame's base (word 18), the statics (word 2), the windows (3-14) are memory operands. P7 (b)'s cap is 3.
- **A3, the poll.** A back edge is `dec r13; jne T; mov eax, YIELD; ret` (`49 ff cd`, `0f 85 rel32`, `b8 imm32`, `c3`), the
  yield resuming at T; the native entry's the same over its yield (`0f 85 06 00 00 00`), 15 bytes, resuming after it.
- **A4, floats.** SSE2's legacy encodings: addsd, subsd, mulsd, divsd, ucomisd, cvt*, movsd, movq between the files.
  A NaN result the evaluator looks at is its step (`ucomisd x, x; jp`); F2I is cvttsd2si with no steps (ci's F2I is x86's:
  u64 and p by gcc's two-step sequence, `_Bool` by `ucomisd` with X15, setne or setp); fneg flips bit 63 through RAX; the
  compares are ucomisd with `sete`&`setnp`, `setne`|`setp`, `seta`/`setae` (swapped for < and <=). A float parameter's
  rounding keeps crt's NaN bits by queue 692's integer path (cvtsd2ss would quiet a signaling NaN). A u64 to a float:
  gc's halving with the sticky bit for a value with its top bit set (one rounding).
- **A5.** No red zone, no push, no call: a native call is a jump with its return address from a RIP-relative lea in the
  record, its return `jmp *%rcx`.
- **A6, division.** idiv runs only for a divisor neither 0 nor -1 (by -1: neg, the remainder 0; the minimum by -1 is ci's
  trap's step, as on arm64), div only for a divisor not 0, with RDX zeroed: no #DE at a native PC.
- **A7 (b), the encoding.** Each instruction by the asm crop's matcher and encoder (`arbace.asm.amd64.asm/assemble-one`), the
  forms in its operand order; every branch in its long form (obj's relaxation, JCC_4 and JMP_4); every PC-relative operand
  a fixup this namespace patches from its own one-pass layout (each size known before any offset). A fixup in any other
  instruction is refused.
- **A8, the check** (§17.3): each instruction's line is `i OFF HEX FORM | TEXT`, TEXT the matcher's MCInst as x86i's
  `Inst.Text` writes it; the header `arbace-native 2 amd64` (4 since queue 819, §20.1).
- **A9, the boundary set** (§17.3).
- **A10.** One `native_linux.go` for both ISAs; amd64's functions each at a 16-byte boundary, the gaps and the region's rest
  `cc`.
- **692's findings carried.** The `callees` line sizes the native entries' table (the image's, unchanged); the NaN path of
  the float parameter's rounding; every case the templates do not cover is a refusal with its reason (a step by P6 (b)),
  never an exception.

**What amd64's first set refuses** (each its operation's step, P6 (b)): the wide class w (CR12-A13): its loads, stores,
arithmetic, compares, conversions and constants. native-sample on amd64: 34 of 34 units native, 17155 instructions
(84689 bytes), 253 operations their steps (arm64: 11, all of them wide operations arm64 steps too), every one of the wide
class's kinds: wld 78, wbin 38, i2w 35, wst 32, w2i 19, wsh 17, wcmp 11, w 5, wneg 4, w2w 4, w2f 4, wtest 3, f2w 2, wnot 1. c-sample: 4 of 4, 1415 instructions, 12 steps; native-oob: 121 of 121,
12860 instructions.

### 17.3 The check on amd64 (check_x86.go)

(`check_a64.ae` and `check_x86.ae` are the package `go/arbace/corecheck` since core-imports-1222: SPEC.md §20.13.)

At a function's first entry (as a64i's on arm64) and, without mapping, by `flatrun --native-check IMAGE` on any host:

1. **The sweep**: x86i's `Decode` at each recorded offset, from 0, each instruction where the previous ended; its length and
   its `Text()` must be the image's, the sweep must end at the code's end.
2. **The whitelist**: the templates' instructions by the matcher's name (no push, pop, call, std, syscall, loop, jrcxz,
   VEX, EVEX, x87); no lock or rep prefix; no operand RSP, RBP or R14 in any width; XMM15 only in ucomisd; R15 only in an exe.
3. **The boundary set**: every direct branch's target, every RIP-relative lea's target, the body's offset, every exit's
   resume offset an instruction start; a backward branch only a poll's `jne` (`dec r13` before it, `mov eax, YIELD` and `ret`
   after it, the yield resuming at its target); the native entry's 15-byte poll, its yield resuming after it; `jmp *%rcx`
   alone, and only after the prologue's add, a native call's last context store or a native return's.

The verb: `bin/core-kernel native-sample --isa amd64 --decode-only` (23:09:54 to 23:11:26 UTC, 34 judged, 0 failed). Every
function of native-sample, c-sample and native-oob passes (34, 4, 121 functions; 2103, 248 and 972 direct branches, 49, 2
and 1 back-edge polls, 27, 1 and 121 entry polls); the polls' bytes counted from the images (76, 3 and 122 polls). The
controls, each refused by its own check: a word changed (the first function's second instruction, and one of each of 21
templates' kinds: MOV64rm, MOV64mr, LEA64r, MULSDrr_Int, CVTTSD2SI64rr_Int, CVTSI642SDrr_Int, CVTSD2SSrr_Int,
CVTSS2SDrr_Int, UCOMISDrr, MOVSDrm, MOVSDmr, IDIV64r, DIV64r, DEC64r, SHL64ri, SAR64ri, BTC64ri8, IMUL64rr, MOVSX64rr32,
MOVZX32rm8, JMP64r: the ModRM's reg field changed, the text kept; the decoder reads another instruction or refuses it); a
forward jump landing one byte into its target (boundary); the back edges without their poll (19 functions); the native
entries without theirs (27); a store below RSP after each prologue's first instruction (`emit --red-zone`, 34); a write
of R14 there (`emit --write-r14`, 34). The semantic control (`mutate semantic`: a body's first register add made a sub,
same length) passes the check: its rejection is the judge's, on amd64.

**Queue 745** (the review of 714 at db69be517). The whitelist gains MOV16mi (a zero fill's 2-byte piece, `movw $0`) and
CMP64i32 (the overlap test of an inline copy of 129 to 256 bytes, `cmpq $imm32, %rax`, which the matcher gives its RAX form):
either made its function refused at its first entry. The verb's templates row checks the whitelist against every form
amd64.ae can emit, so that a template and the list cannot drift apart again: `arbace.kernel.native templates` reads the
namespace's own source, evaluates each `ins!` and `br!` site with its unknowns enumerated (a register its literals and two
temporaries, a let substituted, a parameter the values its callers pass, an immediate the values around each encoding's
bounds inside the instruction's range, a width 1 to 8, a condition each one), encodes each form as the emitter does and
writes it as one function. The check refuses none of them except its three controls (the red-zone's and write-r14's
templates, and a `pushq`). At 745: 253 sites, 882 forms, each name of x86Allowed among them. The masks of `1 << 63`
(amd64's store of a 63-bit field, the bodies' static `(- (<< 1 w) 1)` for a 63-bit type, wconst-limbs's high limb of a
127-bit type on arm64) no longer use checked arithmetic, which threw. native-sample gains fill6, copy200, bits63 and
wmask127, with the edges row.

**Queue 756** (745's method on arm64). arm64's check had no whitelist: checkWords compared each word's a64i decode with its
form's lowering, so any instruction a64i decodes passed (svc, bl, msr, a write of x28 or sp: the templates row's controls,
all five taken at 08:50 UTC before the change). check_a64.go now has one, as amd64's: `a64Allowed`, the forms' names (78:
the integer, float and branch templates, each b.COND by its condition), and `a64Kept`, the registers no template names
(x18, x28, x29, x30, sp, in both widths), judged after the decode at a function's first entry and by `--native-check`. The
enumeration is one engine for both ISAs (`arbace.kernel.native.templates`; amd64's image byte for byte 745's, its lines
apart), arm64's half in `arbace.kernel.native.arm64-templates` (its tables and constants read from the namespace, a local
function called in a form evaluated, mem-access!'s float register taken from its callers): 334 sites, 12349 forms, 4803
encodable, each decoded and in the whitelist; the whitelist is the forms' names exactly (the row fails on a name missing
or a dead entry). `native-sample --isa arm64 --decode-only` runs on any host: the images, the templates row with its five
controls (svc by the names, x18, x28, x30 and sp by the registers), a word changed (one of 18 heads too), the polls left
out, and the mul made an add (taken). On 737's merge (§18): 548 sites, 16887 forms, 6006 encodable, none unresolved (a wide
register's limb, `limb-mem`, area!'s state at emission, taken as its base x17 or a page's temporary and its offsets' bounds,
0 to 32760 by 8); the whitelist 83 names (adcs, b.cc, csel, ngcs and tbnz added: the x87 routines' and the wide values'),
the kept set unchanged (x15, the routines' return, and x17, the area's base, are the templates' own), and the heads 22.
A float slot's operand, `fmem` (mlir-native-1222, SPEC.md §35.11), is a form of the same kind and learnt the same way
(native-tmpl-arm64-1223): x17 and the slot's offset, taken at the bounds of a d register's scaled reach (0, 8, 4088, 4096,
32752, 32760), or past the reach x16 at offset 0, the address its add made; the slot itself is not followed. Until then its
seven sites (the float load and store, the spill and reload, a variadic float argument, a native call's float result, the
entry's zeroing) were unresolved and the arm64 templates' row failed; the landing ran the far rows and the templates' row of
amd64 alone, and core-native-decode (arm64's templates on an amd64 host) is a `:full` step it did not run. The far rows
(`native-sample --only far`) now hold the enumeration: every site resolved, a far slot's ldr through x16 and str at x17's
32760 among its forms.

### 17.4 Decisions (CR12-A13 to CR12-A19; none ruled; each carried as recommended)

> **CR12-A13. The wide class in amd64's first set.** (a) Every wide operation its step on amd64 (refused by its template,
> P6 (b)), the native area and the exits' lists unused there, as built; (b) amd64's wide templates now, on §16.1's area
> (add/adc, sub/sbb, mul's RDX:RAX, the compares by limbs); (c) (b) with long double's arithmetic by x87 (P18 (c)).
> **Recommendation: (a)** for this set: every template here is checked on arm64 by the decoder alone, and the wide class is
> the largest set of templates whose results only a run judges; (b) next, on the main host, where its runs are. **Carried:
> (a).**

> **CR12-A14. The branches' form.** (a) Every branch long (JCC_4, JMP_4), a one-pass layout, the poll's bytes fixed, as
> built; (b) short branches where they reach (layout to a fixpoint, as obj's relaxation). **Recommendation: (a)**: sizes
> known before any offset, the poll a fixed 15 bytes the check matches; the cost is code size (about 4 bytes a branch).
> **Carried: (a).**

> **CR12-A15. The indirect jumps.** (a) Only `jmp *%rcx`, after one of three fixed instructions (the prologue's resume, a
> native call's entry, a native return's address), checked by the loader, as built; (b) any register, the targets left to
> the boundary set (which cannot see an indirect target). **Recommendation: (a)**: each indirect target comes from Go's
> table, the image's resume offsets or the record, never from a value the code computes. **Carried: (a).**

> **CR12-A16. amd64's semantic control.** (a) A body's first register add made a sub (the same length, so the layout and
> every other check hold), as built; (b) arm64's mul made an add (imul r, r is 4 bytes, add r, r 3: the layout shifts and
> the boundary check refuses it, no longer a semantic control). **Recommendation: (a).** **Carried: (a).**

> **CR12-A17. The image's line for an instruction.** (a) `i OFF HEX FORM | TEXT` (offset, bytes, the matcher's form and
> its MCInst text), header `arbace-native 2 amd64`, as built; (b) one byte stream per function with a table of forms.
> **Recommendation: (a)**: the loader's check is per instruction and the line carries all it compares. **Carried: (a).**

> **CR12-A18. R15.** (a) A temporary, the loader refusing an image naming it outside a `-buildmode=exe` executable
> (runtime/debug's build setting), as built; (b) never used (five temporaries). **Recommendation: (a)** (A2's ruling).
> **Carried: (a).**

> **CR12-A19. Where amd64's check runs.** (a) At a function's first entry on amd64 and statically on any host by `flatrun
> --native-check` (the same code), as built; (b) on amd64 alone. **Recommendation: (a)**: the VM checks every emitted
> instruction without amd64. **Carried: (a).**

### 17.5 Dialects

No dialect's definitions changed (test/core/dialects.edn: flat.edn, cstruct.edn and the kernel's grammar untouched); no
version raised.

### 17.6 What runs only on amd64 (the main host)

From a checkout of the branch on the x86_64 host (`bin/core-kernel`'s ISA is the host's, `CORE_KERNEL_ISA` another):

- `bin/core-kernel native-sample`: native-sample and c-sample run natively against the evaluator (the division rows d and o
  among them: A6's survival), with amd64's rows (§17.2's steps; no-wsync and adc-sbc are arm64's) and controls (21 wrong
  words, add-sub, no-poll, no-entry-poll, the probe).
- `bin/core-kernel native --only LIST8` (the eight, §16.9), `bin/core-kernel native --only TORTURE62` (every 25th of
  ref-gcc15.edn's torture-execute), `bin/core-kernel native --cstruct --corpus ci-run` (CR4a's 23).
- `bin/repr-asm x86i-decode-check` (x86i's decoder against the crop's).

## 18. CR12 on arm64 (queue 737): long double's arithmetic and wide values over 128 bits, as built

Queue 737 brings arm64's steps left at 405ace641 (§16.9: 333, 10 and 1793) native, in the order of the steps each saves,
on cr12-arm64-wide-737-1218 from cc2ee9bd9. At cc2ee9bd9 CR4a's 1793 were long double's and `_Float128`'s software
arithmetic (1179: crt's `CmpOp` 796, mul 162, sub 89, add 88, the conversion to an integer 44; every mul, add, sub and
conversion of the 80-bit format), the wide types of more than 128 bits (611) and three others (`ci/WDiv` 2, va_pack_len
1), with 6 units refused (five wide yields of more than 128 bits or of no known type, one setjmp). The decisions are
§18.5's, CR12-P25 to CR12-P31.

### 18.1 Long double's arithmetic (CR12-P25, P26)

- **Compares** (crt's `CmpOp` of x87's 80 bits and of binary128) inline: an operand whose exponent is all ones (an infinity
  or a NaN) is the operation's slow exit (its step); else each operand's sign-magnitude key (x87: the significand, then the
  exponent, at least 1 for a significand not 0 since §18.7; binary128: the high word without its sign) made a two's
  complement key by its sign, the keys compared by `cmp`/`sbcs` (equality by `eor`/`orr`, so +0 = -0), the condition
  crt's.
- **The conversion to an integer** (crt's `Uint64` of an x87 value, its truncation, no flag) inline: the exponent rebased,
  outside (-64, 64) or a NaN or infinity 0 (crt's), the significand shifted, negated by the sign.
- **Add, sub and mul** as native calls of the image's own routines (CR12-P25 (a)): crt's fast paths `xadd`, `xsub`,
  `xmul` written in A64 once per function that uses them, after its body (the function's `epilogue!`), entered by `b`
  with the return address in x15 (`adr`) and the operands' and result's addresses in the area (x1, x2, x3), returning
  x0 = 0 with the result stored (two limbs and the count) or x0 = 1, after which the call site takes the slow exit: the
  operation's step. As crt's fast path, the routine refuses (x0 = 1) a rounding mode not to nearest, an operand not finite
  and normal (the explicit integer bit, the exponent neither 0 nor all ones) and a result out of the normal range (0 or
  denormal or overflow); it rounds to nearest even on a sticky bit kept through the alignment (sub's: a borrow from the
  sticky bits below the aligned 64), and or's FE_INEXACT into crt's FFlags when it drops a bit (CR12-P26). Every branch
  of the routines is forward (no poll: checkPolls is unchanged).
- **The context** (CR12-P26): words 27 and 28 are the addresses of crt's `FFlags` and `RoundMode` (Go sets them at each
  `Run`); the context has 29 words on both ISAs.
- **What stays the step.** Division (`ci/WDiv`) and the remainder, `_Float128`'s add, sub and mul (crt has no fast path
  for binary128: its arithmetic is big.Int's, exact, CR12-P31), every slow path above.
- **native-sample.c's `ldops` and `ldround`**: long double's add, sub, mul, the compares and truncations in a loop, the
  halving of a value down to the last bits of the significand, zeros, an infinity, a NaN, an underflow and an overflow
  (the slow paths), each value's bits hashed by `ldh`; `ldround` (ctl `XL`) the rounding of two additions and a product. Both native, no static step but division's.
- **Controls.** `emit --x87-trunc` (the routines truncate where crt rounds to nearest even): the judge rejects the run (XL:
  15 against the evaluator's 3). The wrong word of the routines' return (`br x15`): refused by the decoder. Before the
  change (07:59:26 UTC, cc2ee9bd9's emitter on the same unit) native-sample's ldops, ldround and ctl had 54 static steps
  (num.int 33, num.cmp 12, num.conv 9); after (07:59:39) 4, every one `ci/WDiv`.
- **Probes** (the queue's own, `.tmp/w737/sf/` in the worktree, linked with musl so `<fenv.h>` is ci's): `ldstress.c`
  (6000 rounds of random x87 operands, specials among them, some rounds rounding downward, `fetestexcept` printed each
  round) and `ld2.c` (30000 rounds, another seed): native as the evaluator, byte for byte (their slow paths run as steps:
  7,067 and 35,380 of num.int).

### 18.2 Wide values of more than 128 bits (CR12-P27, P28, P29)

- **The area's stride** (CR12-P27 (a)). A function's wide registers take S words each in the native area: one more than the
  most limbs of a wide type its operations name, at least 3 (§16.1's), at most 17 (16 limbs, 1024 bits); the `fn` line's
  tenth field when it is not 3, which the loader reads (`WStride`) for the area's size and for `wsyncIn`/`wsyncOut` (a
  value of more than S-1 limbs stays Go's, count 0). amd64 has no `:max-limbs`, so its stride is always 3 and its images
  for the functions it emitted before are byte for byte the same (c-sample, native-oob, native-sample at cc2ee9bd9, a probe
  of 347 units: checked with cc2ee9bd9's emitter).
- **Templates** for the integer types of more than two limbs, memory to memory through the area, limb by limb (no value
  held in registers): constants, loads and stores (crt's fix of the top limb, sbfx/ubfx), add and sub (adds/adcs,
  subs/sbcs: the carry kept in the flags across the loads and stores between), and, or, xor, not, neg (negs/ngcs),
  conversions between wide types (sign or zero extension) and from and to the integers, compares (eor/orr for equality,
  cmp/sbcs over every limb for the orders, signed or not), truth (orr of the limbs), and the shifts by a value (crt's Shl
  and Shr, unrolled over the result's limbs, no loop and so no poll: the count clamped to 64 L when N or more, each result
  limb its source limb, the index clamped to the register's count word and replaced by the fill outside the operand,
  or'ed with its neighbour's bits by A64's shifts modulo 64 and the `(x << 1) << ~n` trick). Mul, division and remainder
  stay their steps (CR12-P29).
- **Far registers.** A function with many registers at a wide stride puts some past 32,760 bytes, out of an ldr's reach:
  area! moves x17 by the 4 KiB pages that bring them within it (`add x17, x17, #P, lsl 12`), and a template's registers of
  another page get a temporary of their own; the offsets are bounded at 16 MiB.
- **Yields** (CR12-P28, P23 (b) taken): a yield of a type of at most S-1 limbs is the area's copy (S words); of more limbs, or
  of no known type on amd64, a copy exit (`x CODE wcopy -1 RESUME wcopy wIN/OUT`): Go makes the source register from the
  area when it holds it, copies Go's value into the result's register and writes it back to the area; counted as a step.
  On arm64 a yield of no known type (a call's result) copies the area's words when its count is not 0, else takes the copy
  exit. The loader refuses a copy exit whose registers are not the frame's.
- **native-sample.c's `bigs` and `bigq`**: `_BitInt(256)`, `unsigned _BitInt(200)` and `_BitInt(130)` in loops: constants,
  globals' loads and stores, add, sub, xor, not, neg, the compares, truth, conversions between the three and to `long`, and
  a conditional yield; `bigq` (ctl `XQ`) the carries of 256-bit sums and shifts by 64, 70, 128 and 192. Both native (stride
  5), their one step a multiplication.
- **Controls.** `emit --wide-nocarry` (the limbs added and subtracted without their carries): the judge rejects the run
  (XQ: 0 against 119). The wrong word of `ngcs`: refused by the decoder. Before the change (08:12:30 UTC, cc2ee9bd9's
  emitter) native-sample had 76 static steps and `bigs` was refused (its 256-bit yield); after (08:12:36) 10 steps, 0
  refused.
- **Probes** (`.tmp/w737/sf/`): `bigstress.c` (4000 rounds of every operation above over random 256-, 200-, 130- and 193-bit
  values, a call's result yielded among them) and `shstress.c` (3000 rounds of Shl and Shr over 130-, 200-, 256- and 575-bit
  values, signed and unsigned, by counts up to 700, multiples of 64 among them): native as the evaluator, byte for byte
  (the first version of the shifts addressed its loads through x17, the area's base, and stored the result elsewhere:
  shstress's judge rejected it at 09:04:00 UTC; fixed, it passed at 09:04:34); `hugestress.c` (`_BitInt(1500)`,
  more limbs than the stride's 16: its yields the copy exit, 80 run); `far.c` (a function of 2104 operations over 575-bit
  values, 2907 page moves): refused at cc2ee9bd9 (08:40:41 UTC), native with no static step after (08:41:00), its output
  the evaluator's.

### 18.3 setjmp (CR12-P30)

CR4a lowers setjmp as `dc.prompt` and `dc.capture` (ci's `SjBody` and `SjStmt`): longjmp is a Go panic that `SjBody`
recovers around its body, not an abort of the flat dialect that a native body could take as an exit. A panic cannot pass
the native code's frames (CR12-P2 (a): Go's unwinder does not know them), so the unit stays refused by name, with that
reason in the image (CR12-P22 unchanged): one unit of CR4a.

### 18.4 The proofs

As §16.9 (a snapshot of the working tree, two threads, judged against CR3's evaluator; "units" native and refused,
"steps" the operations native units run as their steps, as emitted, static): every run as the evaluator, 0 differ.

| item (state) | the eight | torture's 62 | CR4a's 23 |
|---|---|---|---|
| before (cc2ee9bd9) | 2749, 0; 333 steps | 8697, 0; 10 | 8415, 6; 1793 |
| long double and the stride (no page moves, no shifts) | 2749, 0; 2 | 8697, 0; 0 | 8418, 3; 349 |
| far registers by pages | 2749, 0; 2 | 8697, 0; 0 | 8420, 1; 412 |
| the shifts (as committed) | 2749, 0; 2 | 8697, 0; 0 | 8420, 1; 19 |

Each cell: units native, refused; steps. The second row's CR4a kept 327 operations as steps for "a wide register too
far" and refused two units by a yield there; the page moves make them native, and their units bring their own shifts
(388 `.Shr`, 5 `.Shl`), which the last row takes. What stays: the eight's 2 (a division and a remainder of more than 128
bits), CR4a's 19 (16 products over 128 bits, `ci/WDiv` 2, va_pack_len 1) and its one unit refused by setjmp (§18.3).
Times (UTC): before 07:52:19 to 08:06:33 (native-sample 07:50:46 to 07:52:19, 67 judged, 0 failed); the second row
08:18:16 to 08:35:36; the third 08:41:51 to 08:59:42; the last 09:05:09 to 09:22:23. The logs and tables are in the
worktree's `.tmp/w737/proof-{base,c12,c12b,c12c}/`.

The checks on the final tree (09:23:58 to 09:29:27 UTC, the worktree's `.tmp/w737/checks/`), 0 failed in each:
native-sample 73 judged (§16.9's 67, then the rows `ldops` and `bigs`, the controls `x87-trunc` and `wide-nocarry`, the
wrong words of `br x15` and `ngcs`); `native-sample --isa amd64 --decode-only` 35 judged; check: 9 samples, 2 pairs, 46
controls; enc: 61 checks; flat-sample 5; flat-compile-sample 4; c-sample 20; cstruct-sample 13 rows; and the essential
gate's steps that need no build (makefile, markers, claude-md, records-check, provenance, caches-table, reap, crops-score,
repr-java-closure, jrt-derive, arm64-host).

### 18.5 Decisions (CR12-P25 to CR12-P31; none ruled; each carried as recommended)

> **CR12-P25. Long double's add, sub and mul on arm64** (P18 (a) revisited for x87's format). (a) Native calls of routines
> the image carries, crt's fast paths in A64, one copy a function after its body, the slow path the operation's step, as
> built; (b) the same code inline at each site (a routine's words at every operation); (c) one copy an image, called across functions
> (a new kind of line, and checkPolls and the loader's branch checks extended past a function's words). **Recommendation:
> (a)**: the code is checked as every word of a function is, and a function pays only for the routines it calls.
> **Carried: (a).**

> **CR12-P26. crt's floating state in native code.** (a) The context's words 27 and 28 the addresses of `FFlags` and
> `RoundMode`: the routines read the mode (not to nearest: the step) and or FE_INEXACT into the flags, as built; (b) every
> routine's result its step when the flags would change (most products); (c) the mode and flags passed at each exit.
> **Recommendation: (a)**: two words of data, and crt's state is the one the evaluator reads. **Carried: (a).**

> **CR12-P27. Where a value of more than 128 bits lives.** (a) The area, a register taking the function's stride (its
> largest type's limbs and their count, up to 16 limbs), as built; (b) a second area of variable size, a register's words
> found through a table; (c) Go's registers only, every operation its step (as before). **Recommendation: (a)**: §16.1's
> area and lists unchanged in kind, one more field on the `fn` line, Go's code a stride for a 3. **Carried: (a).**

> **CR12-P28. The yields the area cannot hold** (P23 (b) taken). (a) A copy exit, counted as a step, as built; (b) the unit
> refused (P23 (a), as before). **Recommendation: (a)**: one exit instead of a whole unit on the evaluator. **Carried:
> (a).**

> **CR12-P29. Mul, division and remainder over more than 128 bits.** (a) Their steps, as built (the shifts, 393 of CR4a's
> steps once its units over 128 bits were native, are templates, §18.2); (b) templates (a schoolbook product over the
> limbs, L² umulh/madd pairs); (c) routines as P25's. **Recommendation: (a)** now: CR4a has 16 products and 2 divisions
> of these types, and crt's code is exact. **Carried: (a).**

> **CR12-P30. setjmp.** (a) Refused by name, P22's reason in the image, as built; (b) longjmp an exit that unwinds natively
> called frames (none may lie between the prompt and the abort: a function with a prompt gets no native call); (c) a
> lowering to an abort of the flat dialect (a change of the dialect, outside this queue). **Recommendation: (a)**: one unit
> of CR4a, and (c) is the dialect's to decide. **Carried: (a).**

> **CR12-P31. `_Float128`'s arithmetic.** (a) Its step (crt's big.Int code), as built; (b) a binary128 routine written for
> native code (113-bit significands in two limbs), judged by runs alone since crt has no fast path to follow.
> **Recommendation: (a)**: every mul, add, sub and conversion among CR4a's steps was x87's. **Carried: (a).**

### 18.6 What runs only on amd64 (the main host)

amd64's templates are unchanged (A13: the wide class its steps); what changes there is shared: the context's 29 words, the
`fn` line's stride (always 3 on amd64), the copy exit (a yield of more than 128 bits or of no known type, refused before,
now an exit: its first runs are amd64's), and native-sample's new functions (`ldops`, `ldround`, `bigs`, `bigq`; on amd64
their wide operations are steps and `bigs`'s two yields copy exits). Owed: `bin/core-kernel native-sample` (the new rows
`ldops` and `bigs` accept amd64's steps), `native --only LIST8`, `native --only TORTURE62` and `native --cstruct --corpus
ci-run`, and `native-sample --isa amd64 --decode-only` (also checked here).

### 18.7 Review 775's findings fixed (queue 737's author)

Review 775 (a non-author's, of 737 merged with 756 at 68b9fea03) found no H and six M. Fixed here, on
cr12-arm64-756-on-737-1218: M1, M5, M3 and M2, and L5 (§18.1 cited CR12-P28 for `_Float128`'s arithmetic; P31 is meant).
M4 (crt's NaN results are the default NaN, an x87's the operand's) and M6 (ci's setjmp inside a loop restarts the loop)
are left for a later task.

- **A correction of 737's record (L6).** The queue's report said that a NaN or an infinity in the truncation to an integer
  takes the slow exit; it does not: the inline code gives 0 there, as crt's `qtrunc` does and as §18.1 says.
- **M1: native-sample's "control unsupported" on amd64.** With `--without bin --no-fallback` amd64 refuses every unit with a
  wide operation by "the wide class on amd64 is its step" (CR12-A13) before any num.int: at 12:25:04 UTC, 36 refused, 10 of
  them so (wmask127, ldround, fctl, ldops, bigs, bigq, ctl, ldh, wides, wbench). The row accepts exactly those refusals on
  amd64 and names them; on arm64 it is as before.
- **M5: the routines' rounding-mode test and FE_INEXACT.** `test/core/kernel/native-fenv.c`, built with musl (bin/ci's
  fesetround, feclearexcept and fetestexcept are crt's RoundMode and FFlags) into native-fenv.nodes and native-fenv.core:
  long double's add, sub and mul under the four modes, FE_INEXACT read after each, its status a hash of every value and
  flag. native-sample runs it natively against the evaluator (12:28:20 UTC: status 59 both; main native, its 320 dynamic
  num.int the slow paths of the three modes not to nearest and the divisions). Its controls, emit flags: `--x87-any-mode`
  (the routines' RoundMode test left out: status 39 against 59, 12:28:24) and `--x87-no-inexact` (their FE_INEXACT left
  out: 179 against 59, 12:28:27), each rejected by the judge.
- **M3: x87 pseudo-denormals compared by their bits.** An x87 scales exponent 0 as exponent 1, so a pseudo-denormal (exponent
  0, integer bit 1) equals the normal of exponent 1 with its significand. crt's `qmag` and the inline key now take
  max(exponent, 1) for a significand not 0 (a denormal's order is unchanged; zero's key stays 0, so +0 = -0). Review 775's
  ldt.c: `010 010` before (`pd == mn`, `pd5 > mn` false); at 12:26:29 UTC the new inline compare against the old crt
  (flatrun not rebuilt) disagreed, native `100 001`, the evaluator `010 010`; after flatrun's rebuild with the new crt
  (12:29:43), SAME at 12:30:15, `100 001`, as an x87. ldx.c changes in its two lines of pd5 against the minimum normal
  (12:30:31, SAME). A Go test of crt's printed `qmag`/`Cmp`/`CmpOp` (10 orders, 6 compares, on the pinned go) passes with the
  change and fails 9 ways without it (12:27:10, 12:27:21). No C record moves: the only pseudo-denormals in gcc 15.2's
  testsuite are gcc.target/i386/builtin-issignaling-1.c's, which no record runs, and arithmetic never makes one. Stage 0
  embeds the old crt: its evaluator (bin/ci, the oracle side's node programs) keeps the old order until the main host
  rebuilds it; flatrun, built from the checkout, has the new.
- **M2: a longjmp leaked the native calls' arena.** A step's longjmp is a Go panic that unwound coreflat's Run past its
  restores of `arenaTop`; after about 12,000 a Go-entered Run had no native calls. Run now restores `arenaTop` to its base
  in a `defer`. Review 775's sjx.c (60,000 longjmps out of natively called frames, then 2,000 calls through a refused
  function): with 68b9fea03's coreflat (12:30:09 UTC) `mid` ran 17,659 calls as steps and `leaf2` was entered 16,000 times
  from Go; with the defer (12:29:48) 1 and 1; the output the evaluator's in both.


## 19. CR12's next slice (queue 805): setjmp natively, the wide class's division, conversions out of range, as built

A branch from fef1ca195. Three things: setjmp and longjmp in native code (P30 (b) built, CR12-P32), the operations
native-sample's units still ran as their steps counted by kind with the largest kinds taken into native code (CR12-P33 to
P35), and amd64 kept as it was (its decode-only check at its count).

### 19.1 setjmp and longjmp (CR12-P32)

The premise of P22 and P30 was that a longjmp, a Go panic, would have to pass native frames. It does not: native code is
never on Go's stack when a step runs. The code returns to Go with an exit code and Go runs the step (coreflat's
`nativeBody.Run`), and a natively called frame is the arena's, not the machine stack's (§15). So a longjmp from a natively
called frame already unwound correctly, with the arena's top restored by review 775's M2 defer (§18.7). A run before this
queue showed it: native-sample's new `sjs` was refused by dc.prompt, while `sjthrow` (native, its longjmps 3 steps in a
natively called frame) and `sjleaf` (entered from Go 5 times) ran natively (20:19:53 UTC, statuses 48 and 125 as the
evaluator's). What blocked the prompt's function was the re-entry: after a longjmp, ci's `SjBody` enters its body again at
the setjmp statement's label, and native code had no entry there.

- **The emitter** (arbace/kernel/native.ae). `dc.prompt` emits its region. `dc.capture` defines a label before its region
  and records it as an `sj` exit, `x CODE sj OP RESUME dc.capture`. This exit is never taken: it names where Go enters the
  code again. A function with either has no native entry (`callee-frame`), so it is always entered from Go. A prompt or
  capture in a value region, or in a natively callable function, stays refused by name.
- **The loader** (go/arbace/coreflat/native.ae). `ParseNative` reads the kind `sj`. `attach` maps each capture's label
  (the `dc.capture`'s `:label`, ci's `SjStmt.Code`) to its resume offset, and finds each operation's innermost capture
  (`sjLabels`, in pre-order). A function whose prompt's captures the image does not all name, or whose `sj` exit is not a
  dc.capture, is refused (its evaluator body runs).
- **The run.** A function with a prompt runs under `ci.SjRun`, the compiled path's own `SjBody`. A longjmp to a jmp_buf the
  frame set enters the code again at the capture's offset (the context's word 15, as any resume does, through the
  prologue's `br`); the region's setjmp step then returns longjmp's value (ci's `sjResume`). Before each step the frame's
  setjmp statement is set (`Frame.SjSet`) to the operation's innermost capture, as `SjStmt.Run` sets it around its region,
  so setjmp's native records the right label. Natively called frames have no prompt. The wide registers' area and the
  wide body's enter and leave span the whole activation, so a re-entry keeps them, as the evaluator's frame does. Each
  entry builds the context again, from `T.SP` as sjTry restored it.
- **The report** keeps `N entries` for activations and adds `; N longjmp entries` when there are any.
- **arm64's resume check** (`checkResumes`, new in check_a64.ae). The body's offset, and every exit's resume but a return's,
  must be a word of the function. amd64's boundary check already holds every resume to an instruction's start, sj's too.
- **The fixture.** native-sample.c's `sjs`: two setjmp statements (a switch's and an if's), longjmps from `sjthrow`
  (natively called through `sjleaf`) to either, and one from within the second's region to the first; J runs it alone.
  Before (HEAD's emitter, 20:19:53): sjs refused by dc.prompt. After (20:20:15): sjs native, `1 entries, 18 steps (core.call
  17, ...); 7 longjmp entries`, sjleaf and sjthrow called natively, status 125 as the evaluator's. native-sample's new row
  `setjmp` requires that.
- **Its control.** `emit --sj-after` puts a capture's entry after its region, so a longjmp skips its setjmp statement. The
  judge rejects it: J at status 74 against 125 (20:20:36), and the row `control sj-after`. This row and `setjmp` run on
  both ISAs, since the emitter's half is shared.
- **CR4a's one setjmp unit** (ci-run/signal-sync.c, refused in §18.4) is now native: `main` with `2 longjmp entries`,
  status 136 as the evaluator's (`bin/core-kernel native --cstruct --corpus ci-run`, 20:52:21 to 21:00:43 UTC, 23
  programs, 23 as the evaluator, 0 refused).

### 19.2 The operations still evaluated, by kind (CR12-P33 to P35)

Counted two ways: as emitted (the image's `step` rows, the templates' refusals under P6 (b)), and at run time
(native-sample's default run, the report's steps by kind, a Go entry's return left out). HEAD's emitter is fef1ca195's,
applied to the final sample; the new one is this branch's.

As emitted, on HEAD's own sample (5): `ci/WDiv` 4 (ldops 2, long double's; ctl 1, `__int128`'s; wides 1, `unsigned
__int128`'s) and a product over 128 bits 1 (bigs, P29). The largest kind was the wide class's division. On the final
sample HEAD emits 23: WDiv 16, WRem 6 (dvs's 17, ctl's 2, ldops's 2, wides's 1), Mul 1. This branch emits 1: bigs's Mul.

At run time, before → after (by kind, the whole run):

| kind | before | after |
|---|---|---|
| num.int | 486 | 101 |
| num.conv | 83 | 7 |
| core.call | 367 | 384 |
| num.cmp | 5 | 5 |
| num.float | 3 | 3 |
| flat.load, flat.store, flat.copy, flat.zero | 3, 1, 2, 1 | 3, 1, 2, 1 |

The operations each unit moved:

- **dvs** (new, queue 805): its 17 divisions and remainders of `__int128`, `unsigned __int128`, `_BitInt(100)` and
  `_BitInt(40)` are templates. num.int 473 → 90; the 90 left are the divisions the templates leave to the evaluator (a
  divisor of 2^64 or more, or of 2^32 or more with a dividend of 2^64 or more). Its core.call 80 are ldh's calls.
- **flts**: its conversions to an integer out of the range where fcvtzs and cvttsd2si agree, num.conv 74 → 0.
- **wides**: its `unsigned __int128` division (num.int 4 → 3) and two out-of-range conversions (num.conv 8 → 6).
- **ctl**: W's `w / 7` (num.int 2 → 1). The 1 left is W's `w % (x * 2^64 + 7)`, kept a step on purpose: no-wsync's control
  needs a step that reads a wide register.
- **ldops**: its two long double divisions are native calls of the routine `xdiv`. Both divide by zero here, so they still
  fail to their steps at run time (num.int 6 unchanged).
- **sjs**: refused → native (§19.1). Its core.call 17 are setjmp's and longjmp's natives, as every extern's call is.

The templates:

- **Integer division of the wide class** (arm64.ae's `gen-wide`, `ci/WDiv` and `ci/WRem` of an integer type of at most 128
  bits). It works on the magnitudes, the sign fixed after: a quotient by the operands' signs' xor, a remainder by the
  dividend's. fix! wraps signed MIN / -1 to MIN, as crt does. A divisor below 2^32 takes three udivs of 64 by 32 bits.
  One of 2^32 or more takes one udiv when the dividend's magnitude is below 2^64. A divisor of 0 goes to the step, which
  raises crt's SIGFPE.
- **x87 division** (`xdiv`, beside xadd and xmul, ending in xround). It is crt's `xdiv`: (q1, r1) and (q2, r2) as two
  128-by-64 divisions (`div128!`, Hacker's Delight's divlu: two 32-bit digits, each a udiv by the divisor's high half
  corrected at most twice, unrolled with no loop), the sticky bit r2 != 0. The slow path (zero, a denormal, an infinity, a
  NaN, a rounding mode not to nearest, a result out of range) is the step.
- **Conversions to an integer** (`gen-f2i`). Out of fcvtzs's agreeing range they produce x86's integer indefinite value,
  as crt's cvtt64 and cvtt32 do: MinInt64 or MinInt32 for a NaN or a value past the range. For u64 and p, gcc's two steps:
  2^63 or more converts x - 2^63 and flips the top bit; 2^64 or more gives 0.
- **Their probe** (.tmp/805/p/dv.c, with musl, 20:29:09 to 20:29:29 UTC): 3000 random divisions in the five integer types
  of both signs, 4000 long double divisions, and 28 doubles at every conversion's edges (±0, the 32- and 64-bit bounds
  either side, 2^63, 1.8e19, 3e19, ±inf, NaN) to each integer type. Natively, the output was the evaluator's
  (3891 bytes, digest 7c2d82b6bdb5cdec). main's steps fell from num.int 43000 and num.conv 100 (HEAD's emitter, 20:29:50,
  the same output) to num.int 16596 and num.conv 0.
- **The control** `emit --wdiv-nosign` (the signed results left unsigned): V at status 25 against 109.

What is left, largest first:

- core.call 384: ldh's 322 calls (a long double parameter: no native entry, §16), main's 35 first calls and externs, and
  ldround's 24 (ldh's).
- num.int 101: dvs's 90 large divisions, ldops's 6 x87 slow paths, wides's 3, ctl's 1 and bigs's 1.
- num.conv 7: wides's 6 and fcalls's 1, conversions that are not exact.
- num.cmp 5: long double compares with an infinity or a NaN.

The next kind to take is the calls with a wide parameter (CR12-P36).

### 19.3 The proofs

On this branch's final tree (arm64, this host; GOMAXPROCS 4):

- `bin/core-kernel native-sample`: 82 judged, 0 failed (20:41:30 to 20:43:56 UTC; again on the final tree, 21:07:03 to
  21:09:36). HEAD's snapshot (`git archive` of
  fef1ca195 with its flatrun, 20:49:28 to 20:52:13) judged 76. Its one failure there was the GC probe's row, the timing row
  that fails under load: a 2.95 s GC without the poll against 1.22 s with it, and here every process ran on 4 cores beside
  another agent's run. The six new rows are J's and V's runs, `setjmp`, `dvs`, and the controls `sj-after` and
  `wdiv-nosign`. The rows `floats`, `wides` and `ldops` now require the conversions and division natively.
- `native-sample --isa amd64 --decode-only`: 36 judged before (HEAD's snapshot, 20:37:22) and after (20:46:03); its
  native-sample 43 → 47 functions (the sample's sjs, sjleaf, sjthrow and dvs), 915 → 1082 resume offsets (sjs's two
  capture entries among them, each at an instruction's start), the templates' test unchanged (253 sites, 882 forms).
- `native-sample --isa arm64 --decode-only`: 31 judged before (20:35:37) and after (20:47:07); the templates' test 552 →
  632 sites (the division and conversion templates), the whitelist's 83 names unchanged (no new instruction kind).
- check: 10 samples, 2 pairs, 46 controls; enc: 62 checks; flat-sample 5; flat-compile-sample 4; c-sample 20;
  cstruct-sample 13 rows (21:03:22 to 21:03:48 UTC), 0 failed in each. native-sample.c regenerates its .nodes and .core
  byte for byte (`CI_NO_MUSL=1 bin/ci nodes`, then `arbace.kernel.cstruct/flat-text`), as fef1ca195's did.
- `native --cstruct --corpus ci-run` (§19.1): 23 as the evaluator; CR4a's steps 19 → 17 (16 products over 128 bits,
  va_pack_len 1; its 2 divisions now templates), its refused unit 1 → 0.

### 19.4 Decisions (CR12-P32 to CR12-P36; none ruled; each carried as recommended)

> **CR12-P32. setjmp and longjmp natively** (P22 and P30 revisited). (a) Refused by name, as before; (b) a refusal at the
> call into native code when a setjmp is live above it; (c) native frames unwound by a saved SP/FP chain on a longjmp;
> (d) a trampoline returning through each native frame; (e) the prompt's activation under ci.SjRun, re-entered at its
> capture's offset, as built. (b) to (d) answer a problem that does not exist here: no native frame is on Go's stack when a
> step raises the panic, and the arena's top is restored by its defer. **Recommendation: (e)**: two new pieces (an `sj` line
> and SjRun around the run), and the prompt's semantics are ci's own. **Carried: (e).**

> **CR12-P33. The division of the wide class's integers.** (a) Its step, as before; (b) templates on the magnitudes, a
> divisor below 2^32 by three udivs, or a dividend below 2^64 by one, the rest the step, as built; (c) a full 128-by-128
> division (normalization and Knuth's D, or 128 unrolled shift-subtract steps), no step but for zero. **Recommendation:
> (b)**: every division in native-sample and CR4a has a small divisor, and the step stays exact for the rest. **Carried:
> (b).**

> **CR12-P34. Long double's division.** (a) Its step, as before; (b) the routine `xdiv`, crt's fast path with its two
> Div64s as divlu, as built; (c) the same code inline at each site. **Recommendation: (b)**, as P25's routines.
> **Carried: (b).**

> **CR12-P35. A conversion to an integer out of fcvtzs's agreeing range** (arm64). (a) Its step, as before; (b) x86's
> integer indefinite value inline, gcc's two steps for u64, as built. **Recommendation: (b)**: crt's cvtt64 and cvtt32 are
> two constants and one subtraction. **Carried: (b).**

> **CR12-P36. The calls of a function with a wide parameter** (the largest kind left, ldh's 322). (a) Their steps, as now;
> (b) a natively called frame with its own wide area in the arena (the callee's stride, its parameters copied in by the
> caller's templates); (c) the parameter passed in two integer registers for at most 128 bits, the area only for more.
> **Recommendation: (b)** in a next slice: §16's rule that only the frame Go entered has wide registers becomes "every frame
> has its area". **Carried: (a)** in this slice.

### 19.5 What runs only on the main host (x86_64)

The emitter's setjmp half is shared, so amd64 emits sjs natively too: its capture entries pass the boundary check (§19.3).
Owed there:

- `bin/core-kernel native-sample` on amd64: the rows `setjmp` and `control sj-after` and J's and V's runs. dvs and the W
  case are the wide class's steps on amd64 (A13), so `dvs` accepts amd64's steps.
- `native --cstruct --corpus ci-run`: signal-sync's prompt natively on amd64.
- `native --only LIST8` and `native --only TORTURE62` on both ISAs: their long double programs now divide through `xdiv`
  and their wide divisions take the templates on arm64. This host can run the arm64 side but did not, since those runs are
  longer than this slice's budget.

### 19.6 Fixed (review 805)

Review 805 (a non-author's, of 1872b27cf) found no code bug: ready with fixes, one M and two L, all fixed here on
cr12-next-805-1218. Ruling, as relayed with the review's fixes: P32 (e), P33 to P35 and P36 (a) were confirmed or listed by
main.

- **M1: the division template's 2^32 threshold.**
  - **The gap:** native-sample did not guard the threshold (arm64.ae's `lsr x16, blo, #32`). dvs's divisors were below 2^32
    or powers of two (2^31, 2^35, ...), none in [2^32, 2^33) with a dividend of 2^64 or more.
  - **The new cases:** dvs now divides dividends of 2^64 or more ((2^64-1)(2^32-1), 2^128-1-i, 2^64+n) by 2^32-1 (the
    template's three udivs) and by 2^32, 2^32+1 and 2^33-1 (the step), unsigned and signed of both signs. Every quotient
    and remainder is folded whole, both limbs, into `dvh`.
  - **The mutant** (the reviewer's copy of arm64.ae with `(imm 33)`, run as a copy of the tree, never a tracked edit):
    - on fef1ca195..1872b27cf's tree, native-sample judged 82 with 0 failed (00:18:14 to 00:20:49 UTC, 2026-12-19);
    - with this fix, row V fails: status 102 on both sides, the outputs' digests differ (`dvh e2fed1e930c88eee` natively
      against `9ab0db3bf4a109a1`), 82 judged, 1 failed (00:25:22 to 00:27:59).
    - dvs's 64-bit sum is equal under the mutant. Only the whole values in dvh catch it.
- **L1: J and V were judged by a 7-bit status.**
  - **The fix:** they now print their sums (and sjlog, and dvh) through write(2), `__syscall3` (ci's native, no musl), and
    the judge's digest of the output decides. The default run prints main's sum too. The judged loop requires J's and V's
    output to be non-empty.
  - **A planted shift of 128** (sjs's and dvs's results + 128, a copy of the sample): J at status 125 and V at 102, the same
    statuses as the evaluator's, but the outputs differ (`sjs 626fd` against `6267d`, `dvs ...c266` against `...c1e6`;
    00:32:01).
- **L2:** the help text broken mid-sentence at native.ae's emit usage and bin/core-kernel's native-sample usage is rewrapped.
- **The variadic controls.** The sample's new functions (`say`, `dvmix`) reorder the image, so the wrong-word controls of
  va_start's area (`add x11, x21, #16` and its store) now take `vsecond`, which the default run did not call: two controls
  failed with no refusal. The default run now calls `vsecond` too, so either variadic function, whichever is first, is
  refused at load.
- **Regenerated byte for byte.** native-sample.nodes and .core come from the .c by `CI_NO_MUSL=1 bin/ci nodes` and then
  `arbace.kernel.cstruct/flat-text`, the same files, byte for byte (00:32:10 to 00:32:16).
- **The runs** (arm64, `taskset -c 0-3`), 0 failed in each:
  - native-sample: 82 judged (00:27:59 to 00:30:27; 49 units, the new `say` and `dvmix` among them);
  - `--isa amd64 --decode-only`: 36 judged (00:32:16 to 00:34:13; native-sample 49 functions);
  - `--isa arm64 --decode-only`: 31 judged (00:34:13 to 00:35:11);
  - check: 10 samples, 2 pairs, 46 controls (00:35:11 to 00:35:13).
- **Owed on the main host (amd64):** `bin/core-kernel native-sample` (J's, V's and the default run's printed lines; dvs's
  new divisions are the wide class's steps there), and `--isa amd64 --decode-only`. This host ran the latter.

## 20. CR12-P36 (queue 819): every natively called frame its own wide area, as built

Branch `cr12-p36-819-1219` from 774eb6537 (queue 814's tip, which holds 805's 7eaa44cc2). P36 (b) is built as §19.4
recommended it; it and the two decisions below (P37, P38) are carried as recommended, none ruled.

### 20.1 The rule (§16.1 and §16.2 revised)

- **Every frame has its area.** §16.1's "a natively called frame has no wide register (a function with one gets no native
  entry)" no longer holds. A natively called frame's wide registers live in the arena after its float slots: the record,
  the integer slots, the float slots, then NW registers of the function's stride (§18.2) each. The context's word 26 is the
  current frame's area, as word 25 is its float slots.
- **The record has seven words.** The caller saves its word 26 in the record's seventh word (offset 48) and sets word 26 to
  the callee's area; the native return restores it, before the float slots' word (amd64's fixed templates before `jmp *%rcx`
  are kept: the call's last store is still the arena's or the float slots', the return's the float slots'). `nativeFrames`
  reads the seven words.
- **Who gets a native entry** (`callee-frame`), besides §15's and §16.2's rules:
  - a parameter is a slot, or a wide type's in memory (ci's Param of kind m, Wide: `[:mem OFF TYPE]`) of at most two limbs
    and 4, 8 or 16 bytes;
  - wide values are allowed when every wide type the function names (`fn-wlimbs`: the `:ty` and `:from` of its wide
    operations) fits the ISA's stride (arm64 up to 16 limbs, amd64 2: its wide class is its steps, CR12-A13);
  - a wide return only of a type known to have at most two limbs: the `:ty` of the returned value's operation, or of a value
    operation's yields when they agree. A call's result returned as it is has no known type, so such a function keeps no
    native entry (P38);
  - its arena frame at most 1 MiB.
- **The call.** A wide operand goes into the callee's C frame at its base plus OFF, as ci's Call stores it (crt's
  `StoreWide`: the top limb fixed by crt's rule, a one-limb type of 16 bytes extended by its sign or by zero). It is taken
  from the caller's area when the register's count is the type's limbs; otherwise the call is its evaluator step (the slow
  path: nothing has changed then but bytes below the C stack's pointer). The store goes through the windows as any store does.
- **The return.** A wide result's two limbs and its count (arm64: x0, x1, x2; amd64: RAX, R8, R9) go into the caller's register,
  at the caller's stride.
- **The image.** The `fn` line's eleventh field is NW, written when a function with a native entry has wide registers (the
  tenth, the stride, is then always written). The loader refuses a function whose wide registers differ from the image's.
- **The image's format** (review 819's L1). The header is `arbace-native 3 arm64` or `arbace-native 4 amd64` (1 and 2
  before: a native call's record of six words). The loader refuses an image of format 1 or 2 by name ("an image of an
  earlier format"), where it misread the six-word records before (an index out of range). An older flatrun refuses a new
  image by its header in the same way ("not an image of arm64 (arbace-native 1) or amd64 (arbace-native 2)").
- **Go's side** (coreflat):
  - A nested exit whose step reads or writes wide registers takes the innermost frame's area from word 26 (WStride × NW words).
  - It takes Go's registers of that frame from `nwide`, keyed by the area's address. `nwide` holds a value the area cannot (its
    count 0: more limbs than the stride, a call's result of no known type) across the frame's exits (P37), as `wfr` keeps
    the frame Go entered's.
  - `wfr` maps the step's frame to those registers while the step runs. A wide yield's copy (§18.2) works the same way.
  - That entry is deleted on every way out of the step (review 819's M1). A longjmp is a Go panic: it unwound past the
    delete after the step, and `wfr` kept one entry a longjmp (native-wframes L 480: a live heap of 121 MB against 27). The
    pending frame is now a local of the activation, deleted by its deferred cleanup (the one that restores the arena's top)
    as well as after the step. A core.return's step (`Ret`) is never nested: the native return takes that exit only in the
    frame Go entered, so it held no entry.
  - `nwide`'s entries are not deleted when the frame returns. They are bounded by the arena's addresses (at most one an area,
    each NW values), and a native return does not pass through Go: deleting them would need a walk of the map at each
    activation's end. Review 819's reuse probe (native-wheld at three sizes) kept the maximum RSS between 53 and 58 MB, and
    native-wframes R and L leave the live heap flat. Kept as built.
  - The panics "a wide register in a natively called frame" and "a wide copy in a natively called frame" are gone.
- **The native entry does not zero the area.** Every register is written before it is read. A count left by an earlier
  activation at the same address is overwritten or never read: `wsyncIn` reads only the step's operands, and `nwide` matters
  only for a count of 0 written in this activation.
- **Varargs, function pointers, aggregates.** A variadic function still has no native entry, so its calls are their steps,
  as 805 left them; its body runs natively from Go, `va_arg` of a long double included (a step). A call through a pointer
  (`core.call-indirect`) is still its exit. A struct passed by value (`[:mem OFF "" SIZE]`) keeps the function without a
  native entry; a struct by pointer is a slot. (Queue 832 makes each a native call when the callee has a native entry, by
  ci's convention: §21.)

### 20.2 What it gives (native-sample, arm64)

The default run's operations evaluated, by kind (`flatrun --native-report`, core.return's returns to Go left out):

| | core.call | num.int | num.cmp | num.conv | num.float | flat.load | flat.store | flat.copy | flat.zero |
|---|---|---|---|---|---|---|---|---|---|
| 774eb6537, its sample | 435 | 146 | 5 | 7 | 3 | 4 | 1 | 2 | 1 |
| 774eb6537, this sample | 597 | 166 | 14 | 7 | 3 | 6 | 1 | 2 | 1 |
| this branch | 90 | 166 | 14 | 7 | 3 | 6 | 1 | 2 | 1 |

- **By unit** (this sample, base → branch): ldops's core.call 218 → 1 (ldh's first call, Go's); ldround 24 → 0; dvs's 128
  → 1 (dvmix's `unsigned __int128` parameter); ldfact 36 → 0; ldchain 71 → 1; ldcalls 36 → 3.
  - ldh had 362 entries from Go (each call its step). Now it has 1, and the rest are native calls.
  - V's run: core.call 132 → 6.
- **What is left.** main's 38 first calls, sjs's 17, w256via's 18 (calls of w256mk, whose `_BitInt(256)` result has four
  limbs, and of w256h, whose `_BitInt(256)` parameter has four), fcalls's 4 and sjthrow's 4.
- **The new fixture `ldcalls`** (native-sample.c; the .nodes and .core regenerated, §20.6) covers:
  - ldh's long double parameter;
  - ldfact's long double result (recursive);
  - ldchain's recursion through natively called frames with a long double parameter;
  - lddiv's division by zero: xdiv's and the compares' slow paths, steps in natively called frames (18 nested);
  - w256via, natively called, which holds a `_BitInt(256)` call result its stride-3 area cannot: Go keeps it in `nwide`
    between the call of w256mk and the call of w256h (16 nested steps).

### 20.3 The probes (test/core/kernel/native-w*.c, committed after review 819)

Queue 819's probe and three of review 819's are fixtures (each `.c`, `.nodes`, `.core`, and `.out`, the evaluator's output),
run by native-sample on the evaluator (against the `.out` and its status) and natively (against the evaluator):

- native-wcalls (queue 819's probe, below; status 33);
- native-wframes (review 819's p2, C17): wide parameters and results of every kind (long double, `__float128`,
  `_BitInt(128)`, signed `_BitInt(100)`, `_BitInt(129)` stepped, `__int128` with long double), wide returns (r100, r128,
  rsel and rdiv; r256, rll and rcall without a native entry), 25 mixed parameters, unprototyped calls, and a longjmp out of
  natively called frames (status 0); `L N` is M1's leak loop, `R N` the reuse loop;
- native-wheld (review 819's p4): a `_BitInt(256)` call result Go holds in frames of stride 3 across nested native calls at
  reused addresses, 1500 deep; ldr, a call's result returned (no native entry, P38's note) (status 57);
- native-wlimbs (review 819's p5, C17): the limb-count rule, k65's and ku's slow paths, kq's four 2-limb types native
  (status 52).

native-wcalls is a C program of long double calls, run on ci (`flatrun --nodes`), the evaluator and natively (arm64), each
printing the same 252 bytes:
- lfact: a long double result, recursive;
- ldeep: a long double parameter, 1500 frames deep;
- mix: double, long double, float, int and long double parameters, a long double result;
- outer → middle → inner: a chain of natively called frames whose innermost steps (a division by zero, an infinity, a NaN)
  run in natively called frames;
- structs holding long doubles: by pointer (pnorm, native) and by value (pval, its steps);
- calls through function pointers (twice, third: core.call-indirect, their exits);
- vsum: `va_arg` of long double (variadic: its calls are steps);
- `unsigned __int128` with long double parameters (h128, native), a `_BitInt(256)` parameter (h256, its steps), and a
  `_BitInt(256)` call result held by Go (via256).

Its core.call steps went from 2236 on 774eb6537 to 95.

### 20.4 The controls

- **Required: `emit --no-warea`**, a frame that skips its own wide area (the callee's wide registers left in its caller's
  area). native-sample's row `control no-warea` rejects it: status 101 against the evaluator's 95, and the output differs (since
  2026-12-23 over native-wcalls, its line lfact: on amd64 native-sample's run ends in a Go panic, which is no wrong result). In
  the probe, lfact's and outer's lines differ.
- **`nwide` taken out** (review 819's L2, committed): `flatrun --native-nwide off` (coreflat's `NativeNwide`) gives each exit
  fresh registers, so a value Go holds is lost. native-sample's rows: `control no-nwide`, the default run's (status 88,
  output 598f82e1e77b, against 95 and 29f792cd7dc9), and `control no-nwide native-wheld` (both lines differ).
- **The leak** (review 819's M1): the row `leak native-wframes L 120` wants the run as the evaluator's and the live heap after
  the last collection (`GODEBUG=gctrace=1`) at L 480 within 8 MB of L 120's. Before the fix: 48 MB and 121 MB; after: 27 and
  26. The maximum RSS, which the collector's pacing moves by tens of MB from run to run (57.7 to 97.5 MB at L 480 after the
  fix, over three runs), is printed, not judged.
- **An image of the earlier format** (review 819's L1): decode-only's row `control old-format` gives native-sample's image the
  header of format 1 (arm64) or 2 (amd64); `flatrun --native-check` must refuse it by name (status 70). 000124dae's flatrun
  takes it (status 0); images of 774eb6537's emitter (review 819's ldc and p4) are refused by name.
- **Wrong words of the record's seventh word**, the call's store and the return's load (`str`/`ldr x17, [x27, #48]`): each is
  refused by the decoder (native-sample's wrong-word rows).
- **Failing first.** The row `wide calls` (ldh, ldfact and ldchain entered from Go once; ldchain, lddiv and w256via with
  nested steps; ldops's core.call 1) fails on 774eb6537's emitter and flatrun with this sample: ldh 362 entries, ldfact 45,
  ldchain 31, no nested step, ldops's core.call 218. It passes on this branch.
- **Changed with the image.** native-sample's row `bigs` reads the stride as the tenth field, now that a function with a
  native entry and wide registers has an eleventh.

### 20.5 Decisions (CR12-P36 to CR12-P38; ruled as recommended, the user, 2026-12-19, decision 43)

> **CR12-P36** (§19.4). (a) No native entry for a function with wide values: its calls stay their evaluator steps. Queue
> 805 carried (a), and main's note on 805 records it as ruled, "steps for now". (b) Every natively called frame has its own
> wide area in the arena, its wide parameters stored by the caller's template, its wide result returned in registers, as
> built here. (c) The parameters in two integer registers: it would not remove the area, since the callee's own wide values
> need one. **Recommendation: (b)**: on native-sample (§20.2) (a) costs 597 core.call steps of the default run against (b)'s
> 90, and every call of ldh 362 entries from Go against 1. **(b) supersedes (a) by the user's word (decision 43,
> 2026-12-19): ruled (b).**

> **CR12-P37. A wide value a natively called frame's area cannot hold** (a call's result of more limbs than the function's
> stride). (a) No native entry for a function that may hold one. A call's result has no known type, so this excludes
> nearly every function that calls one returning a wide value. (b) Go holds it by the area's address (`nwide`), across the
> frame's exits, as built. (c) The stride of the widest type in the unit for every function. **Recommendation: (b)**: the
> evaluator's semantics, at the cost of one map lookup per nested exit with wide operands. **Ruled: (b)** (the user, 2026-12-19).

> **CR12-P38. A wide result across a native return.** (a) Two limbs and the count in registers, for a type known to have at
> most two limbs, as built. (b) The register's words copied whole into the caller's area, at any stride. (c) As (a), the
> type of a call's result returned as it is taken from the callee's own declared return type (its `wrets`), so that a
> function such as native-wheld's `ldr` (`return d ? ldr(...) : x`: 120 entries, 200 steps, every recursive call a step)
> gets a native entry (review 819's note). **Recommendation: (a)**: every long double, `__int128` and `_Float128` result.
> (b) adds a copy loop at every return for types that §18.2's templates mostly leave to steps; (c) is (a) extended, left for
> a later queue. **Ruled: (a)** (the user, 2026-12-19).

### 20.6 The proofs

On this branch, arm64 (this host, GOMAXPROCS 4):

- `bin/core-kernel native-sample`: **86 judged, 0 failed** (08:52:24 to 08:55:26 UTC; 56 of 56 units native). The 82
  rows of 774eb6537 plus `wide calls`, `control no-warea` and the two wrong-word rows of the record's seventh word. Before,
  on 774eb6537: 82 judged, 0 failed (08:21:52 to 08:24:25).
- `--isa arm64 --decode-only`: 31 judged, 0 failed (08:55:26 to 08:56:30). native-sample is 50186 words in 56 functions,
  and the templates' test has 676 sites. 774eb6537 had 43459 words in 49 functions and 649 sites. The whitelist's 83 names
  are unchanged: no new instruction kind.
- `--isa amd64 --decode-only`: 36 judged, 0 failed (08:56:30 to 08:58:23).
  - native-sample's 56 functions pass the loader's amd64 check: 28402 instructions, 48 entry polls, and 286 indirect jumps,
    all in their fixed templates. 774eb6537 had 49 functions, 23431 instructions and 33 entry polls.
  - The templates' test has 284 sites and 904 forms (774eb6537: 253 and 882), each decoded and in the
    whitelist. The probe's amd64 image passes the same check: 20 functions.
- `native --cstruct --corpus ci-run` (CR4a's corpus, now 30 programs): 30 as the evaluator, 0 differ, 0 refused, 10890
  units native (08:42 to 08:52:01; the tree then differed from the final one only in comments and a local's name in
  native.ae).
- check (10 samples, 2 pairs, 46 controls), enc (62), flat-sample (5), flat-compile-sample (4), c-sample (20),
  cstruct-sample: 0 failed in each (08:45:43 to 08:46:04).
- native-sample.c regenerates its .nodes and .core byte for byte (`CI_NO_MUSL=1 bin/ci nodes`, then
  `arbace.kernel.cstruct/flat-text`).
  - At 774eb6537 the .nodes did not regenerate: queue 814's a6d8da1a8 (long double constants folded in x87's format) makes
    `ldh(1e-4930L * 1e-10L)`'s argument the denormal `0x663278e62` where the committed file had `0x0`.
  - This regeneration takes it.
- reap (72 cells, 0 problems) and crops-score (`--judge --strict`, 0 problems) do not move.

After review 819's fixes (M1, L1, L2, L3 and the probes committed), arm64:

- `bin/core-kernel native-sample`: **93 judged, 0 failed** (09:46:22 to 09:49:19 UTC): the 86 above, `control no-nwide`, the
  four probes against their `.out`, `control no-nwide native-wheld` and `leak native-wframes L 120` (live heap 27 MB at L
  120 and at L 480).
- `--decode-only`: arm64 36 judged, 0 failed (09:49:43 to 09:50:55); amd64 41 judged, 0 failed (09:50:55 to 09:53:05). Each
  adds the four probes' images checked by `flatrun --native-check` (amd64: native-wcalls 5849 instructions, native-wframes
  7546, native-wheld 2282, native-wlimbs 2139, all passed) and `control old-format`.
- Failing first, on 000124dae's flatrun: the leak row's live heap 48 MB at L 120 and 121 MB at L 480; `control old-format`'s
  image taken (status 0, 28 functions passed). The two no-nwide rows fail with `--native-nwide on` (each run the
  evaluator's).
- `native --cstruct --corpus ci-run` (CORE_KERNEL_THREADS=3): 30 programs, 30 as the evaluator, 0 differ, 10890 units
  native, 0 refused (09:53:21 to 10:02:31; no file it reads edited meanwhile).
- check (14 samples: the four probes' `.core` read and printed back byte for byte), enc (66), flat-sample (5),
  flat-compile-sample (4), c-sample (20), cstruct-sample: 0 failed in each (09:53:21 to 09:53:44).

### 20.7 What runs only on the main host (x86_64)

amd64's side is built (the call's wide operands, the record's seventh word, the wide area's context word, the wide return)
and checked here only as text, by the loader's amd64 check. Owed there:

- `bin/core-kernel native-sample` on amd64: the rows `wide calls`, `control no-warea` and `control no-nwide`, the default
  run's and V's printed lines. On amd64, ldh, ldfact, ldchain and w256via keep their wide operations as steps (CR12-A13), now
  in natively called frames.
- The same command's probe rows: native-wcalls, native-wframes, native-wheld and native-wlimbs (test/core/kernel/, each
  against its `.out` and natively against the evaluator), `control no-nwide native-wheld`, and `leak native-wframes L 120`
  (by hand: `flatrun --native IMG test/core/kernel/native-wframes.core L 120` against the evaluator's run, IMG emitted by
  `arbace.kernel.native emit test/core/kernel/native-wframes.core IMG --isa amd64`).
- `bin/core-kernel native --cstruct --corpus ci-run` on amd64.
- As §19.5: `native --only LIST8` and `native --only TORTURE62` on both ISAs.

## 21. CR12's next slice (queue 832): structs by value, calls through pointers and variadic calls on the native path, as built

Branch `cr12-next-832-1219` from 651ff818d (queue 819's tip with its review's fixes and §20.5's rulings). The three kinds 819
left stepping (§20.1, "Varargs, function pointers, aggregates") are native calls now when the callee has a native entry.

### 21.1 Which convention: ci's, not the platform's (CR12-P40)

The brief asked for each ISA's C ABI: SysV amd64's classification and AAPCS64's composites, HFAs and va_list. The native path
has no use for either, and must not take one:

- **A native call is a call between two of ci's frames.** The caller writes the callee's integer and float slots in the
  arena and its memory parameters in its C frame on ci's C stack (§15.2, §20.1), as ci's Call (go/arbace/ci/prog.ae) and
  Enter (aot.ae) lay them out. No native code calls code another compiler built, and none is called by it. The one
  foreign convention met is Go's ABIInternal, at the entry from Go: `entryAt` (coreflat/native_linux.ae) calls the image
  through a Go function value, the context's address in R0 (RAX), the exit code back in R0 (RAX), x18, x28 to x30 and sp
  (RSP, RBP, R14 and X15) kept. It is Go's, not C's, and no argument crosses it: the parameters are in ci's frames.
- **The evaluator's steps read the same frames.** Any step in a natively called frame (Go's `nativeFrames` builds ci.Frames
  over the arena and the C stack) and every function entered from Go read parameters where ci's Call put them: an
  aggregate's bytes at its Param's Off, the hidden result's address in integer slot 0, the varargs in the area above the
  frame, the va_list as a pointer to the next one. A native call that placed them by the psABI's or AAPCS64's rules would
  give the steps another layout than they read; every run must equal ci's.
- **So the rules built are ci's.** Each platform rule the brief named has its ci counterpart, which is what the templates
  implement and the controls (§21.5) break:

| the platform's rule (cited) | ci's rule (built) |
|---|---|
| SysV psABI (gitlab.com/x86-psABIs/x86-64-ABI, the edition doc/cpp/CODEGEN.md cites), §3.2.3 "Parameter Passing": each eightbyte of an aggregate classified INTEGER, SSE or MEMORY, MEMORY when it is larger than two eightbytes (16 bytes); INTEGER eightbytes in rdi, rsi, rdx, rcx, r8, r9, SSE in xmm0-xmm7 | ci's `Param{K: 'm', T: "", Off, Size}`: every aggregate, whatever its size and members, copied whole (`Mem.Move`) into the callee's C frame at Off. No class, no register: `agg-arg!` copies Size bytes from the operand's address to the callee's base + Off |
| psABI §3.2.3, "Returning of Values": a MEMORY-class result's storage provided by the caller, its address passed in %rdi as a hidden first argument and returned in %rax | ci's `CallSpec{SRet, SOff}`: the caller's frame base + SOff passed as the hidden first argument (the callee's integer slot 0, `RetM`'s `slot`), the result copied there by `RetM`, which returns that address (as rax); built as the plan's `:sret` entry and `return!`'s `[:m ...]` |
| AAPCS64 (github.com/ARM-software/abi-aa, aapcs64.rst, release 2026Q3), §6.8.2 "Parameter passing rules": B.3 an HFA or HVA used unmodified; B.4 a composite larger than 16 bytes copied to memory and replaced by a pointer; C.2 an HFA/HVA in v registers when NSRN + its members ≤ 8; C.12 a composite in consecutive x registers when its double-words fit 8 - NGRN; §5.10.5 "Homogeneous Aggregates" (at most four members) | the same `Param{K: 'm'}` copy: no HFA count, no x/v registers, no copy-and-pointer for large ones (ci copies any size into the frame) |
| AAPCS64 §6.9 "Result return": the address of the result's memory passed in x8 (§6.1.1, Table 2: r8, the indirect result location register) | ci's hidden first argument in integer slot 0, as on amd64 |
| psABI §3.5.7 "Variable Argument Lists": va_list a structure of gp_offset, fp_offset, overflow_arg_area and reg_save_area over the register save area | ci's `__builtin_va_list` a pointer to the next argument (doc/c/SPEC.md §7.9; ci's `VaArg`, `VaStart`): the arguments past the parameters written by `writeVarArg` above the callee's frame (VA = base + the frame's size rounded to 16), 8 bytes each (an integer's, a double's bits, a wide value's limbs), an aggregate its size rounded to 8; since c-va-align-1224 one aligned at 16 bytes or more at the next multiple of its alignment, VA a multiple of the greatest (`va-layout`; native-va-align.c, its controls va-unaligned and va-base16) |
| AAPCS64 §6.8.1 "Variadic subroutines" and §14 "APPENDIX Variable argument lists" (§14.1 "Register save areas", §14.2 "The va_list type"; §10.1.5 "Definition of va_list": `__stack`, `__gr_top`, `__vr_top`, `__gr_offs`, `__vr_offs`) | the same pointer and area as on amd64 |

- **Which arm64.** The native path runs on Linux only (coreflat's native_other.ae: "native code needs linux on arm64 or
  amd64"), so its arm64 is AAPCS64's Linux variant, not Apple's (whose va_list is a plain pointer to 8-byte stack slots,
  by Apple's "Writing ARM64 code for Apple platforms"; not re-read for this slice: the page did not render to the
  fetcher). ci's own va_list happens to have Apple's shape on both ISAs.
- **The citations** of AAPCS64 were read in aapcs64.rst at release 2026Q3 (its section numbers as GitHub renders them). The
  psABI's §3.2.3 and §3.5.7 are the numbers doc/cpp/CODEGEN.md already cites for that document; its text was not re-read
  here (the fetcher reached only the repository's front page).

> **CR12-P40. The native path's calling convention for aggregates, hidden results and varargs.** (a) ci's, as built: the
> evaluator's frames, so a step or an entry from Go reads what a native call wrote. (b) Each ISA's C ABI (psABI §3.2.3,
> §3.5.7; AAPCS64 §6.8.2, §6.9, §14): aggregates classified into registers, the result's address in rdi or x8, va_list the
> platform's structure. It would need a second layout that every step's frame (nativeFrames) and every entry from Go
> translates, for no caller outside ci; it would matter only if native code called or were called by another compiler's
> code (the C target's objects, c/README.md), which no queue plans for this path. **Recommendation: (a).** Built; not ruled.

### 21.2 What was built

- **The plan** (`arbace.kernel.native/call-plan`, ISA-neutral): a call's arguments as the callee's frame takes them, ci's
  Call's convention: `[:sret SLOT OFF]` (the hidden result's address, the caller's base + OFF, from the call's `:sret [1
  OFF]`), `[:i SLOT]`, `[:f SLOT F32]`, `[:w OFF TYPE]` (§20), `[:m OFF SIZE]` (an aggregate: the operand marked `[:m SIZE]`
  in the call's `:args` holds its address), and a variadic callee's further arguments `[:vi OFF]`, `[:vf OFF]`, `[:vm OFF
  SIZE]` at their offsets in the varargs area (each ci's argSize: 8, or the aggregate's size rounded to 8), with the area's
  size `:va`; a wide variadic argument (CR12-P41 (b)) `[:vw OFF TYPE]`, its limbs' words, when its type is known (its
  operation's `:ty`) of at most two limbs. No plan (the call its exit, as before) when a mark is `:pack`
  (`__builtin_va_arg_pack`), a parameter's kind is not its argument's, a wide variadic argument's type is unknown (a call's
  result) or over two limbs (ci's argSize is its value's limbs, known only at run time), or the varargs area exceeds
  max-inline (256 bytes).
- **Who gets a native entry** (`callee-frame`), §20.1's rules extended:
  - a parameter may be an aggregate (`[:mem OFF "" SIZE]`) of 1 to 256 bytes (the copy inline, no loop to poll);
  - a return may be an aggregate's (`core.return` with `{:slot S :size N}`, ci's RetM) of 1 to 256 bytes;
  - a variadic function, unless it reads ci's own list of its further arguments (`core.va-pack-len`, or a call with a
    `:pack` mark): a natively called frame has no `Frame.VArgs`.
  - a wide parameter may be an integer type of more than two limbs (a `_BitInt(256)`'s, `[:mem OFF "s256"]`), up to the
    ISA's `max-limbs` (arm64 16; amd64 2, its wide class its steps, CR12-A13), its size its limbs' (StoreWide then writes
    the limbs alone). arm64's wide-arg! checks the caller's count, takes the C frame's range through the stack's window, and
    copies each limb from the caller's area, the top one fixed by crt's rule (sbfx or ubfx). A wide return stays at most two
    limbs (P38 (a), ruled).
- **The call** (each ISA's `direct-call!`): the C stack's room is `(sp - frame - va - 16) &^ 15`, as ci's Call computes it;
  an aggregate goes in by `gen-move!` (flat.copy's template: both ranges inside a window, no backward overlap, else the
  call's step at its slow label, nothing changed but bytes below the C stack's pointer); a variadic integer or double by an
  8-byte store through the stack's window; a wide one's limbs from the caller's area when its count is the type's limbs
  (else the call's step, as wide-arg!), stored as they are (ci's writeVarArg stores the Wide's limbs unnormalized); the
  hidden address by an add to the caller's base (arm64: x21; amd64: the
  context's word 18).
- **The aggregate's return** (`return!`, `[:m S SIZE V OP]`): to Go, its evaluator step as before; to a native caller, the
  result's bytes copied (`gen-move!`) to the address in slot S, that address the value in x0 (RAX). A copy the windows do not
  hold is the return's statement run as a step in the natively called frame (Go's RetM), then the native return: coreflat's
  `attach` takes a step exit of a `core.return` (its step a statement), and `run` runs that statement where it ran an
  expression.
- **Calls through pointers** (CR12-P39): `call-op!` compares the pointer with each candidate's address, crt.Text + 16 × its
  index (ci's FuncAt), the first equal's native call (its own slow path when Go has not yet checked it); none equal, the
  call's exit (ci's FuncAt and Call: a native of ci, a function without a native entry, a bad pointer's SIGSEGV). The
  candidates: the unit's functions with a native entry whose address the unit takes (`core.fn-ref`, in a body or in
  `unit.init`'s static initializers) and whose plan takes the call, at most 8 (`max-icands`), by index.
- **A call's shape** (queue 832's review, M1 and M2; `call-op!`'s `fit`): a used result only from a callee that returns
  one of its class (a void callee returns with x0 or RAX zeroed alone, ci's zero Arg for classes i and f, but a wide
  result's high limb and count would be the registers' stale values); a call through a pointer only to a callee of its
  shape: its argument count the callee's parameter count (at least it, for a variadic callee) and the hidden result's
  address exactly when the callee returns an aggregate. A call of another shape (UB in C, but ci runs it) is its step:
  ci's Call, whatever it does with it. Before, call-plan mapped the arguments over the parameters pairwise (extras
  ignored) and the hidden address fit any first integer parameter, so twelve address-taken `long (*)(long)` functions
  filled the 8 slots of a `struct S3 (*)(long)` call, and a void callee through an `__int128 (*)(long)` pointer panicked
  (a count out of range) or, its registers left by an earlier wide call, gave a wrong value silently.
- **Two rules defensive, with no control** (the review's L1): a wide variadic argument's count checked against its type's
  limbs (`va-wide!`), and a wide parameter of more than two limbs' top limb fixed (`wide-arg!`). The area's values are
  already normalized: native code writes a register's count as its type's limbs and fixes its top limb after each
  operation; Go writes one back by `wsyncOut`, its count `len(W)` and its limbs W's, and crt's Wide is "len = (N+63)/64,
  always normalized: the bits above N sign-extended (signed) or zero (unsigned)" (go/arbace/crt/wide.ae, its type's doc). So the check never fails and the fix changes nothing on any input built: the review's mutants removing
  each ran equal on every fixture and probe (its wb2 and wb3 set padding bits through a union, the callee reading its
  parameter's raw words: equal). They stay as the guard of an assumption (a Wide of another length from Go would step,
  not be stored with a wrong count), and as ci's StoreWide, which fixes on every store.

> **CR12-P39. A call through a pointer.** (a) Compare the pointer with the candidates' addresses (as built): no table, no new
> context word, the targets' frames known at emission as a direct call's; a pointer to anything else steps. (b) A
> descriptor per function (its frame's sizes and parameter kinds) in a table the call reads at run time, one generic
> template for every target: no candidate limit, but a template that writes arguments by a descriptor's kinds (a loop or a
> dispatch per argument) and a new context word, each ISA's. (c) Leave them their steps (as 819). **Recommendation: (a)**:
> native-fptr's call-indirect steps go from 8585 to 26 with the existing direct-call template. Its limit: a call's
> candidates are the unit's address-taken functions of the call's shape (its argument count, the hidden result's address,
> its result's class; since the review's M2) whose plan takes it, the 8 of lowest index; a pointer to any other steps,
> however it is called. A unit with more than 8 address-taken functions of one shape keeps the rest as steps: native-shape's
> f8 to f11 (12 of `long (*)(long)`); before M2's fix functions of other prototypes counted too, so its mk3 and twist,
> taken after the twelve, stepped on every call (6 entries each, now 1). Built; not ruled.

> **CR12-P41. Variadic calls.** (a) A native entry for a variadic function that does not read ci's `Frame.VArgs`, its
> callers writing the varargs area; a wide variadic argument (long double, `__int128`) keeps the call its step. (b) As (a),
> and a wide variadic argument of a known type of at most two limbs native too: its area's size static (the type's limbs),
> its count checked against them at run time (else the step), as built. (c) As (b), and `Frame.VArgs` kept in Go for
> natively called frames (a map by base, as `nwide`), so a pack-reading function could be native too. **Recommendation:
> (b)**: native-va's lsum and wmix (long double and `unsigned __int128` arguments) go from a step per call to one entry;
> (c) is not worth its Go state for `__builtin_va_arg_pack`, an always_inline GNU builtin. Built: (b); not ruled.

### 21.3 What it gives: the census (arm64, `flatrun --native-report`, core.return's returns to Go left out)

| fixture, run | the base (651ff818d) | this branch |
|---|---|---|
| native-sample, its ten runs (-, d, o, s, l, k, b, f, J, V) | `-`: core.call 90, num.int 166, num.cmp 14, num.conv 7, num.float 3, flat.load 6, flat.store 1, flat.copy 2, flat.zero 1 | every run's counts the same |
| native-wcalls | core.call 95, core.call-indirect 70, flat.load 73, num.int 41, num.cmp 6, num.conv 2 | core.call 67, core.call-indirect 2, the rest the same |
| native-wframes | core.call 3887, core.call-indirect 50, num.int 212, num.conv 82, flat.load 63 | core.call 1882, core.call-indirect 1, the rest the same |
| native-wheld | core.call 10134, flat.load 10, num.int 6 | the same |
| native-wlimbs | core.call 55, num.int 26, num.conv 24, flat.load 6 | core.call 44, the rest the same |
| native-agg (new) | core.call 787, flat.load 45 | core.call 32, flat.load 45 |
| native-fptr (new) | core.call-indirect 8585, core.call 30, flat.load 40 | core.call-indirect 26, core.call 30, flat.load 40 |
| native-va (new) | core.call 383, flat.load 32, num.int 17, core.va-pack-len 1 | core.call 22, flat.load 32, num.int 17, core.va-pack-len 1 |
| native-shape (the review's) | 59e085180: an internal panic at `wvoid` (no report) | core.call 55, core.call-indirect 37, flat.load 24, core.va-pack-len 10 |

The review's shape rules (M1, M2) move none of the other fixtures' counts: each row above is the same at f88e094b3 as at
59e085180. native-shape's steps left: f8 to f11's calls (the candidates' limit), vw's and vvoid's (a void callee for a
used result, M1: 11 calls), fwd's and fwd2's (no native entry, and fwd3's `core.va-pack-len`), main's first calls. The
review's fp1 on its own: mk3 and twist 6 entries each at 59e085180, 1 at f88e094b3; its vsum 4, now 1 (callmany's call,
its candidates no longer filled by three-parameter functions of other shapes); call-indirect 71 steps, now 58.

- **native-sample does not move.** It passes no aggregate by value and makes no call through a pointer, and vsum (variadic)
  is called once, from main: a callee's first entry is always Go's.
- **What is left** in the new fixtures: main's first calls (each callee's first entry is Go's, §15.2); h300's 300-byte
  aggregate (over 256 bytes: no native entry); fold's 9 calls of jumpy (a setjmp's prompt: no native entry, §19.1), main's
  calls through pointers to vfirst's and jumpy's first entries and to __syscall3 (a native of ci); lsum's 14 `va_arg` of a
  long double (num.int: its step, §16.5, nested now) and npack (`__builtin_va_arg_pack_len`); `say`'s loads (a string in the
  read-only data, as before).
- **The probes of §20.3 move too:** native-wcalls' pval (an aggregate of long doubles) 10 → 1 entries, apply's calls
  through pointers (twice, third: 40 and 30 → 1), h256's `_BitInt(256)` parameter 40 → 21 (main's 19 calls native; via256's
  20 still steps, the argument a call's result Go holds, P37); native-wframes' and native-wlimbs' parameters over 128 bits
  likewise. native-wheld's calls are of results Go holds: unchanged.
- **Per function** (entries from Go, base → branch): native-agg's deep 301 → 1, nest 41 → 1, pass2 10 → 1;
  native-fptr's fibp 8361 → 1, add 44 → 1, psum 10 → 1, vfirst 6 → 1; native-va's vrec 201 → 1, isum 111 → 1, lsum 13 → 1, wmix 12 → 1.

### 21.4 The fixtures (test/core/kernel/native-agg, -fptr, -va, -shape)

Each `.c` (built `CI_NO_MUSL=1 bin/ci nodes`, raised by `arbace.kernel.cstruct/flat-text`), `.nodes`, `.core` and `.out` (the
evaluator's output). ci (`flatrun --nodes`), the evaluator and native arm64 give the same bytes and status on each, on the
base and on this branch:

- **native-agg** (status 45, 200 bytes): aggregates of 1, 3, 8, 12, 16 (four floats; two doubles), 24, 64 and 300 bytes by
  value, mixed with integer and double parameters; a callee writing its copy; a chain passing a parameter on; recursion 300
  deep with an aggregate parameter; aggregates of 8, 16, 24 and 64 bytes returned, nest's recursively; keepsret's local live
  across an aggregate call; objects in the statics and on the stack.
- **native-fptr** (status 27, 186 bytes): a table of four functions in the read-only statics, called by index and passed
  to fold; double, float (f32 rounding) and long double targets; fibp's recursion through a pointer (18 deep); an
  aggregate through a pointer; a variadic target (vfirst: a native entry since this slice), a setjmp prompt's (none) and
  __syscall3 (ci's native).
- **native-va** (status 8, 222 bytes): integer, pointer and double varargs; aggregates (16 bytes) as varargs; 24
  arguments; va_copy and a va_list passed down; variadic recursion 200 deep; a variadic function calling another; long double
  and `unsigned __int128` varargs mixed with long ones (P41 (b)); `__builtin_va_arg_pack_len` (no native entry).
- **native-shape** (status 7, 158 bytes; the review's probes fp1, vs, va1 and pk1 in one, and a sret probe of its own):
  twelve address-taken `long (*)(long)` functions before mk3 and twist (aggregate results) called through pointers (M2);
  wmk (a wide result) and two void functions through `__int128 (*)(long)` pointers, vw's return right after a wide call
  (its registers' count in range: M1's silent half, the line `stale`) and vvoid's (`wvoid`, the count out of range: M1's
  panic); aggregates of 3, 5 and 13 bytes as varargs between scalars (`odd`); fwd, fwd2 and fwd3 (`__builtin_va_arg_pack`
  and its length at top level, in a nested block and in a loop) called from main, a natively called frame (`pack`);
  vcall, a variadic caller whose aggregate result's temporary ends where its own varargs begin (`vcall`).

### 21.5 The controls

`emit --FLAG`, each breaking one rule of §21.1's table in both ISAs' templates; native-sample's rows `control FLAG` require
the fixture's run to differ from the evaluator's (arm64 here; amd64's owed, §21.7):

| flag | the rule broken (its platform counterpart) | fixture: status, the evaluator's |
|---|---|---|
| `--agg-off` | an aggregate copied 8 bytes past its parameter's offset (a wrong stack slot) | native-agg: 16, 45 |
| `--agg-byref` | its address stored in place of its bytes (a wrong class: by reference, as AAPCS64's B.4 or the psABI's MEMORY would pass a large one) | native-agg: 49, 45 |
| `--agg-short` | its last 8 bytes left out (a wrong size: an eightbyte, or an HFA member, too few) | native-agg: 49, 45 |
| `--sret-off` | the hidden result's address the caller's base, not its temporary's (the hidden pointer in the wrong place: rdi or x8 wrong) | native-agg: 30, 45 (keepsret's line) |
| `--ret-nocopy` | an aggregate return's copy left out | native-agg: 18, 45 |
| `--va-skew` | the varargs written 8 bytes past their area's start (a wrong va_list offset) | native-va: 139 (SIGSEGV), 8 |
| `--icall-first` | a call through a pointer always its first candidate's (the pointer's test left out) | native-fptr: 6, 27 |
| `--wide-notop` (arm64) | a wide parameter of more than two limbs stored without its top limb (a wrong size) | native-wcalls: 2, 33 |
| `--rets-any` (review M1) | a used result taken from a callee returning nothing (the result register's class) | native-shape: `stale` wrong (status 70 at `wvoid` after it) |
| `--shape-any` (review M2) | a call through a pointer's candidates whatever their prototype | native-shape: mk3, twist 6 entries |
| `--va-noround` (review L1) | a variadic aggregate's size not rounded to 8 (the next argument's offset) | native-shape: `odd` wrong |
| `--vargs-any` (review L1) | a reader of ci's list of its further arguments called natively (no `Frame.VArgs`) | native-shape: `pack` wrong |
| `--sret-skew` (review L1) | the hidden result's address 8 bytes past its temporary | native-shape: `vcall` wrong (status 5, 7) |

The review's five are judged by their own line of native-shape's output (or, `--shape-any`, by mk3's and twist's entries),
so each catches its rule and not another's: `--rets-any`'s `stale` line is the silent wrong value, before `wvoid`'s panic.
`--sret-skew` is caught only where the 8 bytes past the temporary are live: a temporary is the last of its caller's frame,
and the caller reads its result through the returned address, so the overrun lands in the 16 bytes ci's Call leaves between
frames, unless the caller is variadic and the temporary ends at its own varargs (vcall: `long pad[1]` puts it there).

- **The first sret control missed.** The hidden address 8 bytes off was invisible: the caller reads the result through the
  address the call returns (as rax), not through its temporary, and the shifted copy overwrote nothing live. The fixture
  gained keepsret (a local live across the call, first in its frame), and the control aims the address at the frame's base.
- **Also new:** the row `wide parameters over 128 bits` (arm64): h256 21 entries; on the base 40 (its report at 651ff818d),
  so the row fails there, as `control wide-notop` does (the base emitter has no such flag).
- **Failing first, the review's** (on 59e085180's emitter, `.tmp/832b/basetree`; flatrun unchanged since): native-shape's
  native run is an internal panic (status 70, "slice bounds out of range [:30]", wvoid's line), so its probe row fails, its
  `stale` line already wrong (the silent half: the same lines alone give status 20 against 62 there, equal at the tip),
  and the shape row finds no report; the review's fp1 gives mk3 and twist 6 entries each on the base, 1 at the tip. The
  five controls' flags are unknown to the base emitter, which ignores unknown flags (for main: it should refuse them), so
  on the base they run the base's code: that shows only that the rules do not exist there, as for the seven.
- **No control for a register class, an HFA count, an sret register or a va_list field's offset** as such: ci's convention
  has none of them (§21.1). Their counterparts are the rows above.
- **Failing first** (`.tmp/832/ff.sh`, on 651ff818d's emitter and flatrun): the row `aggregate, indirect and variadic calls`
  finds 3 of its 14 functions entered from Go once (deep 301 entries, fibp 8361, vrec 201, lsum 13, wmix 12, ...); each control's run is the
  evaluator's (the base emitter has no such flag). `path ret-step`'s image (this branch's emitter) on 651ff818d's flatrun:
  mk8, mk16 and nest `refused-load` ("exit 7: operation 17 (core.return) has no evaluator step of its kind"), so the row's
  nested returns are 0: coreflat's change (attach and run) is what takes them.

### 21.6 The proofs

On this branch, arm64 (this host, GOMAXPROCS 4, cores 0-3, shared with three other jobs):

- `bin/core-kernel native-sample`: **107 judged, 1 failed** at the final code (22:00:37 to 22:05:02 UTC): `probe poll`, the
  longest GC with the poll 1.132 s against the row's 0.25 s. The host's load, not the code: by hand, this branch's runner
  and image against 651ff818d's, interleaved (22:11:52 to 22:12:11), gave 0.250/0.149, 0.406/0.361, 0.419/0.551 and
  0.571/0.775 s, rising and falling together. The 107: the base's 93 rows, the three fixtures against their `.out`, the row
  `aggregate, indirect and variadic calls`, the eight controls, `wide parameters over 128 bits` and `path ret-step`
  (`emit --ret-step`: every aggregate return of a natively called frame its step, so Go's RetM runs there, the run still the
  evaluator's: nest's 40 returns and mk8's 19 nested steps). Earlier: 105 judged and 0 failed at 2c8c99734 (21:50:12 to
  21:54:20) and at 4f53a1fd3 (21:39:47 to 21:43:14); a first run at 4f53a1fd3's code failed `probe poll` and `leak
  native-wframes L 120` (live heap 29 MB at L 120, 40 MB at L 480; by hand L 120, 480 and 960 gave 40/39, 26/39 and 27/40 MB
  over two runs each: flat, the one-sample row's noise under load). The base (651ff818d): 93 judged, 1 failed, `probe poll`
  (0.318 s).
- `--decode-only` (22:05:02 to 22:09:31): arm64 **39 judged, 0 failed** (36 and the three fixtures' images; native-sample 50782 words against the
  base's 50186: vsum's and w256h's native entries, the calls of native-sample's variadic and aggregate callees); amd64 **44 judged, 0
  failed** (41 and the three: native-agg 24 functions and 13092 instructions, native-fptr 19 and 6230, native-va 13 and 7895,
  each function passed by `flatrun --native-check`; the templates' test 301 sites and 909 forms, the base's 284 and 904, each
  decoded and in the whitelist; arm64's whitelist still its 83 names).
- `native --cstruct --corpus ci-run` (CORE_KERNEL_THREADS=2) at the final code: 30 programs, 30 as the evaluator, 0 differ,
  10890 units native, 0 refused (22:12:42 to 22:26:57; at 4f53a1fd3's code the same, 21:21 to 21:37:27). Its units' wide
  parameters: 2245 of `q80` (long double, two limbs, as before) and 18 of `u575` (nine limbs, builtin-bitg's and builtin-stdc's:
  within arm64's max-limbs of 16, so their calls may take the new path; the runs equal either way, how many of them did is
  not counted); 42 variadic functions, 291 calls through pointers.
- check (17 samples: the three fixtures' `.core` read and printed back), enc (69), flat-sample (5), flat-compile-sample (4),
  c-sample (20), cstruct-sample: 0 failed in each (22:26:57 to 22:27:25).
- fast5 at 0c3b1cafd: 11 of 11 (22:27:39 to 22:28:50).
- Failing first (§21.5): `.tmp/832/ff.sh` on 651ff818d's emitter and flatrun.
- **The review's round, at f88e094b3** (the code and native-shape; load 6 to 7.5 on this host):
  - `bin/core-kernel native-sample`: **114 judged, 2 failed** (23:10:43 to 23:15:34): native-shape's probe, its row `a
    call's shape` and its five controls pass; the two failures are the load-sensitive rows (L2): `leak native-wframes L
    120` (live heap 39 MB at L 120, 48 MB at L 480, the row's margin 8 MB) and `probe poll` (the longest GC with the poll
    0.533 s; the ticker's longest gap 0.011 s). The other fixtures' counts are 4f53a1fd3's to 0c3b1cafd's (§21.3).
  - `--decode-only` (23:15:34 to 23:20:39): arm64 **40 judged, 0 failed**, amd64 **45 judged, 0 failed** (native-shape's
    amd64 image: 30 functions, 8167 instructions, each passed by `--native-check`; the templates' test 301 sites, 909
    forms, as before).
  - The poll row (L2), ten samples interleaved by hand (`.tmp/832b/poll.sh`, 23:20:50 to 23:21:36, load 5.8 to 6.7),
    the longest GC with the poll, tip/base images: 0.298/0.168, 0.217/0.199, 0.411/0.666, 0.190/0.488 and 1.112/0.447 s;
    the ticker's longest gap 0.005 to 0.014 s in all ten. Without the poll the GC took 2.0 to 2.6 s, but the ticker's gap
    was 0.009 s in one of the ten (base's fourth): the ticker alone does not tell a run without the poll, so the row is
    left as it is, for after-tag 105 (judging the GC's stop-the-world pauses from gctrace, or several samples).
- **At aec763a03** (this round's code and SPEC; the code f88e094b3's):
  - `native-sample` again (23:37:50 to 23:42:18, load 4.5 to 6.4): 114 judged, the same two failed (leak 29 and 43 MB;
    poll 0.321 s, the ticker's gap 0.010 s), every other row as at f88e094b3.
  - `native --cstruct --corpus ci-run` (CORE_KERNEL_THREADS=2; disk 12 GB free): 30 programs, 30 as the evaluator, 0
    differ, 10890 units native, 0 refused (23:22:19 to 23:37:03).
  - check (18 samples: native-shape's `.core` read and printed back), enc (70), flat-sample (5), flat-compile-sample (4),
    c-sample (20), cstruct-sample: 0 failed in each (23:37:03 to 23:37:31).

### 21.7 What runs only on the main host (x86_64)

amd64's side (the plan's stores and copies, the aggregate return, the candidates' compares) is built and checked here only
as text, by the loader's amd64 check. Owed there:

- `bin/core-kernel native-sample` on amd64: the probes native-agg, native-fptr and native-va, the row `aggregate, indirect and
  variadic calls`, the seven controls (agg-off, agg-byref, agg-short, sret-off, ret-nocopy, va-skew, icall-first) and `path
  ret-step`; with §20.7's rows still owed.
- `bin/core-kernel native --cstruct --corpus ci-run` on amd64.
- As §19.5: `native --only LIST8` and `native --only TORTURE62` on both ISAs.
- The review's: native-shape, its row `a call's shape` and its five controls (in native-sample on amd64; M1 applies there
  too, a void return leaving R8 and R9), and the review's probes (fp1, fp2, ag1, va1, pk1, vs, wb, wb2, wb3: data/832 of
  the queue), each emitted `--isa amd64` and run natively against `flatrun X.core`; their amd64 images pass
  `--native-check` here.

## 22. CR12's third slice (queue 862): what still stepped after 832, as built

The base is bbfbfa673 (832's tip; its emission is 52281a119's, which adds the census alone). ci's convention stays the rule
(CR12-P40), calls through pointers with at most 8 candidates stay compared in turn (CR12-P39) and wide variadic arguments
stay typed (CR12-P41 (b)): the user's decision 62. What follows adds to them.

### 22.1 The census

`flatrun --native-census FILE` writes a row an exit that ran a step (the function, the operation's pre-order index, its name
and how often), and `arbace.kernel.native.census` joins it with the unit: a table operation's construct is its type and width;
a call's, the condition of `callee-frame` or `call-plan` that keeps it from being native, or that it has a native path, whose
step is then the callee's first entry (Go checks a function at its first entry, §15.2) or an operand the path leaves to Go (a
wide value Go holds, a NaN to a float parameter). Its tables rank each kind and construct by its steps and by its programs.
It reads the unit by the emitter's own functions (`unit-callees`, `call-plan`), so a rule changed there changes the reading
with it: the base's census is read with the base's emitter.

**The corpora** (arm64; LIST8, TORTURE62 and ci-run's 30 programs: 100 runs of 98 programs), steps and programs. Every run
is the evaluator's at both.

| kind | construct | the base | the tip |
|---|---|---|---|
| core.call | a native of ci (a system call) | 2737 in 98 | 2737 in 98 |
| core.call | no native entry: a wide result of no known type or over two limbs | 2563 in 2 | 0 |
| core.call | a native path: first entries | 1416 in 98 | 1427 in 98 |
| num.conv | a long double to or from another type | 873 in 2 | 873 in 2 |
| core.call-indirect | through a pointer, at most 8 candidates: first entries, natives of ci | 232 in 98 | 232 in 98 |
| num.cmp | long doubles | 154 in 2 | 154 in 2 |
| flat.zero, flat.copy | 257 to 4096 bytes | 102 in 98 | 0 |
| flat.load, flat.store | a second thread's stack (thread-abort's), a NaN, others | 121 in 5 | 118 in 4 |
| num.int, num.float, core.va-start | long doubles, products over 128 bits, a division | 71 in 10 | 71 in 10 |
| core.call-indirect | through a pointer, 9 to 64 candidates: first entries | 8 in 2 | 8 in 2 |
| core.call | no native entry: a scalar parameter in memory | 7 in 4 | 0 |
| core.call | setjmp's prompt; another shape; goto \*e | 13 in 7 | 13 in 7 |
| flat.zero | 32 and 40 bytes, on the second thread's stack | 2 in 1 | 2 in 1 |
| core.call, core.va-pack-len | `__builtin_va_arg_pack` | 10 in 1 | 10 in 1 |
| **all** | | **8309** | **5645** |

**The fixtures** (native-sample's ten runs, c-sample, native-sample's eight older probes and this queue's five, emitted by each
emitter): 17025 steps at the base, 1574 at the tip. The largest: wide results of no known type 10267 → 16 (native-shape's
function returning the result of a call through a pointer: `unit-wrets` types direct calls alone); first entries and operands
left to Go 3602 → 301; flat.load 470 → 64 (a float's NaN); aggregates, copies and fills of 257 to 4096 bytes 767 → 0 (5 calls
left are of over 4096); calls through a pointer with more than 8 candidates 351 → 139 (first entries, and functions with no
native entry); scalar parameters in memory 300 → 0; `wcopy` 180 → 0. These are at the first limit, 4096; at 1024, as ruled,
native-big's sizes changed (§22.3); the corpora's census is not run again: no copy or fill site of theirs is over 1024 bytes
(the review's static count), so it is to stay as it is.

Ranked by steps, wide results come first, though in two programs; ranked by programs, the zeroing of 304 bytes. What is
left is, in order: the natives of ci (system calls, by design), each callee's first entry (7 a program in the median), and
the long double conversions and comparisons that 737's routines leave.

### 22.2 What was built

- **Loads near the read-only data's end** (a; `ro-test!`). `say`'s steps: the windows' limit is their length less 7, so that
  one comparison serves every width up to 8 bytes, and a load of 1 to 4 bytes in the last seven steps. The read-only data ends
  where the unit's string literals do, so a short literal's every byte was there. Such an access now passes a second test (its
  offset past the limit at most 7 less its width). The writable windows keep the one test.
- **Wide results** (b; `unit-wrets`, `call-wtype`). 832 gave a function returning another's wide result no native entry (its
  type unknown), and a call's result no type. `unit-wrets` finds each function's one wide return type, a returned call's its
  callee's: the least fixpoint over the unit's calls, so recursion adds nothing and a function with two types, or a value of no
  known type, has none (two types of at most two limbs keep their entry, as before). With it: such a function has its entry; a
  frame's stride follows its calls' results too, so the area holds them; a variadic argument that is a call's result is native.
  A result of more than two limbs comes back as the address of its register in the callee's area (x0, RAX) and its count: the
  area is above the caller's arena top and nothing runs between the return and the caller's copy. `va-wide!` takes as many
  limbs as the area's registers have. This is CR12-P38 (c)'s case (native-wheld's ldr, entered once) and after-tag 106 and 112.
- **amd64's limbs** (c). `:max-limbs` 16, as arm64's: parameters, yields, results and variadic arguments of 3 to 16 limbs; its
  wide operations stay its steps (CR12-A13).
- **Aggregates and copies to 1024 bytes** (d; `max-inline`; built at 4096 first, 1024 as ruled). Parameters, results,
  variadic arguments, `flat.copy` and `flat.zero`, unrolled as before: no back edge, so nothing to poll. A pair's offset on
  arm64 reaches 504, so the bases move every 512 bytes (`far-chunks!`). Every musl program zeroes 304 bytes at its start: a
  step each, now none. A larger one is its step, as before (native-big's 1031 and 4104 bytes).
- **More than 8 candidates** (e; `max-tcands`). 9 to 64 candidates of the call's shape: a binary search over their addresses
  (an address rises with the function's index), an equality test at the leaf, the direct call's template there. Any other
  pointer steps as before. **The bound on a call's code** (the review, F1; `max-site-code`, `site-cost`; ruled with CR12-P42):
  each candidate has its own copy of its arguments' stores, so the code grows with candidates times bytes. With the limit at
  4096, sixty-four candidates of eight 4096-byte structures were over a megabyte, past what arm64's conditional branch
  reaches: the encoder refused the whole function, which 832 ran natively; on amd64 they were 566,480 instructions and a
  minute's emission. The candidates are now taken, by index, while their estimates' sum is at most 4096 instructions: 48 a
  candidate, a quarter of its aggregates' bytes, four a limb of its wide arguments. The estimate beside the emitter's numbers
  is in `site-cost`'s docstring. Without aggregates and wide values all 64 still fit (3072). The corpora's largest such call
  is 211 words (arm64), 192 instructions (amd64), and the units compared did not change by a byte (§22.5). At the limit of
  1024 the bound is still needed: native-cut's kilo, twenty candidates of one 1024-byte structure, takes 13 of them.
- **What a call leaves out, by name** (the review). A call some of whose candidates are left out, by either limit, has a row
  `cut` of `IMAGE.tsv` (how many of how many, the instructions estimated and emitted) and its exit's line a last field
  `cutLEFT/ALL`; `flatrun --native-report` and `--native-census` then name its steps `core.call-indirect(cut:LEFT/ALL)`, the
  report lists each function's such calls whether they ran or not, the census table has them as a kind of their own, and
  `bin/core-kernel native` prints how many the corpora have and writes them to `cuts.tsv`.
- **Scalar parameters in memory** (f; `scalar-param`, `scalar-arg!`). Not among 832's leftovers; the census found it in 4 of
  its 98 programs. A parameter whose address its function takes is in the C frame, and its function had no native entry. The
  caller stores it by its type, as ci's storeArg does; a NaN to a float parameter is the slow path's (crt's F64ToF32 keeps its
  payload).
- **Not built: `__builtin_va_arg_pack`** (after-tag 109). (Since cr12-exe2-1222 an executable has it, §29.4; the image loaded under Go still steps it.) The census ranks it last: one program of the corpora (ci-run's
  va-arg-pack) and two fixtures. A native entry would save one of the two steps of a forwarder's call, since the call that
  passes the pack on stays a step (its arguments are known only at run time). What it would take: `Frame.VArgs` made again for
  a natively called frame's steps. Its values are still in the caller's slots while the callee runs, so the image could carry,
  per call site, the list of the variadic operands' registers, and Go read them through the record's return address: no new
  record word. CR12-P41 (c) stays the decision that covers it.

> **CR12-P42. What steps after 832.** Each part built on its recommendation; **ruled** by the user (2026-12-21, decision 85):
> (a) to (f) as built, with (d) capped at 1024 bytes, and the review's bound on a call's code through a pointer (F1) with its
> tests and those of F2 to F4 (§22.3). The cap is queue 891's (the review's ready patch).
> (a) *The read-only window's tail*: a second test on the read-only path alone (as built), or on every window, or the slab
> padded by 7 bytes (its length is what a fault is judged by, so the pad would have to be known to both). Recommended: as
> built; the second test runs only past the limit. **Ruled: as built.**
> (b) *Wide results*: the type by a fixpoint over the unit, a result over two limbs by its register's address (as built), or a
> `:ty` written on each call by the raiser (a change of the `.core` text and its records). Recommended: as built; the count
> check at each use still guards a wrong type. **Ruled: as built.**
> (c) *amd64's limbs*: 16 as arm64 (as built), or 2 until its wide operations are native. Recommended: 16; the copies are the
> whole cost, and a wide value then crosses a call without Go. **Ruled: 16.**
> (d) *The inline limit*: 1024 bytes unrolled (as built, 4096 at first); 4096; 256; or a loop with a poll for any size, which
> needs context words for its state across a yield (a new image format). Recommended: 1024; what it costs is code, about
> 0.5 KB (arm64) and 2 KB (amd64) for a 1024-byte copy, and the corpora have no copy or fill site over 1024 bytes (the
> review's data: reports/862-d-copy-sizes.md of the queue). **Ruled: 1024** (`max-inline`).
> (e) *More than 8 candidates*: halving up to 64, each leaf its own copy of the call's template (as built); one generic call
> through a descriptor per function (CR12-P39 (b)); or the steps. Recommended: as built; no call the corpora ran has more
> than 64 (the census names one that has). Since the review a call's code has a bound too, 4096 instructions by estimate: the
> candidates past it are steps, counted by name. **Ruled: as built, with the bound** (F1, `max-site-code`).
> (f) *Scalar parameters in memory*: stored by the caller (as built), or their steps. Recommended: as built. **Ruled: as
> built.**

### 22.3 The fixtures and controls (native-sample, both ISAs)

Each fixture runs natively as the evaluator and as ci (`flatrun --nodes`), against its `.out`, and its row bounds its steps by
kind, so a template lost fails the row. At the base each steps; each control is a rule broken at emission, caught by its run's
output or status. The limit of (d) has a row on each side (queue 891): native-big's bounds its copies and fills from below too
(`flat.copy:40-70`, `flat.zero:40-60`; 56 and 49 of its 63 and 55 are the 1031-byte ones), so a limit raised past 1031 bytes,
4096 as built first, fails it (7 and 6 left; 2048 the same). 4096 fails native-cut's `calls cut` too (big8 and big1 cut
again), and so does 1023 (kilo's 1024-byte callees then without a native entry). A limit of 1025 to 1030 is caught by neither.

| fixture | its steps at the base | at the tip | controls |
|---|---|---|---|
| native-ro (a) | flat.load 60, core.call 11 | flat.load 3 (a float's NaN), core.call 9 | ro-any (argument 13; 4093 since item 475, the slab ending on a page): the last seven bytes for any width |
| native-wret (b) | core.call 1680, wcopy 180, flat.load 17 | core.call 17, wcopy 0, flat.load 0 | wret-short, vwide-short: a result's, a variadic argument's last limb left out |
| native-big (d) | flat.copy 294, flat.zero 252, core.call 250 (its sizes when the limit was 4096) | flat.copy 63, flat.zero 55 (1031 and 4104 bytes), core.call 101 (first entries, and the calls of those sizes) | range-first (argument 1): a range's last bytes not tested; agg-short |
| native-many (e) | core.call-indirect 314 | core.call-indirect 114: 102 of two functions with no native entry (goto \*e), 12 first entries | icall-near: the leaf's equality test left out |
| native-smem (f) | core.call 309 | core.call 42 (30 of them a NaN to a float parameter) | scalar-half: half the parameter's width stored |

The review of queue 862 added the following (its counts at the fix round's tip). At 512972b11 the rule each of the last three
controls breaks could be broken with every row passing:

| fixture | what it adds | its steps | controls |
|---|---|---|---|
| native-cut (e, F1) | two calls through pointers that leave candidates out: 7 of 20 (one 1024-byte structure), 6 of 70 (three longs); and two whose structures are over the limit | by name 27 and 82: the calls of what is left out, and each taken candidate's first | icall-nobound: the bound left out, the 1024-byte call cut no more; and the row `calls cut`, which holds each call's counts in both reports and its instructions emitted between a half and one and a half of the estimate |
| native-null (a, F2) | a unit whose read-only data is empty; loads of 1 to 4 bytes through a null pointer are ci's fault | | ro-empty (argument a0): the test of an empty window left out |
| native-wret, line ptr (b, F3) | wide results of calls through pointers, returned (no known type, so their caller steps) or thrown away by a caller of narrower registers | core.call 159, core.call-indirect 100; wcopy 20 on amd64 (a value of no known type copied by Go) | wret-any: a result wider than the caller's registers taken as a native one |
| native-smem, a signaling NaN (f, F4) | a float parameter in memory given a signaling NaN, its bits kept | core.call 102, flat.load 180 | smem-fcvt: the NaN converted, so quieted |

The controls run with the argument that reaches the rule: ro-any and range-first load past the data's end, where ci faults
(status 139) and the broken rule returns Go's neighbouring bytes. `native-sample`'s older rows changed with the rules:

- `aggs`: one step left (the copy overlapping forward), its two of 320 bytes native.
- `wide calls`: w256via enters once. `emit --no-wrets` (no wide return type known) keeps what it was, as `path no-wrets` (the
  run the evaluator's, w256via's calls nested steps) and for `no-nwide`, on native-sample and native-wheld: with the types
  known, those fixtures leave no wide value to Go, and the control of CR12-P37 (b) would have nothing to catch.
- `wide parameters over 128 bits`: h256 entered once (21 before), and judged on amd64 too.
- `shape-any` is emitted with at most 8 candidates (`--icall-max8`): 64 leave no crowding for it to show. `path shape-any at
  max-tcands` (the review) holds that the same image at today's limit runs as the evaluator.
- `path no-wrets` runs native-wheld's too (the review), and `fctl`'s row bounds its steps (1 on arm64, 319 on amd64).

### 22.4 The two rows that failed under load (after-tag 105)

**`probe poll`** judged one sample's longest collection with the poll (under 0.25 s). A collection's marking is concurrent: its
length is the cores it gets. Beside ten busy processes the longest was 0.68 to 2.85 s in 12 samples of 12, the poll there and
the ticker's gap 0.01 s in the two printed whole; and the gap alone does not judge it either, since a loop without its poll
left it at 0.031 s in one sample of four (the collection then waits for the loop in its marking, the world not stopped). What
does not move is that a loop without its poll lets nothing that needs the whole world end before it does. `flatrun --gc-probe`
now also stops the world every 20 ms (`runtime.Stack` of every goroutine), and the row counts the stops: 139 to 284 with the
poll, 1 to 4 without, under every load tried. The row is ok when one of up to six samples has 20 stops or more and the longest
under 0.25 s (0.01 to 0.09 s seen), and the loop without its poll has fewer than 20 in a run of over a second.

**`leak native-wframes`** compared one sample's live heap at L 120 and L 480. Load only adds to it (a later marking finds more),
so the row takes the least of up to six samples at each, and ends at the first that decides. And it was **empty since queue
832**: the leak it guards (review 819's M1, a frame kept by each longjmp out of a natively called frame's wide step) needs
j2's call through a pointer to be a step, which 832 made native. With the loader's fix taken out, the row's image passed
(39 and 39 MB), and the counter in its place counted no such longjmp. Its image is now emitted with `--icall-step`, j2's steps
are counted (120000 at L 120), and the fix taken out gives 51 to 62 MB at L 120 against 118 to 142 MB at L 480.

| | planted load | with the fix | the failure planted |
|---|---|---|---|
| probe poll | 4 busy processes, host load 24 to 26 (10:18 to 10:19 UTC) | ok, sample 1: 198 stops, the longest 0.031 s | FAIL, 4 samples of 4: 3 stops each |
| leak | the same | ok, sample 1: 36 and 28 MB | FAIL, 3 samples of 3: 60 to 62 and 118 to 136 MB |
| both | 12 busy processes, host load 17 to 24 (10:17) | ok twice: 157 and 177 stops; leak at sample 2 (36 38, 47 37 MB) and 1 | not run |
| both | the host itself slowed (10:50 to 10:52) | ok: 158 stops; leak at sample 2 (32 36, 43 36 MB) | FAIL: 2 and 3 stops; 51 56 and 127 142 MB |

The old single sample would have failed the leak at the second and the fourth line (47 against 36 + 8, 43 against 32 + 8 MB).
Each row has its failure as a permanent control, judged by the same function: `poll-off` (the countdown never at zero) and
`wfree` (`flatrun --native-wfree off`: the frame kept).

### 22.5 The proofs

arm64, 2026-12-20, times UTC; the branch's base is bbfbfa673.

| check | at | result |
|---|---|---|
| `native-sample --isa arm64`, the base | 09:40 to 09:45 | 114 judged, 0 failed |
| `native-sample --isa arm64`, the tip | 12:20 to 12:27 | 132 judged, 0 failed |
| LIST8, TORTURE62, ci-run at 52281a119 (`bin/core-kernel native`) | 09:46 to 10:10 | 8, 62 and 30 programs as the evaluator, 0 refused |
| LIST8, TORTURE62, ci-run at 4289c50c4 (the same units, emitted again) | 11:16 to 11:43 | 8, 62 and 30 programs as the evaluator |
| `native-sample --decode-only`, arm64 and amd64 | 11:43 to 11:51 | 45 and 50 judged, 0 failed; templates among them |
| check, enc, flat-sample, flat-compile-sample, c-sample, cstruct-sample | 11:51 to 11:52 | 0 failed |

A first whole run at fda9c51ce (11:06 to 11:13) had one failure of 132: `shape-any`, whose crowding of 8 candidates the new
limit of 64 took away; 4289c50c4 gives the control its old limit.

The review's fix round, at a0bc26459 (arm64, the same day, under the big-job lock):

| check | at | result |
|---|---|---|
| `native-sample --isa arm64` | 14:57 to 15:06 | 146 judged, 0 failed |
| native-sample's amd64 rows on arm64, the images run by x86i in process (a scratch runner, not of the tree: queue 877) | 15:06 to 15:18 | 128 judged, 0 failed; left out: `k`, `probe poll` and `poll-off` |
| LIST8 | 15:18 to 15:20 | 8 programs as the evaluator, no call cut |
| images of 512972b11's emitter and the tip's: LIST8 and ci-run's fnptr-result-width and thread-abort on arm64, fnptr-result-width and atomic-gcc on amd64 | 15:20 to 15:25 | 12 images, byte for byte the same |
| `native-sample --decode-only`, arm64 and amd64 | 15:25 to 15:30 | 47 and 52 judged, 0 failed |
| check, enc, flat-sample, flat-compile-sample, c-sample, cstruct-sample | 15:30 | 0 failed |

The limit of 1024 as ruled (queue 891 (b), at da033a942; arm64, 2026-12-21, under the big-job lock):

| check | at | result |
|---|---|---|
| native-cut and native-big emitted with `max-inline` 4096, 2048 and 1023 (a copy of native.ae first on the path), and native-big's images run natively | 09:22 to 09:24 | `calls cut` fails 4096 (four calls cut) and 1023 (many alone), takes 2048; native-big's lower bounds fail 4096 and 2048 (flat.copy 7, flat.zero 6), each run as the evaluator |
| `native-sample --isa arm64` | 09:24 to 09:29 | 146 judged, 0 failed; native-big 101, 63 and 55 steps, its 1024-byte functions without a copy's step, its 1031-byte ones with them |
| c2j's compile check (`bin/arbace-go --host-compile-check`) over arbace.kernel.native | 09:24 to 09:25 | 36 sources compiled, 0 failed |

### 22.6 What runs only on the main host (x86_64)

amd64's side is checked here as text alone, by the loader's amd64 check. Owed there:

- `bin/core-kernel native-sample` on amd64: **expected, until it ran there**, `132 judged, 0 failed` (arm64's 146 less its
  own rows, with `icall-nobound` since the limit is 1024; 128 of them judged on x86i at a0bc26459, the other three `k`,
  `probe poll` and `poll-off`). New since 832: the seven fixtures' probes, `calls cut`, the ten controls of their table,
  `path no-wrets` twice, `path shape-any`, `poll-off`, `wfree`, h256's row and `wide-notop`.
- `bin/core-kernel native --cstruct --corpus ci-run` on amd64: 30 programs, 30 as the evaluator, 0 differ.
- `native --only LIST8` and `native --only TORTURE62` on amd64 (§19.5): 8 and 62 as the evaluator, 0 differ. On arm64 they
  ran here at the base and at 4289c50c4, LIST8 at the fix round's tip too.
- Each of the three is to print `calls through pointers with candidates left out: 0`.

## 23. CR12's next slice (cr12-next-1221): long double's compares and conversions on arm64, as built

The base is 5f7c995fa (queue 891 (b)'s tip: CR12-P42 as ruled, the inline limit 1024). Nothing ruled before changes: ci's
convention (CR12-P40), P25/P26's routines and P35's out-of-range conversions stay as they are; this slice adds templates to
them and changes no image format, no loader, no runner.

### 23.1 Which slice, and why

§22.1's census leaves three kinds, in order: the natives of ci (system calls: by design, no template's), each callee's first
entry (1427 steps in 98 programs), and the long double conversions and comparisons that 737's routines leave (num.conv 873
and num.cmp 154 in the corpora, nearly all in ci-run's ftoi-x86.c, and more in the fixtures).

- **First entries need a ruling.** A first entry is a step because Go checks a function's words (`checkWords`, then
  `checkPolls`) when Go first enters it, and fills its `fntab` entry only then (§15.2: "no word runs unchecked"). That is
  CR12-P4 as amended in §9, the decoder's check at first entry, carried with P1 to P8. Taking these steps away moves where the
  check runs, which is a new decision: CR12-P44 below, with its options. It is not built here (ruled (c) by the user,
  2026-12-22 05:28 UTC; cr12-entry-1222 builds it: §23.5).
- **The long double operations need none.** They are crt's own code written as templates, which is what P25 and P26 (crt's
  fast paths in A64, `FFlags` and `RoundMode` reached through the context's words 27 and 28) and P35 (x86's out-of-range
  values inline) already did, with the slow paths left as the operation's step (P6 (b)). So this slice takes them. Its small
  choices are CR12-P43, built on the recommendation and confirmed by the user, 2026-12-22 05:28 UTC (§23.5).

### 23.2 What was built (arbace/kernel/native/arm64.ae; amd64 unchanged, CR12-A13)

- **Compares** (`gen-qcmp`, x87 and binary128 alike; crt's `qCmp`, `qmag` and `CmpOp`).
  - Before, an operand with an exponent of all ones was the operation's step.
  - Each operand's exponent of all ones is now tested on its fraction: x87's bits 0 to 62, binary128's 112 bits.
  - An infinity, x87's pseudo-infinity included, is compared by its sign-magnitude key, as before for finite values. `qmag`
    puts the pseudo-infinity below the infinity.
  - A NaN branches to an unordered tail:
    - the result is 1 for `ne` and 0 for every other op;
    - FE_INVALID (1) is or'd into crt's `FFlags` for `lt`, `le`, `gt` and `ge`;
    - for `eq` and `ne`, FE_INVALID only when an operand is signaling, its quiet bit 0 (x87's bit 62, binary128's bit 111):
      the tail tests the first NaN's quiet bit, then the other operand in full (a NaN, and quiet or not).
  - No step is left in the compare's code. `raise-flags!` is the or into `FFlags`, through the context's word 27.
- **A long double to a double or a float** (`.Float64` and `.Float32` of x87; crt's `Float64` fast path and `fbits`).
  - Before, only an exact normal value was native.
  - A normal value whose biased exponent in the target is in the normal range ([1, 2046] for a double, [1, 254] for a float):
    - its 64 bits are rounded to 53 or 24 to nearest even when `RoundMode` is 0;
    - FE_INEXACT (32) is raised when bits drop;
    - a carry into the next binade adds one to the exponent, and a carry past the largest is the step (crt's overflow:
      FE_OVERFLOW and an infinity).
  - Bits dropped under another rounding mode are the step (fpack's directed rounding).
  - A significand of 0 gives the zero of its sign, a pseudo-zero's too.
  - An infinity gives the target's infinity.
  - A NaN is made quiet: its payload's top bits (62 down) are kept, and FE_INVALID is raised when it is signaling (bit 62 is
    0).
  - Still the step: a denormal or an unnormal (the integer bit 0), and a result out of the normal range.
  - A float made by this template is a quiet NaN or no NaN, so its conversion to a double skips its NaN check (`:qnan`).
- **A double to a long double** (`crt/WFromFloat64` to x87; crt's `qOfBits`). Before, only a normal double was native.
  - A zero gives the zero of its sign.
  - A subnormal is normalized, exactly: its fraction shifted up by its leading zeros k (`clz`), the exponent 15360 − k.
  - An infinity gives x87's (the integer bit alone).
  - A NaN is made quiet: the integer and quiet bits set, the fraction below them. FE_INVALID when signaling (bit 51 is 0).
  - No step is left.
- **The templates' test** (`templates`, arm64): 697 sites and 6260 functions at the base, 739 and 6327 here. The forms' names
  are unchanged, so `a64Allowed` is too: the new code uses `clz`, `bfi`, `ubfx`, `tbnz`, `orr` with a shifted register, and
  others already in the whitelist.
- **Emit's controls**: eleven flags, one for each rule the new code keeps (§23.4). Each changes the image only when given.
- **amd64**: its wide class stays its steps (CR12-A13). Its images, and arm64's images with no long double operation, are
  unchanged byte for byte. Checked here: c-sample, native-sample, native-oob, native-fenv, native-wheld, native-agg,
  native-shape and native-big, emitted by each emitter, the same on amd64; on arm64 the same except c-sample's `main` and
  native-sample's `fctl`, `ldops`, `lddiv` and `wides`.

### 23.3 What it gives: the census (arm64; `flatrun --native-census` joined by `arbace.kernel.native.census`, as §22.1)

**The corpora**: LIST8, TORTURE62 and ci-run's 30 programs, 100 runs of 98 programs (the units of §22.1, kept). Each was
emitted by each emitter, the base's census read with the base's emitter. Every run gives the evaluator's status and output
at both (0 differ in each corpus). Steps, and programs:

| kind | construct | the base | here |
|---|---|---|---|
| num.conv | from a long double (x87 to a double or a float) | 776 in 1 | 0 |
| num.conv | to a long double (a double or a float to x87) | 97 in 2 | 0 |
| num.cmp | long doubles: gt 96, lt 24, ge 12 (ftoi-x86); eq 18, ne 4 (builtin-fpclass-fl) | 154 in 2 | 0 |
| every other kind and construct | | 4618 | 4618, row for row |
| **all** | | **5645** | **4618** |

The 1027 steps that went away are every long double conversion and compare the corpora still stepped: ftoi-x86.c's NaNs,
infinities and ±0 through `(float)`, `(double)` and its compares, builtin-fpclass-fl's NaN compares, and
builtin-assoc-barrier's one conversion. What is left, by steps:

- ci's natives (2737 in 98);
- first entries (1427 in 98);
- calls through pointers with at most 8 candidates, which are first entries and ci's natives (232 in 98);
- loads and stores: a second thread's stack, NaNs, and others, as in §22.1 (118);
- long double's arithmetic off its fast paths, products over 128 bits, and a division (71).

Of these, first entries need a ruling (CR12-P44).

**The fixtures.** native-sample's default run, at the base and here: both give status 95 and the same output, and every one of
its 56 units is native. The rows whose steps changed:

| function | the base | here |
|---|---|---|
| `wides` | 13 steps (num.conv 6, num.cmp 2) | 5 (num.float 1, num.int 3, core.return 1) |
| `lddiv` | 20 steps (num.cmp 9, 18 nested) | 11 (9 nested) |
| `ldops` | 11 steps (num.cmp 3) | 8 |

native-ldconv (§23.4), its steps by kind:

| | the base | here |
|---|---|---|
| num.cmp | 2142 | 0 |
| num.conv | 239 | 114 |
| core.call (ci's natives and first entries) | 6357 | 6357 |
| flat.store (a float NaN's store) | 20 | 20 |

The 114 conversions left are the denormals, the unnormals, the results out of range and the directed modes' inexact values.

A probe outside the tree (`.tmp/cr12n/probe/ldrand.c`) draws 512 random x87 values. Their exponents are drawn near the
edges that matter: double's and float's ranges, zero, x87's specials. The probe:
- compares each value with itself and the 23 after it, by all six ops;
- converts 2512 values to a double and a float under each of the four rounding modes;
- widens 4000 random doubles;
- hashes every result's bits with its flags.

Run natively at the base and here, it gives the evaluator's output and status (123). The steps: num.cmp 8634 at the base,
0 here; num.conv 22068 at the base, 16568 here (the directed modes' and the out-of-range values').

### 23.4 The fixture and its controls (native-sample, arm64)

test/core/kernel/native-ldconv.{c,nodes,core,out} is built by `CI_NO_MUSL=1 bin/ci nodes` and `arbace.kernel.cstruct/flat-text`
(native-fenv's way, without musl). It needs no libc: `feclearexcept`, `fetestexcept` and `__fesetround` are ci's natives,
and its output goes through `__syscall3` write. It prints four hashes, each over a result's bits and its flags:

- `cmp-x87`: all six ops over every pair of 19 x87 values:
  - ±0, ±1, 2;
  - a denormal and a pseudo-denormal, and the smallest normal;
  - the largest finite value of each sign;
  - ±infinity, and two pseudo-infinities (the integer bit 0);
  - quiet NaNs, one of them negative with a payload, a signaling NaN, and two pseudo-NaNs;
- `cmp-f128`: the same over 11 _Float128 values: zeros, ±1, the largest finite, ±infinity, quiet and signaling NaNs;
- `narrow`: 32 x87 values to a double and a float under each rounding mode. Among them:
  - exact values;
  - for the double's 11 dropped bits and for the float's 40: values below a half, ties to even and to odd, values above a
    half, and a carry into the next binade;
  - the edges of each format's normal range: the largest binade, a carry past it, the smallest normal, and a value below it;
  - 0.1;
  - zeros and a pseudo-zero;
  - a denormal and an unnormal, whose conversions are steps;
  - infinities and a pseudo-infinity;
  - quiet and signaling NaNs with payloads, and a pseudo-NaN;
- `widen`: 16 doubles and 4 floats to a long double:
  - the doubles: zeros, subnormals of either sign, the smallest normal, 1, the largest finite, infinities, and quiet and
    signaling NaNs with payloads;
  - the floats: a subnormal, -0, the largest subnormal, and -infinity.

It runs as the evaluator and as ci (status 50). Its row in native-sample's table of probes is
`native-ldconv 50 arm64=num.cmp:0,num.conv:100-120`. `arm64=` is new: a bound that holds on arm64 alone, since amd64's wide
class is its steps. The row fails at the base (num.cmp 2142, num.conv 239). The upper bound catches a template that falls
back to the step; the lower bound catches one that takes in a case that must stay the step. `wides`'s row now requires its
long double compares and conversions to be native on arm64 (its steps `num.float 1, num.int 3, core.return(ret) 1`).

The controls are emit's flags, each a rule broken. Each must change the one line of native-ldconv's output that its rule
feeds, which the row checks against the evaluator's. They ran one after another (arm64, 2026-12-21, 21:26:26 to 21:26:50);
all eleven were caught:

| control | the rule broken | status (50) | its line |
|---|---|---|---|
| `--ldcmp-nan-key` | no NaN test: a NaN compared by its key | 45 | cmp-x87 differs |
| `--ldcmp-inf-nan` | an infinity taken as a NaN | 110 | cmp-x87 differs |
| `--ldcmp-quiet` | no FE_INVALID for an ordered op on a NaN | 50 | cmp-x87 differs |
| `--ldcmp-eq-invalid` | FE_INVALID for eq and ne on a quiet NaN | 50 | cmp-f128 differs (checked on binary128's line) |
| `--ldcvt-trunc` | truncated, not rounded to nearest even | 48 | narrow differs |
| `--ldcvt-no-inexact` | no FE_INEXACT | 18 | narrow differs |
| `--ldcvt-nan-raw` | a NaN's quiet bit not set | 50 | narrow differs |
| `--ldcvt-special-sign` | the zeros', infinities' and NaNs' sign dropped | 50 | narrow differs |
| `--ldext-sub-skew` | a subnormal's exponent one more | 18 | widen differs |
| `--ldext-nan-quiet` | no FE_INVALID for a signaling NaN | 50 | widen differs |
| `--ldext-special-sign` | the zeros', infinities' and NaNs' sign dropped | 50 | widen differs |

native-sample runs them on arm64 (EOF8, after the table of cuts) and checks each line against the evaluator's. native-ldconv
is in `--decode-only`'s list on both ISAs.

### 23.5 Decisions (CR12-P43, CR12-P44; both ruled 2026-12-22)

Both were written here as built on the recommendation and not ruled (cr12-next-1221). **The user ruled them on 2026-12-22 at
05:28 UTC** (item 452): CR12-P43 confirmed as built, (a) to (d); CR12-P44 (c), a caller's direct callees checked at the
caller's own first entry, which main's cr12-entry-1222 builds. The texts below are the ones the user ruled on. Item 454
(§23.9) since changed what (a) and (b) do with x87's unsupported encodings, by gcc 15.2's measured bytes, not by a new choice.

> **CR12-P43. Long double's compares and conversions, natively** (arm64). Built on the recommendation; **confirmed by the
> user as built, (a) to (d), 2026-12-22 05:28 UTC.**
> (a) *Compares*: an infinity compared by its key and a NaN unordered, FE_INVALID raised as crt's CmpOp raises it, in the
> template (as built); or an exponent of all ones the step, as before. Recommended: as built. These are crt's own branches,
> and native-ldconv's two compare lines hold each of them.
> (b) *A long double to a double or a float*: rounded to nearest even inline when `RoundMode` is 0, with the specials (zeros,
> infinities, NaNs) inline, as built; denormals, unnormals, results out of range and the directed modes' inexact values the
> step. Or every mode inline (fpack's directed rounding: a tail for each mode), or only exact values, as before.
> Recommended: as built. The directed modes are rare outside fenv's tests, and their step is crt's own code.
> (c) *A double to a long double*: every class inline (zeros, subnormals normalized by `clz`, infinities, NaNs), as built; or
> normals alone, as before. Recommended: as built. With this, no conversion of a double to x87 steps.
> (d) *The float NaN's second check*: a float made by (b)'s template is a quiet NaN or no NaN, so its conversion to a double
> skips the NaN check (`:qnan`), as built; or the check kept. Recommended: as built. The control `--ldcvt-nan-raw` shows that a
> NaN left signaling changes the narrow line.

> **CR12-P44. First entries** (§15.2; CR12-P4 as amended in §9). This is now the largest kind left after ci's natives: 1427
> steps in 98 programs, 7 a program in the median. Not built here. **Ruled (c) by the user, 2026-12-22 05:28 UTC; main's
> cr12-entry-1222 builds it.**
> (a) *As now*: Go checks a function at its first entry from Go, and a native call to a function not yet checked is the
> evaluator's call step.
> (b) *Every function checked at load* (`Prepare`), as P4 first said: no first-entry step. The cost is the whole image's
> decode at load, functions never run included.
> (c) *A caller's direct callees checked at the caller's own first entry*, their `fntab` entries filled then: no step for
> direct calls. Checking is still lazy, one level ahead. Calls through pointers keep theirs, unless their candidates are
> checked the same way.
> (d) *A check exit*: a native call to an unchecked function exits to Go with a new kind of exit. Go checks the callee,
> fills its `fntab` entry and resumes the native call. Lazy, exact, and no evaluator step. It needs an exit kind and a resume
> point in the call's sequence.
> Recommended: (c) or (d), for the user to choose; (b) if load time does not matter. Each keeps "no word runs unchecked". (d)
> changes the image's exits, so CR12-A19's amd64 check would need the same exit.

### 23.6 The proofs

The one proof, at 81b0cc94b, ran on arm64 on 2026-12-21 under the big-job lock, with times in UTC. The tree was clean.

| check | at | result |
|---|---|---|
| `native-sample --isa arm64` | 21:56:07 to 22:01:16 | 158 judged, 0 failed. This is §22.5's 146 plus native-ldconv's row and its eleven controls. native-ldconv: status 50, num.cmp 0, num.conv 114. `wides`: 5 steps. `probe poll` and `leak native-wframes` passed at their first sample. |
| `native-sample --decode-only`, arm64 | 22:01:16 to 22:02:53 | 48 judged, 0 failed. The templates' row passed: every form in the whitelist, none missing and none dead. |
| `native-sample --decode-only`, amd64 | 22:02:53 to 22:06:08 | 53 judged, 0 failed |
| check, enc, flat-sample, flat-compile-sample, c-sample, cstruct-sample | 22:06:08 to 22:06:43 | 0 failed. In order: 26 samples, 2 pairs and 46 controls; 78 checks; 5 judged; 4 judged; 20 judged; and cstruct-sample's 13 rows ok. |
| `native --only LIST8` | 22:06:43 to 22:09:04 | 8 programs, 8 as the evaluator, 0 differ. 2749 units native, 0 refused, and 0 calls through pointers with candidates left out. |
| c2j's compile check (`bin/arbace-go --host-compile-check`) over arbace.kernel.native and arbace.kernel.native.arm64 | 22:09:04 to 22:09:54 | 40 sources compiled, 5016 classes, 0 failed |

The controls (§23.4), the census (§23.3) and the probe ran before the proof, by hand, at 48656d3b3's content.

### 23.7 What runs only on the main host (x86_64)

amd64 is checked here as text alone, by the loader's amd64 check (`--native-check`, the decode-only rows). Its images are the
base's byte for byte (§23.2). Owed there, in addition to §22.6's list, which still holds:

- `bin/core-kernel native-sample` on amd64. **Expected, until it has run there**: `141 judged, 0 failed`. That is §22.6's 132
  plus native-ldconv's row of probes (status 50, the evaluator's output, no bound on amd64) and item 390's eight rows
  (§23.8: native-wlstack's four probe rows and its four `wlstack-moved` rows). The eleven controls, the `arm64=` bounds and
  `control wlheap-off` are arm64's.
- `native-sample --decode-only` on amd64: one row more than before (native-ldconv, emitted for amd64 and checked). It ran here
  (§23.6), so it is not owed; item 390 adds native-wlstack's (§23.8), run here too.
- Item 390's stress on amd64 (§23.8): each fixture's default run natively with `flatrun --native-stack-move on`, against the
  evaluator. amd64 runs the same Go code (`Run`, `run`, `heapWords`), and its code copies wide values within the area since
  CR12-P42 (c). Expected: as on arm64, every fixture as the evaluator. The corpora too: `bin/core-kernel native --only LIST
  --stack-move` over LIST8, TORTURE62 and ci-run's 30, expected 0 differ, as on arm64.

### 23.8 Item 390: a frame's wide area on Go's stack (found on the way; fixed on cr12-wl-1221)

The probe of §23.3 found a run that was not the evaluator's, at the base too (5f7c995fa's emitter gives the same image). It
became item 390, fixed on the branch cr12-wl-1221 (from c85b057da). The program is test/core/kernel/native-wlstack.c, case
a:

```c
static unsigned long ga(void) { return 5; }
static long double fa(void) { union L u; ga(); u.m[0] = 0x8000000000000009ul; u.m[1] = 0x3fff; return u.l; }
int main(...) { for (int i = 0; i < 3; i++) { union L u; u.l = fa(); say("a", u.m[0]); } ... }
```

Natively at c85b057da, fa's first call returned 0 (both limbs). The evaluator, ci and the later calls (fa then natively
called, its area the arena's) gave the value.

**The mechanism.** nativeBody.Run made the frame's wide area `wl` with `make` (go/arbace/coreflat/native.ae:517 at
c85b057da; the printed .tmp/core-flat/go/coreflat/native.go:523). The pinned toolchain's escape analysis (`go build
-gcflags=arbace/coreflat=-m`) reports it "does not escape", and a slice that does not escape and is at most 32 bytes stays on
the goroutine's stack (one x87 register is three words, 24 bytes). `run` gave its address to the code as an integer, the
context's word 26 (native.ae:544). A step's Go code moved the stack, and Go updated `wl` but not word 26. The code then wrote
the register where the stack had been, and `wsyncIn` read the moved area's count, 0, so the return took Go's register: zero.

**When the stack moved.** A scratch runner (c85b057da's code, printing word 26, `wl` and `env`'s address after each step)
showed that the stack moves at the step that is ga's first entry, which checks ga, whenever the stack is then smaller than the
check needs. For native-wlstack:
- at the default GOGC it moved in 7 of 8 runs, each with word 26 ≠ `wl` and the result 0;
- the one run where it stayed gave the value;
- with `GOGC=off` it stayed.

So a collection had shrunk the stack after the unit was read, and the check grew it again. The smaller first probe (q9.c)
failed with `GOGC=off` too, its reading having grown the stack less. The same holds for any step or yield, since Go may grow
or shrink a goroutine's stack whenever its own code runs.

**The fix** (go/arbace/coreflat/native.ae). `heapWords`, a function not inlined (`^:go/noinline`) that returns its `make`,
makes the area: "escapes to heap" (`-m`). It removes the class, not this program alone. Every address the context holds is
now the heap's, a slab's or a global's, never the stack's:

| word | what | where it lives |
|---|---|---|
| 0, 17 | the frame's integer slots, `fr.I` | the heap: ci's Call (go/arbace/ci, printed prog.go:256, "escapes to heap"); a natively called frame's, the arena |
| 25 | the frame's float slots, `fr.F` | the heap: prog.go:259, "escapes to heap" |
| 2 | the statics, `p.Statics` | the heap: a field of the program, grown by `append` |
| 3 to 14 | the windows: each slab's base, limit and host delta | the slabs' bytes: `make` in crt's Mem, stored in its slabs (the heap), or a host mapping; set again after every call's step |
| 20, 21 | the arena's top and limit | the heap: `arena`, a global's `make` of 1<<20 words |
| 24 | `fntab` | the heap: native.go:273, "escapes to heap" |
| 26 | the wide area: the frame Go entered's `wl`, or a natively called frame's in the arena | the heap: `heapWords` (was the stack) |
| 27, 28 | crt's `FFlags` and `RoundMode` | globals |
| 1, 18, 22, 23 | the C stack's base and pointers | the machine's addresses, not Go's |
| 15, 16, 19 | the entry's offset, the poll's budget, the function's index | no address |

The context `env` is itself on the goroutine's stack. Its address is passed at each entry and never kept across one, and Go
runs nothing while the code runs.

**amd64** runs the same `Run` and `run` (native.go, `linux && (arm64 || amd64)`), so the fix is its too. Its wide loads are
steps that write the area through Go's slice, so case a alone does not show it there. Its code still copies wide values
within the area (CR12-P42 (c)).

**The checks** (native-sample, both ISAs unless said).
- native-wlstack's four cases are probe rows, each natively as the evaluator:
  - a: the program above;
  - b: three wide registers;
  - c: a native of ci's step in the callee's place;
  - d: the value loaded before the step.
- `wlstack-moved`: the four cases again with `flatrun --native-stack-move on`, which moves the stack after every step: grown
  past 512 KiB by `stackDeep`, then shrunk by `runtime.GC()`.
- `control wlheap-off` (arm64's): `--native-wlheap off` makes the area as before. Case a's first line must differ from the
  evaluator's, and it does in every run. Measured: 8 of 8 with the stress, and also c, whose one register held the area; 9
  of 12 without it, at the default GOGC.
- At c85b057da's runner, case a failed at the default GOGC in most runs, which is the failing-first.

**The stress over every fixture** (by hand, 22:21 to 22:23): the default runs of the 21 fixtures natively with
`--native-stack-move on`. With the fix, all 21 are as the evaluator. With `--native-wlheap off`, native-wlstack alone differs.

**The stress over the corpora** (arm64, 2026-12-21, by hand under the big-job lock, times in UTC). The census's units
(LIST8, TORTURE62, ci-run's 30, the flat units of .tmp/862/corp) were emitted by this tree's emitter. Each program ran on
the evaluator and natively with `--native-stack-move on`, its budget ten times `native`'s. Every program gave the
evaluator's status and output, and every one ran native code:

| corpus | at | programs | as the evaluator | ran native code | units entered | entries | steps, each followed by a move |
|---|---|---|---|---|---|---|---|
| LIST8 | 22:40:50 to 22:42:41 | 8 | 8 | 8 | 233 | 246 | 448 |
| TORTURE62 | 22:42:47 to 22:46:23 | 62 | 62 | 62 | 1000 | 1125 | 1596 |
| ci-run | 22:46:23 to 22:54:21 | 30 | 30 | 30 | 1138 | 1188 | 3533 |

The statuses and outputs also equal the census's evaluator records (.tmp/862/corp/*.ev), 100 of 100. `bin/core-kernel native
--stack-move` runs the same stress within the corpus verb. Its one run, `native --only LIST8 --stack-move` from 22:54:42 to
22:56:49, gave 8 programs as the evaluator, 0 differ, 2749 units native. amd64's corpus stress is owed with §23.7's.

**The proof** ran once at 2f54db097, on arm64 on 2026-12-21, under the big-job lock, with times in UTC. The tree was clean.

| check | at | result |
|---|---|---|
| `native-sample --isa arm64` | 22:25:01 to 22:30:03 | 167 judged, 0 failed: §23.6's 158, native-wlstack's 4 probe rows, 4 `wlstack-moved` rows and `control wlheap-off`. `probe poll` and `leak native-wframes` passed at their first sample. |
| `native-sample --decode-only`, arm64 and amd64 | 22:30:03 to 22:34:58 | 49 and 54 judged, 0 failed |
| check, enc, flat-sample, flat-compile-sample, c-sample, cstruct-sample | 22:34:58 to 22:35:31 | 0 failed. check has 27 samples and enc 79 checks, native-wlstack.core among them. |
| `native --only LIST8` | 22:35:31 to 22:37:34 | 8 programs as the evaluator, 0 differ |

No namespace under arbace/ changed, so c2j's check had nothing to compile. The changed Go (go/arbace/coreflat,
tools/flatrun) is built by bin/lib/core/flat-build, with the pinned toolchain, for every flatrun check above. It is not part of
Arbace's executable.

### 23.9 Items 452-454 (cr12-x87u-1222, from 685f11276): x87's unsupported encodings; the stress at yields

Review rv12 of cr12-next-1221 and cr12-wl-1221 (2026-12-22) found both ready, with one Low finding and one out of scope; main
made them items 453 and 454, and 452 the rulings of §23.5.

**Item 454: x87's unsupported encodings are invalid operands.** The 387 and later do not support an x87 value whose exponent
is not 0 and whose integer bit is clear: a pseudo-infinity, a pseudo-NaN, an unnormal, a pseudo-zero (Intel's SDM vol. 1,
§8.2.2; a pseudo-denormal, the exponent 0 with the integer bit set, stays supported). crt took them as values: a
pseudo-infinity an infinity below the true one, a pseudo-NaN a NaN of its payload, an unnormal or a pseudo-zero its value; the
templates of §23.2 copied that. gcc 15.2's -O0 code on x86-64 (the queue's data/rv12, answers-amd64.txt, review rv12's
x87u.c) takes each as an invalid operand: every compare unordered with FE_INVALID on ==, !=, < and >; every conversion to a
double or a float the indefinite (fff8000000000000, ffc00000) with FE_INVALID. 70 of x87u.c's 130 lines differed from crt.
- crt (go/arbace/crt/wide.ae): `xunsup` names the encodings. `qun` reads one as the indefinite (a negative quiet NaN), so
  `qCmp` answers unordered and `fbits` the format's indefinite; `qsnan` reports one as raising FE_INVALID wherever a
  signaling NaN does (CmpOp's == and !=, fbits, Conv, qnanop); `qnanop` gives the indefinite for one. `qmag` is unchanged
  (its callers never key an unsupported encoding now; its doc says so).
- The arithmetic: review 780's L1 (a pseudo-NaN operand the indefinite with FE_INVALID; test/c/run/x87-nan.c's 12 pseudo-NaN
  rows, in ci-run's records as passing) was lost in the after-tag merge: at 685f11276 `bin/ci run test/c/run/x87-nan.c` printed
  12 rows differing (07:56 to 08:03 UTC, rc 12); with the rule, 0 (08:10:53 to 08:11:06, rc 0).
- arm64's templates (arbace/kernel/native/arm64.ae): `gen-qcmp` sends an unsupported x87 operand to FE_INVALID and unordered
  for every op (eq and ne too); the x87 conversion to a double or a float gives the indefinite with FE_INVALID inline (a
  pseudo-zero was a zero inline, an unnormal its step). amd64's file is untouched: its wide class is its steps (CR12-A13),
  so it followed crt at this base; merged with cr12-x87-1222, the x87 itself gives these answers (§24.2) and native-x87u,
  native-x87fix and native-x87a run on it with bounds of 0.
- The fixture test/core/kernel/native-x87u.{c,nodes,core,out}: x87u.c, its .out gcc 15.2's bytes. Its probe row: status 0,
  the evaluator's output its .out, native as the evaluator, arm64's bounds num.cmp 0 and num.conv 2 (the pseudo-denormal's
  two conversions, its step). Failing first: at 685f11276 the evaluator and the native code (both the base's) printed
  data/rv12's answers-crt.txt, 70 lines from the .out; the base's image on the new crt, 67.
- Controls (emit; native-sample, arm64): `--ldcmp-unsup-ordered` (an unsupported operand keyed as before: 56 cmp lines
  differ) and `--ldcvt-unsup-value` (converted as before: 4 dbl, 4 flt and 3 flags lines differ).
- native-ldconv.out moves: its pseudo-infinity, pseudo-NaNs, unnormal and pseudo-zero; its four hashes are chained, so all
  four lines, and the status, 50 to 22. Its num.conv steps 114 to 106 (the unnormal's 8, inline now); its eleven controls
  still differ from it.
- **CR12-P72 (was x87u-1; main's ruling, 2026-12-22: follow gcc's bytes).** Built first as crt's one rule (the indefinite
  for every conversion); gcc 15.2's run of x87u2.c (the queue's data/x87u, answers-amd64.txt: 49 of its 176 lines differed)
  shows libgcc's conversions do not follow it, so crt follows gcc:
  - `(__int128)x`, `(unsigned __int128)x`: libgcc2.c's __fixxfti and __fixunsxfti, x87 arithmetic of their own
    (crt's fixxfti, fixunsxfti, fistu64f): a < 0 ? -fixuns(-a) : fixuns(a); fixuns: the high word (UDItype)(a / 2^64), the
    rest's low word added. An unsupported encoding (an unordered compare) gives 8000000000000000 in both words, +infinity 0,
    0, each with FE_INVALID; 1.0 raises FE_INEXACT (its high word's conversion of 2^-64).
    From 2^128 on (c-byval-1222, its merge's review), the low word's x - 2^63 is rounded by the x87: FE_INEXACT beside
    FE_INVALID (`fistu64f` subtracts by qAddSub for its flag); 2^128 and -LDBL_MAX are the fixture's values 8 and 9.
  - `(_Float128)x` and `(_Float16)x`: __extendxftf2 and __truncxfhf2 read x87's bits as they stand, the integer bit unread
    (crt's qunraw): a pseudo-infinity an infinity, a pseudo-NaN a NaN of its fraction (FE_INVALID when its quiet bit is
    clear), an unnormal or a pseudo-zero the normal value of its exponent, a pseudo-denormal zero. x87 to double and float
    stays the hardware's (fstp: the indefinite, item 454).
  - `!x` and `(_Bool)x`: an unsupported encoding is not zero, with FE_INVALID (crt's IsZero; arm64's gen-wtest and, since
    cr12-merge-1222, amd64's wtest!, whose run lacked it on native-x87u2's 5 nflag lines; control `--ldtest-unsup-quiet`). A signaling NaN's truth test (fucomi raises FE_INVALID for one too) is left as it was: gcc's
    bytes do not cover it.
  - The fixture test/core/kernel/native-x87u2.{c,nodes,core,out}: x87u2.c, its .out gcc's lines less lflag and ulflag (the
    flags of the conversions to long and unsigned long, item 476's, printed for gcc alone). At 32b898e53 crt differed on 35
    of its 160 lines (200 since c-byval-1222).

**Item 453: the stress at yields and wide copies.** `--native-stack-move` (§23.8) moved Go's stack after each step only. A
yield returned to the code after its Gosched, and a wide copy after its copy back, with no move, so an area on the stack
written after yields alone escaped the stress: native-wlstack's new case e (fe: a loop of yields, then its one wide register
loaded and returned) with `--native-wlheap off` was caught 0 of 4 by 685f11276's flatrun with the stress, 4 of 4 now.
moveStack now runs after a yield's Gosched and in a wide copy before its copy back (go/arbace/coreflat/native.ae, its call
sites only). native-sample: a probe row for e, `wlstack-moved` over five cases, `control wlheap-off` over cases a and e.

**Item 454 widened (main, after cr12-x87-1222's amd64 slice; gcc 15.2's answers in the queue's data/x87a): three more cases,
x87's 80-bit format alone** (binary128 stays libgcc soft-fp's). The branch merged 892's line 9 (c-reconcile-1222, c687c5a8e)
first, so these sit on the reconciled NaN model (qprop, qnanconv).
- *An unsupported operand in + - * /*: the indefinite with FE_INVALID, whatever the other operand (a NaN too). qprop's x87
  rule (an operand with its integer bit clear, the default NaN) covers every unsupported encoding once qun calls each a NaN.
- *Two NaNs of equal significands and opposite signs*: the positive one, every operation, both orders. qprop takes it
  (the reconcile's x87 tie); 685f11276's qnanop took soft-fp's operand rule (ffff in four rows). test/c/run/pending/x87-nan-tie.c,
  answered (data/x87a's tie-answers-amd64.txt, 7fff in all eight rows), moved into ci-run's corpus as a self-checking program
  (`ci-run verdict: exit 0`, its expected bits gcc's), with its control in test/c/selfcheck-mutants.tsv (soft-fp's sign
  expected: it must fail).
- *Tininess after rounding*: `fpackt` detects it after rounding for x87's results (qpk) and x87's narrowings (fbits: double,
  float, _Float16): a result below the smallest normal that rounds, with the exponent unbounded, to the smallest normal is not
  tiny, FE_INEXACT alone (Intel's SDM vol. 1, §4.9.1.5's x87 behaviour, gcc's bytes). crt's x87 fast path (xround) already did
  this at nearest; the slow path (directed modes, denormal operands) and the narrowings raised FE_UNDERFLOW too. binary128's
  `fpack` is unchanged (soft-fp's tininess as before). (Since small-c-1231 binary128's results and narrowings too are tiny after rounding: libgcc's
  soft-fp has it so on x86, gcc 15.2's flags in test/c/run/f128-tiny.c.)
- **CR12-P73 (was x87u-2; main: stays as built)**: x87's narrowing to _Float16 takes the same tininess after rounding (fbits serves the
  three formats; gcc's bytes answer double and float only). Recommended: as built, the x87 source's rule; the alternative,
  _Float16 before rounding, would need fbits told the target apart.
- The native code takes these cases as crt's steps (the arithmetic off its fast paths, a narrowing to a subnormal-range value),
  so no template changed; arm64's native run of the probe equals the evaluator's.
- The fixture test/core/kernel/native-x87a.{c,nodes,core,out}: data/x87a's x87a.c (16 x 16 operands through + - * /, eight
  narrowings), its .out gcc's 2072 lines. The evaluator and arm64's native code give them; 685f11276's flatrun differs on 842.
  Probe row status 0, arm64's bound num.conv 12 (the narrowings' steps). Each case's control is a mutated crt (scratch
  flatruns, .tmp/x87u/mutants.sh in the branch's worktree): the tie as soft-fp's, the unsupported operand as its NaN, and
  tininess before rounding, each must move native-x87a's lines (§23.9's run, below); the tie's also
  test/c/selfcheck-mutants.tsv's line for x87-nan-tie.c.

**Item 465 (review of cr12-entry-1222 and cr12-x87-1222, M1): the conversions to integers.** gcc 15.2's -O0 code on x86-64
(the queue's data/rv-cr12e, x87fix.c and answers-amd64.txt) converts every unsupported encoding to the integer indefinite at
every width: (unsigned long) and (long) 8000000000000000, (int) 80000000, (short) 8000, (unsigned int) and (unsigned char)
their 64- and 16-bit fistp's low bits, 0; a pseudo-denormal 0. crt's Fist and FistU64 give it since item 454 (qun's
indefinite NaN); before it a positive pseudo-infinity's (unsigned long) was 0 (the +infinity's path) and an unnormal or a
pseudo-zero its value (685f11276: 11 of the fixture's 84 lines). arm64's template (gen-x87-fix) took an unnormal and a
pseudo-zero as values; it sends them to the indefinite now (the exponent not 0 nor all ones and the integer bit clear),
control `--ldfix-unsup-value` (10 lines differ). gen-x87-int (crt's Uint64) gives such an encoding 0, as qtrunc of a NaN;
no fixture reaches it. The fixture test/core/kernel/native-x87fix.{c,nodes,core,out}: x87fix.c, its .out gcc's cvt lines;
its inv lines (FE_INVALID after each conversion) are printed for gcc alone. amd64's template is main's (cr12-x87-1222).
- *Not built, for main*: gcc raises FE_INVALID on every conversion to an integer that is out of range, a NaN or unsupported;
  ci raises none for any of the three types (float and double: ci's cvtt64 and cvtt32 in go/arbace/ci/expr.ae, f2i; long
  double: crt's Fist and FistU64), so long double follows the others here, and the flag is one item for all three.

**Item 475 (main's ruling: a15ff8646 is right, a machine maps its read-only segment in pages).** Queue 781's slab ends on a
page, so native-ro's argument 13 and native-big's 1 read the page's zeros instead of faulting: the rows `native-ro 139` and
`native-big 139` and the controls ro-any and range-first failed at 685f11276. The fixtures move, not crt: native-ro's
argument is 4093 (its 4 bytes cross the page's end; 4092 still reads zeros) and native-big's 3797 (300 bytes; 3796 still
fits), each the first that faults, in the rows and both controls; the two .c files' comments say so (comments only, their
.nodes and .core unchanged).

**Item 452**: §23.5, the rulings of 2026-12-22 05:28 UTC.

The other kinds left after §23 are in §23.3; the first entries are CR12-P44, ruled (c) and built by cr12-entry-1222.

## 24. CR12's wide class on amd64 (cr12-x87-1222): integers past 64 bits, long double by the x87, as built

The base is 685f11276. This is CR12-A13's (b) and (c), "next, on the main host". The image format, the shared half's rules and
arm64's images are unchanged; only emit's list of controls grew.

### 24.1 What was built (arbace/kernel/native/amd64.ae)

A wide register lives in its frame's native area (§16.1, §18.2, §20.1). x86 takes the area's limbs as memory operands, so every
template is memory to memory, for any number of limbs the area holds. None keeps a limb in a register between operations.

- **Integers**: constants, loads and stores (crt's LoadWide, StoreWide and Norm), `+ -` with their carries in the flags, `*` by
  columns with a three-limb accumulator, `& | ^ ~` and negation, shifts by any count (`shld`, `shrd`), compares by a subtraction
  over all the limbs, truth, and conversions between integer types.
- **Division** to 128 bits in full: two `divq` for a divisor below 2^64, else one `divq` by the divisor's top 64 bits and one
  correction. A divisor of 0 is the step, which raises crt's SIGFPE. A division over 128 bits is the step.
- **Long double** by the x87's own instructions: `fldt`/`fstpt`, `faddp`, `fsubrp`, `fmulp`, `fdivrp` (AT&T's names for
  st(1) - st and st(1) / st), `fcomip` for the ordered compares and `fucomip` for `==` and `!=`, `fstpl`/`fstps` to double and
  float, `fldl` and `fildq` from them and from integers, `fisttp` to integers.
- **_Float128**: compares, truth, negation, loads and stores. Its arithmetic and conversions stay the step, as do the decimal
  types' operations and the wide bit-fields.

The rounding: x87's RC field and crt's `RoundMode` have the same numbering. The control word wanted is 0x37f with `RoundMode` at
bits 10 and 11. When the word in force is that one, the operation runs as it is; else it is set for the one operation and the
former put back. The flags come from the status word: x87's exception bits are crt's `FFlags` bits, less the denormal operand's.

### 24.2 Where the x87 and crt agree, and where not

They agree, value and flags, in the four modes, on normals, zeros, denormals, pseudo-denormals, infinities, invalid operations,
division by zero, overflow and one NaN or two of different significands. Go leaves the precision control at 64 bits; the
template sets it anyway when it is not. In arithmetic they differed in three places when this slice was written, and there the
operation was its step:

| the case | the x87 | crt, before cr12-x87u-1222 |
|---|---|---|
| an unsupported operand (exponent not 0, integer bit 0) | FE_INVALID, the indefinite NaN | the value its bits spell |
| two NaNs of one significand and opposite signs | the positive one | the first for `+` and `*`, the second for `-` and `/` |
| a result rounded up to the smallest normal number | tiny after rounding: no FE_UNDERFLOW | tiny before it: FE_UNDERFLOW |

The third also holds for a conversion to a double or a float. gcc 15.2.0's program on this host gives the x87's answers in all
three (`native-ldrand`'s lines `tiny`, `unsupported` and `nans`; every other line of it is equal in gcc, crt and the native run,
the denormal operand's flag masked).

**Since cr12-merge-1222 none of the three steps** (CR12-P47 (b)): cr12-x87u-1222 (§23.9) made crt answer as the x87 does, and the
templates' tests for these cases are gone. native-ldrand.out's three lines moved to `tiny 578d0f0270c6afcf`,
`unsupported 612e9c2839748077`, `nans 9ec0d27c6e8feff0`; all 14 lines are now those of gcc 15.2.0's program at -O0 (cr12-exe-1222's
run of it). An executable and the loader's image have the same x87 code (§27's P65 is then only the SSE unit's part).

**Unsupported operands in compares and in conversions to double and float** were the x87's from the start, by the
coordinator's correction of 2026-12-22 on the evidence of the queue's `data/rv12`. **In conversions to integers** they give the
integer indefinite at every width (the queue's `data/rv-cr12e`, gcc 15.2.0; the review's M1): `fisttp` answers so, and the second
look u64 and p take now leaves its answer for an operand whose integer bit is 0. Before, a positive pseudo-infinity gave 0 there and
an unnormal was the step.

### 24.3 The loader's check (go/arbace/coreflat/check_x86.ae)

- The integer forms are 28 more names of the whitelist, each one the templates' enumeration emits.
- The x87's instructions are a table of their own, `x86X87`: what each needs on the stack and leaves on it, and its register
  operand where it has one. No other x87 instruction is taken.
- `x87Check` follows each function: the stack's depth and whether the control word is Go's, the same on every way into an
  instruction. Both must be as Go left them at each return, indirect jump, entry and back edge. `fnstcw` and `fldcw` are taken
  only at their two places in the context, and only in turn.
- **What that proves of the control word** (the review's L1): the word put back is the one `fnstcw` stored, as no other instruction
  whose address is by the context's register may reach its four bytes, but the template's own store of the operation's word. A
  store through another register is not seen, here or in any other check of the image. Which word the operation's is is not proved.
- **SSE3** (CR12-P48): `fisttp` needs it and Go's GOAMD64=v1 does not promise it. `Prepare` asks CPUID (leaf 1, ECX's bit 0) once, by
  a few bytes beside the convention's self-test, and refuses every function of an amd64 image without it, by that name.
- The enumeration (`templates`) gives a lone x87 form the instructions that balance it, so the check judges it as code.

### 24.4 What it gives (amd64, `flatrun --native-report`; core.return's returns to Go left out)

| run | steps at the base, calls left out | here |
|---|---|---|
| native-ldconv | 11556 (flat.load 7194, num.cmp 2892, flat.store 1194, num.conv 276) | 0 |
| native-fenv | 2264 (flat.load 1048, flat.store 571, num.int 401, core.const 163, num.conv 81) | 0 |
| native-sample | 23549 (flat.load 9486, num.int 6393, flat.store 3050, num.conv 2833, num.cmp 1169, others 618) | 5 (num.float 3, flat.copy 1, num.int 1); the num.int none since cr12-merge-1222 |
| native-sample V (dvs) | 4131 | 0 |

By function, from native-sample's report: `ldops` 1428 steps to 0, `bigs` 455 to 0, `wides` 375 to 2 (a double's 0 / 0,
and the sum of two NaNs that differ in their signs alone, §24.2), `fctl` 318 to 0, `lddiv` 144 to 0; `dvs` 3731 to 0 (V).

### 24.5 The fixtures and the controls (native-sample, amd64)

- **native-ldrand** (new): random operands, half of them drawn near the edges, a hash line a kind: the four operations, `tiny`,
  `unsupported`, `nans`, `compare`, `narrow`, `widen`, `fix`, `int128`, `div128`, `int200`. The four rounding modes for
  arithmetic and narrowing, the flags in every floating line but `fix`. Its row allows no step of long double's on amd64.
- **native-x87u** (new): the queue's `data/rv12/x87u.c`, judged by gcc's bytes; **native-x87fix** and **native-x87a** are
  cr12-x87u-1222's (§23.9). On amd64 all three run with no step but the calls of ci's natives.
- The rows `edges`, `wides`, `ldops`, `bigs`, `dvs`, `fctl`, `wide calls` and `native-ldconv` now bound amd64's steps as they
  do arm64's; the control `wlheap-off` runs on amd64 too.

Each control breaks a rule at emission and must change its own line of native-ldrand:

| controls | the line |
|---|---|
| `--x87-no-inexact`, `--x87-any-mode`, `--x87-trunc` | add, mul, div |
| `--x87-tiny-before`, `--x87-nan-first` (cr12-merge-1222: crt's former rules of §24.2 put back) | tiny, nans |
| `--ldcmp-nan-key`, `--ldcmp-quiet`, `--ldcmp-eq-invalid` | compare |
| `--ldcvt-trunc`, `--ldcvt-no-inexact` | narrow |
| `--ldext-nan-quiet`, `--f32-fcvt` | widen (on the text without `unit.fp-flags`, since fp-flags-1224) |
| `--wide-nocarry` | int200 |
| `--wdiv-nosign`, `--wdiv-nofix` (new: the quotient's correction left out) | div128 |
| `--ldtest-unsup-quiet` (CR12-P72's, shared with arm64) | native-x87u2's nflag lines |
| `--x87-cw-left`, `--x87-cw-store`, `--x87-stack-left` | none: refused by the loader's check |

Two more: `--ldfix-unsup-value` (the second look without its test) must move native-x87fix's lines, and `flatrun --native-sse3 off`
(CPUID's bit taken as 0) must have every function of an image refused by that name.

arm64's `--ldcmp-inf-nan`, `--ldcvt-nan-raw`, `--ldcvt-special-sign`, `--ldext-sub-skew` and `--ldext-special-sign` break rules
of arm64's code that the x87 keeps by itself here.

### 24.6 What still steps on amd64

§23.3's census of the corpora (arm64's) leaves, after the natives of ci, each callee's first entry. That is the call path,
another slice's (cr12-entry-1222). The next kind in reach was a float NaN's load and store: crt's `F32ToF64` and `F64ToF32` of a
NaN keep it signaling, which `cvtss2sd` and `cvtsd2ss` would not, so it was the step. Its bits are now made inline
(`f32-conv!`); `--f32-fcvt` is its control. The corpora were not run for this section: amd64's own census is not established.

### 24.7 Decisions (CR12-P45 to CR12-P49)

Ruled 2026-12-22, as cr12-merge-1222's brief records it: P45, P46, P47 and P49 confirmed as built; P47's (b) built since crt was changed;
P48 with one check at load. The texts below are the ones ruled on.

> **CR12-P45. Long double by the x87, inline at each site.** (a) The x87's instructions in each operation's template, the
> loader proving the stack and the control word (as built); (b) one routine an image an operation, called as arm64's are (P25);
> (c) crt's integer algorithms as templates, as arm64's. Recommended: (a). The hardware is the reference crt copies, an
> operation is a few dozen instructions, and (b)'s calls would save code size alone (native-sample grew from 29931 to
> 55067 instructions, the integers' templates included).
>
> **CR12-P46. The control word, and memory for it.** (a) The word in force compared with the one wanted, set only when they
> differ, both kept in the context's words 15 and 16 (as built): Go writes them before each entry and the prologue reads them
> once, so between they are free; (b) two new words in the context, a new image format; (c) the word set and put back at every
> operation. Recommended: (a). `fldcw` is slow, and rounding to nearest needs none.
>
> **CR12-P47. Where the x87 and crt differ in arithmetic** (§24.2's table). (a) The step, crt's answer (as built); (b) the
> x87's answer, crt then changed to it. Recommended: (a) now, and (b) as a question for crt: gcc's programs on x86-64 give the
> x87's answers in all three cases, as they did for the compares and conversions the correction names.
>
> **CR12-P48. Truncation by `fisttp`** (SSE3). (a) As built: one instruction, whatever the rounding mode; (b) `fistp` with the
> control word set toward zero. Recommended: (a). Every amd64 processor since 2005 has it, but Go's GOAMD64=v1 does not
> promise it, and nothing checked for it at load. **Ruled: checked once at load** (§24.3).
>
> **CR12-P49. 128-bit division and products of any width natively.** (a) As built: only a divisor of 0, and a division over 128
> bits, step; (b) arm64's limits (P29, P35: a large divisor and a product over 128 bits step). Recommended: (a). `divq` gives
> the 128 by 64 bit division arm64 has no instruction for.

## 25. First entries, aliases and the memory windows (cr12-entry-1222), as built

The user ruled CR12-P44 (c) (2026-12-22): a caller's direct callees are checked, and their `fntab` entries filled, at the
caller's own first entry; calls through pointers keep the step. The invariant stays: no word runs unchecked. Built from
685f11276 on both ISAs' shared code (go/arbace/coreflat/native.ae). amd64 was run; arm64 was checked by decode alone (§25.8).

### 25.1 The design question: a first entry that is itself native

A caller's first entry may be a native call, and then no Go code runs that could check its callees. The answer uses what
the image already has: **an armed entry**.

- Every native entry starts with a poll: a countdown, a branch over the yield, the yield (an exit to Go), then the body.
- When Go checks a function that has direct callees not yet checked, it fills its `fntab` entry with the address of the
  entry's *yield*, past the countdown. A plain entry is the address of the countdown.
- The first native call of an armed function therefore makes the frame, runs nothing of the body and exits to Go as a yield.
  Go (`run`) sees a function whose callees are still to be looked at: `lookAhead` checks them and fills their entries, armed or
  plain, makes the function's own entry plain, and resumes after the poll.
- A function with nothing left to check gets a plain entry at once.

No instruction, exit kind or image format changed, and the poll's shape was already part of the load check (`checkPolls`,
`checkX86`). Checking stays lazy, one level ahead. `fill` is the one writer of `fntab`, and it refuses by name
(`refused-entry`, "its words not checked") a function whose check has not passed.

| case | what happens |
|---|---|
| a callee the emitter refused | it has no code: its entry stays 0 and each call is the evaluator's step |
| a callee whose check fails | `refused-load` in the report, its entry stays 0, the evaluator runs it |
| recursion, direct or mutual | the function is already checked when its callees are looked at, so its entry is filled plain |
| a setjmp prompt; a function reached through a pointer alone | entered from Go, as before; its callees are looked at then |
| two threads entering at once | not possible: crt's scheduler runs one goroutine at a time, and a check has no switch point. Once a second thread exists, native calls are off (context word 21), as before |

**The cost.** More functions are checked than run, by one level: 20 for 11 (binary-trees), 43 for 28 (85_asm), 69 for 51 (fft).
The largest single look-ahead seen is printf_core's: 13 callees, 12972 instructions. `flatrun --native-check` decodes a whole
image of 124677 instructions in 0.41 s, process start and load included, so that look-ahead is at most about 45 ms on this
host under load. The run times with and without it are within the noise of a loaded host (85_asm: 371, 358, 371 ms without;
460, 258, 290 ms with).

### 25.2 Aliases (CR12-P52)

musl names functions of the unit by weak and strong aliases (`__init_tls`, `__libc_start_init`, `dummy`). The emitter knew no
native entry under an alias's index, so each call by one stepped, and the census read it as "a native of ci". **§22.1's row
"a native of ci (a system call), 2737" is therefore too high**: 4 to 13 of a program's steps in the five of §25.4 were calls by an
alias. How many of the 2737 were is not established.

An alias of a natively callable function is now callable under its own index: the loader fills its entry with its
function's. The frame carries the alias's index, as the evaluator's does (a fault's trace names the alias), so a function that has an
alias saves the context's index in a call's record, not its own as an immediate. The code of every other function is unchanged.
A chain of aliases resolves in the loader in the order of the forms alone: an alias recorded before the one it names keeps
entry 0, and its calls step.

### 25.3 The memory windows (CR12-P53)

The four windows (§4, §5) were fixed: the main stack, the data, brk's heap, the read-only data. Any access to an mmap'd slab
stepped, and musl's malloc takes its groups from mmap. The 118 loads and stores of §23.3 are mostly a second thread's stack,
which is such a mapping; but the census's programs hide the larger case, since they allocate little. binary-trees at depth
12 ran natively in 42 and 61 s (two runs, the host's load different), against 20.5 s on the evaluator.

- A load's, store's, copy's or fill's step gives a window to the slab its address lies in, when none covers it (`cover`): a writable slab the
  second or the third window in turn, a read-only one the fourth. `window` leaves a writable window empty for a read-only slab.
- A second thread's stack is its first window from the start.
- After every call's step, the only one that can unmap, each window's slab is looked up again; one that was unmapped, split or
  replaced gives its window back to its first slab (`set`).

- **Wherever other code may have run** (native-yield-1223). Besides a call's step, two places let another thread or a signal's
  handler run: a poll's yield (while a second thread runs or a timer is armed), and the step of a load or a store whose fault
  has a handler that returns. One rule holds for all three. Before, `publish` leaves the thread as the evaluator needs it: the
  innermost frame, the C stack's pointer, the arena's top, and the depth with the chain's native frames counted. After, `again`
  sets the windows when crt's `Mem.Gen` is not the one they were set at (or another entry of the thread moved them, §25.9), and ends native calls if a thread was started. Every
  place of crt that changes a slab moves `Gen` (Map, Reserve, MapFile, Unmap, Protect, Brk, Rodata, Seal, Unseal, and since §25.9 mapNear and Join). Until then a
  yield did neither, and a load's or a store's step kept the windows: a loop went on over memory that had been unmapped,
  protected or (brk past the heap's capacity) moved, a flag set there was never seen, a store into a read-only page landed; and
  a handler's native calls and frame lay over those of the function it interrupted, a crash or its locals overwritten.
  `native-sample --only yield` (native-yield.c): 22 cases, two images each, as the evaluator, and for each part left out
  (`--native-yield-state gen`, `ver`, `sp`, `top`, `depth`, `arena`) a case that needs it.

Which slabs the windows cover changes only which accesses step, never what one gives. No instruction changed.

### 25.4 What it gives (amd64)

Steps, each run with the evaluator's status and output. "Before" is this tree with `--native-ahead off` over the image emitted without aliases;
§22.1 and §23.3 give the corpora's (arm64).

| program | before | look-ahead | and aliases | entered from Go, before and after |
|---|---|---|---|---|
| tcc-tests2/85_asm-outside-function | 36 | 18 | 11 | 28, 4 |
| torture-execute/20000112-1 | 23 | 15 | 7 | 17, 3 |
| compcert/fft | 64 | 26 | 13 | 51, 4 |
| gcc.dg/c23-float-7a | 26 | 21 | 13 | 14, 3 |
| benchmarksgame/binary-trees (default) | 13 | 9 | 5 | 11, 3 |
| ci-run/atomic-gcc | not measured | not measured | 21 | not measured, 4 |

The census of these six after (`arbace.kernel.native.census --isa amd64`), 70 steps: ci's natives 42, calls through pointers
15, long double loads, stores and conversions 8, a NaN's loads, store and add 4, a byte load 1 (atol's; its cause not
established). **No direct call with a native path steps any more.**

The windows, `--native-windows off` against on:

| program | off | on |
|---|---|---|
| ci-run/thread-abort, steps | 167 (flat.load 69, flat.store 44, flat.zero 4) | 51 (1, 1, 0) |
| native-map, loads and stores that step | 23040 | 4 |
| binary-trees 8, steps | 1424382 | 296965 |
| binary-trees 12, time (one run each, a loaded host) | 61.4 s | 13.5 s (the evaluator 20.5 s, measured earlier) |

binary-trees still steps where one operation alternates between more mappings than there are windows, and at 29250 calls.

### 25.5 Calls through pointers: not built (CR12-P51)

All 15 of the six programs' are the first entry of a function reached only through a pointer: `libc_start_main_stage2`, `main`
and stdout's write, 2 or 3 a program, native afterwards. The ruling keeps their step.

### 25.6 The fixtures and controls (`native-sample --only entry`, 14 rows, inside native-sample)

| row | what it holds |
|---|---|
| first entries; the same with Go's stack moved | native-entry as the evaluator, the exact list of who was checked at whose entry, 13 and 1 call steps, no yield |
| path ahead-off | the check at each function's own entry from Go: 32 and 1 |
| control entry-unchecked | entries asked for without a check: 20 refused by name |
| control entry-word | a word of a callee changed: refused at its caller's first entry, before it runs |
| control entry-refused | a callee the emitter refused: its 2 calls step |
| alias trap; control alias-name | a fault under an alias has the evaluator's trace; with the index an immediate it names the wrong function |
| windows native-map (none, u, s) | mappings, one unmapped and mapped again, a thread's stack; a load and a store after munmap fault as the evaluator |
| control windows-stale (none, u, s) | a window kept past its munmap: rejected in all three |

**Mutants** of the loader (by hand, once): `fill` without its guard, a failed callee's check ignored, no armed entry, an armed
entry not made plain, an alias's entry not filled, no `cover`, a thread's stack not its first window: seven, each caught by a
row above. An eighth, marking a function as looked at after its callees and not before, is equivalent and not caught.

Older rows whose patterns counted first entries were loosened to take 0 or 1. `wlstack-moved` and `control wlheap-off` now run
with `--native-ahead off`, since they need the step that look-ahead removes.

### 25.7 Decisions (CR12-P50 to CR12-P53; confirmed as built 2026-12-22, as cr12-merge-1222's brief records it)

> **CR12-P50. How a native first entry reaches Go.** (a) the armed entry of §25.1; (b) a new exit kind in the call's sequence
> (P44 (d)), which changes both ISAs' images and checks; (c) the callees of callees checked at once, to the closure, which
> comes near to checking everything at load. Built and recommended: (a).

> **CR12-P51. Pointers' candidates.** (a) the step kept, as ruled; (b) the candidates of a site with at most 8 checked at the
> caller's first entry too, which would save 2 or 3 steps a program. Built and recommended: (a).

> **CR12-P52. Calls by an alias.** (a) native under the alias's own index, its trace the evaluator's; (b) resolved to the
> function at emission, simpler, but a fault's trace would name the function and not the alias; (c) the step kept.
> Built and recommended: (a).

> **CR12-P53. Windows for mappings.** (a) four windows, reassigned at a step, the writable ones in turn; (b) more windows, which
> lengthens every access's test; (c) fixed, as before. Four other ways of choosing the window (all three in turn; loads and
> stores apart) gave 238887 to 372108 steps at binary-trees 8 against (a)'s 296965, and no better time: not taken. Built and
> recommended: (a).

### 25.8 The proofs, and what is owed

On amd64, 2026-12-22, at f01376b99: `native-sample --only entry`, 14 judged, 0 failed. `flatrun --native-check`: native-entry 23 functions and native-map 6, on both ISAs, all passed.
Of the older rows, those that read a report of native-sample, -agg, -fptr, -va, -shape, -wcalls or -cut were run by hand and
held. c2j's check of the four changed namespaces: 0 failed. No new reference to an outside Java class.

Not run here: the whole of native-sample, on either ISA; anything of arm64's code; the corpora at the tip.

### 25.9 Many small slabs (native-windows-1223), as built

Lua's bench (c-real-2) made 1.7 million steps with the windows on, nine in ten in 91 small `mmap` slabs: musl's malloc maps each
group by itself, and a program's live objects lay in more slabs than there are windows. Three cures, none of which changes an
instruction of the way through an access:

- **Side by side** (crt's `mapNear`, `gap`, `Join`; doc/c/SPEC.md, "Where `mmap` maps"). Small anonymous mappings come from one
  reservation of the host, 256 MiB, and private neighbours that agree in protection are one slab. The holes are filled first:
  without that the holes themselves kept the slabs apart. `CI_MMAP_APART=1` maps as before.
- **Kept windows.** `memWindows` is the thread's (`ci.Thread`'s `Windows`), not an entry's: a function entered from Go starts with
  what the last one learned, set again when `Mem.Gen` has moved. Two entries of one thread nest (a handler's, a callback's),
  and the inner one brings `gen` up to date, so the outer would not see the change by `gen` alone: `ver` counts what
  moved, and an entry whose context was written at another `ver` writes it again. `--native-windows fresh` learns them at each entry.
- **The spare windows for ranges** (`host-range!`: copies, fills, atomics, wide accesses). They are asked in the allocator's cold
  code after the two writable ones, as §32 has it for loads and stores.

| Lua's bench 1 (amd64, `--regs loop`) | steps |
|---|---|
| before | 1,705,132 |
| side by side, a hole never filled | 371,839 |
| and the windows kept | 351,658 |
| and the holes filled | 101,095 |

`native-sample --only slabs` (native-slabs.c) holds each cure by a count of steps, and its control, the same case without the cure, must
have over 500. `--only yield` has the cases for `ver` (`--native-yield-state ver`).

## 26. LLVM IR's, C++'s and Rust's units on the native path (cr12-llvm-1222), as built

2026-12-22, branch cr12-llvm-1222 from 685f11276. CR5's direct emission (SPEC.md §13) gives flat units; until here only C's went
through this back end. Four commits: the road and the thread-local objects (4af5039b8), the windows on mapped memory
(85db9b2de), the bit natives (914b54f87), rustc's intrinsics in the direct emission (5703e788f). The wide class on amd64 is
§24's and the call path §25's: neither is touched here.

### 26.1 The road: `bin/core-kernel llvm-native`

`arbace.kernel.llvm.native` emits a module directly, links it with the layer and musl as `llvm-direct` does, raises the linked
program into its flat unit and emits that unit's machine code. `bin/lib/core/llvm-native` runs each unit twice, on CR3's
evaluator and by `flatrun --native`, and asks that status, output and error output are the same; then each side is judged:
llvmi's modules by llvmi's own judge against its recorded verdicts, a fixture by its header's lines, a Rust program by rustc's
recorded status and output. The direct emission's own judges (the round trips, the bar) stay `llvm-direct`'s and are not run
again. `--corpus` takes whole corpora, `--only` a list; the default is a list of 30 (test/core/kernel/llvm-native-sample.txt).

What the native path does with the languages' runtimes:

- **§13.10's exceptions** need nothing of their own: the pending flag is a thread-local word tested after a call, so with
  CR12-P55 a call that may unwind costs a native load and a branch. The fixtures `llvm-eh-*` run natively, throws included.
  **No machine unwinding** (unwind-arm64-1224): a throw is a flag and ordinary returns, so no native road emits DWARF CFI,
  compact unwind or tables of its own (arbace/kernel/native/arm64.ae, exe.ae and exe_arm64.ae name none), and no frame is
  searched for saved registers. Values cross a call in their slots; the allocator's registers are stored before a native call
  and loaded after it (§30.3, `with-mem!`), the flag tested after the loads. LLVM's and Wasm's loops are jumps, not `scf.loop`, so
  regs/plan gives such a function one mapping for its whole body (`:body`), its landing pads' labels included. d8 to d15, callee-saved under
  AAPCS64, are never used: the float temporaries are d16 to d23 and the allocator's d24 to d31. A native call's record keeps
  the caller's x20, x21 and C stack pointer, and its return restores them whether the flag is set or not, so a caller's
  dynamic allocation and arrays past 4 and 32 KiB hold after a landing. The fixtures `llvm-eh-frames` (§13.10's ABI of its own)
  and `llvm-rt-cxx-frames` (Arbace's own C++ front end's IR, linked with C++'s lowered runtime; under `--runtime`) cover this:
  integers and doubles live across the throwing calls, a destructor run by the unwinding, three frames deep. On arm64 both
  agree with the evaluator, with `--regs` off and loop, and as static executables.
  Neither of those had a register mapped (unwind-loops-1224). `llvm-eh-mapped` (llvm-native's sample) and `wasm-flat-mapped`
  (wasm-flat's controls) do: an inner loop of no call works an integer and a double hard, the outer loop calls a function that
  throws on odd turns, and the landing reads every held value. Each is emitted with `--regs loop` (its `;regs` line) and proves
  its premise in the same row (its `;mapped` line, bin/lib/core/regs-premise): the function's native row in the image's table
  must name the registers its mappings hold (`, mapped x3 x4 x15 d24 ...`), and the control `--regs-narrow`, the mapping's lists
  cut to one register each, must fail that check. A processor with no `;mapped` line of its own fails the row (amd64's: to be
  written from its run).
  **The managed crops never reach this back end** (unwind-loops-1224, by reading): OCaml's, Clojure's, Scheme's and Haskell's
  units are compiled to Go forms by managedc (arbace/kernel/managedc.ae, bin/lib/core/managed-compile) and built by Go, and Go's
  crop runs on goi's machine (arbace/kernel/corego.ae), so no register of the allocator is ever held for them; their throws, traps
  and handlers are Go's. The emitter's units are flat ones: C's, LLVM's (C, C++, Rust), MLIR's, Wasm's and asm's.
- **C++'s lowered runtime and Rust's lowered std** are linked programs of their own, hours to build and not on this host. A
  module naming them is refused by that name (`unresolved: C++'s lowered runtime (9: _ZdaPv ...)`); its own functions are
  counted by the census all the same. Not established: any run linked with them.
- **Rust's small programs** (the pack test/rust/ir/synthetic.tar.xz) run with test/core/kernel/llvm-rust-std.ll, a std of about
  the dozen functions they name, in IR: the entry, printing, the panics (raised as Rust's exception class and caught by the
  entry, status 101). It is a fixture, not a runtime: what it lacks exits 99.

### 26.2 The static census

`llvm-native --census` emits and runs nothing: each module's own functions, then each of musl's sources once, for both ISAs.

| | modules | not emitted | own functions | refused | own operations | amd64: always steps | arm64: always steps |
|---|---|---|---|---|---|---|---|
| LLVM IR and C++ (ee, c-O0, c-O2, cpp, tx-O0, tx-O2), before | 562 | 0 | 3518 | 0 | 394,626 | 26,581 | not taken |
| the same, with CR12-P55 | 562 | 0 | 3518 | 0 | 394,626 | 24,575 | 148 |
| Rust (the packs' modules under 1.2 MB), before | 64 | 19 | 5648 | 0 | 292,649 | 75 | 0 |
| the 19, with CR12-P58 | 19 | 0 | 4711 | 0 | 328,823 | 5512 | 43 |

No function is refused whole, on either ISA. What is left, by class:

- **amd64's wide class**: all 24,575 (20,122 of them in one module, c-O0.run.builtin-stdc) and all but 14 of Rust's 5512: §24's.
- **arm64**: 148 divisions, remainders and products of more than 128 bits; in Rust 28 conversions between a float and 128 bits
  (crt's rounding) and 15 expressions too deep for the temporaries.
- **Calls with no native path**: `__builtin_trap` (1001 in LLVM's and C++'s, 4513 in Rust's: rustc's `unreachable`), and one
  `exit` a module at main's end (133, no plan): each runs at most once a program, so a step is right. The bit natives (1228) are
  CR12-P57's. musl's `a_cas`, `a_or` and their kin and the system calls are ci's, as in §23.3.

The first form of the census put all of musl in one unit and did not end in its 25 minutes: the cost is not linear in a unit's
functions. It now takes a source at a time. The Rust packs' nine largest modules (1.7 to 7.1 MB of IR) are not counted.

### 26.3 The refused classes closed

1. **Thread-local objects** (CR12-P55): 2006 steps. A template reads a static's address from the table the context's word 2
   names; for a thread's native code that is now a table of the thread's own, its thread-local entries its block's.
2. **Mapped memory** (CR12-P56, withdrawn at the merge: §25's CR12-P53 serves it). No static census shows it: a load is native, and steps when its address is in no window. Only
   the stack, one slab of static data, the break and the read-only data had one, so what musl's malloc maps, large static
   objects and a thread's stack always stepped. The windows are read at every access, so Go repoints them when a step
   shows where the program is; no template changes, and both ISAs gain.
3. **ci's bit natives** (CR12-P57): `clz`, `ctz`, `popcount`, `parity`, `bswap` and musl's `a_ctz_64` and `a_clz_64` in place, as
   expressions of the table's body language in the shared half.
4. **rustc's intrinsics** (CR12-P58), in the direct emission: `bitreverse`, `bswap.i128`, `fpto[su]i.sat`, overflow and
   saturation past 64 bits, `minimumnum`, `maximumnum`; `powi` by its runtime's name. Each had refused its module whole.

| run | steps before | after |
|---|---|---|
| tx-O0.vla-dealloc-1 (P56) | 8,031,171 | 3981 |
| llvm-time-matmul (P56) | 24,704,154 | 230,600 |
| llvm-time-sieve (P56) | 12,893,077 | 55 |
| fixture llvm-tls (P56, after P55) | 3828 | 827 |
| fixture llvm-bits (P57) | 30,031 | 60 |

The table is cr12-llvm-1222's, with P56's code; §26.5 has P53's steps for the same images. Before is the same image and binary
with the rule off (`--native-maps off`, now `--native-windows off`; `--bits-step`). matmul's rest is its third matrix:
two windows follow memory, and three mappings are in use.

### 26.4 The controls

| rule | control | caught |
|---|---|---|
| the judge | a register add made a sub in a function the run enters (`mutate semantic@add`) | llvm-tls's output |
| P55 | `flatrun --native-tls off`: every thread the main thread's table | llvm-tls's output |
| P53 | `flatrun --native-windows stale`: a window kept on a slab a call unmapped | llvm-maps reads the old mapping's bytes |
| P57 | emit `--bits-smear`: a leading-zero count without its last step | llvm-bits's clzl and clzll lines |
| P58 | three rules broken in one emission | llvm-rust-intrin: bitreverse 5 lines, fptosi 10, ssub 2, no other |

Two of them were not caught at first. The mutant that takes the image's first register add changed a function no run
enters and passed, hence `mutate HOW@FUNCTION`. And `--bits-smear` passed over dense random values, whose low half hides the
missing step; half of the fixture's values are now single bits. The fixtures' expected lines are computed apart, over
Python's integers. The arm64 images of llvm-bits, llvm-rust-intrin and llvm-tls pass `flatrun --native-check` (the decoder, the
whitelist); their runs are owed to an arm64 host.

### 26.5 Decisions (CR12-P55, CR12-P57 to CR12-P59, none ruled, each built as recommended; CR12-P56 withdrawn, P53 serves)

> **CR12-P55. A thread's thread-local objects.** (a) A table of statics a thread, the context's word 2 naming it, as built;
> (b) a second table and a template of its own for a thread-local's address; (c) the step, as before. **Recommendation: (a)**:
> no template changes and the main thread pays nothing; the cost is one table of 8 bytes a static for each thread.

> **CR12-P56. Memory outside the windows. Withdrawn at the merge (cr12-merge-1222): CR12-P53 serves.** As it was: (a) The windows repointed after a step: the stack's at the running thread's, the
> heap's at the slab last stepped on, the static data's lent to a second slab used in turn with it and given back on the
> first step on static data (then not lent again for a number of misses that doubles), as built; (b) a fifth and sixth
> window in both ISAs' templates; (c) as before. **Recommendation: (a)**, and (b) if programs with three or more live
> mappings matter: it costs a compare and a branch at every access that misses the others. A window is looked up again
> after every call's step, the only steps that unmap; a load's or a store's step that returned has unmapped nothing.

CR12-P56 and §25's CR12-P53 are the same idea built twice on the same day, on two branches that did not see each other. Both
executables ran the same six images, once each:

| image | steps, P56 | steps, P53 (at ae98b476d) | output, P53 |
|---|---|---|---|
| llvm-time-matmul | 230,600 | 230,448 | the evaluator's |
| llvm-time-sieve | 55 | 33 | the evaluator's |
| llvm-bits at 200,000 values | 60 | 17 | the evaluator's |
| tx-O0.vla-dealloc-1 | 3981 | 3561 | the evaluator's |
| llvm-maps | 285 | 255 | the evaluator's |
| llvm-tls | 827 | 803 | differs: that branch has no CR12-P55 |

The step counts of P53's side hold §25's other changes too. **The merge kept P53 and dropped P56's code** (native_win.ae,
`--native-maps`, `crt.LastSlab`): one mechanism is enough, and P53's is the smaller. CR12-P55 stays, with native_tls.ae. The fixture llvm-maps stays as well: P53 passes it, and `--native-windows stale` is caught on it.

> **CR12-P57. ci's bit natives.** (a) Their bodies in the shared half, about 20 plain instructions, as built; (b) each ISA's own
> instructions (BSF, BSR, POPCNT; CLZ, RBIT, CNT); (c) the call, as before. **Recommendation: (a)** now, (b) later as a template
> of the ISA's file: (b) is faster but adds forms to each whitelist, and POPCNT is not in amd64's baseline v1.

> **CR12-P58. rustc's intrinsics.** (a) In the direct emission by the C++ lowering's definitions, `powi` left to the runtime that
> has its body, as built; (b) refused by name, as before, the modules left to the composed path. **Recommendation: (a)**.

> **CR12-P59. Programs that need a lowered runtime.** (a) Refused by the runtime's name where it is not built, Rust's small
> programs on a small std in IR, as built; (b) the lowered runtimes linked in, on a host that has them, by the same verb;
> (c) the runtimes emitted natively once as a library image of their own. **Recommendation: (a)** by day and (b) next, owed
> below; (c) only when a unit's emission time asks for it.

### 26.6 The proofs and the times

On amd64, 2026-12-22, at 317001f2d: `bin/core-kernel llvm-native` over its 30, status 0 in 565 s under 12 GiB. 29 modules ran
natively, each equal to the evaluator: llvmi's 15 pass by llvmi's judge on both sides, 9 fixtures print their header's lines, 5
Rust programs end with rustc's recorded status (37, 134 and three 101). The thirtieth, cpp.samples.classes, is refused by the
name of C++'s lowered runtime, as expected. Every control of §26.4 was caught. The runs' seconds, all 29 together: the
evaluator 14.1, native 15.0. c2j's check of the four changed namespaces: 0 failed.

Three programs that compute, run once each on this host (amd64, other jobs beside), wall seconds with start-up:

| program | ci | the evaluator | native, P56 off | native |
|---|---|---|---|---|
| llvm-time-matmul: a product of 160 x 160 doubles on malloc's memory, 3 times | 4.19 | 5.31 | 5.08 | 1.18 |
| llvm-time-sieve: the primes below 4,000,000, static memory | 2.83 | 3.65 | 1.07 | 0.73 |
| llvm-bits, 200,000 values in place of 2000 | 1.38 | 2.13 | 0.57 | 0.63 |

llvmi's corpora have no program that computes for long: their runs are start-up, where the native path loses (about 0.2 s more
to load the image of a program linked with musl). The first two programs are files of test/core/kernel in no sample.

Owed: the whole corpora natively (`bin/core-kernel llvm-native --corpus ee,c-O0,c-O2,cpp,tx-O0,tx-O2`), `llvm-direct`'s sample
over the changed emission, the arm64 host's runs, and C++'s and Rust's programs linked with their lowered runtimes.

## 27. The first executable Arbace compiles alone (cr12-exe-1222): the design

Until here a unit's native code runs inside a Go process (`flatrun --native`): Go maps it, holds C's memory behind windows,
enters each activation, and runs every operation the templates refuse as the evaluator's own step. This section is the other
way to use the same templates: a **static ELF executable for linux/amd64 with no Go runtime in it**, made by Arbace alone.

    C forms -> the core's flat dialect -> arbace.kernel.native's templates -> arbace.asm.amd64's encoder
            -> one ELF object (arbace.asm.elf) -> arbace.asm.link -> the executable

No cgo, no host toolchain, no libc but musl's own C, compiled the same way from the unit. There is no step: **an operation that
has no template is refused when the executable is built**, by the function's and the operation's names.

### 27.1 What is shared with the pilot, and what differs

The emitter stays one. `*exe*` (nil: the loader's image) is a flag of `arbace.kernel.native` and of `arbace.kernel.native.amd64`;
`arbace.kernel.native.exe` holds what only an executable has: the layout, the start, ci's natives, the closure of what the
program reaches, the object and its checks. Shared as they are: the reading of CR3's bodies, the integer, float, wide and x87
templates, control, the held values, the call's plan (ci's convention: slots, C frames, aggregates, variadic areas). Different:

| the site | the image under Go | the executable |
|---|---|---|
| an address in memory | a guest address: a window's test, its delta | the machine's address, used as it is |
| a static's address | a load from Go's table (context word 2) | a constant, known when the executable is laid out |
| a call | the callee's entry read from a table; 0 the step | `jmp` to the callee, a relocation the linker resolves |
| a return | to Go when Go entered the frame | always through the call's record |
| a loop's back edge, an entry | a countdown, then a yield to Go | nothing (the kernel preempts) |
| a trap (a division by 0, `__builtin_trap`) | the step, which raises crt's fault | the machine's own: `#DE`, `ud2`, a load from address 0 |
| a large or overlapping copy, a large fill | the step | the runtime's `memmove` and `memset` (`rep movsb`, `rep stosb`) |
| a NaN's or x87's corner where crt and the hardware differ | the step (crt's answer) | the hardware's answer, which is gcc's (P65) |
| setjmp | the evaluator's, a Go panic for longjmp | two natives over the frame's state (P66) |
| an operation without a template | the step | the build is refused |

### 27.2 The address space

ci fixes C's addresses (go/arbace/crt/mem.ae), and the bodies hold some of them as constants. The executable keeps ci's:

| from | what | how |
|---|---|---|
| 0x200000 | the ELF header and program headers | a load segment (musl reads them through `AT_PHDR`) |
| 0x400000 + 16 f | the address of the function f | constants alone, compared by a call through a pointer; not mapped (P62) |
| 0x600000 + c | the address of the label c (`&&l`) | constants alone, compared by `goto *e` |
| 0x1000000 | read-only data (`:ro 1`) | `.rodata`, writable while the initializers run, then `mprotect` |
| 0x5000000 | the code | `.text`, at most 48 MiB |
| 0x8000000 | data (`:ro 0`, and the main thread's thread-locals) | `.data`, then `.bss`; the context and the runtime's words at its end |
| after it | the heap | the kernel's `brk` |
| the kernel's | `mmap`, the stack | the kernel's |

The statics get their addresses by ci's own allocation (`Static`, `Rodata`: slabs of at least 1 MiB), run at build time by
`arbace.kernel.native.exe`. A program that prints an address prints ci's.

### 27.3 The start

(Since cr12-exe2-1222 there is one stack, the machine's, and the vDSO is hidden: §29.1, §29.6.)

`_start` is ours: it clears X15 (the templates' zero), sets RBX to the context (a static), maps the frames' arena (1 GiB,
`MAP_NORESERVE`), and splits the kernel's stack: RSP stays where the kernel left it, for the runtime's own calls and a signal's
frame, and the C stack begins 64 KiB lower, 8 MiB long as ci's. Then the unit's initializers run (`unit.init`, native
functions as any other), `.rodata` is sealed, and the unit's entry is called as ci calls it:
`__libc_start_main(main, argc, argv, 0, 0, 0)` with the kernel's own argv, environment and auxiliary vector, or `main` and
then `exit_group` when the unit has no start. musl's own C does the rest: its TLS setup, its `exit`, its stdio.

### 27.4 ci's natives

ci replaces the functions of musl whose bodies are assembly. Each becomes a template of the same name, a native function with
the callee's frame of §15, so a call of one is a call like any other: `__syscall0` to `__syscall6` and the cancellation
point's (`syscall`), musl's atomics (`lock`ed operations, `xchg`), `__get_tp` (`%fs:0`, musl's own reading) and
`__set_thread_area` (`arch_prctl`), the setjmp family, `sqrt`, `fabs`, the fenv natives over crt's two words (`FFlags`,
`RoundMode`: two words of `.bss`, the x87 templates') and the SSE unit's own control word (P65), `__ci_fmt_fp` (answers -1: musl's own `fmt_fp` runs, by x87), the traps, `_init` and `_fini`.
A native without a template is refused by name.

### 27.5 What is refused, and by what rule

The build walks what the program reaches: the start, `main`, the initializers, and from each function its calls and the
functions whose address it takes. Every reached function is emitted; every reason why one cannot be is collected (the census,
§27.8), and one reason is enough to write no executable. What nothing reaches is left out.

Three checks stand behind the refusal, each on the finished file and not on the emitter's word:

- every `ud2` of the code is a trap the emitter declared (an operation it refused leaves one it did not);
- each jump between functions, read back from the linked bytes, lands on the entry of the function it names;
- the load segments the kernel will map are at the addresses the code holds as constants.

### 27.6 Decisions (CR12-P60 to CR12-P71; none ruled)

> **CR12-P60. The addresses.** (a) ci's own, kept in the ELF (as built); (b) the linker's, every address a relocation.
> Recommended: (a). The bodies hold function and label addresses as constants, a program's output that prints an address stays
> ci's, and the judge needs no exception. The price is a fixed layout: no static PIE.
>
> **CR12-P61. The frames.** (a) The emitter's convention: the context in RBX, integer slots at RSI, an arena of frames at R12,
> C's memory on a second stack (as built); (b) System V's frames and registers. Recommended: (a) now, since every template
> depends on it and it is proven; (b) belongs to a register allocator, a slice of its own.
>
> **CR12-P62. A function's address.** (a) ci's constant, with nothing there; a call through a pointer compares it with the
> functions the program takes the address of and jumps to the match (as built); (b) a jump to the address itself, every
> function with one convention for its arguments. Recommended: (a) for the pilot, as P39 and P42 (e) already do it. In (a) a
> pointer that matches nothing is jumped to, so NULL faults as it does in gcc's code. (b) is needed for code that is not ours
> to call a function: a signal handler. Since cr12-exe2-1222: a pointer that matches nothing is jumped to in the first page
> alone, any other ends the program with a line (P92); and no address of code that is not the program's may reach it, so
> `_start` hides the vDSO from musl (§29.6). Handlers have (b)'s entry (§29.1).
>
> **CR12-P63. The natives.** (a) ci's names, each a template (as built); (b) musl's own x86-64 assembly through repr/asm.
> Recommended: (a). musl's assembly expects System V's registers (P61); (b) follows P61 (b).
>
> **CR12-P64. No template.** (a) Refused at build by function and operation, for all that is reachable (as built); (b) a trap
> at run time that names itself. Recommended: (a), the brief's.
>
> **CR12-P65. Where crt and the hardware differ** (§24.2: a result tiny before its rounding, two NaNs of one payload, an
> operand the x87 does not support; an SSE operation's NaN). (a) The hardware's answer (as built); (b) crt's, written as
> templates. Recommended: (a): it is what gcc's program gives, and P47 asks the same of crt. It follows that `<fenv.h>` reads
> and sets both places: a flag is raised when crt's word or MXCSR has it, and `fesetround` turns both units, where ci's SSE
> operations always round to nearest and raise nothing. The denormal operand's flag, which crt does not keep, is left out.
>
> **CR12-P66. setjmp.** (a) The frame's state in the jmp_buf: return address, slots, base, C stack pointer, and the three
> areas' offsets packed in one word, five words in all, so `__builtin_setjmp`'s buffer holds it too (as built); (b) as ci, through an
> unwinding. Recommended: (a). Every value is in memory at a call, so nothing else is live. `sigsetjmp` does not save the
> signal mask, as ci's does not.
>
> **CR12-P67. Threads, processes and signal handlers.** (a) Refused by name for now: `__clone`, `fork`'s, and
> `__restore_rt` (the address `sigaction` gives the kernel) have no template (as built); (b) built at once. Recommended: (a). A
> thread needs its own context, arena and thread-locals; a handler needs P62 (b)'s entry.
>
> **CR12-P68. What is compiled.** (a) What the program reaches (as built); (b) every function of the unit. Recommended: (a):
> smaller, and a refusal in code nothing calls does not matter. A static's initializer that takes a function's address
> reaches it, whether or not the static is used.
>
> **CR12-P69. The arena.** (a) 1 GiB reserved, not committed; past it, or past the C stack's 8 MiB, the call's own test
> faults (SIGSEGV), as ci's stack overflow does (as built); (b) grown on a fault. Recommended: (a).
>
> **CR12-P70. A wide result whose type the call does not name** (a call through a pointer, returns of several types). (a) Room
> for the widest type among the functions the program takes the address of, each candidate copying by its own (as built); (b)
> refused, as the image under Go steps. Recommended: (a).
>
> **CR12-P71. A division of more than 128 bits.** (a) The runtime's `rt.wdiv`, a bit at a time (as built); (b) Knuth's
> algorithm D by `divq`. Recommended: (a) until a program's time asks for (b): its cost is the width squared.

### 27.7 As built, and what ran

`bin/core-kernel native-exe build UNIT OUT` writes the executable; `native-exe-sample` is its check
(`bin/lib/core/native-exe`). All numbers are of 2026-12-22 on the loaded amd64 host (load average 24 to 30), so a time is a
size of effect and not a benchmark.

**Programs.** Status and output are ci's for a program that only writes, `puts`, `printf("hello...")` through musl, and seven of
LIST8's eight: `20000112-1.c`, `fft.c`, `long-double-load.c`, `binary-trees.c` (with 14; with no argument both end by SIGSEGV),
`c23-float-7a.c`, `bitint-122.c`, `atomic-gcc.c`. The eighth, `85_asm-outside-function.c`, is refused by name.

**Against cf2g's executable** (the same node program through `bin/ci aot` and TamaGo's Go):

| | Arbace's | cf2g's |
|---|---|---|
| hello, the file | 205488 bytes | 5594322 bytes |
| hello, a run from the shell (200 runs, three times) | 0.9 to 1.5 ms | 10.6 to 11.1 ms |
| hello, resident memory | 2060 KB | 16080 KB |
| `fft.c`, three runs | 0.70 to 0.77 s | 0.55 to 0.66 s |
| `binary-trees.c` 14, three runs | 1.3 to 1.6 s | 4.8 to 5.3 s |

The program that only writes is 55640 bytes with musl's start. On `fft.c`'s float loops Go's compiler is the faster;
why was not measured (P61's missing register allocator is the guess).

**The fixture** `test/core/exe/ops.c` holds what an executable runs by the machine or its runtime where the image under Go
steps: divisions of 200, 256 and 700 bits, copies past the inline size and overlapping, setjmp across frames, `goto *e`, a
call with too many arguments, the bit builtins, the SSE flags and rounding directions. `ops.out` is gcc 15.2.0's output but for
the line `overlap` (undefined in C, the evaluator's); the evaluator gives the same but for the line `floats` (P65). Six
arguments pick a fault, each ending by the signal gcc's program ends by.

**Existing fixtures** agree with the evaluator (`c-sample`, `native-sample` with ten arguments, `-agg`, `-big`, `-fenv`,
`-fptr`, `-many`, `-null`, `-oob`, `-ro`, `-smem`, `-wcalls`, `-wheld`, `-wlstack`, `-wret`). Three differ from it as P65 says:
`-x87u`, `-ldconv`, and `-ldrand` in its lines `tiny`, `unsupported` and `nans`. All three print what gcc 15.2.0's program
prints at -O0 (the denormal operand's flag masked there; at -O2 gcc's own `compare` and `narrow` lines of `-ldrand` change).
`-va`, `-shape`, `-wframes` and `-wlimbs` are refused (§27.8).

**Controls**, each caught by name: a relocation off by one ("_start: the jump at 350 lands at 1 bytes past the entry of
init.0") and refused operations left in the image ("main: 3 refused operations left in its code"), both by the finished
file's check; a native taken out of the table, by the refusal; a wrong system call number, by the run (its first part,
`divu200`, is missing: no static check knows the number a program passes). Six mutants of the runtime's rules are caught at
the part that uses the rule: the direction of an overlapping copy, a long division's signs, longjmp's float slots, the flags
and the rounding of the SSE unit, a division's fault.

### 27.8 The census: what a whole program needs that no template has

Static, over what each program reaches: the eight programs, the three above and the pilot's fixtures. No corpus was counted, so
how often each class occurs is not established.

| the class | where | what it takes |
|---|---|---|
| `_Float128`'s arithmetic and conversions | `native-wlimbs`, `native-wframes` | crt's software format as runtime routines, or compiled from C |
| `__builtin_va_arg_pack` | `native-va`, `native-shape` | the caller's variadic area passed on |
| machine code in the source (`mach.fetch`) | `85_asm-outside-function.c` | repr/asm's bytes placed as a function with System V's frame (P61 (b)) |
| an unprototyped call whose argument is of another class | `native-wframes` (`kr`) | a trap at the call, since C leaves it undefined |
| `__clone`, `fork`, `__restore_rt` | no program here | P67 |

### 27.9 What is next

(Since: the register allocator is §30; the entry the kernel can call, `_Float128`'s routines, arm64 and the corpus census are §29.)

A register allocator over the same templates (P61 (b)); an entry for a function's address the
kernel can call (P62 (b)), which signal handlers and threads need; `_Float128`'s routines; arm64's instructions for the start
and the natives; then a static corpus census to order them.

### 27.10 What nothing defines, what nothing reaches, and tables (nodes-missing-1230), as built

**A name nothing defines.** `bin/ci nodes` left it in the node program without a word, and native-exe refused the function as a native with no template. Now:

- Named by code gcc -O0 keeps, or by a table, called through or not: `bin/ci nodes` refuses, with the name, who names it and the file (doc/c/SPEC.md, the
  rule of an unresolved function). `vfork`, which only native-exe defines, is taken (`arbace.c.runtime/executables-own`).
- Named only by code gcc drops: told by `bin/ci nodes`, and written as a last line `; dead-only FN NAME WHO`. native-exe refuses such a program before it
  compiles anything, with the list. `--dead-calls trap` instead makes each a body that writes `arbace: NAME, which nothing defines, is called; ...`
  and faults (`ud2`, SIGILL): a wrong mark stops the program and never gives it a value. A result wider than a register stays refused.

> **CR12-P128. A function only dead code names** (ruled (a), with the trap by option, the user, 2026-12-31). (a) Refused, with the list (as built, the default); (b) a trap that names itself
> (`--dead-calls trap`); (c) the dead branches folded away before the walk, a second judge of what is dead. Recommended: (b) as the default.

**What nothing reaches.** The reach was taken after the whole node program had been raised, read and checked. It is taken first on the commands (`reached-commands`), and what
it leaves out is neither raised nor checked: a fault in such a function is not seen. The build says how many. A function it left out that the operations reach
after all is a refusal. `--pc` raises the program whole, for its rows are the whole program's operations.

**Tables.** An initializer that only stores integer constants is written as bytes of the image (`table-data`); before, a table of N elements was N stores,
compiled and run at each start. One with an address, a string, a bit-field, a double or an object of a thread's own stays code, whole.

**Checked by** `bin/core-kernel native-exe-sample --missing` (`bin/lib/core/native-exe-missing`, in the whole sample too): test/core/exe/missing's
programs, each with a planted fault.

### 27.11 A program of hundreds of files (lm-ash-1231), as built

`bin/ci nodes` held every file's checked forms until the link, which a program of a hundred files does not fit in 2 GiB. `--units=DIR` reads, checks and
builds one file at a time, writes what the link asks of it (its fragment, the names it defines, refers to and makes weak: `arbace.c.runtime/unit-record`)
to DIR and drops its forms; the program's text is the one made at once. A record serves again while all of these stand: its key (the fragments' own key,
so the builder, the checker, the reader and the target's headers; the options; the file's path and text), the digest of every header read, and the files
that stand where a header read may be looked for, so that a header put before another counts. A file whose text or headers ask which files there are
(`__has_include`, `__has_embed`) is built each time, its record not kept; so is one that takes a file in by `#embed`, whose bytes no digest holds
(small-c2-1231: the old bytes came back). A record cut short is said and built again. The question of a name nothing
defines is asked as before. `CI_PREBUILT=0` and `CI_LINK_CHECK`, which build from the forms, are refused with it.

Checked by the rows of `test/core/exe/missing/units` in `bin/core-kernel native-exe-sample --missing`: each of the text, the options, a header and
the search changed, against the program made at once; the faults (`CI_UNITS_MUTANT=key`, `headers`, `search`, `embed`), each a question not asked.

## 28. The emission made fast (cr12-emit-1222), as built

Built from ae98b476d. No template and no word changed: every image compared is the same bytes (§28.5). Times are of a shared
host (64 processors, load 25 to 55), so they are good for proportions, not for a second's difference.

### 28.1 Where the time went

One small program of LIST8 (torture-execute/20000112-1, 145 functions, 29693 instructions, amd64), by timers around the phases and by
every function of the emitter wrapped in a clock; the emitter runs evaluated in stage 0, not compiled:

| phase, before | time |
|---|---|
| the ISA's namespaces loaded | 4.9 s |
| the unit read and checked | 1.8 s |
| the passes that decide callees and wide returns | 1.1 s |
| the emission | 17.5 s |

Of the emission with the clocks on, which slow it (31.7 s): the macros of a kind's body expanded again for each operation, 11.1 s for
4021 operations; amd64's table, 16 MB of text read by one thread, 5.2 s; the bytes printed by `format`, 2.7 s; an operation's keys made
into a map, 2.8 s, asked 115819 times.

### 28.2 What was built (CR12-P75)

- **Once, not each time.** A body is expanded once a body and macro table. In a pass an operation's options and classes are kept by
  the operation's identity (`k/*op-opts*`, one map a function, one thread at a time). An instruction's line is made once a form.
- **The table and the unit read in pieces.** amd64's table is laid out a row a line by its generator, so its sections' lines are read by
  several threads (5.4 s to 0.6 s; the map equal, its order too); one laid out otherwise is read whole. A unit's text is cut at
  lines that begin with `(`. A piece read to its end without an error ended between two forms, since a cut in a string or a
  list leaves it open; if any piece fails, the text is read whole, so the forms and the errors are the reader's.
- **Side by side** (`k/side-by-side`). The unit's checks, the passes over its functions and the functions' emission each run on up to
  8 threads (`ARBACE_KERNEL_JOBS`), the largest function first; the results are put together in the unit's order. A function's emission reads
  the unit and what the passes decided and writes nothing shared but caches of pure values.
- **Overlaps.** The unit is read while the ISA's namespaces load, amd64's table while the unit is read, and `emit-list` reads the next
  program while it emits one.

These changes are in the driver (native.ae), and four outside it: `arbace/kernel.ae` (the reader and the checks of every unit, the
threads), `arbace/asm/amd64/asm.ae` (the table's reading), and one line's making in each ISA's file.

### 28.3 What it gives

| | before | after |
|---|---|---|
| 85_asm (341 functions), arm64, emission | 38.9 s | 2.5 s |
| 20000112-1, arm64 | 9.2 s | 1.4 s |
| c23-float-7a, arm64 | 9.4 s | 0.7 s |
| 85_asm, reading and checking the unit | 7.1 s | 1.6 s |
| 85_asm, one process from start to end | not measured | 10.6 s amd64, 8.6 s arm64; with one thread 21.0 s and 19.8 s |
| LIST8's eight units, amd64, one `emit-list` | five of them: 4 min 19 s | all eight: 38.0 s, peak 2.7 GiB |
| `native --only LIST8` natively: units built and raised, emitted, run | stopped at 1200 s | 118 s, 8 as the evaluator, 0 differ |

LIST8's run that stopped at 1200 s included building the units and may have waited for a lock; how much of it was emission is not
established, so 1200 s against 118 s is not the emission's gain alone.

**LIST8's census** (amd64, `arbace.kernel.native.census`), the one §25 owed: 1051 steps in the eight. 967 are mir/lacc/long-double-load's,
nearly all on `q80`; the other seven step 84 times: 7, 11, 13, 5, 13, 14 and 21. By construct: `q80` operations 964, ci's natives 55,
calls through a pointer 20, the rest 12. binary-trees says little here: the list gives it no argument, so `atol(NULL)` faults at once,
with status 139 in the evaluator, natively and in gcc's record alike. That fault is the `flat.load i8` step whose cause §25 left open.
With the argument 8 the evaluator and the native run print the same.

What is left of a single program's 9 to 11 s is mostly loading: about 3 s for stage 0 and the driver, 3 to 5 s for amd64's namespaces, of
which 2.4 s is `arbace.asm.amd64.obj`, needed for one function. An emitter compiled ahead of time would take most of it away; not built.

### 28.4 The store of functions (CR12-P76)

`ARBACE_NATIVE_STORE=DIR` keeps what the emitter gave for each function (arbace/kernel/native/store.ae); unset, nothing changes. The key is
the SHA-256 of all the emission reads:

- the function's form, without its operations' and blocks' `:loc`, `:id` and `:from`;
- what the unit decides for it and for each function it calls: the frame, the wide return, whether it has an alias; with a call through
  a pointer, every function whose address the unit takes;
- the emitter: every loaded namespace's source, the host executable's size and time, the ISA's table;
- the flags: every dynamic var of the emitter's namespaces except the few the context holds, so a var added later is in the key
  without anyone naming it.

`ARBACE_NATIVE_STORE_CHECK=1` emits each kept function again and refuses a difference by name.

**It gives little.** 85_asm with one constant changed keeps 340 of 341 functions and takes 7.2 s where the cold run took 8.1 s, since
loading and reading stay. And musl's functions are *not* the same from one program to the next: their code holds their own, their
callees' and their statics' indices, which move with the program's own functions. A second program kept 1 of 145.

### 28.5 The fixtures, the controls and the proofs

`bin/core-kernel native-sample --only store`, 6 rows, inside native-sample too (1 min 42 s alone on the loaded host):

| row | what it holds |
|---|---|
| store | native-entry cold, then warm: the storeless image, 23 functions kept the second time |
| store edited | a callee's frame grown: the storeless image of the edited unit; 21 kept, each emitted again and the same; 2 emitted |
| store broken | a file cut short: counted, emitted again |
| control store-cut context, flags, emitter | that part left out of the key (`--store-cut`): the stale function refused by the check |

**The bytes**, compared with images emitted by ae98b476d: 85_asm, 20000112-1, c23-float-7a, native-entry and native-sample, image and table,
on both ISAs; and of LIST8 on amd64 also binary-trees, atomic-gcc and fft. All the same. The unit's reader and checks, old and new,
gave the same forms and problems for eight texts, seven of them broken on purpose (a string holding a line that begins with `(`, an open string, an
extra `)`, a text cut short, an id twice, an id too high or absent, wrong shapes).

### 28.6 Decisions (CR12-P75, CR12-P76; neither ruled)

> **CR12-P75. Threads in the kernel's reading and checks.** (a) up to 8, `ARBACE_KERNEL_JOBS` to change it, for every reader of a long unit; (b) in
> the native emission alone. Built and recommended: (a); the results do not depend on the number. A corpus run that already has a
> process a program may set it to 1.

> **CR12-P76. The store's functions.** (a) by their exact indices, as built; (b) with the indices as relocations, so that musl's
> functions are shared by every program: it needs the templates to say which numbers are indices, since a displacement's
> or an immediate's size depends on them; (c) no store. Built: (a), off by default. Recommended: leave it off, and (b) only if the
> templates get relocations for another reason, as the executable's target does (§27).

## 29. Handlers, threads, arm64, software floating point (cr12-exe2-1222), as built

§27.9's list but the register allocator, and the review of cr12-exe-1222. All numbers are of 2026-12-22 on the loaded amd64 host.
gcc is 15.2.0, pinned.

### 29.1 One stack, and a function the kernel can call

A signal's frame goes under the machine's stack pointer, so C's stack is that stack: RSP is C's pointer (§27.3's second
stack is gone; so is 64 KiB of it lost to the runtime). A call moves RSP before it writes an argument below it.
**An overflow's `si_addr` is 0**: the call's own test traps by a load from address 0, so a handler that tells an overflow from a NULL
access by the address takes the wrong branch. **Its depth**: ci's 8 MiB below the start is tested by each call, but the pages are the kernel's own stack, which grows to
`RLIMIT_STACK` counted from the top, the arguments and the environment included. With the usual limit of 8 MiB the kernel's
end comes first, by what those take. Both ends are SIGSEGV. A larger limit does not make it deeper.

`sigaction` hands the kernel a C pointer, which is `0x400000 + 16 f` (§27.2). When the program reaches `__restore_rt`, that page
run is mapped (`.handlers`): at the address of each function whose address is taken and whose parameters are at most three
integers stands a jump to its entry `sig.F`, at `__restore_rt`'s the `rt_sigreturn`, elsewhere `hlt`. `sig.F`:

1. finds the thread's context (RBX, which no template changes, in the interrupted registers);
2. keeps the context's words on the stack, since a call changes them and the interrupted code may be anywhere;
3. begins its slots 1 MiB above the interrupted top of the arena (the templates write a callee's record and arguments above
   the top before they claim them);
4. gives the handler a floating environment of its own, as the kernel does the machine's;
5. bounds the C stack by the alternate stack's when it runs on one (`sigaltstack`);
6. calls the function, puts the words back, and returns to the restorer.

`sigsetjmp` keeps the mask, `siglongjmp` puts it back with the thread's stack bound (P66's note on masks no longer holds).

### 29.2 Threads and processes

`__clone` is a native: it maps 64 MiB or more (`MAP_NORESERVE`, §31.4) for the thread, its context, its copy of the thread-locals, its arena;
the stack is musl's own. The child finds its function among those the program takes the address of, as a call through a pointer
does. `__unmapself` and the thread's exit unmap it. A thread-local's address is the context's word 29 plus its place: ci's
addresses for them are the main thread's alone, so they are laid out on a page after the statics. `fork` is the system call; `posix_spawn` runs as musl wrote it.

`vfork` (lm-ash-1231) is the kernel's on amd64: the child runs in the parent's memory while the parent waits. It was `fork`, which POSIX allows; but
programs learn why an exec failed by a variable the child sets, and with `fork` they read the parent's own (busybox's `mount` ended with 111 where it
ends with 255). The child returns from the call and calls on, over the call's record; so the parent keeps the record in registers, which are its own, and
puts it back, and the environment's two floating-point words with it. arm64's is `fork` as before: a64i has no processes to try the other with.
`test/core/exe/vfork.c`; the mutants vfork-fork, vfork-record and vfork-env.

**Refused by name:**

| what | why |
|---|---|
| an atomic object of a size the machine has no instruction for | gcc calls libatomic, whose lock an executable has not (§31). Until §31 every thread and handler was refused unless `--no-atomics` said that the program's C has no atomic access, since the unit did not mark one |
| `pthread_cancel` | its handler looks for the interrupted place between labels of musl's own assembly. Before this it was built, and died by SIGSEGV |
| an indirect call's target the program never takes the address of | a line on standard error, status 127 (§29.6) |

### 29.3 Formats without instructions

`_Float128`'s operations, comparisons and conversions are routines of `c/exe/softfp.c`: C written for this from IEEE 754's rules, integers alone, raised once to
`softfp.nodes` and compiled by the same templates into each program that needs them. crt's own
bodies are no units of the core: they are Go over `math/big`. The rounding directions and the flags are those of
the machine's own types, so `fesetround` and `fetestexcept` see one environment. Against gcc's own operations (libgcc's),
300000 random operands in each of the four rounding directions: no difference in value or flags. The same file
divides and multiplies wide integers for arm64 (20000 random pairs a width, against gcc: no difference), and converts between the x87's format and
integers of more than 128 bits. The x87's converts to a type of 64 bits or fewer by gcc's table for x86-64, binary128 by libgcc's widths, 32 or 64
(doc/c/SPEC.md §13.1; `sf_fix`: that width, then the type's low bits; a `_BitInt(N)` of binary128 always 64: doc/core/SPEC.md §12.4), and the x87's to 128 bits
by libgcc's own arithmetic (`sf_fix128`), on both machines but x86-64's own `fistp`: `test/core/exe/fix.c`, gcc's answers. Until op-corners-1223 the conversion
saturated at the type's own width (`(signed char)300.7L` was 127 on arm64 and 44 on x86-64), and x86-64 refused `(__int128)` of a long double.

Decimal floating point stays refused by name.

### 29.4 Packs and wide arguments

`__builtin_va_arg_pack` passes the caller's own variadic arguments on: the call's record holds the bytes and the number of a
variadic area (word 3), a callee that packs copies them after the arguments it was written with; `_len` reads the number. What
gcc gives for a pack passed on inside another pack changes with its `-O` level, so no fixture has one. A wide argument of more limbs than the parameter is cut to it; of
fewer, refused by name (a fault at run time where its type is known only then: the result of a call through a pointer to functions of several), as is a call without a prototype whose argument is of another class (undefined in C).

### 29.5 arm64

`native-exe build ... --isa arm64` writes an executable for linux/arm64 from the same unit. The unit is x86-64's C: its headers,
musl's x86-64 variants, the structures of that kernel interface, x87's long double. So arm64 needs, beside the
templates of §12 to §26 in an executable's form and its own `_start`, natives and runtime (`arbace.kernel.native.exe-arm64`):

- **the system calls**: `c/exe/arm64.c` takes x86-64's number and arguments and makes arm64's call. The numbers are musl 1.2.6's
  two tables (`arch/x86_64` and `arch/aarch64`, `bits/syscall.h.in`); the calls arm64 has not (`open`, `stat`, `poll`, `select`,
  `fork`, ...) go by the ones it has; `stat`'s structure, `open`'s flags and epoll's events are translated. A number without a translation ends the
  program with a line that names it, 127;
- **long double**: the x87's format through `softfp.c`;
- **a division by 0**: A64 gives 0; the runtime sends itself SIGFPE, as x86-64's instruction would raise;
- **a handler's `ucontext`** is arm64's and the C would read x86-64's: the handler gets an address whose reading faults;
- **the smallest signal stack**: the unit's `MINSIGSTKSZ` is 2048, arm64's kernel wants 5120 and refuses less with ENOMEM;
- **a NaN's bits** are the machine's: an invalid operation gives a positive NaN where x86-64 gives a negative one, and of two NaNs a signaling one wins. A float that is moved and not computed (loaded, stored,
  an argument in memory) keeps its 32 bits, a signaling NaN's too, as `ldr s` and `str s` do (`f32-move!`; until 2026-12-23 `fcvt` made it quiet, SPEC.md §48.5).

It asks for pages of 4 KiB. The finished file's checks are the same, with arm64's relocations and its refused instruction (`hlt #1`).

There is no arm64 host here. The fixtures ran on a64i and on qemu-aarch64 11.1.4 (user mode), against the outputs gcc's x86-64
programs gave:

| the program | a64i | qemu-aarch64 |
|---|---|---|
| `ops`, its six faults | as gcc's but `floats` | the same |
| `start` | as gcc's but `cpu` (a64i has no `getcpu`) | as gcc's |
| `calls`, `qf`, `native-wlimbs`, `native-wret` | as gcc's | as gcc's |
| `sig` with a timer of 10 ms | as gcc's but `pending`: no timer interrupts a read there | as gcc's |
| `thr` | as gcc's but `processes` (it has no fork with a memory of its own) | as gcc's but three values of `processes`: this host cannot `exec` an arm64 file |

`ops`'s line `floats` differs by NaN bits alone: the same
operations with every NaN made one, their flags, the four directions and the long doubles print what gcc's program prints, line for
line. Not established here: arm64's hardware (since: `native-exe-sample`'s arm64 rows passed on it, journal 2026-12-22 15:01 UTC). Still not established: results tiny before rounding only, whose underflow flag arm64
decides before rounding and x86-64 after.

### 29.6 The start, and pointers that are not ours (the review of cr12-exe-1222)

**The vDSO.** musl looks for `clock_gettime` in the kernel's shared object and calls it through a pointer: no function of ours,
with System V's registers. The jump went there and never came back: every program that asked the time died by SIGSEGV with no output. Beside P62 the rule is
now: *no address of code that is not this program's may reach the program*. `_start` rewrites `AT_SYSINFO_EHDR` in the auxiliary
vector to `AT_IGNORE`, and musl uses the system call, as in ci. The fixture `start` asks by `clock_gettime`, `gettimeofday`, `time`, `clock` and `sched_getcpu`.

**A pointer that matches no candidate** is not jumped to: "arbace: a call through a pointer that is the address of no function
of this program with the call's type", status 127. The first page is the exception: a call through NULL faults as gcc's does.

**The arena.** Reserved, not committed: 1 GiB, and half as much again and again while `mmap` refuses, down to 4 MiB; then a line that says so,
127. A refused `mprotect` is a line too. **SSE3** (CR12-P48): `_start` asks CPUID once, and ends with a line, 127, without it.

**The finished file's checks** now also: the entry is `_start`; no `PT_INTERP`, no `PT_DYNAMIC`; the headers' segment is there and
read-only; the data's segment reaches the context's end; and every instruction's bytes, read from the file, are the
emitted ones, so that the refused operations are counted in the file and not in the emitter's list.

The review's questions:

- *Which entries of the auxiliary vector stay?* All but the vDSO's: they describe this process truly, and `AT_SECURE`, `AT_UID` and the like
  must hold for a set-user-id program. Where musl then takes a path ci never takes, it is musl's own C, compiled as the rest.
- *Is a table planned for indirect calls?* Not here. A site holds a call sequence for each function that fits its type, so
  a program like sqlite grows by sites times candidates; past 48 MiB of code the build is refused by name. The
  entry at a function's own address (§29.1) is the start of the better way: one jump, once functions share a convention, which is the
  register allocator's slice (P61 (b)). How large sqlite comes out is not established.
- *The full arena even for hello?* Yes: it costs address space, no memory (hello's resident memory was 2 MB with it), and it is halved
  where address space is scarce.
- *`unit.entry`'s refusal as a stack trace?* Not intended: it is now a row like any other.

### 29.7 The census over C's corpora

`native-exe census-list FILE`: emission alone. A sample of 75 of the 2327 programs of the 15 run corpora, at an even
stride in each, all 75 read and raised: 7367 functions reached, 7 programs refused, 18 functions.

| the class | programs | now |
|---|---|---|
| decimal floating point | 4: `gcc-c23-sub-run`'s three, `ci-run/fabsl-sign.c` | refused; crt's decimal routines would need C bodies as binary128's |
| the x87's format to integers of 135 to 575 bits | 1: `gcc-bitint-run/bitint-29.c` | built: `softfp.c` |
| `__builtin_isinf`, `isnan`, `finite` and their float spellings | 1: `ci-run/builtin-fpclass-fl.c` | built: natives |
| threads without `--no-atomics` | 1: `benchmarksgame/mandelbrot.c` | built since §31 |

Both built ones then ran with gcc's output and status, on both machines (arm64's by qemu). By corpus, programs, sampled, refused: torture-execute 1532, 6, 0;
mir 312, 6, 0; torture-execute-mirror 100, 6, 0; gcc-bitint-run 90, 6, 1; tcc-tests2 82, 6, 0; ci-run 70, 6, 2; gcc-c23-run 47, 6, 0;
benchmarksgame 29, 6, 1; compcert 24, 6, 0; gcc-embed-run 17, 6, 0; gcc-gnu23-run 13, 4, 0; gcc-c23-sub-run 6, 6, 3; cxgo 2, 2, 0; gcc-va-opt-run 2, 2, 0;
gcc-cpp-c23-run 1, 1, 0. Six of 1532 say little: a class of one program in fifty of the torture tests can be missed
nine times in ten. The census says what refuses, not that an executable's output is right.

### 29.8 Decisions

**Ruled 2026-12-22, as the coordinator relays the user's word:** CR12-P47, gcc's answer on the hardware is the reference where crt
differed, so P65 (a) stands; CR12-P48, SSE3 is checked once, for an executable by its own start, which ends with a named message without it (§29.6).

**CR12-P85 to CR12-P98; none ruled:**

> **CR12-P85. The stack.** (a) One, the machine's (as built); (b) two, and handlers on an alternate stack always. Recommended: (a).
>
> **CR12-P86. A handler's entry.** (a) Code at the function's own address, for those the program takes the address of (as built);
> (b) a table looked up by `sigaction`'s wrapper. Recommended: (a): the pointer C holds is the one the kernel calls, and `sigaction` reads back the same.
>
> **CR12-P87. C's atomics beside threads and handlers.** (a) Refused without `--no-atomics` (as built); (b) marks from arbace.c.build
> and `lock`ed templates. Recommended: (b) next, in the C line; then the flag goes. Built as (b): §31; ruled (b), the user, 2026-12-22.
>
> **CR12-P88. The thread-locals' addresses.** (a) On a page of their own, a thread's by its context (as built); (b) ci's. Recommended: (a).
>
> **CR12-P89. vfork.** (a) fork (as built); (b) a child on the parent's memory. Recommended: (a). Built as (b) on amd64
> (lm-ash-1231), (a) on arm64; ruled so, the user, 2026-12-31: a program of others counts on it.
>
> **CR12-P90. A thread's arena.** (a) 64 MiB reserved (as built); (b) by the stack size asked. Recommended: (a). Built as (b) after the review: §31.4.
>
> **CR12-P91. Software formats.** (a) Our own C, a unit of the core (as built); (b) libgcc's soft-fp vendored. Recommended: (a).
>
> **CR12-P92. A pointer to no function.** (a) A line and 127, the first page jumped to (as built); (b) SIGSEGV. Recommended: (a).
>
> **CR12-P93. No room for the arena.** (a) Halved to 4 MiB, then a line and 127 (as built); (b) grown on demand. Recommended: (a).
>
> **CR12-P94. arm64's unit.** (a) x86-64's C with the system calls translated (as built); (b) a unit raised from arm64's headers
> and musl's arm64 variants. Recommended: (a) now: one unit, one evaluator, one set of outputs. (b) is what arm64's own long double
> and structures need.
>
> **CR12-P95. arm64's long double.** (a) The x87's format in software (as built, follows P94 (a)); (b) binary128. Recommended: (a) with P94 (a).
>
> **CR12-P96. arm64's division by 0.** (a) SIGFPE (as built); (b) arm64's 0. Recommended: (a): the unit is x86-64's.
>
> **CR12-P97. arm64's NaNs.** (a) The machine's bits (as built, as P65); (b) x86-64's. Recommended: (a).
>
> **CR12-P98. arm64's `ucontext`.** (a) An address that faults (as built); (b) x86-64's structure filled in. Recommended: (a) until a program reads it.

### 29.9 The checks

`bin/core-kernel native-exe-sample`. The programs of `test/core/exe`, each `.out` gcc 15.2.0's: `start` (the clock, pointers), `qf` (binary128, the environment),
`calls` (packs, wide arguments), `sig` (arguments and nesting; 3000 timer interrupts of float, wide and aggregate work; faults recovered on another stack; environments; pending signals),
`thr` (threads, thread-locals, 6000 created and ended, fork, vfork, `posix_spawn`), and §27.7's `ops`; `shunts` (a statement expression that gives a value and jumps meanwhile: a `switch` in it, a `goto`, a `return`, the `break` and `continue` of the loop around it, which were refused until 2026-12-31), without the register allocator and with it. `ferry` goes through the core's passes first, an object's
list of them, for this host's machine alone: fold, forward and truth in a program that runs, a control for each (`choice-effect`, `frame-call`, `truth-turned`).

Each rule failed first or has a mutant the run or the file's check catches (the sample's rows): `vdso`, `jump-any`, `arena-once`, `no-sse3` for the
start; `no-red-zone`, `sig-keep`, `sj-mask`, `stub-skew` for handlers; `tls-shared`; `pack-skew`; `soft-env`; `file-refused`, `short-bss`,
`entry-skew` for the finished file's check. On arm64 the fixtures found two faults as it was built: a handler's context read through X2, which
arm64's kernel sets for `SA_SIGINFO` alone, and longjmp's value lost in its stack's bound.

`native-exe-sample` at 2026-12-22 11:47 UTC: 52 rows in 27 minutes under heavy-lock, 3 failed. Two were refusals this branch had
brought (`native-wret`, `qf`), since fixed and those programs built and run again at the commit; one row judged a timer's mutant by its status, which is the
timer's, and now judges the part that differs. The part an arm64 host runs, here with qemu-aarch64 for the host: 14 rows, 1 failed, `thr`'s `processes` (§29.5).

### 29.10 What is next

(Since cr12-regs-1222: the register allocator is built, §30; `pthread_cancel` is still refused.)

The register allocator (P61 (b)), and with it indirect calls by the function's own address;
decimal's routines; `pthread_cancel`; a unit of arm64's own (P94 (b)).

## 30. A register allocator over the templates (cr12-regs-1222): what slots cost, and the design

CR12-P61 (b)'s allocator. This section to §30.5 was written and committed before the code; what was built is after it. The rules a
slot obeys are SPEC.md §34.12's.

### 30.1 What loads and stores of slots cost

`test/core/kernel/regs-bench.c`: n-body, a radix-2 fft, a 96 x 96 matrix product, a sieve of 65536 and a spectral norm of 128, nothing linked,
one unit. (Since 2026-12-28 four of the five are other loops of our own: springs in a ring, the letter n, stands for n-body, waves along a quay, q, for the
fft, crates in a yard, y, for the sieve, and a field made smooth, p, for the spectral norm; the matrix product alone stays. Every number of n-body, fft,
sieve and spectral measured on regs-bench in this document is the former loops', not taken again.) "Raw" is the unit as raised, "passed" after `passes --passes all`. amd64 (EPYC 7763, a shared host, load about 25), 2026-12-22.

**User time**, ms, best of 5 interleaved runs. The native columns hold about 65 ms of loading:

| | native, raw | native, passed | gcc -O0 | gcc -O1 |
|---|---|---|---|---|
| n-body | 1056 | 1015 | 143 | 39 |
| fft | 660 | 621 | 56 | 21 |
| matmul | 967 | 704 | 197 | 37 |
| sieve | 399 | 346 | 96 | 49 |
| spectral | 692 | 289 | 56 | 22 |

gcc -O0 keeps every variable in memory too and is 3 to 10 times faster (loading left out), so "in memory" alone is not the cost: how often is.
One turn of matmul's inner loop (passed) is 138 instructions, 27 of them slot accesses and 13 more the reload of the float slots' base from the
context. gcc -O0 stores a variable; the templates store every operation's result. The sum goes slot 1, 13, 17, 1 in a turn: three stores
each waited for by the next load, on a chain that also has the addition.

**Where the program counter is**, by samples (ptrace on a child, about 300 to 3900 a run; a sample falls on the instruction that waits, often the one
after the slow one, so these are shares of blame, not of time exactly). Passed units:

| | slots (float, int, and the float slots' base) | the windows' tests | a value of the block's own | a named slot (a C variable) |
|---|---|---|---|---|
| n-body | 48% | 8% | 36% | 10% |
| fft | 59% | 7% | not established (9 samples in that run) | |
| matmul | 49% | 6% | 37% | 5% |
| sieve | 22% | 18% | 8% | 16% |
| spectral | 50% | 2% | 38% | 4% |

The last two columns are a second run's, so they do not add to the first exactly. They answer the brief's question:

- **A peephole within a block would win most of the float programs' slot traffic**: three quarters and more of it is on values an operation of a block makes
  for the next one. P7 (b) holds such values already, but only integers, and only up to the next operation with an exit; every load, store and
  float operation has one. So in a loop over an array it holds almost nothing.
- **It would not win the loops' own variables**: the sieve's traffic is two thirds theirs, and matmul's sum still crosses memory once a turn.
- **Neither touches the windows' tests**, 2 to 18%, nor the compare that becomes a 0 or 1 before its branch. They stay.

So both, in this order: values held within a block across exits (step 1), then variables held through a loop (step 2), each measurable alone.

### 30.2 The design

**What a template takes.** Nothing new. Since P7 (b) an operand is a slot or `{:r REG}` not owned, on both ISAs, and every slot goes through four functions of
an ISA (an integer or float slot, loaded or stored). A register that stands for a slot is known there. The walk, the choice of registers, the mapping
and the write-backs are the neutral half's; an ISA gives its lists of registers and its moves.

**Step 1, within a block.**

- A value of class i or f used once in its block, by a table operation, by the region's yield or as a control operation's condition, stays in its register.
- An exit no longer ends that. The slow path is out of line already (§15.3): there, and only there, the held values are stored, the exit taken, and
  after it those still wanted are loaded again. The straight path stores nothing.
- A result nobody reads is not stored on the straight path.

**Step 2, through a loop.** A loop (`scf.loop`) is a region with a mapping, slot to register, fixed for the whole region:

- Candidates are the integer and float slots the region reads or writes: named slots, and values made outside and used inside. Weight: accesses, times 8 a loop
  level inside the region. Less the loads and stores the mapping costs at the region's edges and around its calls. The heaviest get registers.
- At the region's entry the mapped slots are loaded; at each way out the ones the region writes are stored.
- A loop inside has a mapping of its own. A slot in both keeps its register; at the inner edges only the difference moves.
- There is no live-range analysis: a register holds one slot for the whole region. That wastes registers and cannot go wrong at a join.

Compared with the alternatives (decision P100): a linear scan or a colouring over the function splits live ranges and shares registers better, and needs
liveness through `goto`, a mapping at every join and moves on edges. With 3 to 4 integer registers to give on amd64, what matters is which slots of the hot
loop get them, and weight answers that.

**The registers on amd64.** Templates keep RAX, RCX, RDX and work in R8 to R11, RDI, R15. A region takes at most 3 of the last six, and R12 (the arena's top, which only
calls read, and which the context holds too) when it has no call. Floats: X8 to X14, which no template names, for regions and held values. Go's ABIInternal lets
any function change all of these, and nothing in Go reads them after a return.

### 30.3 What each step off the native code must see

| where | what is done |
|---|---|
| an evaluator step, hot (an operation without a template) | held and written slots stored before it, all mapped ones loaded after |
| the slow path of a template (a window missed, a NaN, a division's trap) | the same, out of line |
| a fault raised by such a step | the frame is right, since the step runs with everything stored; control does not come back |
| a yield (a back edge's poll) | written slots stored between the poll's branch and the exit; the resume is a run of loads that falls into the loop's top |
| the stack moved by Go's runtime | only during an exit; the prologue reads the slots' address again, and no register holds an address inside the frame |
| a signal | Go's handler runs it at an exit, as before: native code is never preempted elsewhere |
| a native call | as a step: stored before, loaded after (the callee uses every register); its arguments still go by slots |
| `goto` out of a region | stored on the way, then the target region's own registers loaded |
| `goto` into a region, `goto *`, setjmp and longjmp | no mapping: a region with a label something outside jumps to gets none, nor does a function with `cf.indirect-br`, `dc.prompt` or `dc.capture` |
| an entry from Go or a native caller | at the body's start or a resume, where no mapping holds yet or the loads follow |

**The loader's check** must take a poll's stub. A back edge is `dec r13; jne T; mov eax, YIELD; ret`, the yield resuming at T. It becomes: between the
branch and the exit any number of stores into the frame's slots, and the resume at T or at a run of loads from the frame's slots that ends at T. Nothing
else is taken, so a poll still leaves for Go within a bounded number of instructions.

**Outside the first stage**: wide values (x87, SSE limbs) stay in their area; arguments in registers; registers kept over a function's straight code.

### 30.4 The rules, and the mutant of each

| rule | mutant |
|---|---|
| G1. A slot written in a region is stored before anything that reads the frame | `--regs-no-store`: a step reads a stale slot |
| G2. After anything that may write the frame or change registers, every mapped slot is loaded | `--regs-no-load`: a callee's clobber; `--regs-no-reload`: a step's |
| G3. Two slots never share a register in one region, nor does a held value take a region's | `--regs-share` (refused by the loader since native-check-share-1224, §32.9) |
| G4. A back edge finds the mapping the loop's top expects, a yield's resume included | `--regs-edge`: the resume skips the loads |
| G5. Leaving a region by any way stores what it wrote | `--regs-jump`: a `goto` out does not |
| G6. A held value is not taken past a write of its slot | the value's slot is written once, by its own operation (SSA): nothing to break |
| G7. A held copy of a variable (`flat.slot`) is its value when it was read, not the variable's register | `--regs-alias` |
| G8. An operation the remaining temporaries do not suffice for is not lost: it runs with the region's registers put away | `--regs off` and on must give the same operations as steps |

"A stale register after a store through a pointer" (the brief's mutant) needs a slot with an address, and none has one (SPEC.md §34.12): a variable whose address is taken is
in the frame's memory, or promoted under §34.9's rules, whose own mutants hold that case. The fixture has the program all the same.

### 30.5 Decisions (CR12-P100 to CR12-P104; none ruled)

> **CR12-P100. What is allocated over what.** (a) Held values within a block, and one fixed mapping a loop, by weight. (b) A linear scan over the emitted order. (c) A
> colouring of the hot loops. Recommended: (a); (b) when functions' straight code or register arguments are wanted, since it needs the liveness (a) does without.

> **CR12-P101. Who writes back.** (a) Code: the stores and loads around each exit are instructions of the image. (b) A map an exit, applied by Go before and after the step
> (P14 (b)). Recommended: (a). The loader and Go's loop stay as they are, the check decodes these instructions as any other, and the cost is code size on
> paths rarely run.

> **CR12-P102. The poll.** (a) The check widened to a stub of slot stores and slot loads. (b) A loop's registers stored at each turn, the check unchanged. Recommended:
> (a): (b) gives back a store a turn for each variable the loop writes.

> **CR12-P103. Calls.** (a) Everything stored before and loaded after, arguments by slots. (b) Arguments and results in registers. (c) Registers a callee keeps. Recommended:
> (a) in this stage; (b) needs the entries' and the record's convention changed on both ISAs and is worth measuring after inlining (SPEC.md §34).

> **CR12-P104. The switch.** `--regs off` emits what this branch's base emits, byte for byte; `--regs block` step 1 alone; `--regs loop` both. Which one is the default is the
> proof's to say.

### 30.6 As built

`arbace.kernel.native.regs` plans (which values are held, which slots a region keeps, no instruction in it); arbace.kernel.native stores,
loads and moves by the plan; each ISA adds its register lists and four functions. What differs from the design:

- **A held copy of a variable** that nothing writes before the copy's use is the variable's own register (`steady`), so it costs no temporary. A
  held operand read once by a template with no slow path gives its register to it.
- **A function's body is a region too** when it has a loop of jumps outside every `scf.loop`. LLVM's crops (C++'s and Rust's with them) raise
  every loop so, and without this step 2 did nothing for them: `mul` of llvm-time-matmul was the same code with `block` and `loop`. Its
  accesses are weighted by the backward jumps around them, and it is taken to run once. Found by the measurement, not in the design.
- **amd64**: R15 and RDI, R12 with no call, X8 to X14. Two temporaries stay free for the templates, not three: with three a loop could hold no value, and
  `loop` gained nothing over `block`.
- **arm64**: x15, x4, x3 (temporaries), x27 with no call, d24 to d31. A slot past an `ldr`'s immediate (4096) gets no register, since a poll's stub is made of
  such loads. `checkPolls` takes the stub as checkX86 does.
- `CORE_KERNEL_REGS` is the switch's default, for the commands that pass no flag. The emission's store (§28.4) has the switch in its key.

**The judge**: `bin/core-kernel native-sample --only regs`, 28 judged, 0 failed (the whole `native-sample` has the rows too). Six of them hold that emit refuses
by name a flag that is none of its own or without its value: before, a mistyped one gave the default's image in silence. regs-sample.c has a letter a rule: a slow path in a loop, calls, yields, gotos
(out of two loops, back into one, Duff's device), copies read across a write, more variables than registers, a variable written through its
address, values through control, returns from a loop, `goto *`, wide values, loops of jumps. off, block and loop give the evaluator's
status; the other ISA's images are decoded; each mutant is caught by the letter named for it; a yield made to resume at its function's
start is refused by the check.

Beyond the fixture, on amd64 with `block` and `loop`, each run equal to the evaluator in status, output and fault line: native-sample (-, d, o, s, l, k, b, f, J,
V), c-sample, pass-sample, pass2-sample, frame-sample, rv-setjmp, rv-escape, rv-sret, LIST8, and llvm-time-matmul, llvm-time-sieve, llvm-bits. All with
`loop` again, and rv-memparam, after the body's region was added. With the switch off, the images of regs-sample and native-sample are the base's (e64eb4a51) byte for byte on
both ISAs, compared again on the final code. **arm64 is decoded, not run**: its runs are the Mac's.

### 30.7 Measured (2026-12-22, amd64, a shared host, load about 34)

User ms, the best of 5 interleaved runs, loading included (about 80 for the bench). regs-bench's long runs:

| | evaluator, raw | evaluator, passed | native, raw | native, passed | passed, `block` | passed, `loop` | raw, `loop` | gcc -O0 | gcc -O1 |
|---|---|---|---|---|---|---|---|---|---|
| n-body | 9,643 | 7,330 | 1,205 | 1,080 | 520 | 405 | 388 | 154 | 46 |
| fft | 5,004 | 3,326 | 815 | 701 | 240 | 264 | 269 | 63 | 16 |
| matmul | 14,171 | 10,029 | 1,152 | 758 | 507 | 451 | 551 | 207 | 39 |
| sieve | 8,098 | 5,887 | 421 | 390 | 286 | 312 | 363 | 105 | 45 |
| spectral | 13,064 | 2,420 | 722 | 331 | 192 | 183 | 425 | 66 | 21 |

(The evaluator's columns are one run each; `loop`'s are from before the body's region, which none of these functions has.) Whole programs with musl, their loading much larger:

| | evaluator | off | `block` | `loop` |
|---|---|---|---|---|
| compcert/fft | 19,910 | 1,675 | 1,148 | 1,091 |
| binary-trees 12 (one run) | 26,544 | 20,420 | 20,827 | 20,131 |
| llvm-time-matmul | 5,265 | 1,358 | 923 | 833 |
| the same after the passes | not run | 907 | not run | 715 |
| llvm-time-sieve | 4,399 | 740 | 635 | 664 |
| the same after the passes | not run | 519 | not run | 563 |

The evaluator's column is one run. The LLVM rows are one interleaved series, in which a small program linked with musl took 163 to 184 to load and run.
gcc's times for these programs were not taken.

The other programs of LIST8 and llvm-bits run under a second, most of it loading: nothing to see. compcert/fft and binary-trees were timed before the body's
region was added.

- **`block` is most of the gain**: 1.4 to 2.9 times on the bench. `loop` adds to n-body and matmul (22 and 11% less time); on the other three it is
  inside the noise, which is 10 to 20% here.
- **Still 1.5 to 2.5 times gcc -O0 and 4.5 to 10 times -O1**, the better of the two modes, loading (82) left out. In the inner loops of matmul, the sieve and `av` no slot is left but the bound of `av`'s loop
  and its vector's address. What is: a window's test and a taken jump over each slow path, a compare made 0 or 1 and tested again, a move
  before most operations.
- binary-trees gains nothing: its accesses stepped, for want of a window (§32.4).
- Code, on LIST8 and the three LLVM programs: 5 to 8% fewer instructions with `block`, 4 to 5% with `loop`.

### 30.8 Decisions, after the proof (none ruled)

> **CR12-P104, the default.** (a) `off` until native-sample whole, TORTURE62 and ci-run have passed with `loop` on both ISAs (`CORE_KERNEL_REGS=loop`), then `loop`. (b)
> `loop` now. (c) `block`, the simpler half and most of the gain. Recommended: (a). Built: `off`.

> **CR12-P105. Loops made of jumps.** (a) The whole body one region, weighted by the backward jumps around each access. (b) A region a loop found by its back edges, with a
> mapping each. Recommended and built: (a). It needs no new edge; (b) is better for a function with several hot loops, and is the step before a
> linear scan (P100 (b)).

> **CR12-P106. What next.** (a) Slow paths out of line, after the function's end, and a compare joined to its branch: the inner loops' largest parts now. (b) A window's test
> once a loop. (c) P100 (b). Recommended: (a). It needs the check to take a backward jump from a cold path to its resume.

**Owed, after the goal**, with `CORE_KERNEL_REGS=loop`: `bin/core-kernel native-sample` whole on both ISAs, `bin/core-kernel native --only` LIST8 and TORTURE62, ci-run natively. Of executables
(§27), `native-exe-sample` builds `atomloop` and its mutant with the switch on (§31); there it leaves out R12, and a trap needs no store.

## 31. C's atomic accesses as themselves (c-atomics-1222), as built

Before this, arbace.c.build lowered `__atomic_`, `__sync_` and `_Atomic` to plain loads and stores, since ci runs one thread at a
time. The core could not tell them from others: no pass knew to leave them, and an executable's threads lost updates. The review
of cr12-exe2-1222 found that a refusal of threads and handlers was not enough: four forked children, each adding 2000000 times to two
counters in a `MAP_SHARED` page, gave 3140052 and 3014229 for 8000000 twice, unrefused.

### 31.1 The operations

| node | operation | attributes |
|---|---|---|
| `(ald TY A ORDER)` | `flat.atomic-load` | `:ty` i8 to u64 or p, `:order` |
| `(ast TY A V ORDER)` | `flat.atomic-store`, the value stored | |
| `(armw OP TY A V ORDER)` | `flat.atomic-rmw`, the old value | `:op` add sub and or xor nand xchg max min |
| `(acas TY A EXPECTED NEW WEAK ORDER FAILURE)` | `flat.atomic-cas`, the value found | |
| `(fence ORDER)` | `flat.fence` | also `signal` and `libatomic` |

`:order` is C's word, or `sync` for `__sync_`'s, a full barrier besides; an order that is no constant, or that the operation does not
take, is `seq_cst`, as in gcc. **The effects are unknown** (SPEC §7), so no pass moves, folds, merges or drops one, or anything else
across it, whatever the order.

- **`_Atomic` objects** in memory: a read and a write are `seq_cst` nodes. `x op= e`, `++` and `--` are one `armw` where the
  operation on the object's bytes is the operation (integers' `+ - & | ^`, a pointer's step); else (a product, a shift, a
  floating object, `_Bool`, `_BitInt`) an `acas` tried until no other thread came between. A floating or structure object goes by the
  integer of its size. An initialization is no atomic access. An object kept in a slot has no address and stays as it was.
- **Its alignment**: an `_Atomic` type of 1, 2, 4, 8 or 16 bytes is aligned to its size, as gcc's; before, an `_Atomic` structure of two
  ints was aligned to 4, laid out unlike gcc's and refused as libatomic's.
- **Another size**, or an object at less than its size's alignment: the plain access stands after `(fence "libatomic")`. ci runs it; an
  executable refuses it by name.
- **LLVM IR's** `atomicrmw`, `cmpxchg`, `fence`, `load atomic` and `store atomic` go to the same nodes.
- `__atomic_test_and_set` and `__atomic_clear` now take the byte at any address, as gcc's do: stdatomic.h's `atomic_flag` was refused.
- ci, the evaluator and the Go back ends run each as the plain access it was: `ci.AtomicLoad` and its neighbours, plain because no
  other thread runs between two calls. The node text of a program with no atomic access is unchanged.
- **C that the C++ and Rust crops lower to**: marked since ci-atomics-1222 (the user, 2026-12-22). Until then they read it with
  `__atomic_` as macros of plain operations (`ci-atomics` in arbace.cpp.run and arbace.rust.run), so an executable built from such a
  node program ran them plain and nothing refused it; now the builtins reach `atomic-call` as C's own (test/cpp/selftest/ci-atomics.sh,
  which records each node's order: an order 0 to 5 and the weak flag, read with C's own options and the two crops').
  The same programs by their LLVM IR (§26) were marked already.
- **The builtins' sizes**: `atomic-call` takes an integer or pointer of 1, 2, 4 or 8 bytes, and the generic forms on an object of
  those sizes. A 16-byte one is refused by name: a generic form "(16 bytes: libatomic's)", an `_n` form "on an object of type
  unsigned __int128" (the lowering's IR `i128`; gcc calls libatomic for both). `__atomic_is_lock_free` with a size the checker
  cannot fold is a call of a native, ci's and an executable's alike (exe.ae's and exe_arm64.ae's templates since the review of
  ci-atomics-1222): libatomic's answer for a machine without a 16-byte instruction, 1 when the size is at most 8 and the bytes lie
  within one aligned 8-byte word, else 0; gcc 15.2's libatomic says 0 for 16 bytes and for a misaligned 8 too.
- **An object at less than its size's alignment** (a packed structure's member, a type of alignment 1, a structure of chars): the
  builtins, the generic forms among them, are the machine's instruction at the address as it stands. So are gcc 15.2's, which looks at the size alone
  (c-common.cc, `atomic_size_supported_p`: 1, 2, 4 and 8 bytes) and calls libatomic for other sizes; no alignment is asked. x86-64 makes them
  whole, a plain load across a cache line's end apart, gcc's too. arm64's `ldar`, `stlr` and exclusive pair need the natural alignment, or
  with LSE2 an address within 16 bytes: elsewhere the access is a SIGBUS, here and in gcc's program (a relaxed load or store, gcc's `ldr` or
  `str`, is so here alone; by the architecture's rules, not run). test/c/run/atomic-packed.c (cpp-pack-1223; this text had said that gcc calls libatomic).

### 31.2 The machines

| | x86-64 | arm64 |
|---|---|---|
| load | `mov` | `ldar`, a relaxed one too |
| store | `xchg` when `seq_cst` or `sync`, else `mov` | `stlr`, a relaxed one too |
| add, sub | `lock xadd` | `ldaxr`, `stlxr` in a loop |
| xchg | `xchg` | the same loop |
| the others | a loop of `lock cmpxchg` | the same loop |
| compare and exchange | `lock cmpxchg` | the same loop, left when the value is another |
| fence | `mfence` when `seq_cst` or `sync` | `dmb ish`, none for `relaxed` |
| `sync` | nothing more | `dmb ish` after |

`signal` is no instruction. On arm64 a relaxed access is stronger than C asks: a program that lacks a fence between two of them may still look right
there. arm64 has Armv8.0's exclusive loops, not LSE's single instructions, which its later processors alone have.
The weak compare and exchange is the strong one. The loader's image (`--native`) runs them as evaluator steps: its threads are ci's.

### 31.3 The checks

- `test/core/exe/atomops.c`: every operation on every size, on one thread; gcc's output on ci's evaluator, amd64, a64i and qemu-aarch64.
- `test/core/exe/atom.c`: eight threads and four processes on shared counters, a timer's handler beside the code it
  interrupts, a cloakroom whose hooks are bits of one word, a seqlock, and the store then load that needs a `seq_cst` store (by name; by subscript) or a fence. The
  fenced accesses are plain volatile ones, a data race to the C standard, on purpose: relaxed ones are `ldar` and `stlr` of ours on arm64, which would hide a missing fence.
- `test/core/exe/atomlv.c`: every way C writes and reads an `_Atomic` object; each run builds it again and counts its atomic nodes against a count
  made by hand from the source. The review found a store by subscript plain: on arm64 hardware the forbidden outcome 80589 times in 10^6 rounds.
- `test/core/exe/atomloop.c`: atomic operations inside loops with the register allocator (§30), built with `--regs loop`. An atomic operation takes no
  register the allocator maps: r8 on x86-64, x5 and x6 on arm64. The mutant `atom-clobber` takes r15, x3 and x4: x86-64's ends with wrong
  sums (a status under 42), arm64's never ends, a timeout by `timeout -v`'s own line, not by the status 124.
- Mutants, rows of `native-exe-sample`: `atom-nolock` (the counters), `atom-store` (a plain `seq_cst` store: both threads read 0), `cas-nobarrier` (§31.6),
  `atom-nofence` (the same with fences).
- `test/core/kernel/atomic-sample.c` and the passes' mutant `atomic-weak`; `test/core/kernel/llvm-atomics.ll` for LLVM IR.

### 31.4 A thread's memory (the review of cr12-exe2-1222, F2 to F6)

Before this a thread had 64 MiB and its stack's guard page, whatever it asked for. `test/core/exe/stacks.c` has a part for each fault, wrong
in the executable built before (gcc right in all):

| the part | before | now |
|---|---|---|
| `aligned`: thread-locals aligned to 256 and 4096 | at 64 and 320 past it in each thread but the main | placed by the most aligned; past a page refused by name |
| `deep`: a stack of 256 MiB, 1000000 calls | SIGSEGV | the arena is 128 times the stack's size, as the main thread's is (1 GiB for 8 MiB), halved while the system refuses, never under 64 MiB |
| `small`: a stack of 1 MiB, 200000 calls | ran on past the guard page | SIGSEGV: the bound is the stack's lowest address |
| `over`, `wide`: recovery by a handler on `sigaltstack`, twice | died by SIGSEGV | recovered |
| `mapped`: what 100 joined threads, 100 children of `clone()` leave | arm64: each thread's 64 MiB; both: each child's | nothing |

- The stack's address and size are musl's own, from the `struct pthread` that `__clone` gets as the thread's pointer
  (`CLONE_SETTLS`), taken when its stack is the one given. A raw `clone()` has its guard page alone and 64 MiB.
- **The arena's last 2 MiB are for handlers**: a call faults before them, and the kernel's call of a handler gives them to it (its
  own context, put back at its return and by `siglongjmp`). Functions of many locals end the arena before the stack.
- A child of `CLONE_VFORK` leaves the mapping to its parent, which waits; before, both unmapped it.
- Mutants, rows of `native-exe-sample`: `tls-64`, `arena-fixed`, `stack-any`, `no-reserve`, `map-keep`.

### 31.5 Decisions (none ruled)

> **CR12-P99. The effects.** (a) Unknown whatever the order (as built); (b) an acquire or a relaxed access lets some accesses past.
> Recommended: (a) until a program shows what it costs.
>
> **CS-atomics-1. The nodes.** (a) Kinds of their own in ci's loader (as built); (b) the plain nodes with a mark beside them.
> Recommended: (a): a reader that does not know one fails by name instead of running it plain.
>
> **CS-atomics-2. Other sizes.** (a) Refused in an executable, plain in ci (as built); (b) a lock as libatomic's. Recommended: (a).
>
> **CS-atomics-3. arm64's instructions.** (a) The loops (as built); (b) LSE's where the processor has them. Recommended: (a) now.
>
> **CS-atomics-4. `--no-atomics`.** (a) Gone, an unknown option refused (as built); (b) kept as a word for speed. Recommended: (a): a
> program without atomics has no atomic instruction to save.

### 31.6 The memory model on arm64 (atomics-order-1224), as built

Each operation's arm64 instruction against the mapping LLVM and GCC give Armv8.0 (with LSE, their `…al` instructions): equal, stronger, or weaker (a
fault). The flat operations become instructions in `atomic-op!` (`arbace/kernel/native/exe_arm64.ae`), which reads the order of a fence and of
`sync` alone; before each atomic operation every register goes to its slot (`spill-all!`), and no pass moves an access across one (§31.1).

| operation, order | the mapping | ours | |
|---|---|---|---|
| load `relaxed` | `ldr` | `ldar` | stronger |
| load `consume`, `acquire`, `seq_cst` | `ldar` (`ldapr` with RCpc) | `ldar` | equal: `consume` is `acquire` (C's builder passes it, the emitter reads no order; C++'s codegen maps it as clang does) |
| store `relaxed` | `str` | `stlr` | stronger |
| store `release`, `seq_cst` | `stlr` | `stlr` | equal |
| read-modify-write `relaxed`, `acquire`, `release` | `ldxr`/`stxr`, `ldaxr`/`stxr`, `ldxr`/`stlxr` | `ldaxr`/`stlxr` | stronger |
| read-modify-write `acq_rel`, `seq_cst` | `ldaxr`/`stlxr` | the same | equal |
| compare and exchange, strong, any orders | `ldaxr`; `cmp`; `b.ne`; `stlxr`; `cbnz` | the same | equal (the failure order: `ldaxr`) |
| compare and exchange, weak | may fail spuriously | the strong loop | stronger |
| fence `acquire` | `dmb ishld` | `dmb ish` | stronger |
| fence `release`, `acq_rel`, `seq_cst` | `dmb ish` | `dmb ish` | equal |
| fence `relaxed`; `atomic_signal_fence` | none; none, a compiler barrier | none; none, no access moved across it | equal |
| `__sync_*` operations | `ldxr`/`stlxr`, `dmb ish` | `ldaxr`/`stlxr`, `dmb ish` | stronger |
| `__sync_synchronize`; `__sync_lock_test_and_set`; `__sync_lock_release` | `dmb ish`; `ldaxr`/`stxr`; `stlr` | `dmb ish`; `ldaxr`/`stlxr`; `stlr` | equal; stronger; equal |
| volatile | `ldr`, `str` | the same | equal |

**musl's primitives.** The unit's musl is x86-64's, whose `a_*` are inline assembly; arm64's natives give them, judged against musl 1.2.6's
own `arch/aarch64/atomic_arch.h`. `a_swap`, `a_fetch_add`, `a_and`, `a_or`, `a_inc`, `a_dec`: its `ldaxr`/`stlxr` loop, equal. `a_store`:
`dmb ish`; `stlr`; `dmb ish`, stronger than its `str` between. `a_barrier`: `dmb ish`, equal. **`a_cas` and `a_cas_p` were weaker**: a
failure left by `b.ne` with no barrier, where musl's aarch64 `a_cas` gives `a_barrier()` and x86-64's `lock cmpxchg` is a full barrier
whether or not it stores. A failure now ends with `dmb ish` (`cas!`); the row is `native-exe-sample`'s, over the natives' items as emitted
(`arbace.kernel.native.exe natives a_cas,a_cas_p - --isa arm64`): the instruction at the `b.ne`'s label must be `dmb ish`, failing at the old
`cas!` (`sxtw`, `str`) and at the mutant `cas-nobarrier`. No litmus reaches it: musl's callers do not expose the window.

**The roads.**

- amd64 (`exe.ae`'s `atomic!`): `mov`; `xchg` for a `seq_cst` or `sync` store, else `mov`; `lock xadd`, `xchg`, a `lock cmpxchg` loop;
  `mfence` for a `seq_cst` or `sync` fence. Equal under TSO.
- The loader's images (`--native`, `arm64.ae`): the same instructions, every fence `dmb ish`; one thread, a failed `stlxr` the evaluator's step.
- ci and cf2g run C threads as goroutines (`go/arbace/ci/thread.ae`'s `__clone`), under crt's baton (`go/arbace/crt/sched.ae`): a channel a
  thread, one runs at a time, passed at a wait or a preemption point. Each handoff is a channel's send and receive, Go's happens-before, so
  their plain atomic accesses are sequentially consistent. No road but the native executable runs C threads at once.
- wasmflat, Go on the core: one thread.
- LLVM's (`arbace/kernel/llvm/emit.ae`): `monotonic` and `unordered` become `relaxed`, a `singlethread` fence `signal`; the same nodes after.
- Go never reaches the emitter: goi runs goroutines on the host and calls gc's compiled `sync/atomic`. gc (TamaGo's go1.27.1): `Load` is
  `LDAR`, `Store` `STLR`, both inlined and in `internal/runtime/atomic/atomic_arm64.s`; `Add`, `Swap`, `CompareAndSwap` are `LDADDAL`,
  `SWPAL`, `CASAL` when `ARM64.HasATOMICS`, else an `LDAXR`/`STLXR` loop with no `DMB`. Equal for Go's memory model.
- Java through j2g and jrt: a volatile field is a Go atomic type (`arbace/j2g/code.ae`), equal (the JMM's volatile is sequentially
  consistent); VarHandle's plain, opaque, acquire and release modes are `sync/atomic`'s, stronger. Its fences (`VhFence`,
  `go/arbace/jrt/varhandle.ae`) and Unsafe's (`go/arbace/jrt/unsafe.ae`) were an atomic `Add` of 0: with LSE `LDADDAL`, a full
  barrier; without it gc's loop, whose `LDAXR` lets a later load pass an earlier store (the Arm ARM's barrier-ordered-before has no
  edge from a store before a load-acquire), **weaker** on an Armv8.0 processor. Unsafe's `loadFence` was an atomic load alone, `LDAR`,
  which orders no earlier load before it: **weaker** on every arm64 processor. Since vh-fence-1224 every fence of both is one function,
  jrt's `fullFence`: an atomic store of a word then an atomic load of it, `STLR` then `LDAR` (what is before the store-release is
  ordered before it, the load-acquire after it by RCsc, what is after the load after it), `XCHG` then `MOV` on amd64. Its row,
  `test/jrt/fence-listing.bash` (a hand run, no gate step): every fence of the two files calls `fullFence`, and `fullFence`'s own form,
  printed by repr/go and built by gc for both architectures, lists those two instructions, as its own function and inlined; the mutant
  `add` (the old body) is caught on both. Built as recommended, not ruled by the user (§31.7, AOR-2).

**Litmus tests on the processor** (2026-12-24, 11:51 to 11:55 UTC; an Apple arm64 host, 8 cores, LSE and RCpc; under the big lock). The
program is `tools/litmus/litmus.c`, built and run by `tools/litmus/run.sh` (a hand run on the final proofs' arm64 list, no gate step)
through ci's nodes and the native executable (`--isa arm64`): two or four threads meet before and after each round (`seq_cst` stores
and loads of their own lines), thread 0 counts. 10^6 rounds each, the weak outcome's count:

| test | allowed by C11 | forbidden by C11 |
|---|---|---|
| SB | volatile 4963 (the control), relaxed 0, release/acquire 0 | `seq_cst` 0, volatile and a `seq_cst` fence 0, `__sync_synchronize` 0, a `seq_cst` fetch_add of 0 as the load 0, a failing `seq_cst` compare and exchange as the load 0 |
| MP | volatile 2, volatile with the data read before 75 (the controls), relaxed 0 | data and a release/acquire flag 0, release and acquire fences 0, a consume flag 0; the same with the data read before 0 |
| LB | volatile 0, relaxed 0 | acquire loads, release stores 0 |
| IRIW | volatile 32 (its readers' loads reordered: the control), acquire 0 | `seq_cst` 0 |
| 2+2W | volatile 0, relaxed 0, release 0 | `seq_cst` 0 |

LB's and 2+2W's controls show nothing on this processor; a relaxed access is `ldar` or `stlr`, so the allowed outcomes are not expected there.

After the `a_cas` cure (12:05 UTC), the same program: every forbidden outcome 0, the controls SB 3063, MP 0 and 14, IRIW 132.
Go (`tools/litmus/golit`, by the same script), SB and MP with plain
accesses (the control), `sync/atomic`, and a fence of each shape between plain accesses, built by gc (10^6 rounds) and run by goi on
stage 0 (10^5), each with LSE and with `GODEBUG=cpu.atomics=off` (gc's loop):

| | SB plain | SB atomic | SB `Add` fence | SB `Store`+`Load` fence | MP plain | MP `Add` | MP `Store`+`Load` |
|---|---|---|---|---|---|---|---|
| gc, LSE | 699365 | 0 | 0 | 0 | 2915 | 0 | 0 |
| gc, the loop | 650440 | 0 | 0 | 0 | 5496 | 0 | 0 |
| goi, LSE | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| goi, the loop | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

The window of the `Add` fence without LSE does not show on this processor in 10^6 rounds; the cure stands on the Arm ARM's text. goi's
controls show nothing: its interpreter's own work between two accesses of the program orders them.

`tools/litmus/run.sh` itself (12:24 to 12:26 UTC, 103 s, 2.6 GB at the native build): C's 27 tests, every forbidden outcome 0, the
controls SB 4216, MP 0 and 142 with the data read first, IRIW 140; gc's, with LSE and without it, SB plain 692598 and 683193, MP plain
10565 and 1495, every fence's shape 0, and `mp-ld` 0 and 0: the reader's fence an atomic load alone (Unsafe's `loadFence` before
vh-fence-1224), allowed by the model, not shown on this processor.

Not run: Java through j2g (a whole build; its accesses are the Go atomic types and `VhFence` above), ci, cirun, cf2g and the loader's images
(one thread at a time), goi-aot (gc's code again), C++ through LLVM's direct emission (its atomics are the same nodes).

### 31.7 Decisions (none ruled)

> **AOR-1. `a_cas`'s failure.** (a) `dmb ish`, as musl's aarch64 (as built, main's review); (b) none, as before. Built as recommended,
> not ruled by the user.
>
> **AOR-2. jrt's fences without LSE.** (a) `fence.Store(0); fence.Load()`, every fence: VarHandle's five and Unsafe's four,
> `loadFence` among them (main's review; vh-fence-1224, landing in the window before the last builds, since an edit of jrt moves every
> build's key; as built); (b) as before. Built as recommended, not ruled by the user. Its row is `test/jrt/fence-listing.bash`; golit's
> `sb-sl`, `mp-sl` and `mp-ld` are its litmus shapes.

## 32. The allocator's code made shorter, and two spare windows (cr12-regs2-1222), as built

§30's code took 1.5 to 2.5 times gcc -O0's time on the bench, and gained nothing on binary-trees. This section is P106 (a), then the
two largest causes the profile showed, then binary-trees' cause and its cure. All of it is under `--regs block` and `loop`: `off` is the base's
image (e64eb4a51) byte for byte. An executable (§27) takes none of the cold code.

### 32.1 Slow paths out of line

`cold!` collects code that is laid out after the function's body: an access's other windows and its step, an operation's step, a call's slow path,
a return's rare ends. The way through the code then falls through its tests. `cold-near!` lays it out in place, jumped over, when more than 100,000
items would lie between (arm64's conditional branches reach 1 MiB). `drop-falls!` leaves out a jump to what follows it.

**The check.** A cold path goes back into the body by a backward jump, which both checks refused as a loop without its poll. They now take
a backward branch that is not a poll's only when no cycle of the code is left without a poll or an exit to Go (`unpolled`, a walk over each
instruction's two ways on; a native call's return address is one). A loop emitted without its poll (`--no-poll`) is refused by that rule
on both ISAs.

### 32.2 A compare joined to its branch

A compare whose very next operation tests it (an if, `&&`, `||`, a loop's condition) leaves its condition in the flags (`fuse!`, `flags!`) instead of
making 0 or 1 and testing that. On amd64 a float's `==` and `!=` are not joined: they read the parity too.

### 32.3 The two largest causes after that

Samples of ten times longer runs, by the instruction's kind: n-body spent 35% in integer arithmetic (addresses, for the most part), 27% in float
arithmetic with its NaN tests, 13% in branches and 9% in window tests; matmul 53, 16, 10 and 15. Taken, both without a new analysis:

- **Address arithmetic.** An address that is only read is not copied first; x + 0 is x; a value whose one use is a variable is computed in the
  variable's register; a constant divisor neither 0 nor -1 has no trap to test for. On amd64 alone, a sum or a product by a constant is one `lea` or
  one three-operand `imul`, and 2^K multiplies and divides by shifts.
- **The window tried first.** An address the function made itself from its frame or a static tries that window first, any other the heap's. It is only an
  order: a wrong guess costs time, never a result.

### 32.4 binary-trees: the windows, not the calls

At depth 10 it ran **1,282,464 steps**, 1,264,491 of them loads in musl's malloc and free. The program keeps three writable slabs in use all the
time (the data, and two mappings of malloc's), and §25's CR12-P53 has two windows for them: each load took a window from the slab the next load needed.
A replay of depth 8's 241,032 reassignments gave 3,785 with three windows in turn, 740 with four, 470 with five.

**The cure.** A slab that loses its window gets one of two **spare windows** (the context's words 29 to 34, `cover`). Only the allocator's cold code tests them, so
an access in line is no longer and `off` behaves as before. The steps at depth 10: **14,365**, 13,383 of them calls of ci's natives. Both checks
now refuse an access past the context's 35 words, which nothing checked before.

Copies and fills (`host-range!`) did not test the spare windows here: they stepped, and the step gave the slab a window in turn (since §25.9 they do).

**The limit**: four writable slabs besides the stack. A program that reads a fifth in turn with them steps at each access again, about as `off` does (the review:
six mappings read in turn, 7,200 load steps). The result is right; only the time is lost.

### 32.5 A fault found on the way

With the slow path moved, an indirect call whose last candidate did not match fell into whatever came next instead of its step. Every program linked
with musl then ended at once with status 0 (musl calls `main` with three arguments, whatever its prototype), while the fixture of §30
passed. The call now branches to its slow path; regs-sample's letter `h` calls so, and failed before the change.

### 32.6 The judge

`native-sample --only regs`: **46 judged, 0 failed**. New letters: `h` (calls through pointers, constant quotients and remainders, every window), `f` (joined
compares, NaNs on either side), `m` and `u` (mappings; a load after munmap), `d` (§32.8's M1). New rows, beside §32.8's and §32.9's:

- the mutant `cc`, a joined branch on the wrong condition;
- `--cold-near` and `--regs-no-fuse`: another image, the same results;
- `m`'s loads step 15 times, `off`'s 17,960;
- a spare window kept past its mapping's munmap: caught;
- on both ISAs, a loop without its poll and an access past the context: refused.

Beyond the fixture, on amd64 with `loop`, each run equal to the evaluator in status, output and fault line: native-sample (-, d, o, s, l, k, b, f, J, V), c-sample,
pass-sample, pass2-sample, frame-sample, rv-setjmp, rv-escape, rv-sret, rv-memparam, native-map (-, u, s), native-entry (-, d), LIST8, llvm-time-matmul,
llvm-time-sieve, llvm-bits. All their arm64 images pass the check. `off`'s images of regs-sample and native-sample are the base's byte for byte on both ISAs.
The templates' enumeration (§9, §17.3) refuses its own controls alone and leaves no site unresolved; an executable's own forms are apart (§32.11).

### 32.7 Measured (2026-12-22, amd64, a shared host)

User ms, the best of 7 interleaved runs on the least used pair of cores, load 42 to 46, loading included (about 90). The first four columns are one emitter's
modes or stages:

| | `off` | `loop`, §30 | and §32.1, §32.2 | and §32.3, §32.4 | gcc -O0 | gcc -O1 |
|---|---|---|---|---|---|---|
| n-body | 1,050 | 339 | 297 | 317 | 146 | 48 |
| fft | 626 | 205 | 171 | 183 (its own series) | 67 | 18 |
| matmul | 793 | 400 | 325 | 255 | 212 | 43 |
| sieve | 297 | 182 | 156 | 142 | 67 | 22 |
| spectral | 334 | 331 | 291 | 200 | 99 | 45 |

- **binary-trees 12**, best of 5, load 25: evaluator 21,561, `off` 15,664, `loop` before the spare windows 15,744, with them **1,114**.
- §32.3 gives matmul and spectral a fifth to a third; n-body and fft nothing beyond the noise (10 to 20%).
- **What is left**, loading out: matmul is 0.8 times gcc -O0's time, spectral 1.1, fft 1.4, n-body 1.6, the sieve 0.8. All are 2 to 6 times -O1's.
- **Code**: with the spare windows' tests an image is about as long as `off`'s (binary-trees 287,151 instructions against 288,045); §30's 4 to 5% fewer
  are gone, into code that rarely runs.
- **n-body's rest**: a call of `root` in the inner loop (about 45 instructions, and every held value stored before it and loaded after: P103), and a NaN
  test after each float operation, which the evaluator's results need. Neither is small.

### 32.8 After part one's review (review-cr12-regs-1222: 445 random programs, 0 wrong)

- **M1: a struct or an `__int128` passed by value in a loop.** The call found too few temporaries and the whole function was refused, since `with-mem!` stored the
  loop's registers but did not lend them (G8). It lends them now, on both ISAs. The control `--regs-no-lend`: refused as before.
- **M2: planning grew with the square of a function's jumps.** Whether a loop is entered from outside, and whether a jump is in a loop, were found by going over
  every jump for every loop. Both now come from one walk that notes the loops around each operation. A switch of 512 cases with gotos is
  emitted in 26.1 s, with `block` in 20.1 (the review: 128.4 and 21.9); one of 256 in 12.7 and 12.4.
- **L1: no row ran an operation that is always its step** in a loop with registers. One does now (`--without fbin,cv,cmp`), with its control `--regs-no-step`.
- **L2: a float register not loaded again after a step** was seen by nothing. The check below refuses it (`--regs-no-freload`).
- **L3**: a flag given twice, a kind that is none (`--without`) and a function that is none (`--refuse`) are refused by name.

- **The reviewer's kept programs, on this code**: 257 of them, 1,022 native runs with `loop`, `loop` after the passes, and `loop` with random kinds left to the evaluator,
  each also under a random poll budget: 0 differ. 120 arm64 images of 60 of them pass the check.

### 32.9 The check of registers across Go and across calls

The reviewer's 17 mutants all passed the image checks, which prove shape. One property needs no knowledge of the mapping: where Go enters the code (the body,
a step's or a yield's resume) and where a native call comes back, **no register but the context's holds anything**. So a register that some way on
from there reads before it is written is a fault. `lostReg` (check_regs.ae) is that liveness, over the ways on `unpolled` already has, and
each instruction's registers as the decoder reads them (amd64) or as the checked form gives them (arm64). A call's results may be read where it comes back.

- It refuses `no-reload`, `no-freload`, `no-load` and `edge` on both ISAs, so these controls are now the check's and no longer run.
- **The leaf register** (r12, x27) is not free there: it is the arena's top, and a variable only in a loop without calls. `lostLeaf` follows what it holds from
  those places on. A read as a value where it may be the top is refused, and any read where it may be either. Controls: `no-leaf` (after a step), `no-leaf-edge`
  (after a yield), and `jump`, whose letter `b` leaves such a loop without giving the register back. None of 787 images is refused for it:
  84 of 21 fixtures, both ISAs, and 703 kept from earlier rounds. Not seen: its use as an address before the two ways meet, since the arena's records are addressed the same way.
- It refuses nothing else: 593 images of both ISAs, 23,772 functions, `off` and allocated, but for the enumeration's own controls; and none of
  native-sample.core under each of the 75 older control flags, whose rows need their broken code to run.
- **Two slots in one register** (native-check-share-1224): where the frame's values come back to their registers (after a step, a native call, a
  yield's resume, a region's start), each mapped slot is loaded into its own register, so a run of slot loads that loads one register from two slots
  has lost the first one's value. `twoSlots` (check_regs.ae; slotLoadA64, slotLoadX86) refuses it on both ISAs; stores are not judged, since one value
  may go to two slots (a_fetch_or's `str x15, [x20, #48]` then `str x15, [x20, #16]`). It refuses every function `--regs-share` changes where that was
  counted: 75 of 75 in llvm-eh-mapped's unit on each ISA, 49 of 49 in c-diff-kept's on each, 57 of 57 in cpp-diff-kept's on amd64 (57 refused on
  arm64), flat-diff ctl-0's one on amd64 (arm64's caught too). Over 341 images
  of the hosts' worktrees (333 arm64, 159,297 functions; 8 amd64, 4,653), it refused 256 functions, all in the four `--regs-share` images among them,
  and nothing else (142 images of earlier emitters unread, 45 gone); arm64's and amd64's templates' enumerations (6,529 and 1,326 functions) refuse
  the 30 and 5 they refused before. The share mutant's values are still run by a road's own judge with the rule left out (`flatrun --native-two-slots off`,
  c-diff-kept's control-native-share-unchecked, cpp-diff-kept's control-native-unchecked on arm64).
  Its one false refusal (native-arm64-ordinary-1225): c-ordinary's events.c (`counter`'s `(void)e; (void)ev;`), vlamat.c and editdist.c (a
  variably modified parameter's bounds, read and unused) under `--regs loop` on arm64 (regs-sample's `e` on amd64 under `block` too): a frame
  slot's value nothing reads was loaded into the temporary all the same, and two such loads in a row are a run that loads one register from two
  slots. No value was lost (the first load is dead), but the rule cannot tell. The emitter now emits nothing for a `place.get` of a slot whose value
  is dead under the allocator (table-op!); regs-sample's letter `e` (`unused`, `bounds`) holds it native, and `--regs-dead-loads`, the old
  emission, is its control, refused by the loader. regs' `control share` now takes the loader's refusal and the values with the rule off.
- **What it does not see**: a register never stored, or stored too late, a jump past a transition's moves, a copy read after its
  variable changed. Those are still the runs' (`no-store`, `no-step`, `jump`, `alias`, `cc`). To see them the image would have to say which slot
  each register holds.

### 32.10 Decisions (CR12-P107 to CR12-P110; none ruled)

> **CR12-P107. The loops' check.** (a) A backward branch without a poll taken when no cycle is left without one. (b) Cold paths ending in a poll each. (c) Slow
> paths in line, as before. Recommended and built: (a). It asks what the poll is for, and refuses everything the old rule refused that loops.

> **CR12-P108. Slabs beyond the windows in turn.** (a) Two spare windows, in the cold code. (b) More windows in every access, which P53 (b) turned down for its cost in line. (c) A
> slab chosen by use. Recommended and built: (a), since cold code has no cost in line. `off` keeps two windows, and with it binary-trees' 15 s.

> **CR12-P109. What next.** (a) Registers across calls (P103 (b) or (c)): n-body's and binary-trees' rest. (b) A window's test once a loop (P106 (b)). Recommended:
> (a).

> **CR12-P110. The registers' check.** (a) Liveness at the places Go or a call comes back, from the code alone. (b) The mapping written into the image and every store
> and load checked against it. (c) A run that overwrites the registers at each return to Go. Recommended and built: (a). (b) would see the stores too, and makes the
> image's format larger; (c) sees only what a test reaches.

**Owed, after the goal**: §30's list, unchanged (`CORE_KERNEL_REGS=loop`), and arm64's runs, which are its host's: here its images are decoded only.

### 32.11 The templates' test and an executable's own forms

Since cr12-exe2-1222 the test failed: the emitters' sources hold forms that only an executable's emission makes (rsp set and read, `ldur` of a pack's bytes),
and the enumeration took them for templates of the loader's images. It refused three of them on each ISA and left 6 sites unresolved on amd64, 2 on arm64.

- The test is there so that the loader's whitelist and the loader's templates cannot drift apart. The loader must never take these forms in a unit's image, so
  the whitelist stays as it was.
- The engine reads the tests of `*exe*` and enumerates one emitter at a time. The loader's: no branch of an executable's alone, no `^:exe` function.
  An executable's: what its emitter has and the loader's has not, 28 forms on amd64 and 96 on arm64 (`templates SOURCE IMAGE --exe`).
- An own form is judged by the same check, which decodes before it asks the whitelist: it passes, or the whitelist alone refuses it and it is one of
  the recorded forms, 7 on amd64 and 8 on arm64, registers included.
- The emitters test `*exe*` where they write a pack (§29.4). No image changes but the control `--vargs-any`'s.
- Controls: `control-exe`, an own form in the loader's image; `unguarded`, the source with one test of `*exe*` taken away; `own-reg`, an own form of r14 or x28.
- `bin/core-kernel native-sample --only templates [--isa ISA]` runs these rows alone, and `--decode-only` with its others.
- Not covered: the forms of exe.ae and exe_arm64.ae (the runtime, atomics, the start), in no enumeration. A finished executable's check compares bytes with
  the emitted ones (§27.5) and decodes nothing.

### 32.12 After part two's review (review-cr12-regs2-1222: 239 new random programs, 948 native runs, 0 wrong)

- **The leaf register** was outside the registers' check: §32.9 has it now.
- **`retarget!`** had no test that sees it broken. Letter `q` does (the reviewer's program), with the mutant `retarget-any`.
- **`fused`** had none either. Neither C nor the passes put an operation between a compare and its branch (the passes sink the compare), so regs-far.core has
  a second compare moved there by hand, and the mutant `fuse-far` takes that one's flags: 40 for 13.
- **Slabs beyond four**: §32.4's limit.
- The gate decodes only the other ISA's images (`core-native-decode`), so the whole native-sample now has §32.11's rows for the host's own.

## 33. The depth of calls, native frames counted (cr12-depth-1222), as built

**The probe** (arm64, at 98cb9e09f; `.tmp/depth` of its worktree): a C program recursing directly, mutually and through a function
pointer, natively in each register mode. A native call did not count against ci's `MaxDepth` (1<<20): the deepest run that
completed was 440,687 frames on the evaluator and about 296,000 natively (direct 296,265, mutual 299,042, through a pointer
291,636; off, block and loop alike). Past it, Go's fatal error, `goroutine stack exceeds 1000000000-byte limit` (status 2), with
no handler and no name, natively and on the evaluator alike: Go's stack runs out before ci's own bound, at about 1.2 KB a frame
on the evaluator and about 1.8 KB a frame for a native call's evaluator step. (Corrected by the review of cr12-depth-1222: the
stack that ran out is 512 MiB, not the limit's gigabyte, since a goroutine's stack doubles and 1 GiB is over 1,000,000,000
bytes; the fatal error prints the stack's bounds, 0x20000000 bytes.) A frame of 64 bytes of locals faulted on
ci's C stack first (8 MiB: "stack overflow", 139, at 104,628 frames, in every mode). The arena alone (8 MiB) holds about
149,000 native frames, after which the calls take the evaluator's step, as nested frames.

**The ruling, (c)** (main, 12-22): `MaxDepth` is a field of ci's `Prog`, so coreflat sets it to 1<<18 for the core's programs only
(`coreflat.MaxDepth`, set by `coreflat.NewLoader`). Native frames count in `t.Depth`. Both sides raise "stack overflow" (139) by
name at the same depth. ci's default stays 1<<20, so no crop's record moves. The other options, for the record: (a) ci's
`MaxDepth` lowered for every program, and (b) a native-only bound.

**As built.**
- **The budget.** The context's word 35 (`env-depth`; `ctxWords` 36) holds the calls the native code may still make: Go sets it at
  each entry of an activation to `MaxDepth - t.Depth`. `direct-call!` (both ISAs) loads it after the arena's test and takes the
  call's evaluator step when it is 0; once the call is sure (after the callee's entry from the table), it counts it down. A
  native return (`return!`, to a native caller) counts it up. An executable (§27) has none: its context's word 35 is its own
  (exe.ae's `env-arena-end`), and it has no `MaxDepth`.
- **The nested step.** A step from a natively called frame (`nested`) runs with `t.Depth` raised by the native frames above the
  frame Go entered, which is the budget at entry less the word, and restored after it. So the call step a spent budget takes
  counts as the evaluator's would and faults at `MaxDepth + 1` with the evaluator's trace (`rd < rd < ...`), and a frame the step
  enters (a callee entered from Go again) sets its own budget from that depth. setjmp's prompts restore `t.Depth` as before.
- **Who makes a core program.** Every unit loaded through `coreflat.LoadText` or `NewLoader`: tools/flatrun (the C, wasm, MLIR, C++
  and Rust units the crops raise, all run by flatrun) and `corebound.OpenUnit` (tools/boundrun). ci's own programs keep 1<<20:
  `flatrun --nodes` (the ci side of llvm-direct, mlir-flat's ci mode), `corebound.OpenNodes` (the oracle beside OpenUnit),
  tools/cirun, clib and the crops' interpreters. A program between 262,145 and 1,048,576 frames deep would fault on the core
  and run on ci; no record has one (the census of 12-22: no record keeps a depth, gcc's torture tests none deeper than a few
  thousand).
- **Not confused with the stack's size.** `MaxDepth` counts frames. The C stack (crt's 8 MiB, a thread's own size) is ci's
  `SP`/`Lo` test, which native calls make too (`env-lo`), and `sigaltstack` is accepted and ignored (crt's system call 131
  returns 0). A thread has its own `t.Depth`.

- **Go's stack limit raised** (the review of cr12-depth-1222, finding 1). With Go's default limit, 512 MiB usable, 1<<18 left
  2,048 bytes a frame, and an activation entered from Go takes about 2,170: Go's fatal error still came first for ordinary
  shapes, natively after a thread had started (native calls off, CR12-P12 (a): every call the step's; the review's amd64 run
  completed 247,223 and was fatal by 247,637) and with setjmp in each frame (completed 219,051, fatal by 219,465). tools/flatrun
  and tools/boundrun now call `debug.SetMaxStack(2000000000)` first: Go's own ceiling (the runtime's `maxstackceiling`, twice
  the default), so a stack of 1 GiB is usable, 4 KiB a frame at the bound. The cost: up to about 2.2 GB resident at the bound.
- **A limit, named** (the review's finding 1, `shape n`): the evaluator's calls inside nested loops and a switch take more of
  Go's stack a frame (the step's nested statements), and Go's fatal error (status 2) still comes before the bound: on arm64
  with the raised limit, completed 245,625 frames and fatal by 246,718 (about 4.3 KB a frame; with Go's default, the review's
  amd64 run: completed 126,238, fatal by 126,652). The same program natively completes 262,130 (its calls native, their frames on
  the C stack). A lower bound (1<<17, 8 KiB a frame) would cover it; not taken here, a decision for the user. The program is the
  review's `shape.c` (`data/rv-cr12-depth/` on the queue branch).

**The row** (`bin/core-kernel native-sample --only depth`, in the whole sample too): native-depth.c, the depth of calls 262,143
(it runs) and 262,145 (139, "stack overflow") for d, m, p, t (after a thread started and ended, so every call is the step's on
Go's stack) and s (setjmp in each frame), on the evaluator and natively in each mode as the evaluator, and w,
262,145 shallow calls from main (no fault); each mode's image for amd64 and arm64 passes the loader's check and reads word 35.
**The control**: `emit --depth-uncounted` (a native call neither tested nor counted) runs past the bound (statuses 45, 53, 29)
and must (d, m and p: t's calls and s's frames are entered from Go, where the image's count plays no part). **Two mutants the row catches**: the native return's count left out (`add ... (imm 0)`: w faults natively, `rd <
main`) and the nested step's raise left out (d, m and p run natively past the bound).

**The runs** (arm64 natively; amd64's images decoded only): the probe before at 98cb9e09f (`probe.tsv`, `bisect.tsv`), the row
after (33 rows before w, 37 with it, 0 failed). The review's round: t and s added, failing first with Go's default limit (13
failed of 54: t and s natively at both depths, Go's fatal error, and the control on s, since dropped), then 53 judged, 0 failed
with the limit raised.

**Open, ruled and not built here**: ci's own fault (the C crop's): on ci, Go's fatal error comes at about 1,048,000 frames,
before ci's own bound of 1<<20, and has no name. The user's ruling (12-22, via main): (a), ci's `MaxDepth` goes to 1<<18 for
every program after the goal; not in this slice. The small run is this probe's (`.tmp/depth/probe.tsv` and `bisect.tsv` of the
worktree, CR3's evaluator before §33: Go's fatal error past 440,687 frames).

## 34. C++'s and Rust's runtimes linked in (native-runtime-1222), as built

§26 refused a program that names C++'s or Rust's lowered runtime, by that name (CR12-P59 (a)); (b), the runtimes linked in, was next. Here a
runtime is not lowered to C and read again: its units' LLVM IR, in the pinned packs, is emitted directly (CR5-Q5 (b)), as the program is.
All numbers are of 2026-12-22 on the loaded amd64 host unless said.

### 34.1 What was refused

The recorded programs with IR, and the names of a runtime their modules leave undefined:

| list | programs | name a runtime | names |
|---|---|---|---|
| C++: cppi's samples and runtime | 17 | 14 | exceptions and RTTI (`__cxa_throw`, `__cxa_begin_catch`, `_ZTIi`, `__class_type_info`'s vtable, ...) in 32 of the 37 |
| C++: gxx-dg-run's every 25th | 61 | 23 | programs, `new` and `delete` in 22, the library's throw helpers in 5, iostream and threads in 3 each, a static's guard in 1; 144 names in all |
| Rust: rsi's samples and synthetic | 73 | 73 | the allocator's five, `lang_start_internal`, `_print`, `rust_eh_personality` in each; 264 names in all |

### 34.2 A runtime, emitted once

`arbace.kernel.llvm.rtlib`: each unit of `cpp-runtime-ir` (198: libsupc++ and libstdc++) or `rust-std-ir` (120: core, alloc, std and its
crates, compiler_builtins) read, normalized (Rust's first by `arbace.rust.lower/runtime-forms`, the pre-pass the composed path has) and
emitted as its **fragment**, the relocatable form the linker takes: kept in `.tmp/ci-runtime/direct-KIND-KEY/` with an index of what each
unit defines and names. The key (`key-of`; CR12-P116b): the pack's pin, the units in the link's order, each by its bytes (a library of two units and the one of 198 are two), the names the C units beside define, musl's own key (the last two decide which weak name is null), and
the code and the switches as every store of units has them (`arbace.kernel.store/key-lines`, SPEC §39.2, one function for both): every namespace loaded, the host's
executable, the environment's switches, the dynamic vars of the namespaces a unit goes through. A key names what is loaded, so what is loaded late, by name, is loaded before
it is taken (`late`; the verb `rtlib dir` and a run so name one directory; the key's text is kept in it as `key`), and a library during whose making another namespace was loaded, or a source moved, is refused, unwritten. Without the sources' stamp
(ARBACE_CODE_STAMP, which `arbace_tool` makes when a store is named) there is no key, and no library. A first form listed eleven sources by hand, and lacked the
reader of the IR (`arbace/repr/llvm/read.ae`) and musl's key: a line more in either left the old library in use. `bin/core-kernel llvm-native
--runtime-keys` is its control: each input changed alone must move the directory, and must not move it with that input's part left out of the key; no library is made but of one unit. Beside the
fragments, read in each process, the C units: the pending-flag layer (`arbace/cpp/rt/eh.c.ae`, `arbace/rust/rt/eh.c.ae`), Rust's ports, and `arbace/llvm/rt/dyn.c.ae` (new).

**A unit that fails.** Two kinds may be absent, each named in `absent.tsv`: what the emission refuses by a class, and a unit of `rtlib/unread` (one:
compiler_builtins' with module asm). Anything else thrown while a unit is made (a file cut short, no memory) stops the making, and no index is written; a first
form took it for an absence, and kept the library without the unit for every later run. Each fragment has its digest in the index: one torn, changed or gone is made
again from its IR, said on the error output, and must be the index's (`read-fragment`). Both have their control in `--runtime-keys`.

What a runtime's units have that a program's did not:

| construct | as built |
|---|---|
| a function the emission refuses | its body becomes one that writes `arbace: NAME was not emitted (CLASS: WHY)` and aborts (`emit/*absent*`): the unit is not refused, and a program that calls it says which |
| `extern_weak` names nothing defines (`_ITM_*`, `_ZGTt*`, `pidfd_spawnp`, ...) | null, as ld leaves them (`emit/*null-weak*`: neither the units, the C units, musl nor ci's natives define them). A program that defines one is refused by name |
| constructors and destructors (`ios_base::Init`, the emergency pool, locale's) | entries of the link's `.init_array` and `.fini_array` at their priorities (`:cdtors`), and a program's modules' likewise (below) |
| a stack restored in a module that unwinds (4 functions of `floating_to_chars.cc`) | none.c.ae's chain of dynamic allocas beside the unwinding layer, its spare blocks a thread's own, given back on an exception's way out too |
| a call that may unwind in a unit with no landing pad (operator new's throw) | every call of a runtime's unit tested for the pending flag, and of a program linked with a runtime (`emit/*unwind-all*`); before, a module's own landing pads decided (fixtures llvm-rt-new, llvm-rt-nopad; without it runtime/library trapped in operator new) |
| `__dso_handle` | an object of dyn.c.ae's (crtstuff's) |
| module asm | one unit, compiler_builtins' `__rust_probestack`: left out, as rsi leaves it out |
| f16, f128 and inline asm in compiler_builtins | the pre-pass's stubs, by name (346 and 10 functions); of core, alloc and std none |
| weak and comdat functions, aliases, thread-local objects, 16-byte atomics, landing pads, `long double` | taken before this |

**The constructors and destructors of every module** go by those arrays (`emit-module` gives them as `:cdtors`, as C's builder does). Before, the module's `main` called its own
and gave its destructors to `atexit`: a second module's never ran, without a word, and `__attribute__((destructor))` functions ran before the handlers a constructor or
`main` had registered. Now musl's start runs them by priority, in the link's order among equals, and its end the destructors last (fixtures llvm-init, of two C modules, and llvm-rt-init, of
two C++ ones, each with the lines and the status of clang's program). The order of g++'s own inline and template statics differs from clang's, whose IR this is. The census's bare
link has no start of libc and leaves them out.

**A thread_local object's destructor that throws** ends in `std::terminate`. The lowered `atexit_thread.cc` ran the list from a pthread key's destructor, called by musl, where
nothing asks the pending flag: the exception was lost, and the program went on. The layer's `cx$cxa_thread_atexit` (`arbace/cpp/rt/eh.c.ae`) registers it
with the trampoline of `atexit`'s functions, which asks the flag after each (fixture llvm-rt-tls-throw: the terminate handler runs, status 9; before llvm-composed-1223 a file of its
own, `tls.c.ae`, in that unit's place).

C++'s runtime has no function left refused; Rust's has compiler_builtins' 356 stubs and the one unit.

**Left out on purpose** (`rtlib/left-out`): one function of std, its symbolizer (`std::backtrace_rs::symbolize::gimli::resolve`), a body
that names itself. A panic's default hook reaches it through a pointer and calls it for each frame of a backtrace, of which the
pending-flag layer's `_Unwind_Backtrace` gives none (eval/unwind with RUST_BACKTRACE=1: the heading and no frame, status 101, the
function not called). It alone reaches gimli, addr2line, object and miniz_oxide: a Rust program reaches 9,603 functions with it and 4,136 without (eval/panics). And one unit, panic_abort's: it defines the same
`__rust_start_panic` and `__rust_panic_cleanup` as panic_unwind, which std links; the only two names Rust's units define twice.

A program's own refusal found on the way: `atomicrmw fadd`, `fsub` and `xchg` of a float or a double (cppi's runtime/deferred): on the
bits, the exchange tried again (fixture llvm-atomic-float). And a fault: the direct emission gave libc's v* functions the va_list's
overflow area, ci's va_list before after-tag 276 and not since (fixture llvm-va fails without the repair).

### 34.3 The link: the reached part, with fixed numbers

The units a program's names ask for are chosen by `arbace.cpp.run/closure` (the runtime, then musl, then compiler_builtins), and the link
keeps what the program reaches (`link-text`'s `:prune`), of musl too: its inline functions are a copy a unit, half the functions of a
small program.

**An image of the whole, or the reached part?** Measured:

| | functions | native image (text) |
|---|---|---|
| C++'s runtime and the part of musl it can ask for, whole | 15,143 | about 1.2 GB by the reached parts' rate |
| Rust's, whole | 36,904 | about 2.4 GB, likewise |
| a small C++ program (classes, uncaught, coroutine) | 540 to 570 | 45 MB |
| `<iostream>` (samples/io) | 2,611 | 319 MB |
| a Rust program (eval/panics) | 4,235 | 268 MB |

So the reached part. What makes it emitted **once** is the store of functions (§28.4, CR12-P76), which gave little there because a function's
code holds its own, its callees' and its statics' indices, and they moved with the program. A runtime's are now **fixed**
(`arbace.c.build/*numbers*`, `rtlib/numbers`): every function and static of the runtime and of its part of musl has one number a key, the
program's own come after. With them the second program keeps what the first emitted:

| program, in this order | functions | kept | emitted |
|---|---|---|---|
| fixture:llvm-rt-eh (the store empty) | 596 | 0 | 596 |
| fixture:llvm-rt-dyn | 543 | 509 | 34 |
| cpp:samples/classes | 549 | 508 | 41 |
| cpp:runtime/uncaught | 540 | 499 | 41 |
| cpp:runtime/atomics | 806 | 528 | 278 |
| cpp:runtime/threads | 720 | 573 | 147 |

(§28.4's second program kept 1 of 145.) What is not kept is new, or calls through a pointer: its candidates are the unit's (CR12-P39), so it
is keyed by every function whose address the program takes. The raising to the flat unit and its reading are still a program's own work.

**Memory.** The flat unit's text is now raised a command at a time (`arbace.kernel.c/raise-text`, print-unit's text byte for byte), and a unit of
more than 2,000 functions is emitted without its operations' keys kept between the passes: eval/panics (4,130 functions) is emitted at
GOMEMLIMIT=2GiB, peak 4.7 GB, in 464 s, most of it the collector's. At 7 GiB (peak 7.6 GB) the same program, the store empty, is raised in 67 s, read in 18 and
emitted in 42 (arm64), samples/io in 71, 27 and 57. The unit is still read whole; that is what a larger program costs.

A name the *program* leaves undefined refuses it, as before; one only the runtime names (`dl_iterate_phdr`, reached from std's backtraces) is told,
and a call of it faults by its name, as in C's link.

### 34.4 The runs

`bin/core-kernel llvm-native --runtime`, its default list test/core/kernel/llvm-native-runtime.txt: each program on CR3's evaluator and as
native code; status, output and error output the same on both and the crop's record's (cppi's golden files, g++'s status, rustc's status and
output). An uncaught exception's or panic's way out is held by its error output and its status, a caught one's by the destructors' lines.

| program | what it has | status | steps left | seconds, evaluator and native |
|---|---|---|---|---|
| fixture llvm-rt-eh | a runtime_error thrown over frames, a destructor run while unwinding | 0 | 242 | 0.4, 1.6 |
| fixture llvm-rt-dyn | a VLA's stack restored in frames that unwind | 0 | 169 | 0.6, 1.5 |
| fixture llvm-rt-absent | a function not emitted, called (34.5) | 134 | 15 | 0.1, 0.2 |
| fixtures llvm-rt-new, llvm-rt-nopad | operator new's bad_alloc, caught; through a program with no landing pad | 0, 134 | 127, 164 | 0.5, 1.2 and 1.8 |
| samples/classes, p1-first, coroutine | new and delete, a hierarchy; std::vector and a caught int; a coroutine's frame | 1, 7, 3 | 104 to 156 | 0.5, 1.1 to 1.5 |
| samples/io | `<iostream>`, std::vector, `<algorithm>` | 0 | 486 | 2.2, 5.7 |
| runtime/uncaught, ctor-throw | an exception no one catches, its message; one thrown by a constructor | 134 | 172, 189 | 0.5, 1.5 and 1.9 |
| runtime/hello | `<iostream>`, std::map, std::sort, the program's and the library's exceptions, RTTI, exception_ptr | 0 | 895 | 2.3, 7.2 |
| runtime/library | the library's throws through its own frames, guards, locale, format, to_chars | 0 | 1,155 | 4.0, 11.1 |
| runtime/deferred | a va_list read and passed on, long double in structs, float atomics | 0 | 115 | 0.7, 1.1 |
| runtime/atomics | a static's guard entered by four threads, shared_ptr's counts, fences | 0 | 8.1 million | 12.0, 6.3 |
| runtime/threads | four std::threads that throw and catch at once | 0 | 13.0 million | 15.1, 13.6 |
| runtime/thread-throw | an exception out of a std::thread | 134 | 958 | 0.5, 1.6 |
| gxx-dg-run tls/thread_local12e | a thread_local object (it names no runtime) | 0 | 7 | 0.2, 0.3 |
| Rust eval/panics, unwind | panics caught with their payloads, a hook, exit(3); drops while unwinding, a panic out of main | 3, 101 | 823, 1,009 | 2.3, 8.0; 1.8, 6.7 |
| Rust eval/std, threads, intrinsics | std's collections and more; threads, channels, a panic joined; core's intrinsics | 0 | 1,540, 433,456, 466 | 2.4 to 3.6, 9.3 to 15.7 |
| Rust synthetic/collections, strings, fmt, errors, drops | HashMap and BTreeMap, String, Vec, format!, Result, Drop | 0 | 776 to 2,630 | 1.8 to 4.0, 7.6 to 18.3 |

28 programs, `bin/core-kernel llvm-native --runtime` whole on 2026-12-23, 02:34 to 03:01 UTC, both libraries and the store made cold by it: 1,593 s with three
workers, peak 14.0 GB; C++'s library 143 s, Rust's 279 s. Rust eval/vectors was refused then, by an operation of its own (a vector `fptosi.sat`); it runs since 0ccfb8e68c (llvm-vec-elementwise-1225). Before that, by hand and
with an earlier library: gxx-dg-run's eh/ctor-fntry1, eh/uncaught4, inherit/virtual15, init/array66 and ubsan/vptr-1, status 0 as recorded.

After the review's cures (30fe45f737, the same day, 05:41 to 05:49 UTC): the rows llvm-rt-init, llvm-rt-tls-throw, llvm-rt-message, llvm-rt-undefined (refused, `_Z7missingi`), llvm-init, llvm-va-silent and
llvm-va-libc, with llvm-rt-eh, llvm-rt-nopad, samples/io and Rust's drops, each as its record says; the whole list was not run again. C++'s library 102 s, Rust's 198 s, on three workers.

**A native run of these is slower than the evaluator's** but for atomics (half) and threads (0.9): they run for milliseconds, and the load is what is timed. The
image is read as text, checked and mapped, 45 MB for a small program, 270 to 490 MB for `<iostream>`'s and Rust's. Of the two that run longer, most of the time
is atomic operations, steps still (§31's templates, landed since this branch's base, are for them).

**arm64**: eight programs (llvm-rt-eh, llvm-rt-dyn, coroutine, atomics, threads, thread-throw, samples/io, Rust eval/panics) emitted for it and
read by the loader's check on this host (`flatrun --native-check`): 543 to 4,235 functions each, every one passed. Not run on arm64.

### 34.5 Refused by the function's name

A program that reaches a function the emission did not take runs up to its call; the function's body writes its name and aborts, status 134:
`rsi: not lowered: NAME (CLASS)` from the pre-pass's stub, `arbace: NAME was not emitted (CLASS: WHY)` from the emission's own. The driver
gives such a run as `refused by the function: ...`, never as passed. Fixture llvm-rt-absent calls one (compiler_builtins' own strlen).

### 34.6 The controls

`bin/lib/core/llvm-native-runtime-controls`, each held to the difference that is its own:

| control | how | caught by |
|---|---|---|
| a landing pad's cleanup skipped | the module's emission with `drop-cleanup` | llvm-rt-eh: "destructor 5" missing, status 0 |
| a runtime function swapped for another of its type | the link: runtime_error's constructor from a char pointer, by the one from a string | llvm-rt-eh: another exception caught, one line for another |
| the runtime's constructors left out | the link without its `:cdtors` | samples/io: status 139 and no other, in `ostream::operator<<`, no line printed |

`vlist-area` (llvm-direct's, on llvm-va) gives the v* functions the overflow area again: a segmentation fault in vprintf.

### 34.7 Decisions (CR12-P111 to CR12-P116b; none ruled)

> **CR12-P111. What a runtime is made of.** (a) The C it is lowered to, as the evaluator's own way (§26's table counted that). (b) Its IR, emitted directly. Built: (b): no C
> between, and the units of a program and of its runtime are of one emission.
>
> **CR12-P112. Whole or reached.** (a) An image of the whole runtime, mapped beside the program's. (b) The reached part in the program's image, its functions kept by key. Built: (b),
> by the sizes above. (a) needs an image linked to another, which the loader has not, and gives a load that does not grow with the program: the next step if loads matter.
>
> **CR12-P113. Fixed numbers.** (a) Relocations in the kept code. (b) One number a function and a static, a key. Built: (b); a program's tables have holes, which cost nothing seen.
>
> **CR12-P114. A function the emission refuses.** (a) The unit refused. (b) A body that names it. Built: (b), as the brief asks and as rsi's pre-pass does.
>
> **CR12-P115. Names nothing defines.** Weak: null. The runtime's own strong ones: told at the link, a call faults by name. The program's own: refused.
>
> **CR12-P116. Rust's backtraces.** (a) Kept whole: more than half of what a Rust program reaches is the symbolizer. (b) The symbolizer's entry left out, a body that names
> itself: no run here calls it, a backtrace having no frames under the layer; a program that symbolizes an address by itself would be refused by that name. Built: (b).
>
> **CR12-P116b. The library's key.** (a) A list of the sources a unit goes through: short, and what goes stale. (b) Every namespace loaded, as the stores of units. Built: (b), by the
> review. Its price: an edit of any namespace the process loads, the native back end's too, makes both libraries again (about 7 minutes on three workers). (c) The namespaces reachable from the
> emission alone would spare the back end's edits, and needs the graph of what is loaded by name: not built.

### 34.8 Left

- `native-callback-throw` (doc/llvm/LOWER.md §8), the class of an exception thrown through a frame of the C library: a comparator of qsort's that throws (caught, after all its comparisons), `call_once`'s
  function, a program's own `pthread_key_create` destructor. g++'s programs end in `std::terminate`.
- `uncaught-cleanups` (the same): since eh-search-1224 a C++ exception nothing catches ends the program at the throw (§34.9, P127); a `noexcept` function's objects inside a `try` that does not take it are
  destroyed first, as in clang's program (g++'s destroys none of the function's own). Rust's panics have no search.
  A Rust panic out of an `extern "C"` function: rustc's IR has a cleanup pad there (`drop_glue`, then `panic_cannot_unwind`), which runs here and prints the drop. What
  rustc 1.99.1's own program does depends on its caller's table: a `nounwind` call that no entry of the call-site table covers ends the search
  (`failed to initiate panic, error 3`), and nothing is dropped. Status 134 always:

  | program (the review's `r2.rs` with `NW` set, and four more) | opt-level 0 | opt-level 3 |
  |---|---|---|
  | `r2.rs`: the call, then code that may unwind, in a `main` with drops | nothing dropped | dropped |
  | `fn main() { let _e = D("main's"); f(); g(n); }` | nothing dropped | dropped |
  | the same with `g(n); f();` | dropped | dropped |
  | `let _e = D("main's"); f();` | dropped | dropped |
  | `f();` alone | dropped | dropped |
- Rust's composed road (`arbace.rust.run`) keeps its own text of the constructors' order, called from musl's `_init`; std on musl has no constructor of its own.
- A program's own `extern_weak` function that nothing defines is refused by its name, where a runtime's is null.
- The names a program may reach that nothing defines, or that were not emitted, are in `units.tsv` alone; the driver prints none.
- `setjmp` and `longjmp` through the direct emission end at the run (`longjmp to a frame that returned`, status 139), on main too: a refusal by class would be better. (Cured since: SPEC.md §59, but for a setjmp called through a pointer nothing resolves.)
- The other recorded programs that name a runtime: 18 of gxx-dg-run's 23, samples/decls and layouts, and 62 of rsi's 73.
- arm64: a run.
- A program's unit is raised, printed and read back whole: at 2 GiB a Rust program's emission is mostly the collector's. Raised and emitted by function, from the store when it has them, nothing of a runtime would be made twice.
- The load (§34.4): images in a binary form, or the runtime's own image mapped (P112 (a)). Until then a short program gains nothing by running natively. (Done since: §35.)

### 34.9 The composed road (llvm-composed-1223)

A module of LLVM's runs two ways: emitted directly (this section), and composed: lowered to C (`arbace.cpp.lower`), built by ci (`bin/llvmi run`). What §34.3 and §34.2 cured for the first
stood in the second:

- `main` called its own module's constructors and gave the destructors to `atexit`; `bin/llvmi run` took one module.
- A C module that called `atexit`, `__cxa_atexit`, `at_quick_exit` or `pthread_create` did not check: the layer without exceptions (`arbace/llvm/rt/none.c.ae`) gave its names other types than the
  lowering's declarations (`conflicting types for 'cx$atexit'`). It gives the lowering's now.
- An exception out of a `thread_local` object's destructor was lost.

**One text of the order.** `arbace.cpp.lower/structors` lists a module's constructors and destructors: `llvm.global_ctors`, `llvm.global_dtors`, and its globals in `.init_array` and `.fini_array`
sections, each with its priority. Both roads read it. C's builder (`arbace.c.build`, queue 870) puts them in the link's arrays by priority, in the link's order among equals; musl runs the
first before `main` and the second last at exit, in the reverse order. Three texts of the order are gone: `main`'s calls (`arbace.llvm.run`), `_init`'s (`arbace.cpp.run`) and the direct
emission's own list, which left a global of `.init_array` out without a word. The bar compares the two roads' lists; CR4's units keep the checker's (`:c.cdtors` on `unit.tu`). CR4's judge compares the fragments of a program with
constructors before it links it with musl: without the start code the builder refuses one (`no-libc`), so C's were refused there, and C++'s would have been since theirs are no longer
renamed (`cpp.runtime.ctor-throw`; the cstruct sample's object-ctor.c, with its control).

**Several modules**: `bin/llvmi run A.ll,B.ll`, in the link's order.

**Held**: `bin/core-kernel llvm-composed` runs the direct road's fixtures through the composed one, each to the same header: the lines and the status of clang's program. Its default list is C's
(llvm-init, llvm-init-array, llvm-va-silent, llvm-va-libc) with two controls, the second module's constructors left out and a priority changed; `llvm-composed-cxx.txt` is C++'s (llvm-rt-eh,
llvm-rt-message, llvm-rt-init, llvm-rt-tls-throw), with C++'s lowered runtime.

**Runs** (2026-12-23, a loaded host). Composed: C's four fixtures and two controls; C++'s four, llvm-rt-init with status 3 and llvm-rt-tls-throw with 9 (216 s, 1.9 GB, the library read). With the
program's call left to libsupc++'s `__cxa_thread_atexit`, the exception is lost again: `joined`, `end`, status 0. Direct, both runtimes' keys moved: llvm-init, llvm-init-array, llvm-rt-eh,
llvm-rt-init, llvm-rt-tls-throw and samples/io on the evaluator and natively, with three controls. `llvm-direct` over two modules and all its fixtures and controls: status 0. Not run: Rust's programs,
cppi's own lists, llvmi's AOT, arm64.

> **CR12-P126. A thread_local's destructor.** (a) libstdc++'s `atexit_thread.cc` replaced, a file for each road. (b) The program's `__cxa_thread_atexit` named to the layer's, as its `atexit` is, one
> trampoline for both roads and for cppi. Built: (b); (a), of native-runtime-1222, is removed. Not ruled.
>
> **CR12-P127. No search phase.** `uncaught-cleanups` stays a class, on both roads. A search before the cleanups would take a chain of catching scopes for each thread, pushed and popped around every
> `invoke` with a catch or a filter and at every `nounwind` boundary, walked by the raise before the flag is set, in the lowering, the direct emission and both layers, with `longjmp` unwinding it, and
> both runtimes made again. Not ruled.
>
> Since eh-search-1224 (2026-12-24, the user's decision to build it; how, built as recommended, not ruled): C++'s has the search, on both roads, by a scope for each function that catches and not for
> each `invoke`, `arbace.cpp.lower/eh-scopes` (doc/llvm/LOWER.md §8). (a) A scope pushed and popped around each `invoke` with a taker: two stores of the thread-local a call, in every
> loop with a `try`. (b) A scope a function, linked once, and the table of the call under way stored in it where it changes. (c) Tables of return addresses, as DWARF's: no frame of a lowered program
> can be walked. Built: (b). A `nounwind` boundary needs none of its own, its landing pad being a `catch` of everything. Rust's layer and texts are as they were. (In the five Rust programs above ours answers as rustc's at opt-level 3.)

### 34.10 An absent function asked by its C name (arm64-random-1224)

`runtime-link` keeps of a runtime's absent functions (§34.5: the emission refused them, each body names itself and aborts)
those the linked program defines, by the name or by its C name, `emit/c-name`. c-name's two flags came at c2ecc70205
(llvm-composed-1223) and this call kept one argument: it threw ArityException for every program linked with a runtime that has
an absent function, which is every Rust program (std's symbolizer is left out on purpose, §34.2), and no check saw it: the
`--runtime` list runs by hand alone, and the sample's modules link no runtime. On arm64 the Rust pack's 20 programs (main's,
`llvm-native --runtime --from`) all threw so before the cure, `(c-name nm true false)`: an absent function is the runtime's own.

The sample (`bin/core-kernel llvm-native`, core-kernel-llvm-native's step) now holds that road with a runtime of its own,
`test/core/kernel/llvm-rt-stub-lib.ll`, one unit linked as C++'s kind (its names Itanium's): `_Z8stub_onev`, which
`llvm-rt-stub.ll`'s main calls, and `_Z8stub_badDv2_d`, refused by the emission (direct/vector: llvm.fmuladd.v2f64), absent and
not reached. The program returns 7, natively and on the evaluator; its own emission, beside the list's, about 30 s with the
library at its key. Its control, the link mutant `link:c-name-1` (`*link-mutant*`'s `{:c-name-1 true}`), makes the call of one
argument again and must throw ArityException; a stub whose absent function the link did not ask would leave it silent.

`rust-std:eval/unwind` and the rest of `llvm-native-runtime.txt` stay out of every step: no step of any tier emits Rust's
runtime natively (none runs `llvm-native --runtime`; rsi-check's roads are ci's), so they are left to the run by hand, the Rust
pack's (`llvm-native --runtime --from DIR`) and the list's. Built as recommended, not ruled by the user.

## 35. An image that loads in the time of its bytes (native-load-1223), as built

§34.4 ended with a program that runs for milliseconds and loads for a second: the image is a text of 6 to 490 MB, read, parsed and checked at each start.
All numbers here are of 2026-12-23 on the shared amd64 host (load 20 to 30), GOMAXPROCS=4, GOMEMLIMIT=1500MiB.

### 35.1 Where the time went

`cpp:samples/classes`, 549 functions, 585,657 instructions: the text 45.6 MB, the machine code in it 2.9 MB, the unit 9.9 MB.

| part | the text image, ms | sealed (35.2), ms |
|---|---|---|
| the image read from the disk | 29 | 6, its SHA-256 with it (3.5 MB) |
| its text split and parsed | 344 | - |
| laid out, copied, mprotect | 12 | 2 |
| the unit read from the disk | 5 | 6 |
| the unit loaded, each function's exits held to it | 310 | 70, the unit's SHA-256 with it (6) |
| the run, 127 functions checked at first entries (80,810 instructions) | 122 | 14, none checked |

There is nothing to relocate: a function's code names no address (its branches and its `lea`s are relative to the instruction, its calls go through the
table of entries, its statics through theirs). The check of every function of the image takes 845 ms, the SHA-256 of its code 2.
The evaluator's own load is the 310 without the image's part: 156 of them read the unit's text. Before `main`, Go's own start takes 40 ms on every side.

### 35.2 The form, and the seal

`flatrun --native-seal TEXT-IMAGE BINARY-IMAGE [UNIT]` (`go/arbace/coreflat/native_bin.ae`) makes the binary image:

| part | what | read at a load |
|---|---|---|
| header, 352 bytes | the format and the ISA, the parts' lengths, the check's identity, the SHA-256 of the unit and of the text image, the emitter's key, the SHA-256 of the cold part and of all the rest | yes |
| functions, exits, their wide registers, strings | tables of 32-bit words; a function's record has its verdict and its command's place in the unit | yes |
| code | the functions' bytes laid out as they are mapped (the self-test first, amd64's at 16 bytes) | yes |
| instructions | each one's entry in a pool of (length, form, MCInst text) | only to check again, or for the text |

To seal is to check: every function goes through its ISA's check (corecheck) once, and its verdict is written down. A load reads the first four parts, asks
their SHA-256, copies the code into its region and checks nothing again: a refused function is refused by the reason in its record, the others' native
entries are filled at once, with no armed entry (§25) on the way.

**Whose check.** The identity is the digest of the printed Go of the decoders, the checks, coreread and coreflat, of ci and crt (the runtime the code runs over;
P120 as changed), and of the toolchain
(`arbace/corecheck.Identity`, set by `flat-build`), with the build's mode (R15's rule asks it). A program whose check has another identity reads the instructions' part too and checks each function at its first entry, as a text image's; one with no named check seals nothing and takes no seal. The
report's first line says which: `sealed`, or `unsealed` with the other's name. The drivers that seal run with `--native-sealed-only`: an image that would be checked again,
or a text one, is refused by name.

**Which text, which emitter.** `arbace.kernel.native` writes `IMAGE.key` beside a text image: the emitter's key and the text's SHA-256. The emitter's key is the SHA-256 of what
the units' store begins its keys with (SPEC.md §39: the code loaded, the environment's switches), of the ISA's data files and of every dynamic var of the emission, so an
image emitted with a control's flag has another. There is none when the program was not told its sources' stamp (`ARBACE_CODE_STAMP`; the drivers give it). A seal takes both into the header, and
refuses a key that is of another text. The report's first line ends with them (`; text SHA-256; emitter KEY`, or `emitter none`), and `flatrun --native-of TEXT-IMAGE BINARY-IMAGE` asks that
the image is that text's, by the key beside it: another is refused by name. The drivers ask it of each image they seal.

**The text again.** `flatrun --native-text BINARY-IMAGE` writes the text image. A seal reads its own bytes back and holds that text to the one it was made from, byte
for byte; an image whose text would not come back is not sealed. So the text stays what people and tools read, and may be dropped and made again.

### 35.3 Sealed with its unit

With the image read in 8 ms the load is the unit's: its text read, and an evaluator step built for every operation of every function, for the few steps that
exits run. A seal given the unit loads it with the image, so each function's registers and exits are held to its command (`attach`); one that does not agree is
refused in its record. A load with that unit then loads every command but those functions' bodies: a body is read and built when Go first needs it, at an entry from Go or at the
function's first exit from a native call. samples/classes builds 23 of 549.

The unit is held to its SHA-256 at every load: the image of another unit, even of the same shape, is refused by name. A text image has no such test.

### 35.4 Measured

Ten programs, the smallest of §34.4's 23: seconds, the best of three runs (two for the last two); output, error output and status the same on all three sides.

| program | the text image | binary, and what a load reads | sealing, s | text image | sealed | evaluator |
|---|---|---|---|---|---|---|
| gxx-dg-run/tls/thread_local12e.C | 6.6 MB | 1.7 MB, 0.6 MB | 0.38 | 0.17 | 0.05 | 0.12 |
| samples/classes | 45.6 MB | 11.7 MB, 3.5 MB | 2.27 | 0.79 | 0.11 | 0.33 |
| samples/coroutine | 46.4 MB | 11.8 MB, 3.6 MB | 2.01 | 0.80 | 0.11 | 0.46 |
| samples/p1-first | 46.4 MB | 11.8 MB, 3.6 MB | 2.21 | 0.79 | 0.10 | 0.44 |
| runtime/uncaught | 45.4 MB | 11.7 MB, 3.5 MB | 2.11 | 1.23 | 0.15 | 0.38 |
| runtime/ctor-throw | 45.4 MB | 11.6 MB, 3.5 MB | 2.24 | 1.19 | 0.15 | 0.43 |
| runtime/deferred | 49.2 MB | 12.5 MB, 3.8 MB | 2.27 | 0.96 | 0.17 | 0.44 |
| runtime/thread-throw | 51.2 MB | 12.7 MB, 4.0 MB | 2.24 | 1.23 | 0.26 | 0.42 |
| runtime/atomics | 61.3 MB | 14.6 MB, 4.8 MB | 2.82 | 4.62 | 3.55 | 9.88 |
| runtime/threads | 54.8 MB | 13.3 MB, 4.3 MB | 2.89 | 11.45 | 9.67 | 14.99 |

Memory falls too: samples/classes 344 MB with the text image, 70 sealed, 176 the evaluator's.

A large one, samples/io (`<iostream>`, 2,611 functions, the text 319 MB, the binary 56 MB, 24 MB of it read at a load; GOMEMLIMIT=2 GiB): 4.7 s with the text image, 0.47 sealed,
1.6 the evaluator's; memory 1.7 GB, 0.3 and 0.8; sealing 13.4 s and 2.1 GB.

Sealing is a step of the making: a program run once is done sooner with its text. samples/classes gains 0.7 s a run on the text image and 0.2 on the
evaluator, for 2.3 s once.

### 35.5 Which routes load so

All of them load through `flatrun --native` (`OpenNative` takes either form). Sealed by their drivers now: `llvm-native` (with a runtime and without), `wasm-flat --native` and
`mlir-flat run LIST native`. Left on text: `native-sample` and `native`, whose small images are judged by the loader's check at first entries and by edits of their text;
`mlir-flat emit-sample`; every control that edits an image. One kind of `native`'s programs is sealed (native-nan-1230): those that arm an interval timer, whose unit
holds musl's `setitimer`. A text image's functions are checked at their first entries, in the program's own time: a program's first `printf` enters or looks ahead to about 30,000
instructions, at 1.7 µs each 50 ms (measured; 34 to 40 with `--native-ahead off`, under 1 sealed, 10 µs the second `printf`), and `test/c/run/alarm-default.c`, whose timer of 50 ms ends it,
died before its first line. No output was lost: no write had been made. The check is linear and has no one costly part (the decoder 30 %, the instructions' texts 13, the registers' sets 13, the
collector 15), so it is not made faster here. `mc` (the managed worlds compiled) makes no native image at this base.

### 35.6 The controls

`bin/core-kernel native-sample --only seal`, on native-entry's image:

| row | result |
|---|---|
| sealed; its text; its run and its trap; what the load checked | the text byte for byte, the evaluator's runs, nothing checked, no more steps than on the text (an alias's entry) |
| a word that is not its form's | refused when sealed, by the decoder's reason; at a load refused by it, the evaluator's body run |
| a function with one integer register more than its command | refused when sealed: "registers" |
| the check's identity in the header | the digest of the sources in `.tmp/core-flat/go`, computed again; a byte more in any of the seven packages gives another |
| the text's SHA-256 and the emitter's key | in the report's line; another text, another key, none, and a key of another text each refused by name; the key the same when emitted again, another with a flag, none with no stamp |
| sealed by a check of another name | 23 functions checked at first entries, the bad one refused there; `--native-sealed-only` refuses the image, and a text one |
| a byte of the code changed under the seal | refused by name; with the seal not asked (`--native-seal-asked off`) it runs, and the judge rejects the run |
| a byte of the instructions' part changed | refused where that part is read |
| a byte changed in each of the header's six fields after the lengths, in the functions' table (its first record and its last), in the strings (first and last) | each refused by name |
| a text image with any one of its exits' lines lost, a function's index changed, cut at a function's end, or without its last line | each refused by name before it is read (§35.10) |
| a file one byte short or one long; an image sealed into its own text; another unit; an image sealed with a unit not its own; a text that would not come back; no check linked | each refused by name, nothing written |

### 35.7 Decisions (CR12-P117 to CR12-P122; none ruled)

> **CR12-P117. The form.** (a) The text read faster: 45 MB split alone are 66 ms. (b) A binary image in the text's place. (c) The binary beside the text, the text derivable from it and held to it at
> each making. Built: (c). The drivers keep both; where disk matters the text can go.
>
> **CR12-P118. Mapped from the file, or read and copied.** (a) The code's pages mapped from the file: no copy, but the pages of a private mapping not yet copied show what is later written to the file, so what runs
> need not be what was hashed, and a file cut short faults. (b) Read, hashed, copied into the region: 8 ms for 3.5 MB in all. Built: (b): the bytes that run are the bytes that were hashed. (a) would save about 2.
>
> **CR12-P119. The check at each load, or at each making.** (a) Each load, at first entries: 108 ms here, and the instructions' part read. (b) At the making, the verdict trusted by a hash of the whole at each
> load. (c) By a hash a page or a function, asked at first entry. Built: (b): the whole is 3.5 MB; (c) saves a few ms and adds a table. The hash finds a file changed or cut, and an answer of another check
> or another unit; it is no signature, and does not find one forged on purpose: as with the store of functions (§28.4), who can write there is trusted.
> What an image kept from an earlier run then promises: its bytes are the ones sealed, this program's check passed its functions, and it belongs to the unit it runs with. It does not promise that today's
> emitter would write it: an old emitter's image, or one made with a control's flag, runs. So a store that keeps images must ask the emitter's key, or the text with `--native-of`; the drivers seal again at each run.
> The emitter's key moves with every namespace the emitting program had loaded, not with the emitter's own alone. So `--native-of` also refuses a kept image whose code would be the same, when another program, or the same
> one after a change of an unrelated namespace it loads, emitted the text again. That is a rebuild, not a fault: the image is sealed again from its text.
> `emitter none` does not occur in an ordinary run of the drivers that seal: `llvm-native`, `wasm-flat --native` and `mlir-flat run LIST native` each take the stamp, and each has given a key. It can occur on all three when a source of
> the checkout changes between the stamp and the end of the emission, or when `ARBACE_PATH` adds a directory whose namespaces the emission loads (the stamp is of the checkout's alone); on the first two also when an
> `ARBACE_CODE_STAMP` inherited from the caller is not of these sources. The run then goes on, and `--native-of` asks the text alone.
>
> **CR12-P120. The check's identity.** (a) flatrun's whole key. (b) The digest of what decides a verdict. Built: (b): a change of ci or crt leaves the seals good.
> Changed (sealed-read-1223, the coordinator, not ruled by the user): ci and crt are in it. The emitted code is made for ci's frames and crt's calls, so an image kept across a change of
> theirs passed as sealed and would have run over another layout. No driver keeps one; the cost is a check again after such a change.
>
> **CR12-P121. The unit.** (a) Loaded whole, as the evaluator loads it: a short program is then never faster natively. (b) Sealed with the image, a body built at its first need. Built: (b).
>
> **CR12-P122. A runtime's functions shared between images** (P112 (a)). Not built: with the image's part of a load at 8 ms there is nothing left for it to save there. What it could still save is the
> making: the disk (12 MB a program) and the seal's time, a verdict a function kept beside the function in the store.

### 35.8 Left

- Of samples/classes' 0.11 s: Go's start 40 ms; the unit about 70. Both cut since: §35.9. Its text is still read and hashed whole, its 390 initializers and every function's head parsed at each load.
- A seal parses the whole text, checks every function, builds every body of the unit and reads its own text back: 2.3 s and 420 MB for 45 MB. The emission could write the tables itself.
- The emitter's key by the emitter's own namespaces, so that an unrelated change does not ask for a rebuild (§35.7, P119).
- The other thirteen programs of §34.4, `<iostream>`'s and Rust's, were not timed in the binary form but for the one above.

### 35.9 The unit beside the image, and the evaluators' starts (unit-load-1223)

What each runner does before its program's first step, amd64, 2026-12-23, GOMAXPROCS=4, a shared host at load 24 to 60.

**flatrun**, from the process's start to the unit loaded; the best and the median of seven, in ms; old is 83d35fc14a:

| the unit | its text | old | new | CPU, old and new | memory, MB |
|---|---|---|---|---|---|
| c-sample | 0.04 MB | 46, 50 | 9, 10 | 56, 11 | 19, 9 |
| thread_local12e.C | 2.3 MB | 147, 191 | 38, 53 | 179, 43 | 49, 16 |
| samples/classes | 9.9 MB | 535, 654 | 115, 133 | 763, 137 | 168, 42 |
| runtime/ctor-throw | 9.8 MB | 476, 596 | 110, 173 | 727, 131 | 167, 35 |
| Rust's synthetic/drops | 42.0 MB | 1850, 2409 | 457, 516 | 3069, 560 | 671, 178 |
| samples/io | 51.1 MB | 1948, 2706 | 463, 557 | 3311, 575 | 785, 153 |
| runtime/ctor-throw, sealed image | 9.8 MB | 109, 158 | 53, 57 | 139, 64 | 66, 65 |
| llvm-rt-eh, sealed image | 10.2 MB | 122, 131 | 49, 58 | 153, 61 | 70, 75 |
| samples/io, sealed image | 51.1 MB | 532, 576 | 207, 272 | 665, 236 | 315, 265 |

**The other runners**, where their time goes:

| runner, program | the start | of it our units' text | changed here |
|---|---|---|---|
| boundrun, quintet on the core (five units, 3.3 MB) | 614 to 746 ms to Scheme's first unit loaded, 420 to 545 of it hsi's library | 106 to 118 (Haskell's 85 to 99, the others 2 to 7 each) | x86i's tables, 67 ms before `main`; the C unit |
| boundrun, duo on the core, the whole run (best) | 331 to 345 ms before, 192 to 202 after | not separated | the same two |
| boundrun, quartet on the core, the whole run (best) | 334 to 454 before, 352 to 373 after: no difference shown | not separated | the same two |
| managedrun, r7rs/chibi (4.3 MB) | 300 to 380 ms to the unit loaded, of a whole run of 600 | all but 8; the reading alone 110 to 157 | nothing |

**Built.**

- `coreflat/ops.ae`: a flat operation is read straight from the text into the loader's `Op`, and each form is loaded before the next is read. Before, the text became lists, vectors and maps, all of them
  held, and `ToOp` made operations of those. A form the straight reader does not know goes to the old reader whole, by itself; a load that fails reads the text again, so a fault of reading is still
  told before a fault of loading. The sealed image's heads, initializers and bodies are read the same way.
- `x86i`'s decode tables are parsed when the first instruction is decoded. Go's `init` did it in every program that links the package: 42 ms and 17.6 MB in flatrun, which decodes nothing unless it checks an image.

**What the image still needs of the unit**: the SHA-256 of its text, the initializers, the functions' heads, and the body of a function that the evaluator enters. In samples/io the code commands are 40.6 of
the 51 MB and are not parsed; the 1,265 initializers are 9.8 MB and are.

**The controls.** `flatrun --read-check` reads each form both ways, and forty edited copies of it, and holds the two answers to each other, a refusal's reason too. Over fifty units of `test/core/kernel` and
`test/core/exe` every flat form but the header is read straight, with no difference. The flat sample has four rows of it: c-sample, `tools/flatrun/read-forms.txt`, and the mutants `read-twice` and `read-type`,
which must be found. Thirteen malformed units are refused by the old and the new flatrun with one message and one status. A seal's check names its sources, and coreflat and x86i are among them: images sealed
before are refused as unsealed and are sealed again.

**Decisions (none ruled).**

> **CR12-P123. The unit's form on disk.** (a) A binary form of the unit, sealed by its text's hash. (b) The text, read faster. Built: (b): there is no second form to refuse or to round-trip, and it serves the unit
> without an image too. (a) could still take the initializers from a sealed load.
>
> **CR12-P124. The evaluator's bodies at first entry, without an image.** (a) A sealed index of the functions' places. (b) Every body built at the load. Kept: (b). (a) is estimated, not measured, to save about half of
> what is left on samples/io; no driver runs one large unit on the evaluator many times, and a refusal would move from the load to the first entry.
>
> **CR12-P125. The collector's tuning set before managedrun's load.** Tried: CPU 441 to 559 ms became 248 to 349, the time 297 to 353 became 266 to 350, the memory 82 MB became 114. Not taken: the time does not move.

**Left.**

- managedrun: `coremanaged` reads the unit whole through its own copy of the old reader, and reading is a third or more of its load. The straight reader is the thing to try there; it was not tried.
- Haskell's units in boundrun are registered whole: 85 to 99 ms, about 14% of quintet's start.
- The initializers of constants as data in the sealed image: 9.8 MB of samples/io's text are parsed at each load.
- hsi's library is the largest part of quintet's start; it is not a unit of the core.
- Nothing here was timed or run on arm64.

### 35.10 A text image's last line (sealed-read-1223)

A binary image is asked its hashes before a table of it is read; a text one was read as it stood. Of native-entry's 123 exits' lines, each lost in its
turn, 88 runs were right, 10 gave another output, 19 a fault, 5 a panic of Go's and one no end; an index of a function made 1,900,000,000 asked for 15 GB.
So the emitter ends the text with `sha256 HEX`, the SHA-256 of the lines before it (`arbace.kernel.native/digested`, the templates' images too), and the
loader asks it, after the header's line and before any other (`textHeld`, for a run, a check and a seal). `--native-text` writes the line again. An image
without it, an earlier emitter's too, is refused by name; the header's numbers stay. A control that edits a text by hand gives it its line again
(`nat_digest` in bin/core-kernel). To refuse every text image was the other way: the rows of native-sample, `core-kernel native` and c-diff run texts.

