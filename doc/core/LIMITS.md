# What the core does not do

What a program meets on the core's roads that it would not meet with its language's own compiler: one table a language. The
detail and the reasons are in [SPEC.md](SPEC.md) at the section named; where this list and the SPEC differ, the SPEC and the
code win. Written from the text and the code of 2026-12-24 (main c7237d8fff), read again
the same day after some thirty branches (main 4f1f8e8847, limits-census-1224: the C and C++ rows it changed by programs, the arm64 row by the text). Speed and plans are not here.

**What happens** is one of four words:

- **refused**: the program, or the function, does not go through; the message names why. Nothing runs wrong.
- **stops**: it runs, and stops by name at the place (a trap, an errno, an exception).
- **other**: it runs and answers otherwise than the reference, by a choice that is written down.
- **unchecked**: it runs, and nothing says that this program is outside. Read these first.

**Held by**: the row, fixture or class file that fails if the limit moves; "none" when only the text says it.
**Ruled**: "user" and the date (2026, month-day). "user, batch 12-22" and "batch 12-23" are the two confirmations of all choices built
until then (doc/JOURNAL.md, 2026-12-22 19:50 and 21:28, 2026-12-23 22:1x UTC): the user confirmed the batch, not the row. "built" is
built as recommended and not ruled. "asked" is a question that lies with the user.

**The roads**: *ci* (node programs over crt), *evaluator* (the flat or managed unit interpreted), *image* (native code entered
from the evaluator), *executable* (a program of its own on Linux, amd64 or arm64), *flatc* (Go from the flat unit), *cgo* (idiomatic
Go from C), *c2r* (Rust from C), *LLVM direct* and *composed* (IR to the flat dialect, or to C), *compiled* (managed languages to Go).
An image leaves what it has no code for to the evaluator, so it has no limit of its own that changes an answer.

## 1. The first to know

All but the depth are **unchecked** or **other**: no message will tell you.

| limit | who meets it | see |
|---|---|---|
| Some Rust programs that rustc refuses are taken: some lifetimes (a coroutine's, a pointer's within another's binder), no "type annotations needed" | Rust | §4 |
| Some OCaml programs that ocamlc refuses are taken, most of them where it asks for an annotation | OCaml | §9 |
| Ten kinds of requirement answer yes or no wrongly | C++ | §3 |
| An index past an array's end panics in Go, where C reads the neighbour | C to Go | §2 |
| Two threads on one structure are not made safe | C to Rust | §2 |
| On the current seed's evaluator a `char` is taken for a number, and a `^long` parameter converts what the JVM refuses | Clojure | §8 |
| Recursion ends earlier: 262,144 frames of C, 10,000 nestings of a class file's methods, 10,000 calls in flight between languages | all | §2, §7, §16 |
| An unresumed continuation, a wasm exception, an MLIR tensor and a cycle across languages are never freed | OCaml, Wasm, MLIR, mixed | §9, §12, §13, §16 |

## 2. C

### On every road (ci reads and checks the program)

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| an object, structure or union of more than 2^63 - 1 bytes, an alignment past 2^28 or of no power of 2 | refused in gcc's words | c/SPEC §13.1 | test/c/refused/sizes.c | built |
| a structure's member without a type, `struct S { const x; }` | **unchecked**: an int, as C89 had it; gcc 15.2 refuses it from C99 on | none | none | built |
| `-pedantic-errors`: a program gcc refuses with it for a rule it otherwise warns of or passes: `"\x{41}"` (a delimited escape) before C2Y, `#embed` before C23, an identifier not in normalization form C or a character C23 takes in none, a discarded qualifier | **unchecked**: the program is taken and runs; only the few the preprocessor gives are refused (`__VA_ARGS__` as a parameter's name, tokens after `#ifdef X`). The dg judge's reads give the others | c/SPEC §11.2 | the three known files with `:why` (test/repr/c/pp-check-known.edn), for the token check | user 12-25 (a limit) |
| inline assembly with a template; an empty one is in | refused: "inline assembly (SPEC §14)" | c/SPEC §14 | class `by-design` | user 12-21 (empty ones) |
| `<immintrin.h>`'s `_mm_rcp_ps`, `_mm_rsqrt_ps`, `_mm256_rsqrt_ps` (a processor's own table) | declared only: a call is refused, or stops: "undefined function _mm_rsqrt_ps"; other names not in c/include are not declared | c/SPEC §14 | class `intrinsics-declared` | batch 12-22 |
| C23's `roundeven`, `roundevenf`, `roundevenl` of a value that is no constant | ci stops at the call, "undefined function roundeven"; an executable's link refuses it by name, as gcc's does here: musl 1.2.6 neither declares nor defines it (gcc has it in line only with `-msse4.1`); a constant is folded | c/SPEC §7.9 | the link | built (gcc's answer) |
| `scalar_storage_order` big-endian, attribute or pragma | refused by name | c/SPEC §7.9, §14 | class `scalar-storage-order` | user 12-22 |
| `ms_abi` and other calling conventions; address spaces; `weakref`, `ifunc`; `#pragma weak`, `redefine_extname`; options that change the layout | refused by name | c/SPEC §5.6, §14 | classes `by-design`, `abi`, `refused-option` | batch 12-22 |
| `__bf16`, `_Float128x` arithmetic; integers of complex type past what gcc's tests use | refused by name | c/SPEC §14 | classes `by-design`, `complex-int` | batch 12-22 |
| a builtin ci lacks | refused: "not implemented by ci" | c/SPEC §14 | class `missing-builtin` | built |
| a variable length array inside a structure works (CS106), the members after it too, an anonymous member's among them (c-vla-anon-1225; before it, laid over the array in silence); not such a member's offset asked in a nested function, a parameter of such a structure type, or a bit-field after one that no anonymous member holds (refused from c-vla-bits-1225; before it, laid over the array in silence) | refused: "the offset of a member after one of variable size", "a parameter's place", "a bit-field after a member of variable size" | c/SPEC §6.2 | class `vla` | batch 12-22 |
| in a structure with a variable length array, a member after the array asked through an array's name (`v->l`; `v[0].l` works) or of a statement expression's value (`({ ...; u; }).t`) | refused: "the offset of a member after one of variable size" | c/SPEC §6.2 | none | user 12-25 (a limit) |
| `__builtin_apply` and `__builtin_apply_args` with an aggregate, a wide or a `long double`; file-scope assembly with data or relocations | refused: "(not built)" | c/SPEC §14 | none | built |
| rounding other than to nearest: `fesetround`, `fesetenv`, `feupdateenv` | answers -1 and changes nothing (an executable has all four) | c/SPEC §12.2 | test/c/run/fesetround-refused.c | user (CS34 (a)) |
| the order of operands in an expression gcc rewrites first, by a rewrite our model lacks | other: an order C leaves open, the same on every road. The rewrites known are modelled. The last fresh random rows had 5 of 2,084 with products by constants and 2 of 2,178 of the other integer kinds in another order, 0 of 1,100 with pointers and casts; the seven are cured. A reader's 3,500 fresh rows after them had one, cured, and 1,200 of an earlier set four, of which three stay: a product by a factor that has a constant factor of its own, cut to a narrower type (`(f () * g - 4) * (8 - h * 4)`, gcc reads h first), and a sum of two scaled pointer differences with a condition in one, `~(~g + (7 ^ f ()))` cut to a narrower type, and a doubled operand under a cast of its own on the right of a product cut again, `(f () + g) * (unsigned) (h * 2)`. Named and not modelled: more than 256 operands in one expression, a variable array's length in a function's parameter, the place of a compound assignment gcc reads twice (`p[f ()] += g`, f moving p). A `typeof` of a variably modified type may call its sizes once more than gcc: `typeof (*(int (*)[f ()]) 0) p, q`, `typedef typeof (int[f ()]) B, C`, and one with another such `typeof` inside a later declarator's size | c/SPEC §13.3 | test/core/diff/order_rest.py; test/c/run/order-rest.c, order-rest-shapes.c | user 12-24 |
| `longjmp` into a function that returned | stops: "longjmp to a frame that returned" | c/SPEC §13.2 | class `longjmp-returned` | batch 12-22 |
| `-ftrapv`: an overflow in an expression that gcc folds even at -O0 (`i + one - one`, `-(-m)`, `(i + one) * 0`, `(unsigned char) (i + one)`); a GNU vector's lanes, `abs` | other: ends by abort as the source says it, where gcc's code no longer has the operation; the lanes and `abs` are not checked, and gcc's answer to them is not measured. Every other signed `+`, `-`, `*` that overflows ends as gcc's (134) | c/SPEC §13.2 | none (what is checked: test/c/ftrapv/rows.tsv) | user 12-24 (the option) |
| other undefined behaviour: uninitialized objects, bounds, races, `i++ + i++` | **unchecked**: ci's memory decides; the checked mode reports bad addresses | c/SPEC §13.2 | class `ub` | batch 12-22 |
| arithmetic of two NaN constants in cgo and c2r | other: the default NaN, gcc gives the first operand's payload (ci gives gcc's) | §61 | none | built |

### By road

