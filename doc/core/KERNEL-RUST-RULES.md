# What the kernel's C may rely on, and what rustc may assume

kflags-1226, 2026-12-26. The kernel compiles its C with options that give it a kinder meaning than the standard's
(`-fno-strict-overflow`, `-fno-strict-aliasing`, `-fno-delete-null-pointer-checks`, `-fno-allow-store-data-races`,
`-ftrivial-auto-var-init=zero`, `-fzero-init-padding-bits=all`, `-mpreferred-stack-boundary=3`). c2r (SPEC §15) prints that C as Rust,
which rustc compiles by Rust's rules. Where Rust lets rustc assume something the C does not promise, the fault is silent. This
survey goes through the rules one by one.

Measured: small units of our own writing, printed by c2r, compiled by rustc 1.99.1 (LLVM 23.1.3) at opt-level 0, 1, 2 and s, their assembly read beside
gcc 15.2.0's with the kernel's flags; and the assembly of 17 printed units of a small kernel with each option and without. "Safe" means the printed text has no
such licence, or that no level used one in these programs; it is no proof about every program.

## 1. The options of rustc

Four options are needed for the meaning, O1 to O4; O5 is there so that a unit's code is the same whole and over the shared crate, and O6 for the names. The demo sets them in one place (`bin/rust-sysroot`), for `core` and every unit; c2r's judge sets the same
(`c2r_rustc_options`, bin/lib/core/c2r-objects). `make rust-options` of the demo reads each back from an object, with each taken out as a control.

