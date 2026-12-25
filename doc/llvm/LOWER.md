# The lowering of LLVM forms to C forms

Moved (LL1, 2026-11-05) from the second half of doc/cpp/LLVM.md, sections 7 to 10 (and 11 where a branch has it), as the survey's LLS13 decided (doc/llvm/LLVM-CROP-SURVEY.md, "Decided (2026-11-05, the user)"); the forms, the reader, the printer, mode `:full` and the verifier (sections 1 to 6) are doc/llvm/SPEC.md. The lowering's code (`arbace/cpp/lower.ae`) moves at LL2, after C++ codegen's G2: until then the doc's statements are about `arbace.cpp.lower`, and its section numbers stay (7 to 10), so that the C++ survey's records ("LLVM.md section 8") read here with LOWER.md for LLVM.md.

Pieces of the lowering:

- `arbace.cpp.lower` (`arbace/cpp/lower.ae`): LLVM forms -> C forms; `bin/cppi lower`, `bin/cppi lower-check`.
- The runtime (CX7, section 10): libsupc++ and libstdc++-v3/src compiled to IR by the oracle and lowered by `arbace.cpp.lower` (`bin/cppi runtime-build`, `test/cpp/runtime/units.edn`), and the pending-flag layer of exceptions, `arbace/cpp/rt/eh.c.ae`: C forms written by hand, printed by repr/c (`bin/cppi runtime`).

Since cpp-codegen (2026-11-05, [CODEGEN.md](../cpp/CODEGEN.md)) a second producer of LLVM forms: `arbace.cpp.codegen` writes them from the native parser's tree with a semantic analysis of its own (`arbace.cpp.sema`), no clang; the lowering and the runtime take them as they take clang's (`bin/cppi codegen`, `codegen-check`).

## 7. The lowering (`arbace.cpp.lower`)

The C forms are those of doc/c/SPEC.md, printed by repr/c's printer at `:gnu23` and judged by
`gcc -std=gnu23 -O0 -w -fno-builtin -fno-strict-aliasing -ffp-contract=off`.

- **One target** (x86-64 SysV): the IR's data layout must be clang's for it
  (`e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128`), else `:datalayout` (for ci, since
  small-tails, unless the module observes nothing the two layouts lay out otherwise: "LL6" below).
- **Types.** `iN` is its container's unsigned type (`unsigned-char`, `unsigned-short`, `unsigned`, `unsigned-long`,
  `unsigned-__int128`; `i1` an `unsigned-char` 0 or 1; widths between masked: loaded masked to the width, and a width whose
  store size is smaller than its container's (`i24`, `i40`, `i48`, `i56`: bit-field access units clang does not widen over the
  next field) loaded and stored by its store size's bytes, `__builtin_memcpy`, as LLVM reads and writes it; a `load volatile` or `store volatile` of such a width is a plain `__builtin_memcpy`: the qualifier is dropped on that path, harmless for the gcc -O0 builds the check makes, a known divergence of review 018's R8), `ptr` is `(* void)`, `float`, `double`,
  `x86_fp80` as `long-double` (CS35: ci computes it as `double`, the class `long-double`; gcc as x87), aggregates as C
  structs whose members are `f0`, `f1` ... (arrays and vectors as a struct of one member `e`, packed structs
  `__attribute__((packed))`, vectors aligned as LLVM aligns them; a member or element of type `x86_fp80` or `{ x86_fp80, x86_fp80 }`
  in a slot union, `union cx$f80 { long double v; unsigned char b[16]; }` or `cx$c80` (`_Complex long double`, 32 bytes), aligned
  16 and read as its `v`: the IR's layout under gcc, where it is the type's own, and in ci, whose `long double` is 8 bytes, CS35;
  cppi-deferred), each followed by `(c/static-assert (== (sizeof-type
  (struct T)) N))` with N the data layout's size: C's layout and the IR's agree or gcc refuses the unit.
- **Names.** A global keeps its name when C takes it, else `g$` and its escape (`.` as `$_`, other bytes `$XX`) with an
  `__asm__` label holding the linker's name; locals are `l$` and their escape, labels `:b$NAME`. `main` is `cx$main`,
  called by a C `main` that checks for an uncaught exception. No other name is the lowering's own: since CX7 the Itanium
  ABI's entry points (`__cxa_throw` ...) are libsupc++'s, lowered (§10); CX6 renamed them to a hand-written runtime's.