| road | limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|---|
| ci, evaluator, image | recursion past 262,144 frames (ci alone 1<<20 until its own bound moves) | stops: "stack overflow", status 139 | pilot §33 | test/core/kernel/native-depth.c | user 12-22 |
| evaluator | deep recursion with nested loops around the call | Go's fatal error, status 2, from about 126,000 to 247,000 frames | pilot §33 | none | built |
| ci, evaluator, image | the system is crt's: some calls, flags and process relations of Linux it does not model | stops with an errno, or by name; each written down | c/SPEC §12.1 | test/c/run | batch 12-23, some built |
| ci, evaluator, image | sockets, `epoll`, `eventfd`, `memfd_create`; `close_range`'s `CLOSE_RANGE_UNSHARE` beside other threads | the call answers -1 with ENOSYS | c/SPEC §12.1 | the generator's family `absent` (test/core/diff) | built |
| ci, evaluator, image | signals ignored or blocked by whoever starts the program | other: not taken over | c/SPEC §12.1 | none | built |
| ci, evaluator, image, a64i | a write that waits on a full pipe after the program set `O_NONBLOCK` and cleared it, or after a child started, where crt cannot write by `pwritev2`'s `RWF_NOWAIT` (a host that is not Linux; a file without `FMODE_NOWAIT`, a terminal), or whose host file Go's poller does not hold (a descriptor the process inherited blocking: spawn's `os.NewFile`; its write then waits in the host's kernel as before), or whose buffer runs into a hole (faultWrite's host write); on a64i also a signal that is neither a timer's nor a child's end, and a wait while other threads run | **unchecked**: no signal ends the wait (Linux: EINTR, or the handler's restart). Since crt-dir-share-1225 a pipe's or socket's write waits on Go's poller and a signal ends it (EINTR, or its count when bytes moved), and a64i's timers end a host wait too (crt's Look) | c/SPEC §12.1 | test/c/run/pipe-full-intr.c, test/asm/a64i/linux-pipe-full-intr.s (the cured part), test/c/run/pipe-inherit-write.c (the inherited descriptor waits) | built |
| ci, evaluator, image | `futex`'s priority-inheriting operations (`FUTEX_LOCK_PI` and its kin) | stops with ENOSYS, where Linux takes the lock or answers EPERM | c/SPEC §12.1 | none | built |
| ci, evaluator, image | `preadv2`'s `RWF_NOWAIT` on a pipe | stops with EOPNOTSUPP, where Linux answers EAGAIN or the bytes | c/SPEC §12.1 | none | built |
| ci, evaluator, image | `open` with the access mode 3 (ioctl only) | stops with EINVAL, where Linux opens | c/SPEC §12.1 | none | built |
| ci, evaluator, image | `mremap`'s `MREMAP_FIXED` and `MREMAP_DONTUNMAP`; `arch_prctl`'s `ARCH_SET_GS` and `ARCH_GET_GS` | stops with EINVAL | c/SPEC §12.1 | none | built |
| ci, evaluator, image | `F_SETOWN` | other: the owner is kept for `F_GETOWN`, any number taken (Linux: ESRCH for no such process); no `SIGIO` is sent | c/SPEC §12.1 | test/c/run/calls-more.c | built |
| ci, evaluator, image | `statx` | stops with ENOSYS; musl and Go fall back to `fstatat` | c/SPEC §12.1 | none | built |
| a64i, rv64i | `close_range` and `copy_file_range` (crt's on ci) | stop with ENOSYS: the machines' own descriptors (epoll, eventfd) would outlive `close_range`; Go's `io.Copy` falls back to read and write | doc/asm/ARM64-SURVEY.md | none | built |
| a64i, rv64i | `rt_sigqueueinfo` and `rt_tgsigqueueinfo` (crt's on ci); on rv64i `rt_sigsuspend` and `rt_sigtimedwait` too | stop with ENOSYS: the machines hold their own signals | doc/asm/ARM64-SURVEY.md | none | built |
| a64i | a wait for a signal (`rt_sigsuspend`, `rt_sigtimedwait` with no timeout) nothing can end: one thread (the others ended), no timer, no child running, no host signal watched | other: the program ends, 134 with crt's words, where Linux waits for a signal from outside | doc/asm/ARM64-SURVEY.md | none | built |
| rv64i | `SIGCHLD` at a child's end (a64i's since crt-dirfd-1225, test/asm/a64i/linux-sigchld.s) | other: never sent; a handler of it does not run, a child is never reaped by `SIG_IGN` | doc/asm/RISCV64-SURVEY.md | none | built |
| a64i | `SIGCHLD` beyond a child's end and its reap (crt-sigchld-1225, test/asm/a64i/linux-sigchld-exec.s and linux-sigchld-thread.s: no signal lost, `SIG_IGN` and `SA_NOCLDWAIT` reap, the thread that does not block it or waits for it in `rt_sigtimedwait` takes it, its handler ends `nanosleep`, `ppoll`, a timed futex and a read) | other: a child's end ends a wait only by the mask of the thread that last called `rt_sigaction` of SIGCHLD or `rt_sigprocmask`: a wait under a mask of its own (`ppoll`'s, `pselect6`'s) is woken or not by the thread's mask, not by that one, and another thread's wait that blocks SIGCHLD ends with EINTR; with every thread blocking it and none in `rt_sigtimedwait` it is pending in the thread that looked, which another thread's `rt_sigpending` does not show | doc/asm/ARM64-SURVEY.md | none | built |
| x86i | `clone`, `fork`, `vfork`, `execve` and `clone3` | stop with ENOSYS: one thread and no child, so no `SIGCHLD` ever | doc/asm/AMD64-SURVEY.md | none | built |
| ci, x86i, a64i, rv64i | a buffer the program's memory does not hold whole (emu's `within`, crt's) | other: after a pipe's read EFAULT the next read gives only the bytes held back; `readv` of a good and a bad iovec gives 10 (Linux: EFAULT); `/dev/null` written from a bad pointer and `/dev/zero` read across the end are EFAULT (Linux: the count); a pipe's read of 5,000 with 4,500 writable is EFAULT (Linux: 4,096) | c/SPEC §12.1 | none | built |
| ci, evaluator, image, x86i, a64i, rv64i | an access to a shared file mapping that the host answers with SIGBUS and crt did not foresee: another process cut the file shorter, or the file system has no room for a page first stored to | stops: Go's own fault, status 2 ("unexpected fault address"), where Linux raises the program's SIGBUS. The program's own `ftruncate`, `truncate` and `O_TRUNC` are foreseen: SIGBUS, `BUS_ADRERR` (emu-host-map-1225) | c/SPEC §12.1, doc/asm/ARM64-SURVEY.md | none | built |
| a64i, x86i | on a shared file mapping, between two processes at once: arm64's 16-byte atomics (`casp` and `ldxp`/`stxp` of two 8-byte registers) and one across two aligned 8-byte words; x86i's `lock` instructions and `xchg` (x86i has no child: two runs started apart) | **unchecked**: updates may be lost. Those of 1 to 8 bytes within such a word are the host's compare-and-swap on a64i and rv64i (test/asm/a64i/linux-shared-atomic.s, rv64i's), by value: a store-exclusive after another process changed the value and changed it back succeeds (ABA), where a CPU's fails | doc/asm/ARM64-SURVEY.md | none | user 12-25 (a limit) |
| x86i, a64i, rv64i | `mremap` that grows or moves a mapping, `MREMAP_MAYMOVE` or not | the call answers ENOMEM (its own size and a smaller one are done in place, as Linux's); ci grows and moves | doc/asm/ARM64-SURVEY.md | none | built |
| ci, evaluator, image, x86i, a64i, rv64i | `madvise`'s `MADV_DONTNEED` and `MADV_REMOVE` of the program's static data; the memory-failure and the guard advices | the call answers EOPNOTSUPP: its first bytes are not kept | c/SPEC §12.1 | test/c/run/crt-refused.c | built |
| a64i, rv64i | a `futex` wait on a shared file mapping, woken by another process | other: never woken, only its timeout ends it (Linux: 0 at the wake) | doc/asm/ARM64-SURVEY.md | none | user 12-25 (a limit) |
| x86i, a64i | the lockstep with the CPU (`trace`) and a shared file mapping | not judged: the emulator runs on a copy of the file's bytes, for the CPU's own stores are in the file, and its output says so ("N shared file mappings copied, not judged"); test/asm/x86i/linux-host-map.s and a64i's judge it without the lockstep | doc/asm/ARM64-SURVEY.md | none | built |
| crt and the emulators under TamaGo (no host mapping) | a shared mapping of a file open for reading and writing | the call answers ENODEV; of one open for reading alone, a copy that does not show the file's later changes | c/SPEC §12.1 | none | built |
| ci, evaluator, image, a64i, rv64i | a child the program started before its `execve` | other: not the new image's, whose `wait4` answers ECHILD (Linux: the children stay the process's) | c/SPEC §12.1 | none | built |
| ci, evaluator, image, a64i, rv64i | a directory open in a parent and a child process (fork's, or kept over an `execve`) where crt's host is not Linux (no host `getdents64`: `hostDents`), and the program's own `/proc/self/fd` and `fdinfo` on any host | other: its position is not shared: crt lists such a directory whole at its first `getdents64`, so entries are read twice or lost without a word (Linux shares the position). On a Linux host the position is the host description's since crt-dir-share-1225: crt reads by the host's `getdents64` and `lseek`, and a child that has the description goes on where the other left off | c/SPEC §12.1 | test/c/run/dir-shared.c, test/asm/a64i/linux-dir-share.s (the Linux host's) | built |
| ci, evaluator, image | `O_NONBLOCK` set by a child process on a description it shares | other: the parent does not see it (crt keeps the flag of its own, as its `F_GETFL` and reads answer) | c/SPEC §12.1 | none | built |
| executable | `pthread_cancel`; an atomic object of a size libatomic serves; a thread-local aligned past a page, with threads | refused by name | pilot §29.2, §31 | test/core/exe/cancel.c | batch 12-22 |
| executable | decimal floating point | refused: "a decimal type's (crt's)" | pilot §29.3 | none | batch 12-22 |
| executable, a unit linked alone | a 128-bit integer (`__int128`, a wide `_BitInt`) converted to `double` or `float` | refused: "num.conv (w2f): a conversion of s128 to a double (crt's rounding)"; a unit in the image steps to crt there and is right | pilot §16.11, CR12-P18 | none | built |
| evaluator, executable | flags and signs of NaN at the corners (a signaling NaN compared or copied, 0/0 on arm64) | other, one line each beside gcc's | §12.4 | test/core/exe/limits.c, `limits.gcc` | built |
| executable | more than 48 MiB of code or 64 MiB of read-only data; a processor without SSE3 | refused, or stops at the start | pilot §29 | none | built |
| executable | an overflowed stack | other: SIGSEGV with `si_addr` 0; the depth is `RLIMIT_STACK`'s, at most 8 MiB | pilot §29.1 | none | batch 12-22 |
| cgo | an index out of a Go array's bounds, a loop past the end | other: Go panics | §14 | class `cgo-bounds` | user 12-16 |
| cgo, c2r | a program that asks for the floating exceptions (`fetestexcept`, `fegetenv`, ...) | refused: "the program asks for the floating exceptions" | §12.4 | class `c2r-symbol` | user 12-24 (c2r keeps it) |
| cgo | `goto *` to a value that is no taken label | other: panics | §14 | class `cgo-goto-no-label` | batch 12-22 |
| cgo | setjmp, some variable length arrays, thread-local objects and about 150 shapes more | none: the function is printed in its machine form, by name, and answers the same | §14.15 | test/core/kernel/cgo-census.edn | batch 12-22 |
| c2r | `setjmp`: so Lua and every interpreter built on it | refused `c2r-setjmp` | §15.2, §61 | class `c2r-setjmp` | user (K2-Q4 (a)) |
| c2r | assembly whose operands cannot go by address; `__builtin_frame_address` and kin | refused `c2r-asm`, `c2r-frame` | §15.2 | test/core/kernel/c2r-asm-refusals.c | user (K2-Q4 (a)) |
| c2r | `_Float128`, decimals, `_BitInt`; long double or complex passed to a C function | refused `c2r-wide` | §15.13 | test/core/kernel/c2r-ldouble-refusals.c | user (K2-Q4 (a)) |
| c2r | an array of two variable lengths, one in a structure or a typedef; a `va_list` in a structure or a static | refused `c2r-vla`, `c2r-va` | §15.13, §15.16 | test/core/kernel/c2r-vla-refusals.c, `c2r-va-refusals.c` | batch 12-22 |
| c2r | a nested function that needs a frame of its own a call, or jumps out | refused `c2r-nested`, `c2r-escape` | §15.3 | the classes | user 12-21 |
| c2r | the program defines `abort`, `raise`, `malloc` or `free` | refused `c2r-reserved` | §15.3 | the class | user 12-21 |
| c2r | an alias of an object, a weak object, `.preinit_array`, `.ctors` | refused `c2r-symbol`, "not yet" | §15.15, §15.22 | test/core/kernel/c2r-ctor-refusals.c | user 12-21, built |
| c2r | two threads on one structure | **unchecked**: Rust's rules for shared memory are not met | §15.27 | none | user 12-23 |
| c2r | an object of thread storage (`_Thread_local`) | refused: "the object of thread storage" | §15.27 | test/core/kernel/c2r-tls-refusals.c | built |
| c2r | a volatile member of a packed structure, misaligned | right as measured, not promised: one access by the pinned rustc on x86-64, as gcc's; Rust gives no promise of it | §12.11 | test/core/kernel/object-volatile-packed.c (the oracle tier) | user 12-24 (told: no wrong answer found) |
| c2r | an address printed; the last bit of `cbrt`, the sign of `fmin(0, -0)` | other: Rust's own | §15.4 | class `c2r-address` | batch 12-22 |

**The kernel's C** (c2r objects): as above, and the kernel profile has no heap, so `alloca` and variable length arrays are refused
("the kernel profile has no heap"); an "is never written" fact is gcc -O1's (K3-D27, user 12-22, §15.22). Which of a kernel's objects go
through is counted in §15.19 and after.

The rest: 24 classes in test/c/divergences.edn, 27 in
test/core/c2r-divergences.edn, 12 in test/core/cgo-divergences.edn.

## 3. C++

Both roads (LLVM direct and composed) and the front end; the C limits hold too.

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| a class of more than 2^63 - 1 bytes, an alignment past 2^28 or of no power of 2 | refused, as g++ 15.2; a class template's specialization's alignment where the class is needed complete | doc/cpp/SPEC.md §15 | test/cpp/selftest/static-asserts/sizes-past.cpp | built |
| the size of a class with bit-fields of 2^60 bytes or more, and of a class template's specialization past 2^63 - 1 bytes | the checker says nothing, the code generator refuses it; it refuses the second where a pointer alone names it too, which g++ takes | doc/cpp/SPEC.md §15 | none | built |
| an array of more than 2^63 - 1 bytes (`int x[M / 4 + 1]`) | the checker says nothing; `sizeof(char[2][M])` ends it with an arithmetic error | doc/cpp/SPEC.md §15 | none | built |
| wrong programs g++ refuses: a private base's use, an abstract class's object, a scoped enumeration used as an int, and other diagnoses outside the build's list | **unchecked** in a build, unless the code generator refuses them itself; `bin/repr-cpp check` tells | doc/cpp/SPEC.md §15.1 | test/cpp/selftest/road-check.sh (what is refused) | built |
| a wrong program that the code generator itself does not refuse (a private member used, `override` that overrides nothing, a false `static_assert` the generator leaves undecided) | **built without a message**: a build asks the checker only with `CPP_GEN_CHECK=1` (31 % more processor time over four programs with large headers) | doc/cpp/SPEC.md §15.1 | test/cpp/selftest/road-check.sh | user 12-25 |
| a wrong program inside a place that the checker gives up on (a lambda whose init-capture is a pack) | **unchecked** in a build with `CPP_GEN_CHECK=1`, which says so: `NOT ALL CHECKED`, the count, the first place | doc/cpp/SPEC.md §15.1 | test/cpp/selftest/road-check.sh | built |
| an overrider's other return type (`long f()` over `virtual int f()`) in a class template, an explicit specialization or a class local to a function template | **unchecked** in a build and by the checker; g++ and clang++ refuse it | doc/cpp/SPEC.md §15.1 | none | built |
| `bin/repr-cpp check` refuses right programs: 8 of 136 samples without a header (37 of 139 on main `feb96a3116`); those with headers not counted again | a false error, loud; no build uses those diagnoses | doc/cpp/SPEC.md §15.1 | none | built |
| an exception thrown out of a `noexcept` function | other: the function's objects made inside a `try` that does not take the exception are destroyed before `std::terminate`, as in clang's program; g++'s destroys only those of the functions below it | doc/llvm/LOWER.md §8 | class `uncaught-cleanups` | built |
| a static member or variable template's `const` object whose initializer is no constant, and calls a function that argument-dependent lookup finds, with a better overload declared after the first use | other, silently: the later overload; g++ and clang++ take the one declared before the use (for an object not `const`, g++ the earlier, clang++ and we the later) | doc/cpp/SPEC.md §15 | none | built |
| a template that uses a name of an enclosing namespace, `k` of the global one, where a type `k` of the template's own namespace is declared only after it | **other, silently**: the later type is taken; g++ and clang++ take the one seen where the template is written. A program with both names alone is affected | doc/cpp/SPEC.md §15 | none | built |
| a parameter's type that asks for the type of a call which only argument-dependent lookup at the instantiation finds, `ic<decltype(adl2(dv<T>()))::value> *` | refused by name (mangle) | doc/cpp/SPEC.md §15 | none | built |
| an explicit specialization of a function template, called with an argument that only an earlier declaration of the template defaults, where a later declaration has none | refused by name (overload) | doc/cpp/SPEC.md §15 | none | built |
| a function template whose only parameter is a template template parameter with a default, called without `<>` | refused by name (overload) | doc/cpp/SPEC.md §15 | none | built |
| a requirement that deduces a class by a written guide which the generator cannot decide, `requires { ranges::subrange(declval<int(&)[3]>()); }` | **other, silently**: false; g++ and clang++ say true. An object of the class itself, `ranges::subrange s(a);`, is made rightly (test/cpp/selftest/silent/hdr-ranges-ctad) | doc/cpp/SPEC.md §15 | none | built |
| an object of a class initialized from a value whose conversion function gives a class derived from it, `struct D : X`, `operator D()`, `X b(v)` | refused by name; g++ converts and copies the base | doc/cpp/CODEGEN.md | none | built |
| `X x{y}` through y's `explicit operator X()` when X has constructors | refused by name; g++ calls the conversion | doc/cpp/CODEGEN.md | none | built |
| an exception specification that depends on a template's parameter, inside a function type of the template's signature: `template <class T> auto b(T) -> void (*)() noexcept(T::v)` with no `T::v` | **other, silently**: the candidate stays; g++ drops it. As a parameter's type it is refused by name | doc/cpp/SPEC.md §15 | none | built |
| `-ftrapv` | our generator's code ends by abort (134), as g++'s; what gcc folds at -O0, vectors and `abs` as in C (§2). A GNU complex integer is refused, with the option or without; a program ours refuses and clang takes ends at clang's trap, not an abort | doc/cpp/SPEC.md §15.1, c/SPEC §13.2 | test/cpp/ftrapv/rows.tsv, refused.tsv | user 12-24 (the option) |
| an exception thrown through a C library function (`qsort`'s comparator) | other: caught, after `qsort` has made all its comparisons (`call_once` and thread keys alike); g++'s program ends in `std::terminate` | pilot §34.8 | class `native-callback-throw` | batch 12-23 |
| a virtual call in a demanded constant; a member template of a member template's partial specialization, defined outside; template arguments of a class that holds a union or a pointer to a function; a template argument that reads a scalar through a reference, `il<cr>` of `const int &cr = ci;` | refused by name | §51 | none | built |
| `[=] { (void)k; }` of a constant k captures it: the closure's size is 4; g++ and the standard say 1, clang++ 4 | other | §51 | none | built |
| a type trait of a class that is incomplete there, `static_assert(__is_trivially_copyable(A))` before A's definition | **unchecked**: judged by the later definition; g++ and clang++ refuse | "The generator judges what must be a constant expression" | none | built |
| an array bound or a case label that is an object of a class, `int a[Lit(3)]`, `case Lit(2):` | refused by name where g++ and clang++ convert it | "The generator judges what must be a constant expression" | none | built |
| the checker's: `int o(int); static int o(int);`, declared extern and later static | **unchecked**: taken | §51 | none | built |
| the checker's: `void (*p)(int, char) = &f<int>;` of a function template with a parameter pack that the target extends | refused; g++ takes it, and the code generator does | §51 | none | built |
| the checker's: `decltype(T::k)` of a private static data member `k` in a function template's signature | **unchecked**: taken as well-formed; a partial specialization's arguments are judged, and the code generator judges both | doc/cpp/SPEC.md §15.1 | none | built |
| an explicit specialization defined twice, its arguments once deduced and once written (`template <> int S::n(int) {}`, `template <> int S::n<int>(int) {}`) | **unchecked**: taken by the checker, the code generator takes any two | doc/cpp/SPEC.md §15.1 | none | built |
| the checker's: `int (*p)(int) noexcept = M::g;` of a static member set with a template, without `&` | refused; both compilers take it, and `&M::g` is taken here | doc/cpp/SPEC.md §15.1 | none | built |
| the checker's: `int m(int); int m(long);` called with an object of `operator int` | refused, "ambiguous call", though right; a build does not refuse it. Two sequences by one conversion function are not ranked by the conversion after it ([over.ics.rank]/3.3: `ics`'s `(checking?) {:rank 3}`); the code generator ranks them | doc/cpp/SPEC.md §15.1 | none | built |
| the checker's: a satisfaction that depends on itself where a function that is no template matches exactly, or an argument does not convert to a parameter that is not dependent | not satisfied, without the error: the compilers ask no constraint there; an error of the constraint's that they would still give is missed | doc/cpp/SPEC.md §15.1 | checker-right/asked-self-undecided | built |
| the checker's: an error in a needed noexcept-specifier of a template or a class template's member, `noexcept(T::nope)` | reported when a function that is no constexpr one is called or `&f<E>` taken; **unchecked**, taken though both compilers refuse it: for `T` = `int` (no class) everywhere; `void (*p)(E) = f;`, `&S<E>::m`; a constructor's, a destructor's, a constexpr function's; `template struct S<E>;`, `template void f(E);`, `template <> void f(E) {}`; a virtual member or destructor of a class whose object is made; `N` of `noexcept(N)` deduced from it, `n<E>(m<E>)`; a function type's as a template argument | doc/cpp/SPEC.md §15.1 | none | built |
| the checker's: a false `static_assert` in a class template that only a losing candidate's noexcept-specifier instantiates (`f(T, long) noexcept(Bad<T>::v)` beside `f(T, int)`) | refused; both compilers take it | doc/cpp/SPEC.md §15.1 | none | built |
| the checker's: a call in a requirement of a generic lambda outside a template, `[](auto e) { return requires { foo(e); }; }` with no `foo` anywhere | refused; both compilers answer no | doc/cpp/SPEC.md §15.1 | none | built |
| the checker's: `decltype(g<sizeof...(as)>())` with `as` a function parameter pack (`g` with a `static_assert` over its number), and a losing candidate's parameter `decltype(h(T())) = 0` where the body of `auto h` has an error | refused; both compilers take it | doc/cpp/SPEC.md §15.1 | none | built |
| the checker's: an unevaluated call of a function that returns `M<T>` or `M<T> *`, a member of `M<T>` in error, and an unevaluated `M<T>()` whose destructor's body has an error | refused: the class or the body is instantiated; both compilers instantiate neither | doc/cpp/SPEC.md §15.1 | none | built |
| the checker with the constraints' atoms counted (test/cpp/selftest/constraint-atoms-count with `CPP_GEN_CHECK=1`) | does not end (stopped after 8 minutes at 1.8 GB): the checker keeps no judgement of a constraint that the generator keeps | doc/cpp/SPEC.md §15.1 | none | built |
| bit-fields in an `ms_struct` class | refused by name | doc/cpp/SPEC.md §15 | test/cpp/selftest/silent | built |
| a class template's static member template: its partial or explicit specialization outside the class (`template <> template <> int X<int>::d<int> = 3;`), its definition when it is a member class's (`int X<T>::Y::d = 1;`) | refused by name | §51 | none | cpp-loud-1224 |
| an enumerator of an unscoped member enumeration asked of a specialization that was instantiated before the enumeration's definition outside the class template | taken; both compilers refuse it | §51 | none | cpp-macro-heads-1225 |
| a member class whose base is a member template defined only further on (its base is asked for with the class) | refused by name | §51 | none | cpp-macro-heads-1225 |
| an explicit specialization of a member template of one specialization, `template <> template <> struct Q<int>::M<char> {...};`, `template <> template <class U> struct Q<int>::M {...};` | refused by name | §51 | none | built |
| a static data member of a member class of an explicit specialization, defined outside, `int Q<int>::C::s = 5;` | refused by name; its functions are taken | §51 | none | built |
| a base by an alias template that does not use its parameter, `struct D : Al<T>` of `template <class> using Al = B<int>;` | searched by unqualified names, as clang++ and CWG 1558's direction; g++ takes it for a dependent base | doc/cpp/CODEGEN.md | none | built |
| a call of an object whose operator() takes the arguments by standard conversions, a surrogate call function (a conversion to a pointer to function) one of them by a better one: `operator()(long)` beside `operator int (*)(int)()`, `f(1)` | the member called, as g++ 15.2; ambiguous by the standard and to clang++ | §51 | test/cpp/selftest/silent/surrogate-or-member | built |
| a noexcept-specifier of a class's member function asking a template about the class, `void f() noexcept(D<A>::v);` | **answered at the declaration**, the members after it unseen; g++ and clang++ judge it with the class complete | doc/cpp/CODEGEN.md | none | cpp-static-init-1225 |
| an array bound or an enumerator asking a class template about its own class, `int m; int k[1 + D<A>::v];` | answered no, as clang++ 23; g++ 15.2 refuses the program, "invalid use of incomplete type" | doc/cpp/CODEGEN.md | none | cpp-static-init-1225 |
| a constexpr static member function called in its own class's constexpr static member's initializer, `static constexpr int f() { return 3; } static constexpr int x = f();` | **taken**; its definition is not complete there, g++ and clang++ refuse it | doc/cpp/CODEGEN.md | none | cpp-static-init-1225 |
| a static member's initializer naming a namespace's variable that a later non-static member hides, `static inline int x = y; int y;` | refused, `this outside a method`; g++ and clang++ take the namespace's | doc/cpp/CODEGEN.md | none | cpp-static-init-1225 |
| a class template's `static const int w = D<H>::v;` (not constexpr) | instantiated when used, as g++ 15.2; clang++ 23 with the class | doc/cpp/CODEGEN.md | none | cpp-static-init-1225 |
| a static member's initializer asking whether its class has a member declared before it, `int m; static constexpr int x = f<A>(0);`, by a default template argument, or by a concept that a function or class template asks | g++ 15.2 and clang++ 23 answer differently; ours is now the one's, now the other's (clang++'s for these two) | doc/cpp/CODEGEN.md | none | cpp-static-init-1225 |
| `using n::f;` where only a friend declaration declares n's f | accepted; g++ and clang++ refuse it | doc/cpp/CODEGEN.md | none | cpp-hidden-friend-1225 |
| an object whose `operator D()`, D derived from B, takes it better than its `operator B() const`, `operator B &() const` or `operator B &&() const`, converted to a B or bound to `const B &` or `B &&` | **the function that gives B itself is called**; g++ and clang++ call the other | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `static_cast<B &&>(x)` of an x with `explicit operator B &&()` and `operator B() const` | **the second is called**, a temporary made; g++ and clang++ call the first. `B &&r(x);` by such an explicit function alone is refused | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `int &&r = x;` of an x with `operator int &&() const` and `operator long()` | the second is called, as clang++ 23; g++ 15.2 the first | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `__is_constructible(int &&, X)` of an X with `operator const int &() const`; `__is_constructible(const int *&&, int *&)` | **1**; g++ and clang++ 0 | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `__is_constructible(const int &, X)` of an `explicit operator const int &()`; `__is_constructible(const int (&)[2], int (&&)[2])`; `B &&` from an object with templates `operator T &()` and `operator T &&()` | **0**; g++ and clang++ 1 | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `__reference_constructs_from_temporary(A &&, const D)`, D the class A or derived from it | **1**; g++ and clang++ 0 | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `__has_trivial_constructor` of a class whose base's default constructor is deleted | **0**; g++ and clang++ 1 | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `A &operator=(A) requires C` that C drops | **the implicit copy assignment is declared beside it**; g++ and clang++ declare none | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| a class all of whose copies and moves its constraints drop, passed by value between two translation units, one compiled by another compiler | passed in registers by reading, not run; clang++ by its address | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| a constrained return type of a function, `Any auto f() {...}`; `g({I{i}})` for `g(int &&)`; `template <> template <> struct N::O<int>::I<3>`; a `const char *` argument `Cp<g>` of an explicit specialization | refused by name; g++ and clang++ take them | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| two constraints of which neither has a normal form of 1024 clauses or fewer | unordered: a call that only their order decides is refused as ambiguous | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `<ranges>`: `v \| std::views::filter(f) \| std::views::transform(g)`, `v \| std::views::filter(f) \| std::views::take(2)` of a std::vector; `std::is_invocable_v<decltype(std::views::transform(g)), std::ranges::ref_view<std::vector<int>>>` | refused, "arithmetic on {:k :class ..} and {:k :class ..}" (operator\| drops out of the candidates) or "whether operator* is noexcept, its noexcept-specifier not evaluated .. * of a non-pointer"; not known whether a concept of <ranges> asked alone can be false for it without a word. `reverse \| drop(1)` over a vector and `filter` alone over an array are right | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| `std::ranges::max` of an array, or of `{1, 4, 2}`, as the value of a constexpr variable | refused, "a constexpr variable's initializer not folded" | doc/cpp/CODEGEN.md | none | cpp-small-loud-1225 |
| a template's static member that a default argument alone names, `int d(int x = S<int>::v)` | initialized where the first call stands, g++ before the function; the order is not specified | §51 | none | cpp-loud-1224 |
| `auto a = 1, b = 2.5;` of namespace or class scope: two types for one `auto` | taken; both compilers refuse the first, clang++ the second; within a function refused | SPEC, cpp-part-address-1225 | none | built |
| a constexpr closure that captures an automatic variable by reference; a constexpr pointer from a reference that is not usable in constant expressions, `int &r = l; constexpr int *p = &r;` | taken; both compilers refuse | SPEC, cpp-part-address-1225 | none | built |
| `<ranges>`, `<functional>`, `<format>`, `<bits/stdc++.h>` in a compiled program | built, but slowly: a time, not a refusal. The front end reads and instantiates the headers anew for each program, interpreted from its source: `<span>` about 1 minute, `<functional>` about 2, `<ranges>` with `views::transform` 5 (`<format>` and `<bits/stdc++.h>` not timed since the cure) | doc/cpp/SPEC.md | none | cpp-slow-1225 |
| a partial specialization with a pack of template template parameters, `template <template <class> class A, template <class> class... B> struct K<A, B...>` | refused by name, "not a constant" | doc/cpp/SPEC.md | none | cpp-guides-1225 |
| `f(N)` with a template's N = 0 for a pointer | refused; g++ takes it, the standard does not | §51 | none | asked (to tell) |
| a static member's initializer in its class, in a class template's instance or in a generic closure's body, that names a member declared after it: `template <class U> struct P { static inline int x = a; static inline int a = 8; };` beside a global `a` | **unchecked**: the later member taken, g++ and clang++ take the global one; right in a plain class | §51 | none | built |
| a `constinit thread_local` variable of namespace scope or a class, with a destructor; an explicit specialization of a class's variable template, `template <> int S::v<int> = f();` | refused by name | §51 | none | built |
| a structured binding of namespace scope; a header's variable the analysis cannot declare | refused by name, used or not; a header's variable the parser cannot read is **unchecked**: its initialization is lost when nothing names it | §51 | test/cpp/selftest/silent/dropped-variable | built |
| `template <> struct Q<int>::C {...};` after only Q's own constants asked C's size or a constant of it, `enum { e = sizeof(C) };` | **unchecked**: taken; an error in g++ and clang++ | §51 | none | built |
| the same after a member class of Q that nothing used holds a C, `struct D { C c; }; D *d;` | refused by name, "after instantiation": D is made with Q<int> here | §51 | none | built |
| a specialization declared after its first use | **unchecked**: taken at the earlier use too; an error in g++ and clang++ | §51 | none | built |
| linked with g++'s objects: a closure in a variable template's initializer, in a constructor's default argument, in the default argument of a closure's own parameter, or with another in its init-captures | **unchecked**: an entity beside g++'s, whose name differs from clang's (`2vtIiEUl` for `2vtIiEMUl`, C4 for C1); a static in it is not shared | §51 | none | built |
| the address of an object under construction, compared in a constant evaluation with the variable's own, `NR x(&x);` | **unchecked**: unequal, g++ and clang++ say equal | §51 | none | built |
| a call in a template's body that depends on no parameter and asks about a class defined after the template: `struct B; template <class T> int g() { return a((B *)0); } struct B { int i; };`, `a` asking `sizeof(T)` | **unchecked**: judged at the instantiation, B complete (1 for g++'s 2) | §51 | none | built |
| a header's declaration the code generator cannot read or analyze | dropped; what asks for it is refused with its reason, a member of a class template whose definition outside the class was dropped at its use, and so is what would have been decided without it, in a requirement or a substitution too: a call or an operator that a dropped function, taking as many arguments, might have won, a conversion of a class with a dropped conversion function, a name that a dropped declaration of the scope hides, a specialization of a template with a dropped one, a deduction with a dropped guide, and an object of a class whose definition, member, special member or overrider was dropped; the arguments are only counted and the specializations not compared, so a right program can be refused | §51 | test/cpp/selftest/silent/dropped-* | built |
| a noexcept-specifier whose operand the code generator cannot evaluate (`noexcept(impl<T>::value)`, `impl` asking a builtin we do not have) | refused by name where `noexcept(...)` asks whether the function throws, through another specifier too, where its type is asked (`decltype(f)`, `&f`, a choice by it), and where its body is made; nobody asking, no refusal, but an endless chain, `void f() noexcept(noexcept(Up<N + 1>().f()))`, is refused unasked. A typedef's or a template-argument's own noexcept(e) is **unchecked** | §51 | test/cpp/selftest/silent/noexcept-unknown* | built |
| a cast of a function's own parameter in a template argument of its trailing return type, `auto k(T u) -> typename Sel<noexcept(T(u)), int, long>::t` | a right program refused: `T(u)` is read as a type (`unknown type u`, `no viable function among 0`) | §51 | none | built |
| a `constinit` variable copied from a `constexpr` object of a class whose implicit copy runs a member's own copy constructor, `constexpr H gi = gh; constinit H gj = gi;` | a right program refused (not constant); `constexpr H gi = gh;` alone and copies within a constant expression are taken | §51 | none | built |
| a function or a destructor defaulted, defined or overridden where the rules forbid it, in a class nothing makes an object of: `A(int) = default;`, `int operator=(const A &) = default;`, `~H() {}` over a base's or beside a member's deleted destructor, an implicit destructor or `operator=` deleted by a member over a virtual one that is not | **unchecked**: taken; both compilers refuse it | §51 | none | built |
| `#include <bits/stdc++.h>` | taken, slow: 33 minutes to the forms of `int main() { return 0; }` at 5 GiB on stage 0 (2026-12-24, e30ac75297) | §51 | none | built |
| a program of `<tuple>` with `<string>`, of `<system_error>` with `<iterator>` and `<vector>`, of `<tuple>`, `<bit>`, `<functional>` and `<string>` | taken and right, slow: 519 s, 436 s and 621 s with both other compilers on a busy host, 770, 670 and 970 s of processor time (2026-12-25): the front end reads and instantiates the headers on stage 0's evaluator | §51 | none | built |
| `struct H { int di = f(T{}, 1); }` of a template: a default member initializer that an implicit constructor uses before a later, better f in T's namespace is declared | **unchecked**: the later f is called; g++ and clang++ look up to the use | §51 | none | built |
| a call in a template's body on a local variable of `auto`, a closure or a class written there, on `this->m`, with a value parameter of an enumeration or a class, `sizeof...`, a pack, or a value parameter beside a `<` or a `[`, that depends on no template parameter though it is not plain from the names' written types | **unchecked**: a later function of an associated namespace is found, as for a dependent call | §51 | test/cpp/selftest/silent/nondependent-call | built |
| a function template whose substitution our own refusal ends (a type in its signature that we can not fold, `Sel<Ar<int, [] { ...loop... }()>, T>::t`): it can not be told from a substitution failure of the program's | **unchecked**: the call goes to another candidate | §51 | none | built |
| two partial specializations with the same arguments, told apart by their constraints, a member of either defined outside | refused by name in the program's own file; a header's is declined, and refused where it is wanted | §51 | none | built |
| a conversion function template with an explicit object parameter, `template <class S> explicit operator bool(this S &)` | refused by name ("no conversion function") | §51 | none | built |
| the order of a call's object and arguments when the function has an explicit object parameter | the object first, clang++'s; g++ 15.2 evaluates it as the first argument, after the others | §51 | none | built |
| `mutable` on a lambda with an explicit object parameter; a constructor's | **unchecked**: accepted, both compilers refuse; a static, virtual, overriding or cv-/ref-qualified member function and a default argument are refused by name | §51 | none | built |
| a definition outside its class that lacks the `this` of its declaration, `int S::f(S &s) {...}`; `S::f(s)` of a function with an explicit object parameter | **unchecked**: accepted, both compilers refuse | §51 | none | built |
| the checker (not the code generator): a conversion function with `this`, `&S::f` to a pointer to function, a default argument beside `this`, `[this](this auto self)` reading a member, a class that cannot be copied | valid, refused | §51 | none | asked (to tell) |
| a private destructor in `new T(T::mk())`, asked by a requirement, or left of a comma in `decltype(e)` | **unchecked**: true, g++'s false | §51 | none | asked (to tell) |
| a built-in operator's operand of a class that converts to `nullptr_t` beside a pointer or a bool, or to `bool` and `int` in `t + p` | `t == 0`, `+t`, `t - t` refused, or a requirement on them false, where g++ takes them; `t + p` of the last pair taken, g++ says ambiguous | §51 | none | asked (to tell) |
| overloads on pointers to members of two classes of one hierarchy, `m(int D::*)` and `m(int C::*)` for `&A::a`, [over.ics.rank]/4.4 | refused: "ambiguous call" | §51 | none | asked (to tell) |
| a constant read through a template argument that is a base's address or reference, `T<pa>` of `constexpr const A *pa = &c;`, `P->a` | refused: "a constexpr variable's initializer not folded" | §51 | none | asked (to tell) |
| a function template declared and defined with other parameter names that a template argument of its signature names, `s(T t, I<sizeof(t)> *)` and `s(X y, I<sizeof(y)> *)` | refused at the call: "ambiguous call" | §51 | none | asked (to tell) |
| a wrong argument of `template <auto V>`, `Nt<&l>` of a local, `Nt<"ab">`, `Nt<ft>` of a function template, `Nt<*&gi>`, `Nt<&tl>` of a thread's object | the checker says nothing, the code generator refuses it by name | §51 | none | asked (to tell) |
| `Nt<&s.f>` of a member function through an object, `Nt<&Q::k>` of a private member, `Np<&ci>` of a `const int` for `template <int *>` | **unchecked**: taken by the checker and by a build, both compilers refuse | §51 | none | asked (to tell) |
| a constexpr variable whose initializer converts a class object that is no constant, `constexpr int i = r;` of `R r{3};` or of a parameter `T t` | **unchecked** in a build: the value of the run; the checker refuses the first and not the one of a parameter; both compilers refuse both | §51 | none | asked (to tell) |
| a constexpr object made with a copy of another constexpr object that has a mutable member, by a member or a parameter, `constexpr S s{n};` | refused, by [expr.const] and as clang++ 23; g++ 15.2 takes it | §51 | none (silent/mutable-copy is the variable's own copy, refused by both) | user 12-25 (a limit) |
| a static object that holds the address of a temporary another reference extends, `const K &two = K{5, 6}; const K *const p = &two;` | **unchecked**: initialized at run time, an earlier initializer that reads it sees 0; g++ and clang++ make it a constant | §51 | none | cpp-owed-4-1225 |
| the names of functions with requires-clauses in templates' heads | **unchecked** where they differ: `std::optional<int>`'s converting constructor has `S7_`, `S5_` for clang++'s `S8_`, `S6_`; `std::tuple`'s two constructors carry no Q clause, one name of g++'s two and not clang++'s | §51 | none | asked (to tell) |
| a defaulted `<=>` over an array member, or over a member with `<` and `==` alone | refused: "<=> of these operands" | §51 | none | asked (to tell) |
| a cast to a reference by an explicit conversion function to a prvalue, `explicit operator int()` | g++'s: `static_cast<const int &>(o)` refused, `(const int &)o` reads o's own bytes; clang++ converts, which [over.match.ref] says | §51 | none | built |
| a fold over `sizeof(T)` in an alias template's argument in a function's signature, `K<(sizeof(T) + ...)>`; a member template's `requires (sizeof(A) == 4)` of its class's parameter | **unchecked**: mangled `1KIXstDpT_EE` for both compilers' `1KIXfrplstT_EE`, and A as `S2_` for their `T_`: the program runs, a unit of theirs naming it does not link | doc/cpp/SPEC.md §15.1 | none | built |
| `sizeof...(T) == 2` in an alias template's argument; an aggregate's reference member bound to an array's braced cast, `H h{I3{1, 2, 3}, 4}`; an init-capture in a lambda's trailing `decltype`, `[x = x * 2](auto t) -> decltype(x + t)` | refused by name | doc/cpp/SPEC.md §15.1 | none | built |
| a base or member whose move a deleted constructor template takes, `template <class T> Tt(T &&) = delete;` beside a copy constructor | refused by name ("call to a deleted function"); both compilers copy the owner | §51 | none | asked (to tell) |
| a template's thread-local static member with a dynamic initialization, `template <class X> thread_local X H<X>::x(c());` | refused by name | §51 | none | built |
| a defaulted == over an array of arrays in a constant expression | every element compared, as clang++ 23; g++ 15.2 compares the first row only there (at run time all) | §51 | none (checker-right/defaulted-equality-arrays differs in the first row) | asked (to tell) |
| a function whose return statements do not all name one local, `if (c) { A a; return a; } A b; return b;` | the local is moved and destroyed: copy elision is a compiler's choice, [class.copy.elision]/1; g++ 15.2 and clang++ 23 build a local in place that every return of its own scope names | §51 | none (doc/cpp/CODEGEN.md) | built |
| an array bound that compares class objects written in it, `int a[K{1, 2} <= K{1, 2} ? 5 : -1]` | refused by name (not a constant); a constexpr variable of it is taken | §51 | none | built |
| a by-value parameter's object in a range-based for's initializer, `for (int x : r.f(T()))`, C++23 | destroyed when the initializer ends, by [class.temporary] and as clang++ 23; g++ 15.2 keeps it to the loop's end | §51 | silent/range-for-temporaries-2 | asked (to tell) |
| `"abc"_f` with a string literal operator template and an operator of (str, len) | the template, by [lex.ext]/5 and as clang++ 23; g++ 15.2 calls the operator of (str, len) | §51 | silent/udl-string-template | asked (to tell) |
| `V v = r;`, by value from a function that gives a class derived from V | refused by name | §51 | none | asked (to tell) |
| a cast to a base's reference where a converting constructor and a conversion function to a derived class both serve | g++'s: it chooses one; clang++ says ambiguous | §51 | none | built |
| `throw (h);`, the operand in parentheses | moved, by [class.copy.elision]/3 and as clang++ 23; g++ 15.2 copies | §51 | silent/throw-parenthesized | built |
| the vtable slot of an implicit `operator=` that overrides a function of a base other than the primary one | after the declared virtual functions, the ABI's order and clang++ 23's; g++ 15.2 puts it first, so such a class shared between our objects and g++'s calls a wrong function without a word (clang++'s with g++'s too) | §51 | silent/virtual-slots | built |
| an implicit `operator=` that may throw over a virtual one declared noexcept | **unchecked**: taken; both compilers refuse it ([except.spec]/8) | §51 | none | built |
| `const int &r = j;` of a `struct J { operator E(); operator int &&() const; }`, E an enumeration | **unchecked**: the `operator int &&` is called; g++ and clang++ call `operator E` for a non-const j | §51 | none | cpp-assign-value-1225 |
| `X &operator=(X) = default;` | **unchecked**: the checker takes it; both compilers refuse it ([dcl.fct.def.default]/2) | §51 | none | cpp-assign-value-1225 |
| `static_cast<R *>((throw 1, &d))`, a `dynamic_cast` or the conversion to a virtual base of a pointer whose operand throws before it has its value | refused: "a phi without the edge from"; without the throw it is right | §51 | none | built |
| `template <> template <> constexpr int C<int>::k<short> = 2;`, an explicit specialization of a class template's member variable template | refused: "no template for the explicit specialization" | §51 | none | built |
| the address of a member function behind a comma in a conditional, `c ? (n++, &M::f) : &M::g` | refused; right without the comma | §51 | none | built |
| `_Complex double` from a conditional over two doubles, `return c ? a : b;` (GNU) | refused | §51 | none | built |
| `__is_nothrow_assignable(H &, const H &)` of a class H that holds or derives from an `Nt` with `Nt(const Nt &); Nt &operator=(Nt) noexcept;` | **unchecked** in a trait: 0, the copy of the argument counted; 1 for both compilers, which ask the operator alone | §51 | none | cpp-assign-value-1225 |
| the checker, a static_assert asked twice: `static_assert(!ret<A>(0))` in A where a member function of A asks `ret<A>(0)` too; `static_assert(!tr<Q>)` of a variable template first asked with Q incomplete | refused, "static assertion failed", though right: the checker keeps one answer; the code generator alone takes them | §51 | none | cpp-check-static-init-1225 |
| the checker, `extern const int ex; const int ex = 7; static_assert(ex == 7);`, and `static_assert(s2 == s)` of two constexpr pointers to one string | refused, though right | §51 | none | cpp-check-static-init-1225 |
| the checker, `const int a = g1();` before the constexpr g1 is defined, then `static_assert(a == 1);` | **unchecked**: taken; g++ and clang++ refuse it, `a` being no constant | §51 | none | cpp-check-static-init-1225 |
| the checker on four right g++.dg files, cpp0x/constexpr-ptrmem6, cpp0x/variadic-lambda, cpp1y/constexpr-nsdmi4, cpp2a/constexpr-86769 | the first stops the checker (a ClassCastException), the others are refused, "static assertion failed" | §51 | none | cpp-check-static-init-1225 |
| where g++ and clang++ differ | g++'s answer, but for five named requirements where the text decides | §51 | test/cpp samples | built |

The rest: test/cpp/divergences*.edn (52 classes), most of them the reader's and the printer's.

## 4. Rust

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| lifetimes: a closure's tail borrowed in a `Box<dyn Fn() -> &'a T>` (one form); what a closure asks of lifetimes, where the result expected of it holds an object with a lifetime of the bound's own or of the called function's (`Fn(&str) -> Box<dyn Debug + '_>`: `move |b| Box::new(&k)`; a loan of the closure's own locals is refused), or a parameter with an object whose lifetime inference or erasure has lost (`&(dyn Tr + 'a)`, `'a` the called function's, `&(dyn Tr + '_)`, or `&dyn Tr` in a boxed `dyn FnMut(&str, &dyn Tr)`); a closure given to a bound that names both its parameters' lifetimes (`t(|a, b| b)` for `impl for<'x, 'y> Fn(&'x str, &'y str) -> &'x str`); a `fn` pointer or an object within a `for<'x> fn(..)`'s own binder; a coroutine's | **unchecked**: runs, and may read freed memory. A right program is not affected, but for the `fn` pointers three rows below. The other kinds of rustc's lifetime errors that were tried are refused (E0499, E0502, E0505, E0506, E0515, E0597 and more) | §15.5 | test/rust/front/dup/taken-loans.rs (what is taken), regions-refused-1.rs to -12 (what is refused) | user 12-24: checked in this goal |
| lifetimes: one written in a call's turbofish (`g2::<'static>(&k)` for `fn g2<'a: 'a>(s: &'a str)`, `k` a local) is not asked; rustc: E0597 | **unchecked**: runs, and may read freed memory. A right program is not affected | §15.5 | test/rust/front/dup/taken-loans.rs | not ruled (found 12-25) |
| lifetimes: a closure that keeps a parameter whose type is a trait's own with the bound's lifetime in it (`b.each(|s| l.push(s))` for `F: for<'q> FnMut(Self::Item<'q>)`, a lending iterator's); rustc: E0521 | **unchecked**: runs, and may read freed memory. A right program is not affected | §15.5 | test/rust/front/dup/taken-loans.rs | not ruled (found 12-25) |
| lifetimes: a bound's own named lifetime within a `fn` pointer (`i(|s, f| f(s))` for `f: impl for<'q> Fn(&'q str, fn(&'q str) -> &'q str) -> &'q str`) | **a right program is refused**: E0308, "one type is more general than the other" | §15.5 | none | not ruled (found 12-25) |
| a closure that only the result expected of the closure around it makes a `fn` pointer (`j(|s| s.chars().map(|c| c as u32))` for `f: impl Fn(&str) -> Map<Chars<'_>, fn(char) -> u32>`) | **a right program is refused**: E0308, "mismatched types" | §15.5 | none | not ruled (found 12-25) |
| types nothing tells (E0282, E0283), some imports, unused constants, the lints that deny | **unchecked**: taken | §15.5 | test/rust/front/dup/refused-class.rs (what is refused) | asked |
| `println!`, `std::..` and other names of std's macros and crates under `#![no_implicit_prelude]` (rustc: not found, E0433); an attribute on the expression a macro gives as a whole (E0658); a returned borrow beside an alias that hides a lifetime, `&Al<'_>` (E0106); an unsafe call of a library's `#[target_feature]` function (E0133) | **unchecked**: taken | doc/rust/FRONTEND-SURVEY.md, "Attributes, preludes and features" | test/rust/front/dup/attributes.rs (what is refused) | built |
| a panic out of an `extern "C"` function | the drops run, then 134, as rustc's program at opt-level 3; unoptimized, rustc's drops nothing in some callers (other) | pilot §34.8 | class `uncaught-cleanups` | asked |
| inline assembly, SIMD intrinsics, `f16` and `f128`, C-variadic definitions | refused by name | doc/rust/EVAL.md | test/rust/divergences-lower.edn | batch 12-22 |
| a constant that calls one of core's const functions with a body of its own (`const E: Option<u8> = 200u8.checked_add(100)`, `static M: Mutex<Vec<u8>> = Mutex::new(Vec::new())`, `static PART: &[i32] = A.split_at(1).1` and a static that reads it), where the run has no exports of core | refused by name; the datum missing is those bodies | doc/rust/FRONTEND-SURVEY.md, "The front's own IR run" | no kept test | built |
| function pointers: `f == g`; that of a `#[track_caller]` function in a constant; a constant that is `add::<K>` in a generic impl, a trait's default `Self::me`, a const fn's result; a constant `&dyn Tr` or `&'static VT = &VT { .. }`; a static `RawWakerVTable::new(..)` | refused by name in a run without a record, though right | doc/rust/FRONTEND-SURVEY.md, "a tuple constructor as a function pointer" | none | built |
| a static that copies out of another a pointer to a third (`static R: &i32 = &A[0]; static Q: &i32 = R;`), or that reads one whose value is not known, `AtomicI32::new(3)` (the row of core's const functions); a constant that is a static's address (`const R: &i32 = &A;`); an array's length by a constant whose block holds a closure, or by `Self::C.len()`, `W::<2>::C.len()`, `<K as Tr>::C.len()` | refused by name ("no value for static Q", "const unevaluated", "an array's length") in a run without a record, though right | doc/rust/FRONTEND-SURVEY.md, "a static that reads another" | none | built |
| a static or a constant whose initializer writes through a reference or a pointer (`let r = &mut x; *r = 5`, `mem::swap`, a const fn's `&mut`, `Cell::replace`), writes a field (`a.1 = 7`), or writes a local again before a pointer to it is read | refused by name ("no value for static A", "const unevaluated") in a run without a record, though right | doc/rust/FRONTEND-SURVEY.md, "what a static's initializer reads through a pointer" | test/core/k2/probes/b215_const_stale.rs, b216, b217 (the last) | built |
| `is_x86_feature_detected!` | refused by name, "cannot find macro `detect_feature`", though right | doc/rust/FRONTEND-SURVEY.md, "Attributes, preludes and features" | none | built |
| a function of core that has no body in a no_std program (`(a, b) != (c, d)`, `(0..n).map(f)`) | the run stops, 134, `rust: PATH has no body here`; the bare abort if the program has a `write` of its own | doc/rust/FRONTEND-SURVEY.md, "The types operators, indexing and `*` see" | probes t65, t66 | built |
| a method a built-in type does not have | refused by name, without rustc's code (E0599) | the same | none | built |
| `RUST_BACKTRACE=1` | other: the heading and no frames | pilot §34 | none | built |
| weak functions of its own that nothing defines | refused by its name | pilot §34.8 | none | built |
| a section's bounds, ld's `__start_S` and `__stop_S`, asked for in a module that the core lowers (Rust's `#[link_section]`, C++, LLVM's IR) | refused by name: "__start_S, the linker's bound of the section S", also where the program defines that name itself in another module. The lowering to C carries no section; it can once C's own sections are in (c-words-1224) | core §15.22 | test/core/k2/probes/t56, t58 to t60 | built |
| `#[unsafe(naked)]`, its body `core::arch::naked_asm!` by its path | refused: "cannot find macro `naked_asm` in this scope" | none | none | built |
| `cfg_attr` in a `cfg_attr`, or with several attributes, that gives a `repr` | refused in the reader's words: "Don't know how to create ISeq from: arbace.lang.Symbol" | none | none | built |
| `cfg_attr(unix, derive(Clone, Copy))` | refused with another error: E0382, "borrow of moved value", the derive not seen | none | none | built |
| `#[path = "f.rs"] mod m;` | refused with another error: E0425, "cannot find value `V` in `m`" | none | none | built |
| a constant function's value as an array's length, `[u8; k(10) as usize]` | refused: "mono: an array's length" | none | none | built |
| in a run without rustc's record (c2r's road): a body of core outside its vocabulary, `core::mem::drop` | refused: "a local instance not collected"; the road's limit, not the front's: with a record the body is the pack's | core §15.5 | test/core/k2/c2r-core-keys.txt | user (K2-Q2 (a)) |

54 of 355 wrong programs of rustc's own tests are still taken.

## 5. Go

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| `go:linkname`; `/*line*/` files; two types that print alike (a function left to goi) | refused, or left to goi's own evaluator, by class | §28.12 | bin/core-kernel go-sample, `go_refuse_sample` | user (CR11-G19 (a)), batch 12-22 |
| two variables of one name, one line and different types | refused `type` | §28.12 | the same | batch 12-22 |
| one literal (true, false, nil, a small number) at two types in one line, its nodes not one to one with the statement's operands of it (two statements a line; a statement the checker keeps no form of, its literal also nested deeper) | refused `typed` | §28.15, CR11-G10 | none (the one-to-one case taken: go_diff_sample's `twoTypes`, control `two-types-order`) | batch 12-22 |
| an element's store whose index and value are one literal, two such stores on one line at two types; a closure's `return 1, 1` on its outer function's return line | refused `typed` | §28.16, §28.15, CR11-G10 | none (one a line taken: go_diff_sample's `indexValue`, control `refused-index-value-order`) | batch 12-22 |
| types made by the interpreted program: more than 16 with a method of one signature | refused | doc/go/GOI-SPEC.md | test/goi/divergences.edn | built |
| `errors.As` with a target `*I`, I an interpreted interface with methods, other than by a direct call: through a function value or a wrapper, with the conversion written out (`errors.As(err, any(&t))`), deferred (`defer errors.As(err, &t)`); `json.Unmarshal` into such an interface; reflect's `Set` of one; a compiled error's own `As` (the target seen as `*any`) | unchecked: true for every error or value (the interface's runtime type has `any`'s layout and no methods, GC71 (a)); a direct call is goi's own As | doc/go/GOI-SPEC.md, "Since v1: errors.As of an interpreted interface"; §28.14 | test/goi/run/go/t/errorsas.ae; go_diff_sample's `errorsAs`, control `builder-errors-as` (the direct call) | asked (GC71 (b)) |
| reflect of an interpreted interface with methods: `NumMethod()` is 0, `Implements` is true for every type, an interface literal's `Name()` is its text, not empty | other | doc/go/GOI-SPEC.md, "Since v1: an interpreted interface's own runtime type" | test/goi/run/go/t/ifacenames.ae (the names) | asked (GC71 (b)) |
| a run-time error recovered and asked for as `*runtime.TypeAssertionError`, or by an interpreted `interface{ RuntimeError() }` | other on the current seed alone: false there; right on a build of 2026-12-27 (e44ecd181c08); `runtime.Error` and the texts are right on both | the same section | test/goi/run/go/t/runtimeerrs.ae (passes on the build) | built |
| a function of `arbace/pybz2` named at goi's REPL (`(!= x/OutputBuffer_Grow nil)`): the package's structs hold types of `arbace/corebound`, which is not in the executable's table | refused: "not supported by goi yet: a value of type invalid type" | doc/go/GOI-SPEC.md | test/goi/std.ae (red until the next build) | built |
| two labels on one declaration, `L: L1: x := 1` (Go's own check/gotos.go) | refused though right: "label L1 not defined" (the reader keeps the outer label only) | doc/go/GOI-SPEC.md, "Since v1: the wrong programs our checker took" | none | built |
| a wrong program whose first error gc and we both report: the lines after it (anonymous interfaces that name themselves; a cycle met from its other end; a use of a type already refused) | other: some of gc's further lines are missing, some of ours are more; the program is refused | the same section | none | built |
| a constraint that embeds its own generic type at an argument that does not satisfy it, `type T2[P interface { T2[int] }] struct{}` (issue75883.go); a literal newer than the file's Go, `1_000`, `0b1`, `0o7`, `0x1p0` where go.mod says less than go1.13 | **unchecked**: taken where gc refuses them | the same section | none | built |
| a constant string of more than 128 MiB (gc's limit is 2,000,000,000 bytes) | refused: "constant string too long" (making gc's longest took 21 GB) | the same section | none | built |

Six rows of Go's own tests stay unjudged (`syscall.Mmap` 4, the order of initialization 2).

## 6. Java (from source)

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| `StackOverflowError` | other: Go's program ends, no catch runs | §24.29 | none (not compared) | batch 12-22 |
| a serializable lambda that captures | refused `serializable-lambda` | §24 | bin/core-kernel java-diff | batch 12-22 |
| a default of a program's interface beside an unrelated one of the JDK's, or a JDK default declared again without a body, where no class declares the method (classes compiled apart: javac refuses the source) | the JVM's error, interpreted, on the core and by the loader (world-conflict-1224), and in compiled classes, super calls and lambdas too (java-throwable-1225; read in the generated Go, run at a build). Compiled, a `super.m()` over an abstract declaration beside an unrelated default that nothing else calls stops loudly (a method not translated, or Go's build) | §49.15, J2G-SPEC §5.4 | jvm-eval silent-mixed; bin/j2g-unit's test-apart-defaults; the loader and compiled classes at a build | built |
| a class whose outer instance (`this$0`) or captured value (`val$x`) has the name and the type of a field that a superclass declares in the source (java-interp-private-1225) | other: accepted, where javac 26 refuses the class (`the symbol this$0 conflicts with a compiler-synthesized symbol`); then `this$0` named through the class itself reads the outer instance, interpreted and on the core (through the superclass, and compiled: the superclass's field). Of another type each is itself, as java 26 has it | §24.13 | none (the valid program: p738's This0) | asked (to tell) |
| the order of `Class.getInterfaces` of a class made at run time that implements the program's interfaces and the JDK's | other: the program's first, then the JDK's (java 26: as declared); getGenericInterfaces as declared | §49.15 | none | asked (to tell) |
| `1L >>> 3L` as a constant | other: folded, as the specification says and javac does not | §24.29 | bin/core-kernel java-diff | built (CR9b-68) |
| a thread or a thread group in a program's subclass of ThreadGroup (`new Thread(new G("g"), r)`), a leaf of jrt's hand-written classes, which has no class interface (java-throwable-1225) | refused by name: compiled, the method that does it throws UnsupportedOperationException, "p.G extends java.lang.ThreadGroup, and compiled code cannot use an object of a program's subclass as java.lang.ThreadGroup yet" (`J2g_NotTranslated`); interpreted, the class: "The Go build's Java forms cannot extend java.lang.ThreadGroup yet" | J2G-SPEC §5.3 | bin/j2g-unit's test-throwable-print | asked (to tell) |
| reflection on the bridges of jrt's hand-written JDK classes (java-bridges-1224): of the 116 that java 26's class files hold (test/jrt/bridges-java26.tsv, rows of main's javap of jdk26u's java.base), 71 public ones jrt's Go does not define, their types outside jrt's own build (jrt.tables' known-type?: StringBuilder's and StringBuffer's 34 each, 32 returning AbstractStringBuilder and chars and codePoints IntStream; Class's arrayType and componentType, TypeDescriptor$OfField; String.resolveConstantDesc(MethodHandles$Lookup)), and 5 not public (getRoot of Method, Constructor and Field, Method.getGenericInfo, StringBuffer.append(AbstractStringBuilder)), which the member tables, public members alone, leave out | other: getDeclaredMethods and getMethods do not list them; the 40 jrt defines are listed with the class file's flags | J2G-SPEC §5.11 | bin/jrt bridges (its counts) | built |
| a class whose own interface erases to a bridge its library superclass holds: `interface CmpX<T> { int compareTo(T d); }` implemented by `enum E3` (aa590's Br, java-bridges-1224; `class DateX extends Date` has none any more on the build e44ecd181c08, row 2.4b of the final proofs) | other: the class gets a bridge compareTo(Object) of its own, which javac does not write, so getDeclaredMethods lists it (java 26: `Br$E3 []`, `Br$E4 []`, `Br$E4$1 []`); its calls answer as java 26's (`E3 = 1 -1`). Date's went with the build whose runtime answers compareTo(Object); Enum's stays there, on the interpreter and the core alike: open | §24 | none (Br, by hand) | built |
| a run-time class (REPL, interpreter, the class file loader) or a proxy that extends a JDK class and implements an interface one of whose methods has the name and types of a package-private method of that class: `class M extends TreeMap<K, V> implements Comparator<Object>` over TreeMap's `compare(Object, Object)`; `ClassLoader.name()`, `Thread.isTerminated()`, `SocketImpl.reset()` and `EncodedKeySpec.clear()` are the others (java-pkg-private-1225) | **unchecked**: the JDK class's own code calls the class's method too (java 26: its own), since Go has one method for both; without the interface it is right. And an abstract method that overrides a package-private one (class files alone): the JDK class's body runs (java 26: AbstractMethodError) | §24.13 | none (`dynCfPrivate`'s Ifaces: test/j2g/unit.ae's test-dynsub-private) | asked (to tell) |
| a compiled class that extends a jrt exception's translated subclass (`ExceptionInInitializerError`) and declares `void setCause(Throwable)` (java-pkg-private-1225) | **unchecked**: Throwable's package-private `setCause`, jrt's by hand, cannot be renamed apart (J2G-SPEC §4.4), so the constructor calls the class's (java 26: Throwable's). Run-time classes are right | §24.13 | none | asked (to tell) |
| `Method.invoke`, or a method handle, of a package-private method of a class made at run time, on an object whose class, of another package, declares its name and types again (java-interp-private-1225) | **unchecked**, interpreted and on the core: the object's class's method runs (java 26: the named class's; JVMS 5.4.5), the member table finding it by key (`dyncf`'s ByKey). A call in the source is right (p738's PkgOwn) | §24.13 | none | asked (to tell) |
| a class file's code, run by the loader, on a class of the Java forms (java-interp-private-1225's review): a call of its package-private method on an object whose class, of another package, declares it again; a field by name, where a nearer class has an outer instance, a captured value or a static field of that name and another type | **unchecked**: the other package's method runs (`BytecodeCode.select` takes the class's table for a forms class); the nearer field is read (`interpField` takes no descriptor). java 26: the resolved class's method, the field of the descriptor. Class files among themselves are right | §24.13 | none (read in the code, not run) | asked (to tell) |

## 7. Class files (JVM)

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| a VerifyError's message | other: the loader's text, not HotSpot's with its Exception Details | §49.16 | none | built |
| a StackMapTable whose frame does not decode | other: VerifyError (the JVMS's), HotSpot's ClassFormatError | §49.16 | none | user (JVS13 (a)) |
| a class the host cannot define (its superclass not in the Go build) | not verified, said on stderr and counted (`verifier`) | §49.16 | none | built |
| a class whose verification asks a JDK class the host lacks (is a class an ErrorHandler?) | not verified, said on stderr and counted (`verifier`), but where it has an error whatever the answer | §49.16 | silent-verify-jdk; `jvm-verify-gap` | built |
| a class file of version 50 whose StackMapTable is wrong and which inference takes | that method refused by name: "no frame at instruction ..." | §49.16 | none | built |
| a depth of 10,000 nestings (767 Java frames on stage 0, where the core is itself interpreted) | stops: StackOverflowError, earlier than HotSpot's | §49.2 | test/core/kernel/jvm_eval/md.ae | user (§49.2) |
| a method with `jsr` or an exception table no nesting holds, in a class of version 51 or later; a native method; some bootstrap methods | that method throws UnsupportedOperationException: "core.jvm-eval refused FAMILY: ..." | §49.2, §55 | test/core/kernel/class-kept.ae | batch 12-22, built |
| a class absent at the lowering and defined later | stops: "absent at the lowering, defined at the run" | §49 | jvm-eval's controls | built |
| a class that extends a core class HotSpot lets it extend (ConstantCallSite) | refused whole: `extend` | §52.7 | class-diff | built |
| a monitor released by a frame that did not take it, or still held at a method's end | other: IllegalMonitorStateException as the method ends, not at the instruction, so its own handlers miss it | §49.2 | b2j-known.edn, in test/core/kernel/jvm_eval | user 12-23 (outside) |
| a method reference through an interface (a REF_invokeInterface handle) whose selected method is not public, in classes the class file loader defines; `javac` writes no such pair of classes in one compilation | **unchecked**: the method runs (java 26: IllegalAccessError). The plain `invokeinterface` is refused rightly | §49.16 | test/jvm/fixtures/b2j, package-lines (red with `bin/jvmi check --corpus b2j` until the next build) | built |
| an AbstractMethodError's text, there: which class it names for `super.b()` of an abstract `b`, and the words "Receiver class ... does not define or inherit an implementation" | other: the error is right, its text is ours | §49.16 | the same corpus, abstract-above | built |
| a `byte`, `char` or `short` argument out of its range (300 as a byte) | other: narrowed to 44 | §49.2 | none | batch 12-22 |
| a NaN's payload in 4 rows; StackWalker and stack traces see the core's frames | other | §52.7 | test/core/kernel/class-diff-2-known.edn | built |
| writing a class: a method's code of 65,536 bytes or more, a conditional branch of more than 32 KiB (`goto` and `jsr` are lengthened), a table or a constant's text past its 16-bit count | refused by name, never cut | doc/jvm/SPEC.md | by reading (arbace/repr/jvm/full.ae, assemble.ae) | built |
| a class without a local variable table printed as Java (the decompiler): an overload chosen by a local that is a `short`, or an Integer beside an int in one slot | **unchecked**: the class file does not hold the local's type, so the text declares another one (`byte ls = 5` for `short ls = 5; f(ls)`), and the printed program may call the `byte`'s or the `int`'s method. No remark in the text: every small constant's local has such open bounds | doc/classes/CLASSFILE-CROP-SURVEY.md, "As built: ordinary programs decompiled" | none | built |
| the same: a component of a record pattern switched on by type; a type argument only the source had; `m += m += 3`; a class whose name a local hides | refused: by the decompiler, by name in the method's body, or by the compiler of the printed Java | the same section | none | built |

## 8. Clojure

Cures that are in the source and not yet in the seed hold on the compiled roads first; the known file names each difference and its roads.

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| a Character for a number, or a `^long`/`^double` parameter given another type | the evaluator of the current seed, and `eval` on it: converted, where the JVM throws ClassCastException; cured in the source (a new seed carries it) | §33.15 | known.edn `char-as-number`, `parameter-checked` | user 12-22: match the JVM |
| a primitive hint on a fn of more than 4 arguments; a `try` in a primitive `loop` | other: taken; the JVM refuses both | §33.15 | known.edn `prims-over-4`, `jvm-try-branch` | built |
| the current seed's evaluator alone: `map->R` converts a `^long` field, some `recur` and return types are taken, a sorted map in a quoted symbol's metadata stays one | other; cured in the source | §33.16 | known.edn (four ids) | user 12-24: match the JVM |
| a method of a primitive signature the evaluator cannot set, of a deftype, a reify or a protocol | refused by name | §24, §33 | test/core/cljemit.edn | batch 12-22 |

known.edn is test/core/clojure/cdiff/known.edn, 25 rows of 16 ids; among the others `line-a-long` is the core's `:line` as a Long where the JVM has an Integer.

## 9. Scheme, OCaml, Haskell

| language | limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|---|
| OCaml | the typer takes 22 of the 1,331 wrong programs cut from OCaml's type tests (21 where a branch's equation asks for an annotation, "ambiguous"; pr9603), a conjunction no value meets, and a unit's own weak variables without an interface; a few right programs it refuses | **unchecked**: taken (none seen to crash or print a wrong value) | TYPER §36 | test/ocaml/typer-repros | built |
| OCaml | effects on the evaluator run on oi's machine unless `CORE_OCAML_FIBERS` is set; a continuation never resumed | other: its fiber is never freed | §23.13 | bin/core-kernel ocaml-o24-sample | batch 12-22 |
| OCaml, compiled | a unit not given as a file; a capture in a shape the target has no rule for | refused by name | §32.12 | test/core/kernel/managed-refused.edn | built |
| Haskell | 128 of base's 241 modules have no recorded interface (`Text.Read`, `Data.Bool`, ...) | refused: "no interface for Text.Read" | none | none | user 12-24: recorded after the goal |
| Haskell | `proc` (Arrows); a required type argument, `f :: forall a -> ..` (RequiredTypeArguments) | refused by name | none | none | built |
| Haskell | `ApplicativeDo`: a `do` block whose statements GHC would rearrange into `<*>` and `join` | refused by name | none | none | built |
| Haskell | `HasField` as a constraint a program writes, `getField @"x" r`; an own instance of it (`r.x`, `(.x)` run) | refused: "no interface for GHC.Records" | none | none | built |
| Haskell | the patterns `:<|` and `:|>` of `Data.Sequence`: the recorded interface has no signature for them | refused: "no constructor type for .. `:<|`" | none | none | built |
| Haskell | a local function without a signature whose body is a `coerce`, used where nothing says its result: `show (f a)` with `f x = coerce x`; `Dict <- pure d` with `d :: Dict (a ~ b)` in a do block; `(n, f) <- pure (.. :: (Int, forall a. ..))` under ImpredicativeTypes; `==` on two promoted lists that differ after their first element | refused (`unsolved`, `cannot unify`) | none | none | built |
| Haskell | a component with a `forall` bound by a list comprehension's generator, `[f "ab" + f [True] \| (n, f) <- q]`; `map (\(f :: forall a. a -> a) -> ..) [id]` (GHC-83865) | **unchecked**: taken where GHC refuses them; they run right | none | none | built |
| Haskell | `MonoLocalBinds` (GADTs and TypeFamilies turn it on) for a local function that mentions a variable around it, used at two types: `let { p z = show x ++ show z } in p y ++ p x` (GHC-25897) | **unchecked**: generalised and taken where GHC refuses it; it runs right | none | none | built |
| Haskell | a GADT match whose scrutinee's index has a literal's type not yet defaulted, `case T 1 2 of T a b -> print a` with `T :: (Show a, Eq b) => {..} -> T (a, b)` | refused: "a GADT pattern match needs a type signature" | none | none | built |
| Haskell | `coerce` between two applications of a data family, `D Bool Age` and `D Bool Int` (GHC-18872: its parameters are nominal); between a type at two kinds, `S Type` and `S (Type -> Type)` with `data S k = forall (a :: k). S (Proxy a)` (GHC-18872); under LinearTypes, `newtype N a where { N :: a -> N a }` (GHC-38291) | **unchecked**: taken where GHC refuses them | none | none | built |
| Haskell | on hsi, a terminal opened by its name (`/dev/tty`) | other: `isatty` says no, so its echo stays; the standard streams' are known | none | none | built |
| Haskell | on hsi, C's `printf` in a program's own `foreign import`, more than libc's buffer holds, to a file or a pipe | other: written at `fflush` or the end, where libc writes when the buffer is full | none | none | built |
| Haskell | a tuple (or another pattern) whose components are mutually recursive functions, bound in a `let`: `let (m, k) = (\n -> .. k .., \n -> .. m ..) in m 5` | stops: "jump to pat_6 with 0 arguments, 1 expected" | none | none | built |
| Haskell | `(p, q) = (\x -> x + 1, show)` under NoMonomorphismRestriction (GHC-39999); `(z +, z)`, a section without its parentheses (GHC-95880); `h x = c ([x], 3 :: Int)` without a signature, with instances `C [a]` and the overlapping `C [Int]` (GHC-43085) | **unchecked**: taken where GHC refuses them | none | none | built |
| Haskell | a class method used where only a type variable's kind says the class's variable: `fromSing :: Sing (a :: k) -> Demote k` at `Sing 'True` | refused: "unsolved" | none | none | built |
| Haskell | under a class constraint, `let v = case e of { I n -> return n; B b -> return b } in v` (e a GADT, the function `Monad m => ... -> m a`) | refused: "unsolved: Monad" | none | none | built |
| Haskell | a weak or blocked thread's cycle | other: its memory stays | §36.26 | none | batch 12-22 |
| Scheme, compiled | a side of the boundary that names `eval` | refused by name | §36.22 | bin/core-kernel bound-sample | batch 12-22 |
| Scheme | the order of an application's operands | other than Chez: left to right, one order on every road | §32.60 | bin/core-kernel managed-diff | built (MD-1) |

A function a compiler refuses stays with the language's own interpreter, counted and named, and answers the same. The crops' own classes:
test/scheme, test/ocaml, test/haskell `divergences*.edn`.

## 10. Python

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| a frame run while a trace or profile function is set | none on the evaluator: pyi's loop takes it, counted | §31.4, §31.8 | test/core/kernel/python-fallback-classes.txt | batch 12-22 (CR11-P17) |
| compiled: a trace function set in the middle of an expression | other: the events of that line are missed | §32.20 | none | built |
| an abandoned generator, a `__del__` | other: run when the collector comes, not at once | §32.60 | none | batch 12-22 |

123 classes in test/python/divergences-315.edn (against CPython 3.15), 113 in test/python/divergences.edn (3.14); they are pyi's and the core inherits them.

## 11. JavaScript

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| compiled: code made at run time (`eval`, `Function`), and a function of more than 3,000 blocks | none: run by the evaluator or jsi, counted | §32.40 | bin/core-kernel managed-compile js sample | user 12-22 (MC-51) |
| compiled: a source that does not parse, an import that names no file | refused, status 1; or the program's own error | §32.42 | the same | batch 12-22 |
| `toLocaleString`, `localeCompare`, dates: no `Intl` | other: one fixed form | doc/js/SPEC.md | test/js/divergences-bun.edn | user (JSS8 (a)) |
| a 2D canvas | other: draws nothing; reading one back is refused | doc/js/SPEC.md | test/js/divergences-page.edn | built |

## 12. WebAssembly

| road | limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|---|
| flat | a module with garbage-collected types | refused `gc`; the managed road runs it | §22.17, §22.19 | bin/core-kernel wasm-flat's record | built |
| flat | a flat module that a gc module links with | refused `gc-link`: the rows after the link | §22.19 | test/core/kernel/wasm-flat-gc-link.wast | user 12-23 (outside) |
| flat | an exception | other: its memory is never freed | §22.15 | none | built (CR11-W40) |
| flat | more than 1,024 parameters or results | refused by name | §22.13 | none | built |
| all | one thread: `memory.atomic.wait` | `2`, timed out, once its time has passed, never woken; stops: "endless wait with no other thread" when it has no limit | §22.17 | bin/wai own | built |
| all | a first memory past 1 GiB, a table past 10,000,000 | stops as the module is instantiated | §22.15 | none | built (CR11-W41) |
| all | relaxed SIMD; the bits of a NaN | one fixed choice, which the standard allows | §22.15, §22.17 | the spec's scripts | built (CR11-W39) |
| compiled | the legacy `try`, `rethrow`, `delegate` | refused by name, the unit runs on the evaluator | §32.51 | test/core/kernel/managed-wasm-refused.wast | built (CR11-W51) |
| all | a memory's custom page size: limits flag 0x08 in the binary, `(pagesize N)` in the text | other: taken, where Wasm 3.0 and Chromium 159 refuse it (wasm-refuse-1225's bey-01, 02, 08): profile nil builds the custom page sizes proposal | doc/wasm/SPEC.md §9.1 | proposals/custom-page-sizes/'s scripts (bin/repr-wasm wast) | user 11-17 (D326-1 (a)) |