| gcc's promise | without the option | the option |
|---|---|---|
| O1. A null check after an access stays; address 0 is an address (`-fno-delete-null-pointer-checks`) | wrong, measured: `int v = *p; if (!p) return -1; return v;` loses its check | `-Cllvm-args=-force-attribute=null_pointer_is_valid` |
| O2. Two functions have two addresses | wrong, measured: `h = x ? nop_a : nop_b; h == nop_a` is constant when the bodies are equal | `-Zmerge-functions=disabled` (the kernel's own Rust sets it) |
| O3. The stack is aligned to 8, an object of 16 aligns its frame | wrong, measured: a local of `aligned(16)` or a `u128` trusts the caller | `-Zllvm_module_flag=override-stack-alignment:u32:8:max` |
| O4. A question about a pointer's low bits after an access through it stays, `*p = 0; if ((unsigned long) p & 7) bad ();` | wrong, measured: LLVM's pass InferAlignment takes the access for a proof and answers it, also in a later block, through a local, for a read or a volatile access | c2r hides the address it is asked of (SPEC §15.91), all that the kernel's build relies on, by measure; the fixtures' judge has `-Cllvm-args=-opt-disable=infer-alignment` too, and `-Cllvm-args=-opt-bisect-verbose=false`, which keeps the switch quiet |
| O5. (none: the meaning is the same) a function without a word about inlining is put in early, by rustc's MIR inliner, wherever it stands | other code at opt-level 2, measured (2026-12-30): over the shared crate, which had the option, a header's function that calls something was put in early, in the whole text not | `-Zcross-crate-inline-threshold=always`, for every file, whole and crate alike (the user, 2026-12-30, relayed by main) |
| O6. Two units' static objects of one name are two | two units of one crate name would have globals of one name, read in rustc's source: its hash is of the crate's name and the metadata | `-Cmetadata=NAME`, the unit's name whole, before `-` and `.` are turned into `_` for `--crate-name` (`c2r_crate_is`; ruled as built, the user, 2026-12-31) |

O1 reaches what is inlined from `core::ptr`, closures and the unit's own functions (measured on each). It is LLVM's switch for tests, not a promise of rustc's:
the read back is there for that. The kernel's own Rust sets neither O1 nor O3 in the tree the demo pins; its Rust is written to Rust's rules, the printed is not.
O2, O3 and O5 need `RUSTC_BOOTSTRAP=1`, as the kernel's Rust does.
O5 has private statics made global under rustc's own names (`_RNv..`, default visibility), where an exported or kept static leads to a function that names them: SPEC §15.43. A step that gives a unit's
symbols C's names back must make those local too, or two units' statics of one C name meet; and in a unit compiled with `relocation-model=pic` rustc reaches such a static through the GOT, as it
does any global of default visibility (rustc_codegen_llvm/src/mono_item.rs:243). `pie` and `static` reach it directly.
O4 is LLVM's switch for finding faults, no promise either: a pass that a later LLVM names otherwise would go on unseen, and only the fixtures `object-low-bits.c` and `a64-low-bits.c`, whose
controls are built without the option (`c2r-without`), would tell. What it costs was measured on the kernel's C, with clang 23.1.5 in rustc's place: of 31,707 functions in 826 units for x86-64 52 change,
by 49 instructions in all, and no row of a table is lost (2026-12-30).

## 2. What c2r printed wrong

| | gcc's promise | what c2r printed | verdict |
|---|---|---|---|
| T1 | `&p->m` is p's number plus an offset (`-fno-strict-overflow`) | `&raw mut (*p).m`, for LLVM inside an object, so never null | wrong, measured; cured |
| T2 | a static in a section, or `used`, is read from its memory | `static x: T = v`, folded and read-only | wrong, measured; cured |
| T3 | a compound literal stored writes its padding zero | a store of the members, the old bytes left | wrong, measured; cured |
| T4 | an empty asm statement given a pointer reads what it leads to | `asm!("")` without the pointer | wrong, measured; cured |
| T5 | the addresses of two objects defined elsewhere are compared as numbers | the comparison, folded: two objects have two addresses | wrong, measured; cured |
| T6 | (none by the standard; gcc copies it) the padding of a structure copied | `*a = *b`, which copies the members alone when they are two scalars | differs, measured; cured |

The smallest programs:

- **T1.** `while (&p->link) { p = DOWN(p, by); n++; }`, `DOWN` so many bytes off a pointer, down to the item whose link would stand at null: at s a loop that asks this had no end. O1 does not
  help: the address is computed as in bounds. The kernel's macros that ask this: `llist_for_each_entry` and its `_safe`, and a `container_of` of a null pointer whose
  member is tested after. Now the address is computed by `wrapping_byte_add(offset_of!(T, m))` where its number is asked (compared with null or by
  order, a truth, a conversion to an integer), followed through locals, conditionals and the unit's own functions (arbace.kernel.c2r.asked);
  elsewhere the plain place stays. Fixture `object-member-null`.
- **T2.** `static int knob __attribute__((section("knobs"))) = 9; int f(void) { return knob; }` answered 9 whatever the section's table had written.
  Now `static mut` with `#[used]`; `static mut` alone was still folded. A `const` one is folded by gcc too and stays. Fixture `object-static-seen`.
- **T3.** `*p = (struct key){ .c = 1, .i = i };` left the three bytes after `c`: a key hashed or compared by its bytes differs, and a structure given to a
  user carries old memory. Now the padding is written after the store, for a type that has some. Fixture `object-literal-pad`.
- **T4.** `int d[2]; d[0] = v; barrier_data(d);` lost the store. `memzero_explicit` ends with `barrier_data`, so a key stayed on the stack. Now the pointer is an
  input of `asm!` (SPEC §15.32, rule 10; the asm slices found it too). Fixture `object-asm-read`, mutant `asm-empty`.
- **T5.** `extern struct s a, b; int f(void) { return &a == &b; }` is 0 for rustc and a comparison for gcc. The linker's script gives one address two names: `jiffies` and
  `jiffies_64`, `const_current_task` and `current_task`. `for (p = &first; p != &last; p++)` over an empty table ran past its end. What rustc folds: `==` and `!=`, both the
  very start of an object of known size. What it does not: `<`, a difference, one past the end, two functions, an array of no length, which is how the kernel declares
  `__start_x[]` and `__stop_x[]`, and a list's head against a pointer read from memory. Now one side is hidden in a register (SPEC §15.45). Fixture `object-twin-names`.
- **T6.** `struct { u8 c; int i; }`, `{ void *p; int n; }`, `{ u8 c; short s; }`: rustc moves two scalars. Three members, an array, a union or a bit-field in it: the
  bytes, as gcc. Now `core::ptr::copy(b, a, 1)`, one move for two; where the value comes from no memory, zero in the padding (two short stores, where gcc has none).
  Where the kernel can see it, §6. Fixture `object-copy-pad`.

## 3. What T1 does not follow

- An address put into memory and read back is followed since SPEC §15.45, by the type pointed to: rustc does see through it (`h->first = &p->link; if (h->first)` lost its test, with O1
  too). One stored as `void *` and read as another type is not.
- An object's or a function's address against null: rustc answers, gcc compares. No symbol of the x86-64 kernel's link is at 0 (the per-CPU section was, in older kernels).
- `==` between a member's address and another pointer that is no constant (the end of a `list_for_each_entry`): left the plain place. By LLVM's
  reference the address is a poison value where the item is reckoned back from the list's head, which stands in none (`getelementptr inbounds` outside an object). Measured (promises-questions-1,
  2026-12-26): clang 23 writes `inbounds nuw` at a member's place too, from the same C with the kernel's flags, and the kernel is built and run with clang; at 2 and s rustc's
  loop is the comparison of the loaded pointer with the head, and its runs equal gcc's at 1, 2, 3 and s.