- **Functions.** One `c/defn` per define (linkage: `internal`/`private` static, `linkonce`/`weak` `__attribute__((weak))`,
  `available_externally` a declaration only), prototypes first; `llvm.global_ctors` as `constructor` wrappers (§8), and since llvmi (2026-11-05) `llvm.global_dtors` as `destructor` wrappers (`cx$dtor$N`; ci runs neither attribute, so llvmi's `arbace.llvm.run` strips them and has `main` call the constructors and register the destructors with `atexit`). The
  IR is already lowered to the ABI, so C's parameter and return types reproduce its calls: `byval(T)` parameters are
  the struct by value (the body takes its address), `sret` a pointer, coerced aggregates C structs of the same members.
- **Bodies.** A C variable per SSA value, declared at the top (so `goto` never jumps into a scope); each block a
  label; `phi` as copies into a `$p` variable on each incoming edge and a copy out at the block's start (parallel
  copies: the swap problem cannot arise); `alloca` in the entry block an aligned `unsigned char` array (elsewhere, and
  dynamic ones, `__builtin_alloca_with_align`); `load`/`store` through a cast pointer (`volatile` kept);
  `getelementptr` as `(char *)base +` the offsets the data layout gives, constant parts folded; arithmetic at the wide
  unsigned type (wrapping), signed operations on the signed views; `icmp` signed or unsigned, `fcmp`'s ordered and
  unordered predicates by C's comparisons; casts by C's conversions, a `bitcast` between non-pointer types by
  `__builtin_memcpy` from a compound literal of the source type in a statement expression (gcc's C has no
  `__builtin_bit_cast`); an inline `asm` whose template is empty and which has no result (a compiler barrier, `asm
  volatile("" : : "rm"(x))`) as nothing, other inline assembly refused (`:inline-asm`); atomics (CP121 (c), since
  `std::thread` runs on musl's pthreads: until then plain operations, CP1) as gcc's `__atomic_*` builtins with the IR's
  orderings (`unordered` and `monotonic` `__ATOMIC_RELAXED` 0, `acquire` 2, `release` 3, `acq_rel` 4, `seq_cst` 5, written as
  numbers): `load atomic`/`store atomic` `__atomic_load_n`/`__atomic_store_n` on an integer of 1 to 16 bytes or a pointer
  (`volatile` kept in the pointer's type), on a `float` or a `double` the `_n` builtins on the integer of its size, the value
bitcast (cppi-deferred: the same lock-free operation gcc's generic builtins do on 4 and 8 bytes, and the form ci takes), the generic `__atomic_load`/`__atomic_store` through memory on an `x86_fp80` (`volatile` kept there too, and on the generic exchange and the compare-exchange loop, F4);
  `atomicrmw` `__atomic_exchange_n` (`xchg`; on a float or double the integer's, the generic `__atomic_exchange` on an `x86_fp80`) and `__atomic_fetch_add`, `_sub`,
  `_and`, `_or`, `_xor`, `_nand`, the others (`max`, `min`, `umax`, `umin`, `fadd`, `fsub`) a loop of the generic
  `__atomic_compare_exchange` on the old value (refreshed by a failed exchange; the first load an `_n` load where one takes the type), the rest refused (`:atomic`); `cmpxchg`
  `__atomic_compare_exchange_n` into the result's two fields (`weak` kept; the failure ordering as written, the success ordering the join of the two, because LLVM allows a failure ordering stronger than the success one and gcc's documentation does not, report 043's F3); the libatomic entry points clang calls for an atomic of another size (`__atomic_load`, `__atomic_store`, ..., `__sync_*`) keep their linker names as `g$` identifiers with an asm label, because gcc reads the plain names as its builtins (F1); `fence`
  `__atomic_thread_fence`, `syncscope("singlethread")` `__atomic_signal_fence` (an operation of that scope stays a
  thread-wide atomic: stronger, the same result); `unreachable` as `__builtin_trap()`.
- **Intrinsics** by a table: `memcpy`/`memmove`/`memset`, `lifetime.*` and the other hints (nothing), `expect`,
  `threadlocal.address`, `objectsize`, `is.constant`, `trap`, `va_start`/`va_end`/`va_copy` (`__builtin_va_*` on the
  `va_list` the IR allocated), `stacksave`/`stackrestore`, the `*.with.overflow` family (`__builtin_*_overflow`),
  `smax`/`smin`/`umax`/`umin`, `abs`, `ctpop`/`ctlz`/`cttz` (`i128` by halves), `bswap`, `fmuladd` (unfused, as clang's
  x86-64 code), `frexp` (`__builtin_frexp*` into the result's two fields), `x86.sse2.pause` (nothing),
  `eh.typeid.for` (a number per type_info), since llvmi `scmp`/`ucmp` (C23's three-way comparisons at `-O2`), `fshl`/`fshr` on
  8 to 64 bits, `lround`/`llround`/`lrint`/`llrint` (`__builtin_l*`), the math functions (`fabs`, `sqrt`, `floor`, ... as `__builtin_*`). Others
  are refused (`:intrinsic`); since LL6 also `uadd.sat`/`usub.sat`/`sadd.sat`/`ssub.sat` (the overflow builtins' result or the
  bound), `returnaddress`/`frameaddress` (`__builtin_return_address`, `__builtin_frame_address`), `llvm.coro.*` among the refused (`:coroutine`; clang's `-O0` pipeline runs CoroSplit, so the
  IR it writes holds none: the coroutine sample lowers and runs).
- **Debug information** (2026-11-04, with the reader's debug records and structured DI nodes, §1, §4, §5): a body's debug
  records (`dbg_value`, `dbg_declare`, `dbg_assign`, `dbg_label`, `dbg_declare_value`) and its instructions' metadata
  attachments (`:md`, `!dbg` among them) are dropped before it is lowered (`dbg-free`), and the DI nodes (`llvm/meta`) are
  not read: `-g` IR lowers to the C of its `-g0` build. No-ops rather than debug info of cppi's: the C forms' one channel
  for a position is `#line` (`c/directive`, doc/c/SPEC.md), which holds a line and not a variable's location, the variables
  the records describe are SSA values and allocas the lowering renames (`l$...`), and nothing downstream reads them (ci has
  no debugger; gcc's `-g` of the lowered C describes the C, not the C++). A debugger of cppi would take the `!dbg` lines as
  `#line` directives and the records as a table beside the C, from `dbg-free`'s place. Checked: the samples and the
  runtime's samples (16) built `-g` and `-g0` lower to the same C byte for byte but the coroutine sample's (clang's
  CoroSplit keeps more frame allocas at `-g`: the IR differs), and run alike; the essential list (CX10's
  `test/cpp/essential-lower.txt`) passes `bin/cppi lower-check` with `-g`.
- **Metadata as a value** (`!N`, `(! ...)`, a structured node `(!DILocation ...)`, `(!DIExpression ...)` ...: `md-head?`,
  a symbol beginning with `!`) is refused `:metadata`.
- **`callbr`** (asm goto): an empty template without outputs never jumps, so it is its fall-through edge (`:to`), a `br`;
  any other template is refused `:callbr` (cppi runs no assembly, and its indirect edges are the template's to take).
  **Windows EH**'s funclets (`catchswitch`, `catchpad`, `cleanuppad`, `catchret`, `cleanupret`) are refused `:windows-eh`:
  the target is x86-64 Linux (a Windows triple's data layout is refused `:datalayout` before).
- **Constants**: integers as `(lit unsigned N)`/`(lit unsigned-long N)` (an `i128` by shifts), doubles as their
  shortest decimal, floats `(lit float x)`, NaNs by their payload (`__builtin_nan("0x...")`, `__builtin_nans` for a
  signaling one, negated for the sign: constant expressions, also in static initializers), `x86_fp80` as the exact decimal of its 64-bit
  significand (`(lit long-double 1.25M)`); static initializers as `(init ...)` with address constants
  `(conv (* void) (+ (conv (* char) (addr g)) 16))`; a static thread-local has its definition only (C has no tentative
  definition of one).

## 8. Exceptions (CP7, the survey's §5.4)

Since CX7 the runtime of exceptions is libsupc++'s own code, lowered (§10): `__cxa_allocate_exception`, `__cxa_throw`,
`__cxa_begin_catch`, `__cxa_end_catch`, `__cxa_rethrow`, `std::exception_ptr` (`__cxa_init_primary_exception`,
`std::rethrow_exception`, dependent exceptions), `std::terminate` and its verbose handler, the `type_info` classes. Only
the two parts that need DWARF unwinding are replaced, by the hand-written pending-flag layer `arbace/cpp/rt/eh.c.ae`
(CP86 (c)): the unwinder (libgcc's `_Unwind_RaiseException`, `_Unwind_Resume`, `_Unwind_Resume_or_Rethrow`,
`_Unwind_DeleteException`) and the personality routine (`eh_personality.cc`'s `__gxx_personality_v0` and
`__cxa_call_unexpected`).

`cx$pending` is raised by the unwinder's entry points (which `__cxa_throw`, `__cxa_rethrow` and `std::rethrow_exception`
call) and by `cx$resume` (the `resume` instruction); each records the in-flight `_Unwind_Exception` and returns at once.
A `call` that may unwind (not `nounwind` at the call or the callee, not an intrinsic) is followed by `if (cx$pending)
return z;` (`z` the function's zero value): so `__cxa_throw` itself returns after `_Unwind_RaiseException`, before the
`std::terminate` that follows it in libsupc++; an `invoke` by `if (cx$pending) goto unwind; else goto normal;` (with the
edges' phi copies). A landing pad's `landingpad` computes its two fields: the in-flight `_Unwind_Exception`
(`cx$exception()`, what the IR passes to `__cxa_begin_catch`) and the selector: the first `catch` clause whose type_info
`cx$catches` (null: every exception) gives that type_info's number (the same `llvm.eh.typeid.for` gives); a `filter`
clause (a dynamic exception specification) gives -1 unless one of its types catches the exception (an empty one always:
the IR's `ehspec.unexpected` path calls `__cxa_call_unexpected`); else 0 for a `cleanup`, else the frame does not handle
the exception and returns with the flag still set; then the flag is cleared. `cx$catches` does for one clause what the
personality's search phase does (`get_adjusted_ptr`): the thrown object and type from the exception's header (a primary
exception's or, for a dependent one, its primary's; a foreign exception only matches `catch (...)`), the thrown pointer
dereferenced when the thrown type is a pointer (`__is_pointer_p`), then the clause's `std::type_info`'s own `__do_catch`
(virtual slot 4), and on a match the adjusted pointer stored in the header's `adjustedPtr`, where `__cxa_begin_catch`
reads it. The flag is lowered while `__do_catch` runs (it is lowered code, whose calls return at once while the flag is
set) and raised again after. An exception that leaves `main` calls `cx$uncaught`, which does what `__cxa_throw` does when
no handler is found: `__cxa_begin_catch` on it, then `std::terminate()` (libstdc++'s verbose handler: "terminate called
after throwing an instance of 'T'", `what()`, `abort()`, status 134).

**The search phase** (eh-search-1224; the user's decision of 2026-12-24, the design built as recommended, not ruled). The Itanium
ABI unwinds in two phases: `_Unwind_RaiseException` first asks each frame whether it takes the exception, and returns to
`__cxa_throw`, which terminates, when none does, before any cleanup has run. The frames of a lowered program cannot be walked,
so each keeps what the search asks it: `cx$top`, thread-local, is a list of scopes, the innermost first, each in the frame of
a function of C++'s personality that has a landing pad with a `catch` or a `filter`: the scope below it, and the table of the
clauses active, or null. The tables are constants of the module (`cx$clauses.N`: {1, TYPE} a catch, null for every type; {2, 0}
a filter and {3, TYPE} each of its types; {0, 0} the end). `arbace.cpp.lower/eh-scopes` writes them as IR's instructions, one
pass for both roads (the lowering to C and `arbace.kernel.llvm.emit`):

- the scope is linked at entry and unlinked before each return, before a `musttail` call, and at the returns the roads write
  themselves while the flag is set (the function's option `:cx/above`);
- a call that may unwind has its own landing pad's table active, stored before it only where the block's predecessors do not leave
  it so: a loop in a `try` stores nothing in the loop;
- after a `setjmp` (`setjmp-names`, called directly, by an `invoke` or through a file-scope pointer to one) the list is as the
  function had it: a `longjmp` leaves the frames above it linked. C that calls `setjmp` and comes in through C's own front end has
  no such line; no road links one with C++'s runtime.
- the list's address is asked once a function. In compiled Go it is the thread's block plus an offset (`ci.TLSAt`; before, a closure
  and a map a time, which `cx$pending` paid after every call too). Measured on a loaded host (ns an iteration, a call; a `try` round
  the loop; a `try` in the function called): gcc -O2 the same with and without; Go 112, 106, 182 without the scopes, 107, 113, 257
  with them, and 135, 137, 240 before both. So a call of a function that catches costs Go some 75 ns, its scope's stores.

`_Unwind_RaiseException`, `_Unwind_Resume_or_Rethrow` and `__cxa_call_unexpected`'s own throw walk the list with
`cx$catches`'s question (`cx$handled`); with no taker they return, as libgcc's do, and libsupc++ terminates at the throw. A
`noexcept` function's landing pad is a `catch` of everything that calls `std::terminate`, so it is a taker, and the frames
between it and the throw are left first, as under g++. The C library's callbacks start a list of their own where the layer has a
trampoline: a thread by the thread-local, an `atexit` or `quick_exit` handler by `cx$top` set to null and back. A module of another
personality (Rust's), or of none that links no C++ runtime, is as it was. Held by `test/core/kernel/llvm-rt-search.cpp` (23
cases at clang's -O0 and -O2: rethrows, nested tries, a throw from a handler and from a destructor, inlined callees, coroutines, a
thread, `atexit`, `longjmp`) and `llvm-rt-search-spec.cpp` (exception specifications), each against g++'s own lines.

What differs from g++'s program still: in a `noexcept` function, the objects made inside a `try` none of whose handlers takes the
exception are destroyed before `std::terminate`, as in clang's program (`try { D d; t (); } catch (char) { }`); g++'s destroys none of the
function's own. The function's other objects neither compiler's program destroys, nor ours (our own generator's did until eh-search-1224:
arbace.cpp.codegen's `live-cleanups`, test/cpp/codegen/noexcept-dead.cpp). The class is `uncaught-cleanups` when such a destructor
prints. A program links C++'s runtime or Rust's, so no exception crosses from one's frames to the other's; native code that calls lowered code (musl's `qsort`, `pthread_once`, an
`atexit` handler) does not test the flag, so an exception thrown through a native frame returns into it as if nothing were
thrown (the class `native-callback-throw`; the C library is native until C5's musl as C forms). Two native frames are
not such frames. Musl's thread start (CP120 (b)): the lowering renames the lowered code's `pthread_create` to the layer's
`cx$pthread_create`, which hands musl a trampoline (`cx$thread_start`, the routine and its argument in a `malloc`ed pair)
that calls the routine and then `cx$uncaught` when the flag is set, so an exception that leaves a `std::thread`'s callable
(libstdc++'s lowered `execute_native_thread_routine` returns with the flag set, its cleanups run) terminates as g++'s
build does, "terminate called after throwing ..." and status 134 (the runtime sample `thread-throw.cpp`). And the C
library's loop over the constructors: each `llvm.global_ctors` entry is a C `constructor` wrapper (`cx$ctor$N`) that calls the function and
then `cx$uncaught` when the flag is set, so a throw that leaves a dynamic initializer terminates there, before a later
constructor or `main` runs (review 007's finding 9). The wrappers of `llvm.global_ctors`, `llvm.global_dtors` and of a module's
globals in `.init_array` and `.fini_array` are one list (`arbace.cpp.lower/structors`), read by the lowering and by the direct
emission; C's builder puts every module's in the link's arrays by priority, and musl runs them (doc/core/BACKEND-PILOT.md §34.9).
A `thread_local` object's destructor is registered by the layer's `cx$cxa_thread_atexit`, whose trampoline asks the flag after
it. Until CX6 the
library itself was native and exceptions it threw unwound natively through the lowered frames (the classes
`library-throw` and `callback-throw`, gone with CX7).

## 9. The classes of the lowering check

Every file of `bin/cppi lower-check` that does not pass is in a class of `test/cpp/lower-known.edn` (NAME → class):

| class | what |
|---|---|
| `uncaught-cleanups` | a `noexcept` function's own cleanups that print, inside a `try` whose handlers do not take the exception, run before `std::terminate`, as in clang's program (§8) |
| `native-callback-throw` | an exception thrown through a native frame of the C library (§8) |
| a refusal's class (`inline-asm`, `vector`, `intrinsic`, `coroutine`, `datalayout`, `metadata`, `callbr`, `windows-eh`, ...) | the lowering refuses the construct |

Since CX7 the lowered program links the lowered runtime (§10), not libstdc++.so, and the testsuite's own library
(`util/`'s `testsuite_*.cc`) is lowered with it: clang compiles it to IR in each run, the lowering and gcc make
`WORK/libltestc++.a`. The original (CP83 (a): the same IR linked by clang) links the native libstdc++ and libtestc++.
The numbers are in the survey's "As built: CX6 (write-ahead)" and "As built: CX7 (write-ahead)".

## 10. The runtime (CX7)

`bin/cppi runtime-build [OUT]` (default `.tmp/cppi/runtime`; `bin/cppi lower-check` runs it when `OUT` has no library)
builds the runtime a lowered program links in place of libstdc++.so, from `test/cpp/runtime/units.edn`:

1. **Sources**: libsupc++ and libstdc++-v3/src of the pinned gcc 15.2.0 tarball (with `libiberty/cp-demangle.c`, which
   libsupc++ compiles as C, and `libgcc/unwind-pe.h`), extracted into `.tmp/cppi/gcc/`, its digest checked. The units are
   the members of the static `libstdc++.a` the build makes for this host's configuration (Makefile.am's lists: libsupc++,
   `src/c++98` ... `src/c++26`, the compatibility files of `libstdc++.la`, configure's links for the generic locale
   model, `os/generic`, the atomic builtins and `basic_file_stdio`) and those of `libstdc++exp` (the contracts and the
   Filesystem TS; not `std::stacktrace`, which needs libbacktrace). The configured headers are the host's
   (`/usr/include/c++/15.2.0`, Alpine's gcc 15.2.0, the same g++ and the test programs use). The build's two generated
   files (`tzdata.zi.h`, `bits/largefile-config.h`) are made from the tarball as its Makefiles make them; two units go
   through a wrapper of `test/cpp/runtime/shims/` (clang rejects `assert_fail.cc`'s `[[__noreturn__]]` on a later
   declaration; `random.cc`'s rdrand and rdseed use g++'s builtins). Not lowered (`:excluded`): `eh_personality.cc`
   (replaced, §8), `src/c++17/cow-string-inst.cc` (clang rejects it), `stacktrace.cc`.
2. **IR** by the oracle, `clang++ -O0 -S -emit-llvm` with each directory's `-std` and template flags and the per-file
   rules, from the tarball's root with `-ffile-prefix-map`s, so the IR names its sources by their paths in the tarball and
   does not depend on the checkout's place; the digests against `test/cpp/runtime/ir.sha256` (`--update` rewrites them).
3. **The forms' round trip** of each unit (§6: `clang -c` of the print equals `clang -c` of the IR), **the lowering**, gcc
   `-O0` (§7's flags) on the lowered C; the objects archived as `OUT/liblstdc++.a` (all but `exp/`) and
   `OUT/liblstdc++exp.a`, the pending-flag layer as `OUT/rt.o`. `OUT/results.tsv` and `OUT/summary.edn` record each unit's
   levels; every unit is to pass them all.

A lowered program links `rt.o -Wl,--start-group [libltestc++.a liblstdc++exp.a] liblstdc++.a -Wl,--end-group -lm` by gcc:
the C library (musl) and libgcc are native (C5 lowers musl), no libstdc++.so. What the lowered runtime does not have, by
the configuration: `std::random_device`'s rdrand and rdseed, `std::stacktrace`. Threads are musl's pthreads, natively: the
pending flag and the in-flight exception are per thread (CP103 (b)), a thread's start is the layer's trampoline (CP120 (b),
§8), and the atomics of the lowered library and programs are gcc's `__atomic_*` builtins (CP121 (c), §7): the refcounts of
`std::shared_ptr` and `std::exception_ptr`, the guards of function-local statics (`__cxa_guard_acquire`, libsupc++'s,
lowered) and `std::atomic` are shared state that works across threads (the runtime sample `atomics.cpp`).

## 11. The lowered program on ci and compiled (CX8)

Since CX8 the lowered C runs on C23's back end, ci (C5), and is compiled by cf2g (C6); gcc `-O0` stays the judge of the
lowering alone (`bin/cppi lower-check`, §9). `arbace.cpp.run` (`arbace/cpp/run.ae`):

- **The runtime as ci's library.** `bin/cppi runtime-ci [OUT]` reads the lowered C of each unit of the runtime
  (`OUT/units/NAME/lowered.c`, which `runtime-build` keeps since CX8) and of the pending-flag layer (`OUT/rt.c`) with repr/c, as
  ci reads any C file, into `OUT/ci/forms/NAME.ae`, and indexes what each unit defines and references (`OUT/ci/index.edn`,
  arbace.c.musl's `unit-defs` and `refs`); keyed by the runtime's key and the reader's sources (`OUT/ci/key`). About 3
  minutes, 61 MB.
- **Linking.** A program's lowered C is read and checked as a C file of ci's (arbace.c.run/read-unit, `-std=gnu23`), then linked
  as a static link pulls archive members, from the libraries in order: the corpus's own (the testsuite's `util/`, lowered and
  read in the run), the runtime, musl's forms (arbace.c.musl): for each name the program or a linked unit references and nothing
  linked defines, the first library defining it gives its unit, a strong definition before a weak one. The linked units are
  checked by ci's checker (once a process, shared by the programs a process builds) and built with the program into one node
  program (arbace.c.build, `__libc_start_main`'s start). A program with `<iostream>` links about 140 units (2 MB of nodes).
- **Atomics.** The lowering writes gcc's `__atomic_*` builtins (CP121 (c)), on a float or double the `_n` ones on its bits (§7). Since
  ci-atomics-1222 (the user, 2026-12-22: "real atomics reach C's builder") ci's read of the lowered C (the program's and the runtime's)
  takes them as C's own builtins: arbace.c.build's `atomic-call` makes each an atomic node (`ald` `ast` `armw` `acas` `fence`,
  doc/core/BACKEND-PILOT.md §31) with its order, which ci runs as the plain access (its threads switch at calls only) and an
  executable as the machine's atomic instruction. Until then the read defined them as -D macros of plain operations
  (`arbace.cpp.run/ci-atomics`, gone), so a native executable of the node program raced. The generic `__atomic_load`,
  `__atomic_store`, `__atomic_exchange` and `__atomic_compare_exchange` are C's builtins too (CS299 (b): 1, 2, 4 or 8 bytes moved as
  the unsigned integer of the size; another size, an `x86_fp80`'s, refused by name as libatomic's). An IR `i128` atomic, which
  `atomic-n?` writes as the `_n` builtins on `unsigned __int128`, is refused by C's builder by name ("on an object of type unsigned
  __int128"): gcc and clang call libatomic for 16 bytes, and no recorded program has one (the class `atomic-libatomic`, both
  refusals). The fixture: test/cpp/selftest/ci-atomics.sh, each builtin and each memory order and weak flag the lowering writes,
  with the order each node holds.
- **eval**: the node program run by `tools/cirun` (`bin/cppi run`, `bin/cppi check`); **AOT**: the node program translated by
  cf2g (`arbace.c.cf2g/translate`, about 4 MB of Go a program, the runtime's part included) and built by TamaGo's go in shards
  (`bin/cppi check --aot`).
- **va_arg.** A va_list passed on (to `vsnprintf`, `va_copy`, a lowered forwarder) works: the lowering passes the va_list itself
  (§7). A lowered function that reads its va_list does it as clang writes va_arg for x86-64 at `-O0`, inline, by the
  `__va_list_tag`'s fields: `gp_offset` and `fp_offset` say whether the next argument is in the register save area, else it is
  read at `overflow_arg_area`, which is advanced by its size rounded to 8. Since cppi-deferred the lowering writes the address of
  each field (a GEP into `%struct.__va_list_tag` by indices 0, K) as the macro `cx$va_fK(ap)`, which the lowered C defines as the
  field's address. ci's va_list is x86-64's `struct __va_list_tag[1]` since after-tag 276 (doc/c/SPEC.md §7.9): its `va_start`
  writes `gp_offset` 48 and `fp_offset` 176 (the registers used up) and the next 8-byte slot of the variadic arguments at
  `overflow_arg_area`, so clang's code takes the overflow path, which is ci's va_arg, and the fields' addresses serve ci as gcc.
  (Until then ci's va_list was one pointer to that slot, and ci's read defined the macros onto it: `gp_offset` and `fp_offset` the
  runtime layer's `cx$va_full`, `overflow_arg_area` the pointer's place, `reg_save_area` `cx$va_rs`.) One va_list serves both
  readers, so a va_list read inline and passed on, a `va_list` parameter and `va_copy` all work.
  Not covered: an argument of alignment 16 (`long double`, `__int128`), which clang aligns in the overflow area and ci does not
  slot so. The build's flags still name such functions and the judge classes a fault in one (`va-arg`); queue 191's DECISION (a)
  put ci's x86-64 va_list in C++'s next round: this is it, without a change to ci. libstdc++'s `__snprintf_lite` keeps its C
  override for ci (`test/cpp/runtime/ci/`, a library linked before the runtime).
- `long double` (`x86_fp80`) is 8 bytes in ci (CS35) while the lowering's structs carry the IR's 16-byte layout in their static
  assertions: until cppi-deferred a program whose types held one failed ci's check. Since then an `x86_fp80` member or element is
  held in its slot union (§7), whose layout is the IR's in ci too: the static assertions hold, and what is left of the class
  `long-double` is C's two differ shapes of a computation in long double (ci computes it as double).

## LL6: the lowering for ci (`*ci*`), the va_arg instruction, blockaddress

Since LL6 (doc/llvm/LLVM-CROP-SURVEY.md, "As built: LL6") `arbace.cpp.lower/*ci*` (false by default, C++'s lowering for gcc unchanged;
llvmi binds it true, `arbace.llvm.run`) writes the two places where the C for ci differs from the C for gcc:

- **va_list.** gcc's `__builtin_va_list` is SysV's `{ i32 gp_offset, i32 fp_offset, ptr overflow_arg_area, ptr reg_save_area }`,
  the IR's own, so clang's inline `va_arg` code reads it. ci's is a pointer to the next 8-byte slot of the caller's varargs area
  (doc/C23-SURVEY.md §7). For ci, `llvm.va_start` writes the SysV form with every register used (gp_offset 48, fp_offset 176),
  `overflow_arg_area` ci's slot pointer and `reg_save_area` null, so the inline code reads every argument from ci's area, slot after
  slot; `va_end` is nothing, `va_copy` a 24-byte copy; a call to libc's functions that take a `va_list` (`vprintf` ... `vwarnx`,
  `va-list-args`, a declared callee only) passes the `overflow_arg_area` as musl's `va_list`. A 16-byte-aligned argument (long double,
  `__int128`) is the one case where clang's code (aligning the area to 16) and ci's slots (8) disagree.
- **The va_arg instruction** (hand-written IR; clang lowers va_arg itself on x86-64): for ci the next slot of the
  `overflow_arg_area`, its size rounded to 8; for gcc C's `va_arg` on the IR's `va_list`.
- **stacksave and stackrestore.** For gcc nothing (gcc's alloca). For ci, a function that calls `llvm.stackrestore` takes its dynamic
  allocas from the heap on a chain of its own (`cx$dyn_alloc`), `stacksave` returns the chain's head, `stackrestore` frees back to it
  and every `ret` frees the rest (`cx$dyn_restore`, in llvmi's layer `arbace/llvm/rt/none.c.ae`), so a loop's VLAs do not exhaust
  ci's C stack (gcc's `vla-dealloc-1`).

Since small-tails (2026-11-21; doc/llvm/LLVM-CROP-SURVEY.md, "As built: small-tails") five more places, for ci alone:

- **The va_list's place.** An alloca whose address `llvm.va_start` or `llvm.va_copy` takes is at least x86-64's va_list, 24 bytes
  aligned 8 (lower-define's `:va-areas`), which ci's `va_start` above writes whole: IR written for lli's interpreter, with no target
  and `alloca ptr` as its va_list, runs as its frontend would have written it for x86-64.
- **x86_fp80's bits.** `bitcast x86_fp80 to i80` is the x87 encoding of the value ci holds, `bitcast i80 to x86_fp80` the encoding's
  value (`f80-bits`, `bits-f80`): since queue 671 the 10 bytes copied either way, exact, ci's long double being x87's extended in
  memory since queue 522 (crt's q80; until 671 both went through binary64, CS35's long double): a signbit, isnan or exponent test
  clang writes as such a bitcast reads the IR's bits.
- **x86_fp80's store** writes the IR's store size, 10 bytes, the x87 encoding (since queue 671 a `__builtin_memcpy` of the value's 10
  bytes; a volatile store stays ci's plain store, 16 bytes), so two stores of one value are equal byte for byte (a memcmp of the 10
  bytes) and a packed neighbour is not overrun; a scalar x86_fp80 global is its slot union, the IR's 16 bytes. (Until 671 the store
  wrote the value, then two zero bytes at 8, for CS35's 8-byte binary64 long double; on queue 522's q80 those cleared the sign and
  exponent of every stored x86_fp80: gcc's torture 20080502-1, 960513-1 and ieee/copysign2, synth's decl-type-specifiers.)
- **Target extension types** are their layout types, as llvm/lib/IR/Type.cpp's `getTargetTypeInfo` gives them (`spirv.*` and `dx.*` a
  pointer, `spirv.Type` its array, the paddings their bytes, `amdgcn.named.barrier` `<4 x i32>`, `wasm.funcref` a pointer); a void or
  scalable layout is refused `:type` as before.
- **Another data layout.** A module whose data layout is not x86-64's runs when it observes nothing the two lay out otherwise: every
  aggregate type it names the same size and offsets, every `getelementptr`'s stride the same, and, when the pointer widths differ, no
  pointer loaded or stored and no `ptrtoint` or `inttoptr` (`layout-neutral?` over `dl-layout`, LLVM 23's DataLayout rules); else
  `:datalayout`. Since llvm-silent-1224, it is also refused when the layout is big-endian (`E`), when it has a specification
  `dl-parse` does not take, or when an address space the module names has pointers other than 64 bits wide (a symbolic one,
  `addrspace("A")`, is resolved by the layout's `A`, `G` or `P`). `a:N` aligns a non-packed struct, and the last
  `target datalayout` is the module's, as LLParser keeps it. Taking a neutral module at all is Arbace's generosity, not
  LLVM's rule. Neither of LLVM's own tools runs a foreign layout on this target. lli 23.1.5 stops on every such module,
  llvm-dl-neutral.ll among them: "Can't create a MachineFunction using a Module with a Target-incompatible DataLayout". clang 23
  replaces the module's layout with its target's ("overriding the module target triple") and runs it by x86-64's: 1, 1, 1 and
  8 for llvm-dl-big.ll, -agg, -last and llvm-as-sym.ll, where LangRef and the pinned opt give 0, 8, 0 and 4 (main's
  references, lsil/.tmp/refs-llvm/results.txt).
  Each refusal names its reason (`layout-differs`), the data layout after it. A module with no `target datalayout` runs by the
  host's, x86-64's, as lli's JIT runs it (LangRef's default, i64:32, differs: lli's interpreter and opt follow it), unless its
  triple is not x86_64's: refused by name then (`missing-layout`, llvm-tri-i686.ll). The operand bundles taken are those that
  change nothing a run observes (deopt, funclet, the assume bundles, convergencectrl); every other is refused by name, kcfi
  among them (its check traps on a type mismatch, which neither road makes; llvm-bundle-kcfi.ll), and gc-live.
  An address space's pointer size and index width are asked by both roads whatever the layout, clang's own included
  (`space-differs`; llvm-composed-layout-1224: the lowering had asked them only of another layout, and never the index width).

For both: **blockaddress** is a token, `(void *)(unsigned long)N` with N distinct for each (function, block) of the module, and
**indirectbr** a `switch` over its destinations' tokens (`default` traps): LangRef lets a block's address only be compared, stored
and jumped to by its own function's `indirectbr`, and gcc's `&&label` is no file-scope constant, while clang hoists a computed goto's
table into a global.