## 13. MLIR and LLVM IR

| road | limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|---|
| LLVM, both, and C++ by clang's IR | a class aligned at 16 bytes that travels in registers, `struct alignas(16) E { long a, b; }`, given to a variadic function at an odd slot, or one of a single double | **unchecked**: va_arg reads the wrong bytes (1340 for 1234). The IR passes plain i64s and doubles, and the callee places its cursor by the very code it has for `struct { __int128 v; }` (the two differ only in how a member is then loaded), which is right, so a refusal there would take right programs. The callee alone cannot be right either: only a register save area, filled from the call by each argument's class as the psABI has it, would give it the parts without the caller's mark, and ci and the native code have none. Our own C++ generator marks such an argument and is right (`abi-va-registers-odd`, `-half`) | §51 | test/cpp/selftest/silent/abi-va-registers-odd.cpp (ours) | built (c-va-align-1224, va-closures-1225) |
| native executable | `__builtin_va_arg_pack ()` behind own arguments whose size is no multiple of the greatest alignment, 16 or more, of any variadic argument of the program | refused by name | c/SPEC §7.9 | none | built (c-va-align-1224) |
| MLIR | the target's own operations (AMX, AVX-512, `llvm.inline_asm`), variadic calls | refused `amx`, `lli-x86`, `asm`, `varargs` | §35.12 | test/core/kernel/mlir-flat-census.edn | built |
| MLIR | operations outside §35.2's list, and shapes of the listed ones it does not take: a scalable vector whose length changes under a condition, unranked memrefs in loops, an i128 as a number, sparse kernels' rarer forms, `affine.parallel` with reductions, `affine.delinearize_index` and `affine.linearize_index`, an affine-map layout that is not strided | refused by the class's name (`op:NAME`, `layout`, ...) | §35.2 to §35.12 | the same; test/core/kernel/mlir-flat/refused-affine-parallel-reduce.mlir, refused-layout-map.mlir | built |
| MLIR | at the module's level, the llvm dialect's `llvm.mlir.global` (the strings a `printf` prints, and with it calls of variadic functions) and a nested `builtin.module` | refused `llvm` ("the operation llvm.mlir.global at the module's level"), `varargs`, `builtin`; inside a function the dialect's `load`, `store`, `getelementptr` and `alloca` are taken (mlir-ops-1225) | §35.2 | none | built |
| MLIR | a tensor | other: never freed | §35.7 | none | built (MLF-4) |
| MLIR | a `transform` schedule beside the program | skipped, the program runs as it stands, which is right: MLIR applies a schedule only in the interpreter pass (mlir/lib/Dialect/Transform/Transforms/InterpreterPass.cpp, its entry point `__transform_main`), whose transformations rewrite the payload keeping its meaning, and a schedule left in the module is refused at translation (ModuleTranslation.cpp:2606-2613: the transform dialect has no LLVMTranslationDialectInterface), so a run exists only where the schedule was applied and erased (Integration's runnable tests: `-transform-interpreter -test-transform-dialect-erase-schedule`; the others, match_*.mlir, check diagnostics and run nothing). Other: a module whose pipeline lacks the interpreter or the erase, which MLIR refuses ("cannot be converted to LLVM IR"), runs here; the core does not read the pipeline | §35.7 | none | built (MLF-6; B10: reasoned from the pin, mlir-ops-1225) |
| MLIR | the order of a sparse reduction of floats | other: the dense order | §35.10 | none | built (MLF-7) |
| MLIR, the crop's mliri | operations outside its table, which is not §35.2's list: of those the core takes, among others, most of the llvm dialect inside a function (`llvm.br`, `llvm.icmp`, `llvm.alloca`, `llvm.load`, `llvm.store`, `llvm.getelementptr`), `memref.prefetch`, `affine.delinearize_index` and `affine.linearize_index` | stops, exit 1, "mliri: unsupported operation 'NAME'"; `affine.parallel` with reductions the same, "with reductions" | doc/mlir/MLIRI.md | none | built |
| MLIR, the crop's mliri | f80 and f128: mliri holds a value in 64 bits, as a float64 | refused `float` ("the float type f80"), a module with either anywhere, as mlirflat refuses both | doc/mlir/MLIRI.md N2, §19 | test/mlir/mliri-own/words-f80.mlir, words-f128.mlir | built |
| MLIR, translate | the folding of constants by mlir-translate's IRBuilder: vectors, ppc_fp128, a float operator or cast of a NaN or giving one (which NaN APFloat makes is not ported); the other float folds are exact (mlir-ops-1225) | refused "folding ..." (status 3) | doc/mlir/TRANSLATE.md, "Folding" | test/mlir/translate-fold-fp.mlir (the folds taken) | built |
| MLIR, the reader | a float constant written in hex in `llvm.mlir.constant` (`0x7FC00000 : f32`), which MLIR reads as the float of those bits | refused, "'llvm.mlir.constant' op expected integer type" (arith.constant reads it) | doc/mlir/TRANSLATE.md | none | asked (to the reader) |
| LLVM, both | inline and module assembly, scalable vectors, `ifunc`, an alias of a variable, operand bundles with a meaning, prefix data | refused by class | §13.9, §57 | test/core/kernel/llvm-bundle.ll and kin | batch 12-22, built |
| LLVM, both | another target's `va_list`; pointers or indexes that are not 64 bits; a triple other than x86_64 with no data layout | refused `target`, `datalayout` | §57 | test/core/kernel/llvm-real-refused, `llvm-as270-gep.ll` | built |
| LLVM, both | a module with no data layout and no triple | **unchecked**: taken as x86-64's | §57 | none | built |
| composed | `frem` of half, bfloat, fp128; `atomicrmw` of a vector; Windows' exceptions | refused by class | §56 | test/core/kernel/llvm-diff-refused | built |
| composed | the constrained intrinsics, `llvm.experimental.constrained.*` under `strictfp` (a rounding mode or an exception behaviour stated); none in the 5,218 pinned IR modules | refused `intrinsic` ("lower: llvm.experimental.constrained.fadd.f64"); lli runs them (a round.downward fadd gives its answer, exit 0) | §56 | none | built |
| composed | `musttail`, which LangRef guarantees a tail call (30 files of the pinned IR modules) | other: lowered to a plain C call, so a deep recursion ends in a named fault, "cirun: fault: stack overflow", where lli runs 10^7 calls in constant stack (exit 0) | §56 | none | asked (to tell) |
| direct | `callbr`, x86_fp80 vectors and subnormals, some vector constants and integers over 64 bits | refused by class; take the composed road | §13.9, §59 | none | built |
| LLVM, both | the checks of LLVM's Verifier that ours does not make: debug info, the summary index, metadata and attributes no road reads | **unchecked**: taken, as no road lowers them; the reachable ones cured (llvm-verify-main-1224) | llvm/SPEC §6.4 | doc/llvm/VERIFY-CENSUS.md | built |
| LLVM, both | `!llvm.loop`'s `llvm.loop.estimated_trip_count` of the wrong form (Verifier.cpp:1000-1004) | **unchecked**: taken, no road reads the loop's metadata | llvm/SPEC §6.4 | doc/llvm/VERIFY-CENSUS.md | built |
| LLVM, both | an `!alias.scope` or `!noalias` list of the wrong form (visitAliasScopeMetadata, visitAliasScopeListMetadata) | **unchecked**: taken, no road reads the scopes | llvm/SPEC §6.4 | doc/llvm/VERIFY-CENSUS.md | built |
| LLVM, both | an `!alloc_token` of the wrong form (visitAllocTokenMetadata) | **unchecked**: taken, no road reads it | llvm/SPEC §6.4 | doc/llvm/VERIFY-CENSUS.md | built |
| LLVM, both | a value, label or attribute group number of 2^32 or more; a plain `0x` literal past 64 bits, `0xK` past 20 digits, `0xL` or `0xM` past 32 | refused in the lexer's words, where opt sometimes takes them with a value of its own (a number wrapped, digits dropped): the eight probes verify-value-number-wrap, -label, -branch, -global, verify-attrgrp-number, verify-fp-hex-past-64, verify-fp80-hex-past-20 and verify-fp128-hex-past-32, each with its `; opt: valid` line (bin/repr-llvm probes-oracle) | llvm/SPEC §6.4 | test/llvm/probes/verify/ | built (main's ruling 12-24: ours stays a refusal) |