- **The measure** (built as recommended, not ruled by the user): *a promise clang also writes for the same C is one the kernel lives with; one that only rustc writes gets a cure, or a line here that
  says why it holds.*
- A union's or a bit-field's member: a bit-field has no address in C.

### 3.1 The words rustc writes and clang does not

Counted before any pass over 24 small forms (promises-questions-1: `prom.c`, c2r's print of it, clang's of the same C).

| word | ours, clang's | which printed form | does it hold? |
|---|---|---|---|
| `noalias`, `dereferenceable`, `nonnull` of a parameter | 6, 4, 2; 0 | the panics alone: an index past a declared length (`offs[cpu as usize]`: its `&Location`), a call through a null function pointer (`c2r_rt::null_call`: the message and its `&Location`), a call and a declaration each | yes: constants of rustc's own, in no C object |
| the same, not in the 24 | | a guard's `drop(&mut self)` (`c2r_rt::Cleanup`, gcc's `cleanup`) | yes: the guard, a local of c2r's whose address nothing else has |
| the same, not in the 24 | | a structure over 16 bytes given back or passed between the unit's own functions, or by `read_volatile`: rustc's pointer to a temporary of its own | yes: rustc makes the temporary |
| `nonnull`, not in the 24 | | `AtomicT::from_ptr(p)`, a `&` of p | the access itself says as much, but for an object at address 0; no `__atomic` builtin in the kernel units printed |
| `!nonnull` | 1; 0 | a function pointer's value in `match f { Some(g) => .. }` | yes: after its test |
| `assume` | 2; 0 | `wrapping_shl`, `wrapping_shr`: the count under the width | yes: masked just before |
| `!noundef` | 45; 1 | each load of an integer or a pointer | see below |
| `mustprogress` | 0; 1 | | ours promises less |

`!noundef` says that the value loaded is not undefined. A load that races is, by LLVM's reference, and C's plain loads race. LLVM can only act on it where it knows the bytes undefined: a local
never written (c2r's begin as zero) or fresh memory of an allocator it knows by an attribute, which c2r's declarations do not have. No program of ours shows a difference; this is by reading, not measured.

## 4. What is safe

| Rule | gcc's promise | what c2r prints | verdict |
|---|---|---|---|
| Pointer steps | wrap (`-fno-strict-overflow`) | `wrapping_add`, `wrapping_sub`, `container_of` too | safe |
| `p + n < p`, differences, one past the end | as numbers | `as usize` comparisons | safe |
| `ERR_PTR`, dangling pointers held | allowed | raw pointers; no reference is made in an object | safe |
| Misaligned, packed | x86 allows; packed by attribute | `read_unaligned`, `write_unaligned` where C says packed | safe |
| Aliasing by type | off | raw pointers have none; a `*mut` argument is no `noalias` | safe |
| Signed overflow, shifts by a variable | wrap; the count masked by the CPU | `wrapping_*` | safe |
| Data races on plain words | no store invented, none torn (`-fno-allow-store-data-races`) | plain reads and writes | none seen; Rust calls a race undefined, so this rests on LLVM |
| `READ_ONCE`, `WRITE_ONCE` | one access | `read_volatile`, `write_volatile`; of a structure or a union by scalars, in gcc's pieces (SPEC §15.68) | safe; by the structure's type rustc stored `{ u32, u32 }` in halves, measured, cured |
| Uninitialized locals | zero (`-ftrivial-auto-var-init=zero`) | initialized zero | safe |
| `_Bool`, enums | any byte read is a value | `u8`, integers: no invalid value | safe |
| Unions | bytes | a Rust union | safe |
| Loops without effect | may be dropped in C; kept when the condition is constant | `loop`, `while` | safe |
| Small integer arguments | the callee widens again | rustc's callee trusts the caller's widening | differs, measured; no caller of the kernel's found that does not widen (§4.1) |
| Small integer results | the caller widens | rustc's caller widens too (`movzbl %al`) | safe, an assembler function's result too |
| Structures by value, variadics, `__int128` | the psABI | `extern "C"`, `#[repr(C)]` | safe on the sizes tried (3 to 24 bytes); a packed one that holds a structure of bit-fields, or an array of packed ones, may go elsewhere: refused (SPEC §15.60, 5) |
| Red zone, SSE, code model, unwinding | by options | by the target and the options | safe |

### 4.1 An argument narrower than 32 bits

`int f(u8 x) { return x; }` is `movzbl %dil, %eax` for gcc and `movl %edi, %eax` for rustc, which trusts bits 8 to 31 (`zeroext`, `signext` for signed types). A caller
that leaves something there is misread. gcc's and rustc's callers widen. Clang 23.1.6 compiles the C to the same trusting code as rustc, so a kernel built by clang, which
its sources support, has the same need: a caller that does not widen would be a fault there already.

The callers no compiler made were searched for in the pinned tree: each name a 64-bit `.S` file of arch/x86 calls, and each called from an asm text or a thunk macro
in arch/x86, kernel, lib, init, mm, include, virt and parts of drivers, whose C prototype has such a parameter. Four functions, and each caller widens:

| C function | its caller | how it widens |
|---|---|---|
| `x86_acpi_enter_sleep_state(u8)` | wakeup_64.S | a constant moved as 32 bits |
| `vmread_error_trampoline2(.., bool)` | vmenter.S | a pushed constant, loaded as a word |
| `__pv_queued_spin_unlock_slowpath(.., u8)` | an asm text | `movzbl` before the call |
| `xo1_do_sleep(u8)` | a 32-bit file | a pushed constant |

paravirt's calls convert each argument to `unsigned long` first, and a static call is a direct call the compiler widened for. A function pointer called through another
type is what the kernel's own control flow check (kCFI) traps. Not examined: calls the BPF compiler makes, and the names a macro of assembler builds.

So c2r keeps `u8`. Printing such a parameter as `u32` and narrowing it (`let x = x as u8;`) gives gcc's code exactly: one `movzbl` of 3 or 4 bytes where the value is used wide,
none where it is stored or tested as a byte, and a signature that no longer says the C's type, at each declaration and pointer type too. Proposed only if a caller is found
that does not widen.

## 5. What differs, and says so

- An index past a declared length, a division by zero, `MIN / -1`, `__builtin_unreachable` reached, a call through a null function pointer: Rust panics where
  gcc's code traps or runs on.
- A constant shift by the width or more: Rust masks, gcc gives 0. Undefined in C.
- Refused by name: a `weakref`, or some calls of a weak function left undefined (SPEC §15.20), some aliases of an object (a weak one of an object the unit writes, one at another type or declared in a block alone: SPEC §15.52), a negative constant index.
- Not set, following gcc's: `-fmin-function-alignment=16` (`-Zmin-function-alignment` exists). A kernel configured with retpolines, IBT or function
  tracing needs rustc's own options for them.

## 6. Where the kernel can see a copy's padding

A search of the pinned tree's structure definitions finds about 2,200 of two members of unlike size (by their text, so a heuristic). A variable or a type of one is handed on by its bytes,
with a `sizeof`, in 14 files: 13 calls of `copy_to_user`, 4 of `memcmp`, one of `nla_put`, one of `put_cmsg`; none of `jhash` or its kin, and no `cmpxchg` over a union with such a member was
found. Ten of the files are drivers', four the network's (Bluetooth's bnep and hidp, rtnetlink, rds). Those read (komeda, bnx2x, ocelot, sdfec) copy by `memcpy`, or clear by
`memset` and store members; `memset` and member stores keep the padding in Rust too. So no fault of the kernel's is shown, and a leak needs an assignment before one of those calls.
The search does not see a pointer handed to another function that copies it, nor a pair inside a larger structure, whose own assignment rustc copies as bytes.

## 7. How often, and what it costs

32 units of the kernel were printed with these rules, the 23 of the demo and nine more (kobject, klist, llist, plist, radix-tree, random32, iomem, user, smpboot; a tenth, rhashtable, is refused by
name as before, for two functions). rustc accepts each with the demo's flags. 37,191 instructions in all; linked and booted none.

| rule | places in the 32 units | instructions |
|---|---|---|
| T1, T1 through memory: an address by `wrapping_byte_add` | 155 lines in 12 units, beside 772 plain member addresses | through memory, measured on three units: 21 lines more and 2 instructions of 5,362 in serial_core, 4 lines and none in radix-tree, nothing in kobject |
| T5: one side of a comparison hidden | none | gcc's count on the fixture: 5 for `return &a == &b` |
| T6: a copy by `core::ptr::copy` | none | 2 fewer for each copy; for a value of no memory 2 stores more |

So T5 and T6 change no unit printed so far: the analysis found no comparison in which both sides may be the address of an object of known size defined elsewhere, and no structure of two
scalars with padding assigned.

## 8. Alpine's options, one by one

The option list of the 19 units of Alpine's linux-lts 7.3.11 that were read is one list, but that two units end in `-fno-stack-protector`. *Kept*: the
printed Rust means what the C means. *Nothing*: the option says nothing about the program's meaning. *Not kept*: with what is seen then. "Given to rustc" is the build's to do; `objects.tsv` names what
a unit's Rust leaves out (SPEC §15.64).

| option | verdict | |
|---|---|---|
| `-ftrivial-auto-var-init=zero` | kept | every local has a value: no `MaybeUninit` is printed, no `let` without one that a path could read. What a switch's head or a jump passes over, where gcc leaves the frame's old bytes (measured at every level), is zero or its last value. `__attribute__((uninitialized))` is printed as zero: correct, and it costs the stores (libeth's XDP code asks for it; none of the 19 units). An array whose length is known at run time is refused by name |
| `-fzero-init-padding-bits=all` | kept, with a cure | declared objects, literals, a union's rest: as before. **Wrong until now:** a member or an element initialized from a whole value (`struct msg m = { .at = *p }`) held the frame's old bytes in its padding (SPEC §15.33, `object-member-pad.c`) |
| `-fno-strict-overflow` | kept | wrapping operations; a member's address by T1 |
| `-fno-strict-aliasing` | kept | Rust's raw pointers have no such rule |
| `-fno-delete-null-pointer-checks` | kept | given to rustc (§1, O1) |
| `-mpreferred-stack-boundary=3` | kept | given to rustc (§1, O3) |
| `-funsigned-char`, `-fshort-wchar`, `-fms-extensions`, `-std=gnu11` | kept | read by the C reader |
| `-fno-common`, `-fno-builtin-wcslen` | kept | one definition; wcslen is a call as any |
| `-mno-sse`, `-mno-sse2`, `-mno-sse4a`, `-mno-avx`, `-mno-mmx`, `-mno-3dnow`, `-mno-80387`, `-mno-fp-ret-in-387` | kept | a floating value but in memory is refused by name; the target has none of the registers |
| `-mno-red-zone`, `-mcmodel=kernel`, `-fno-PIE`, `-m64`, `-march=x86-64` | kept | given to rustc |
| `-fstrict-flex-arrays=3` | kept where it is asked | c2r's sizes for FORTIFY read it from the unit's options (branch kernel-fortify-1226); before that branch every size is "unknown", and no check of FORTIFY is in the Rust |
| `-fno-allow-store-data-races` | not judged here | another slice's |
| `-fcf-protection=branch` | not kept until rustc is told | an indirect call of a function without `endbr64` faults where IBT is on |
| `-fpatchable-function-entry=16,16` | not kept until rustc is told | who writes into the 16 bytes before a function (call thunks, FineIBT, ftrace) would write into the function before it, unless it looks first. A naked function gets none from rustc: c2r writes its wrappers with the bytes (SPEC §15.36) |
| `-mindirect-branch=thunk-extern`, `-mindirect-branch-register`, `-mindirect-branch-cs-prefix`, `-mfunction-return=thunk-extern`, `-fno-jump-tables` | not kept until rustc is told | no result differs; the processor's leaks these close stay open, and objtool names each place |
| `-fzero-call-used-regs=used-gpr` | not kept | rustc has nothing for it: a function returns with old values in the registers a caller may not read. LLVM has an attribute of that name, and `-Cllvm-args=-forceattrs-csv-path=FILE` gives it, a line `FUNCTION,zero-call-used-regs=used-gpr` for each function by its name in the object (tried on small texts, 2026-12-28); what a function hands on in a call in the last place it then clears at none of its returns |
| `-fstack-protector-strong`, `-mstack-protector-guard-reg=gs`, `-mstack-protector-guard-symbol=...` | kept by a build that asks LLVM for it as below, else not | without it an overflow of a frame is not noticed; the entry c2r writes itself for a variadic function has the guard (SPEC §15.36, §15.69). `-Zstack-protector=strong` is **not** the answer: measured, rustc's code reads `__stack_chk_guard(%rip)`, not the processor's own word through gs; by the kernel's sources (not tried) that is the image's template of a per-CPU object. A way, tried on small texts (2026-12-28): the attribute `sspstrong` by the same file, a target whose LLVM name is `x86_64-unknown-linux-gnu`, a number for the guard's place (`-Zllvm_module_flag=stack-protector-guard-offset:u32:N:max`), and `bin/repr-asm objcopy --stack-guard=%gs:N=SYMBOL` behind rustc (arbace.asm.guard); arm64 with the plain target and `--stack-guard=sp_el0+OFFSET` |
| `-fplugin=latent_entropy_plugin.so` | not kept | a function marked `__latent_entropy` (each `__init` one is) mixes nothing into `latent_entropy`: less randomness at boot, no result else. The two objects it fills at compile time (`compiletime_seed`, `latent_entropy`) begin with bytes of a file the build gives (`c2r-objects --entropy FILE`, SPEC §15.89); without one they are zero, and the unit's row says so. **Until now the option refused the unit's reading**, so none of the 19 was read with its own list; c2r takes this one plugin and names it, any other is refused (SPEC §15.64) |
| `-fno-stack-clash-protection` | not kept | rustc's code writes a zero into each page of a frame over a page: seen by nobody |
| `-fconserve-stack` | not kept | gcc bounds what inlining adds to a frame; rustc doesn't. A deep call chain has less room |
| `-fomit-frame-pointer`, `-fno-asynchronous-unwind-tables`, `-fmin-function-alignment=16` | nothing | given to rustc or its default; the last is needed with the 16 bytes before a function |
| `-O2`, `-falign-jumps=1`, `-falign-loops=1`, `-mtune=generic`, `-mskip-rax-setup`, `-fno-stack-check`, `-g`, `-gdwarf-5` | nothing | rustc sets `al` before a variadic call, which the callee doesn't read |

**An option is read from the unit's line, not assumed.** The zeros of a declaration, a literal's padding and a union's rest are printed only for a unit with one of the two zero options (`:zero-init`). One word for
both: with one of them alone the other's zeros are printed too, a value gcc leaves open. Open: `-fzero-init-padding-bits=unions`, which the kernel doesn't give, is read as nothing.

**What gcc itself doesn't promise.** `*p = v` of a local set member by member, a structure returned or passed in registers: gcc 15.2.0 leaves old bytes in the padding there at some levels
(measured: `struct key v; v.c = 1; v.i = i; *o = v;`), under both options. c2r prints zeros for the stores, and for a value given away but a pair of scalars (SPEC §15.45).