## 14. Machine code (amd64, arm64, riscv64)

A lifted program runs on the evaluator. A trap has status 132 whatever its reason, its words on standard error.

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| a native executable of a program with threads or signals | refused by name | §44.11 | none | user 12-23 (outside) |
| amd64: SSE3 and later, AVX; x87's `fsin`, `fpatan`, `fyl2x`, `f2xm1`, `fbld`; MXCSR's DAZ and FTZ | stops, or refused, by the instruction's name | §46.1, §46.4, §46.5 | test/core/mach/amd64.edn | x87: user 12-23 (outside); the rest built |
| amd64: `loop`, `enter`, `sahf`, `lahf`, `pushf`, `popf`, `cpuid`, `movbe`, `crc32`, BMI2 (`mulx`, `pdep`, `pext`), `cmpxchg` of two registers | stops, or refused, by the instruction's name | §46.1 | test/core/mach/amd64.edn | not ruled |
| arm64: `FPCR` beyond rounding (FZ, the trap enables), half precision, FEAT_CSSC, FEAT_LSE128 | stops, or refused, by name | §47.4, §47.13 | test/core/mach/arm64.edn | built |
| riscv64: what RV64GC has not (Zbb's `clz`, `orc.b`, ... even under `.option arch, +zbb`, which the assembler takes) | stops: "nothing is decoded at" the instruction; rv64i ends by SIGILL (riscv-ordinary-1225: zbb-basics, zbb-strlen) | §44.2 | test/core/mach/riscv64.edn | built |
| riscv64: `jr t0` (`jalr x0, 0(t0)`, t0 the manual's other link register) to an address that is neither the call's nor a place whose address the unit takes (a symbol, a word of 64 bits in data, a table of 32-bit distances read from an address auipc and addi make, that address itself) | stops, by name: "the return address is not the call's, nor a case of its switch's"; to one of them it runs (asm-indirect-1225: mach-riscv64-jr-data, -jr-diff, -jr-shift; -jr-untaken, a case at a fixed distance from a base whose address nothing takes) | §44.6 | test/core/kernel/mach-flat-riscv64.edn | built |
| riscv64: `jr t0` to a case that is also the place its own function was called from (a recursive function whose table leads to the place after its own call) | the jump is taken for the return it looks like; the next return stops, by name: "the return address is not the call's" (mach-riscv64-jr-self, 12 instructions in the function; rv64i ends with 2) | §44.6 | none | built |
| a plain load or store, or a system call that reads its buffer (`write`), at 0x8000000 and the MiB or more after it, where the program has nothing mapped and the evaluator keeps its own data | **unchecked**: it reads or changes that data, the program's registers among it, where Linux gives SIGSEGV or EFAULT; `mmap` with 0x8000000 as a hint gives another place, as Linux may | §46.10 | none | built (asm-statics-2-1225) |
| riscv64: a coroutine's switch (ra and sp loaded from a saved context, then `ret`) | stops at the `ret`, by name: "the return address is not the call's" (riscv-ordinary-1225: coroutine, a generator resumed six times) | §44.6 | none | built |
| riscv64: a handler that ends by its own `rt_sigreturn` (the restorer as x86's sa_restorer would be, riscv64 having none) | stops, by name: "rt_sigreturn, which here only a handler's return to its restorer makes" | §44.10 | none | built |
| threads: a plain load or store | carries no x86 order; nothing shows it, as one thread runs at a time on the evaluator and in an image, and an executable refuses the program by name. Plain accesses side by side on arm64 do show it (measured 2026-12-24) | §44.11, §46.1 | the executable's refusal | user 12-24 (told: no wrong answer found; CRS23-A7-B5) |
| a value the manual leaves undefined that the program reads (`OF` after a shift, a register after a system call) | stops: "is read, and has no defined value" | §46.8 | test/core/kernel/mach-amd64-undef-asks.s and kin | built |
| `fork`, a clone of the process, `clone3`; a system call outside the list | stops: "a clone of the process: ci runs one", "a system call this judge does not pass on" | §44.7, §44.11 | test/core/kernel/mach-arm64-clonenum.s | built |
| a function that changes to another stack by hand and returns there (a coroutine in assembly) | stops: "the return address is not the call's" | §44.14 | none | not ruled |
| a signal at a fault (a handler of SIGSEGV) | stops: a handler runs at the end of a system call only | §44.10 | test/core/kernel/mach-amd64-sigdefer.s | built |
| a store to read-only memory | stops, but with 132 where Linux gives 139 | §44.9 | none | built |
| 16-byte atomics but for arm64's pairs; an object not linked; an executable that is ELF32, position-independent or has PT_INTERP | refused by name | §44.9, §46.10 | none | built |
| a jump through a table the lifting cannot read | stops, by name | §47.10 | test/core/kernel/mach-arm64-switch-unknown-cross.s and kin | built |
| arm64: a jump through a table whose cases are plain labels (symbols of the symbol table, not `.L`): each is taken for a function's start | stops at the `br`, by name: "a jump to an address that is no function's, nor a case of its switch's" (arm64-ordinary-1225: jt-a, 19 lines, `ldrsw` of `.word c0 - tab` and `br`; with `.Lc0` it runs) | §47.5, §47.10 | none | built |
| arm64: a coroutine's switch (x30 and sp loaded from a saved context, then `ret`) | stops at the `ret`, by name: "the return address is not the call's" (arm64-ordinary-1225: coroutine, a generator resumed eight times) | §44.6, §47.5 | none | built |
| a function or a loop of more than 1 MiB of arm64 code (`b.cond`, `cbz`: 262,143 instructions; `tbz`: 8,191) | refused by name: no branch is lengthened; an image leaves the function to the evaluator, an executable is not built | §44 | none | built |
| an object of 65,280 sections or more (ELF, COFF), of 255 or more (Mach-O, as llvm-mc) | refused by name | §44 | bin/repr-asm limits | built |
| arm64's assembler: SVE and SME (`add z0.s, z1.s, z2.s`, `ptrue`, `ld1w`, `ldr zt0`) | refused by name: "invalid element width", "invalid predicate register". The table has their 4,024 encodings of 712 mnemonics; the matching of their 221 kinds of operands is not written (AR11) | doc/asm/ARM64-SURVEY.md | none | user 12-25 (after the proofs) |
| an assembler's literal past 64 bits, a data directive's value past its width, `.p2align` past 31, an octal escape past 255 | refused, as llvm-mc | §44 | bin/repr-asm limits | built |
| COFF's `.comm` aligned to more than 32 bytes, or of 2^32 bytes or more | refused by name (llvm-mc stops at the first and cuts the second) | §44 | bin/repr-asm limits | built |
| Mach-O's `.comm` of a negative alignment; `.build_version` numbers past 65535, 255 and 255 | refused by name (llvm-mc takes the first) | §44 | bin/repr-asm limits | built |
| DWARF: a `.loc` column past 65,535, a line past 2^32 | written whole, where llvm-mc cuts it | §44 | none | built |

## 15. The passes

No program is refused by a pass, and none is on by default (user 12-23, §34). A program that asks for the floating exceptions keeps
every floating operation (§12.4).

## 16. Languages calling each other (the boundary)

| limit | what happens | SPEC | held by | ruled |
|---|---|---|---|---|
| Python's `print` beside another side's output, to a pipe or a file | other: Python's lines are buffered and come later than the other side's printed after them | §36.0 | none | built |
| a side's library: OCaml's standard library, Python's modules, JavaScript's `console` | refused by name: an OCaml external the machine does not implement and a Python `import` of no built-in module by the check, `console` at the run ("console is not defined"); OCaml's unit is typed with no stdlib | §36.0 | `bin/core-kernel bound` (controls quartet-external, quartet-import) | built |
| a program of one's own across languages | not offered: no command builds a user's files, only the programs of test/core/bound and §53's | §36.0 | none | built |
| 10,000 calls in flight | stops: "nested N calls deep across the boundary: refused" | §36.8, §53.5 | test/core/bound/duo.expect | batch 12-22 |
| an exception or exit that jumps over another language's frames; a continuation entered again after its call returned | refused at the place: `escape`, `reentry` | §36.6 | the same | batch 12-22 |
| a call from a second thread, domain or worker | stops: "the boundary has one thread" | §36.8, §36.13 | the same | batch 12-22 |
| lists, tuples and strings | other: copied at the crossing, so a later change is not seen | §36 | the same | batch 12-22 |
| a value the other side cannot hold: OCaml's 63 bits, JavaScript's 2^53, a NaN's payload | stops: "no Number of js's holds it exactly" and kin | §53.2 | bin/core-kernel bound-sample | batch 12-22 |
| types without a form: an option of an option in JavaScript and Python; Haskell's lists of chars and tuples of more than 4; a handle inside a function's type | refused when the program is checked | §36.19, §53.2 | test/core/bound/bdiff | batch 12-22 |
| a cycle through two languages' own handles | other: never collected | §36.4 | test/core/bound/duo.expect | batch 12-22 |
| C++ and Rust in one program, each needing its own runtime (exceptions, the library) | refused at the link: it takes one runtime, and each has its own exception protocol under the same names. One of the two without its runtime links | §13, §34 | none | built as recommended by main 12-25, not ruled |
| an assembly file beside C, C++ or Rust units | no road that joins them; the whole executable as machine code is one | §47 | none | built as recommended by main 12-25, not ruled |
| a Rust module that unwinds, by the composed road (`bin/llvmi`) | refused: "llvmi links C++'s runtime alone"; the direct road takes it | §13 | none | built as recommended by main 12-25, not ruled |

## 17. What the reading found

### The SPEC said it, the code no longer has it

Corrected with this document, each a sentence (§35.12's count too, below):

- SPEC §62: "Left: the order of an assignment's place and value": cured by c-assign-order-1224 (doc/c/SPEC.md §13.3; test/c/run/assign-order.c).
- SPEC §44.10: "`clone` still not handed on": threads run since §44.11.
- doc/c/SPEC.md §12.2: `_Float128` and the decimals "out of eval": in since queue 522, as its §14 says.

Lists in the SPEC that a later section replaces, left as the record of their day: §14.13 (by §14.15), §22.10 (by §22.15 to §22.19),
§31.4 (by §31.8), §32.8 (by §32.40 to §32.51 for the later languages).

### The code refuses it, no text names it

Of about 2,160 refusal texts in arbace/kernel, arbace/c/build.ae and arbace/cpp/lower.ae, some 1,480 stand word for word in no document. Most are
checks of a lowering's own shape that no source program reaches (all of OCaml's, Haskell's, Python's and Scheme's lifts), or name a
class the SPEC describes in other words. Those a program can meet, now in the tables above but in no SPEC section:

- C: which calls `__builtin_apply_args` and `__builtin_apply` do not take (now said in c/SPEC §14),
  "#embed in an initializer (CS75)", `__builtin_clear_padding` "of a type with over N bytes of padding", "offsetof of a variably modified type";
- c2r: "the kernel profile has no heap" (only in K3-BRIEF.md), "a va_list stored in gcc's order", "a pointer to a variadic function";
- executables: "read-only data beyond 64 MiB";
- Java: "a variable arity method reference" and "a closing with no catch around its body": checks of the lowering's own shape, which no
  source program reaches (java-refs-1224). The analyzer makes a lambda of every reference of variable arity, and its `try` with
  resources always has a catch of Throwable around the body. Held by FxVarRef, FxWithRes and the control `variable-arity` of
  `bin/j2g-check order-interp`;
- MLIR: "a memref of memrefs", "an encoding of more than 16 levels" and about 40 more, each under a class the SPEC has;
- OCaml's typer (now TYPER §36) and Haskell's missing interfaces (§9), in no SPEC section.

### Two places that disagree

- §44.10 against §44.9 and §44.11, on threads: corrected, above.
- doc/c/SPEC.md §12.2 against its own §14, on `_Float128`: corrected, above.
- §35.12: "23 runs", where its own classes add up to 24 (19 since async, §35.13): corrected.
- The journal's batch confirmations against five rows then marked "asked" (`-ftrapv`, the 32-bit parameter, the packed volatile, the
  uncaught exception, x86's order): put to the user on 2026-12-24 (16:05 UTC). The first, second and fourth were to be built, and
  are: `-ftrapv` (c/SPEC §13.2; what stays of it, §2 and §3), the 32-bit parameter (c/SPEC §13.2) and the uncaught exception (§3),
  the rows of the last two gone. For the other two no wrong answer was found (doc/JOURNAL.md, "The user's rulings of 16:05 UTC").
