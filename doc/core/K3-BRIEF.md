# K3: the kernel's boot transcript on c2r's core passes, a brief

Status: a design note with measurements, queue 804, 2026-12-18. **Nothing is built**; no file under `arbace/`, `bin/` or
`test/` changed. Base: branch `k3-brief-804-1218` from `00d2379c7` (K2 round 13). The decisions (§6) are the user's; the
questions (§7) are for the coordinator, who answers them from the demo's tree (`/root/kernel-demo`, not on this host). SPEC
§15.12 points here.

Sources:

- doc/KERNEL-DEMO-SURVEY.md, the demo's plan: K0-K8 (§8), KDS1-KDS15 (§11), the ladder (§6), the judges (§7);
- doc/C23-SURVEY.md, "As built: kernel-demo K1" (K1 done 2026-12-07; KDS20-KDS24);
- doc/core/SPEC.md §15 (c2r, K2's scope, D2) and §15.11 (round 13), with c2r's classes in test/core/c2r-divergences.edn;
- Linux 7.3.8's pinned tarball (`https://cdn.kernel.org/pub/linux/kernel/v7.x/linux-7.3.8.tar.xz`, 162,697,748 bytes, SHA-256
  `92e118f37ec9971bb20f91144cc5907fac4af7899f60109681ce2462e0e22eec`). It was fetched on 2026-12-18 at 20:26 UTC into this
  worktree's `.tmp/804/`, and its SHA-256 matched the pin. Only `init`, `kernel`, `lib`, `mm`, `arch/x86`, `include`,
  `drivers/tty` and five files were extracted, and all of it was deleted at the end. It is GPL-2.0: this note quotes only paths,
  names and counts.

## 1. Where K3 starts

K3 (survey §8) is the ladder. It consists of:

- the demo's driver, which swaps one C object for a Rust one and relinks (KDS9 (a));
- `core.o` and a panic handler;
- the executed-set measurement;
- **the first ten leaf TUs in Rust, with the transcript identical**;
- the Rust mutant control, which must fail.

Two things have changed since the survey:

- **K1 is done.** All 539 vmlinux TUs were read from gcc's `-E`, printed, compiled and linked to the reference's vmlinux byte
  for byte. That kernel boots to 128 of 129 lines byte for byte, the 129th being the sched offset (doc/C23-SURVEY.md). The
  demo's records are on `/root/kernel-demo`'s branch `k1-print-proof` (`b148736`), not merged. K1 read and printed; it did not
  check (KDS22).
- **c2r exists, as core passes** (SPEC §15, 13 rounds). It works over cstruct's structured dialect and is judged by
  rust-front's route plus ci.
  - Its scope is K2's, with goto tiers 1-2 and the dispatch tier D, alloca, VLAs, va words and 128-bit integers.
  - Its program shape is hosted: one crate a program, `#![no_std] #![no_main]`, C's `main` started by musl's crt, musl
    declared, a panic handler calling musl's `abort` (§15.1).
  - It reaches functions from `main` (c2r's `reachable`).

**The gap between them** is the program shape, not the C. A kernel TU has no `main`. It defines external functions and
section-placed objects that other objects call and read, and it names objects it does not define (`boot_command_line`, the
linker script's `__bss_start` and section bounds). It links against the kernel, not musl. It runs on `x86_64-unknown-none`,
where c2r_rt's `raise(SIGFPE)`, `malloc` and `abort` do not exist. Slice K3-S1 (§5) is that shape.

## 2. The boot path, in the pinned tree

The path below follows KDS15 (a): the bzImage by the 32-bit boot protocol, as kdvmm boots it.

### 2.1 The wrapper (stays C until K6, KDS15 (a))

- The VMM enters `startup_32` (`arch/x86/boot/compressed/head_64.S:82`).
- `extract_kernel` (`arch/x86/boot/compressed/misc.c:407`) decompresses vmlinux with xz. It is helped by `pgtable_64.c`,
  `ident_map_64.c`, `idt_64.c`, `string.c`, `cmdline.c`, `error.c` and, under `RANDOMIZE_BASE`, `kaslr.c`.
- These are the bzImage's 30 C files (survey §1.3), not vmlinux's, and not K3's.

### 2.2 vmlinux, from its first instruction to the first transcript line

| step | file:line (7.3.8) | what |
|---|---|---|
| 1 | `arch/x86/kernel/head_64.S:38` `startup_64` | assembler (K6); calls the `.pi` C below, then `initial_code` (`:479`, `x86_64_start_kernel`) |
| 2 | `arch/x86/boot/startup/gdt_idt.c:49` `startup_64_setup_gdt_idt`, `map_kernel.c:87` `__startup_64` | position-independent C (`__pi_` symbols, objcopy'd: survey §1.3's two `.pi` objects) |
| 3 | `arch/x86/kernel/head64.c:222` `x86_64_start_kernel`, `:294` `x86_64_start_reservations` | the early page tables, `clear_bss`, `copy_bootdata`, the early IDT |
| 4 | `init/main.c:987` `start_kernel` | `pr_notice("%s", linux_banner)` (`:1008`; the banner is `init/version-timestamp.c:24`) **into the log buffer only**: no console yet |
| 5 | `arch/x86/kernel/setup.c:884` `setup_arch` | e820 (`arch/x86/kernel/e820.c`), the early parameters (`parse_early_param` → `kernel/params.c` → `lib/cmdline.c`) |
| 6 | `init/main.c` | `setup_log_buf`, `trap_init`, `mm_core_init`, `sched_init`, `time_init` (`:1045`-`:1103`) |
| 7 | `kernel/printk/printk.c:4410` `console_init` | runs the console initcalls: `univ8250_console_init` (`drivers/tty/serial/8250/8250_core.c:534`) → `register_console` (`printk.c:4063`) |
| 8 | `printk.c`, `nbcon.c`, `printk_ringbuffer.c` | the 8250 console is `CON_NBCON \| CON_PRINTBUFFER` (`8250_core.c` near `:528`): the buffered records, the banner first, are replayed through nbcon (`nbcon_emit_next_record`, `nbcon.c:980`) |
| 9 | `8250_core.c:393` `univ8250_console_write_atomic` → `8250_port.c:3442` `serial8250_console_write` → `serial_core.c:2130` `uart_console_write` → `serial8250_console_putchar` → `io_serial_out` (`8250_port.c:412`) → `outb` (`arch/x86/include/asm/shared/io.h`, asm) | the bytes on port 0x3f8 |

Every line's text comes from `vprintk_emit` (`printk.c:2423`) → `vprintk_store` (`:2269`) → `printk_sprint` (`:2216`) →
`vsnprintf` (`lib/vsprintf.c:2864`), stored by `prb_reserve` (`printk_ringbuffer.c:1655`). The endpoint is `init/main.c:1627`'s
panic, after `prepare_namespace` (`init/do_mounts.c:457`) and `kernel/panic.c`.

**What this means for the ladder.** Nothing reaches the transcript until step 7. Every TU in steps 1-6 runs silently and must be
right, or the transcript is empty rather than different. A Rust TU on that stretch that breaks gives no line to compare: the
judge's verdict is "no transcript", and debugging needs a side channel. The candidates are `earlyprintk=serial`, which changes
the command line and so the transcript, or KDS15 (b)'s PVH entry; K3-Q7 asks what kdvmm has. The executed set (KDS §6.2) is not
measured yet (K3-Q5).

## 3. What c2r refuses on the way: measured

### 3.1 Preprocessing without a host toolchain

A kernel TU needs:

- its configuration (`include/generated/autoconf.h`, from kconfig, a host C program);
- the generated headers;
- the kernel's command line: `-nostdinc`, the arch and generated include directories, `-include` of `compiler-version.h`,
  `kconfig.h` and `compiler_types.h`, and `-D__KERNEL__ -DKBUILD_*`.

This host has no gcc (the brief forbids host toolchains) and no kconfig binary. K1 read gcc's `-E` output, made on the demo's
host, and the demo's `.config` is not here. So **an exact measurement is not possible here**. The probe measured what can be
measured, with every approximation named:

- **The configuration:** `approx.config`, 269 lines by hand, from the survey's §1.2. To those it adds:
  - the 178 unconditional `select`s of `config X86` and `config X86_64` (`arch/x86/Kconfig`);
  - the 74 unconditional `int`/`hex`/`string` defaults of the extracted Kconfig files;
  - `Kconfig.cpufeatures`'s required and disabled features, by their `depends on` under this configuration.

  That makes 516 `#define`s against the real configuration's 499 `=y` plus its values. **It is an approximation, not the
  demo's configuration** (K3-Q2).
- **Exact given that configuration:**
  - `cpufeaturemasks.h`, by the kernel's own `arch/x86/tools/cpufeaturemasks.awk`;
  - `timeconst.h`, by `bc` over `kernel/time/timeconst.bc` at HZ 250, as `Kbuild` makes it;
  - the syscall numbers, by awk over `syscall_{32,64}.tbl`;
  - Kbuild's `asm-generic` wrappers, from the `mandatory-y` and `generic-y` lists;
  - `utsrelease.h`, `compile.h` and `version.h`.
- **Placeholders** (each is a compiler's output: `gcc -S` of a C file):
  - `asm-offsets.h`, empty;
  - `rq-offsets.h`, with `RQ_nr_pinned` 0;
  - `bounds.h`, by hand.
- **The kernel's `-include`s:** through a wrapper file per TU, because cstruct's reader (`read-tu`, repr/c's own preprocessor
  and checker) takes `-D`, `-I` and `-std` but not `-include` (survey §1.5).

**What this found in Arbace (general GNU C, not the kernel's).** Three preprocessor gaps and one checker gap. Each was spelled
around in the scratch only, so the measurement could go on:

1. **The preprocessor, GNU's comma paste with a named variadic parameter.** `, ## X` where the parameter is spelled `X...`
   (`include/linux/args.h:22`'s `COUNT_ARGS`, `alternative.h`'s `alternative_input`) drops the comma for an empty `X` in gcc.
   repr/c's `pp.ae` (`subst`, near line 1039) applies the rule only to the token `__VA_ARGS__`. Every kernel TU stopped there.
2. **The preprocessor, `,##__VA_ARGS__` with no space before `##`.** Here gcc keeps the comma and appends the arguments when
   they are present; `pp.ae` does so only when a space preceded `##` (its `space-deleted`), and otherwise pastes `,` to the first
   argument, an error. `arch/x86/include/asm/asm.h:14-20`'s `__ASM_FORM` stopped every TU.
3. **The preprocessor, `_Pragma` with a macro-expanded operand.** `__diag_push()` expands to `_Pragma(__diag_str(...))`.
   `lib/vsprintf.c:1713` stops with "expected string-literal". The probe did not work around it, so vsprintf.c is unmeasured.
4. **The checker, the size of a packed enum.** `enum e { ... } __packed;` is one byte in gcc. The checker gives 4, so
   `static_assert(sizeof(enum ...) == 1)` fails in `arch/x86/include/asm/cpuid/types.h:71,105` and
   `include/linux/rw_hint.h:22`, which nearly every TU includes. K1 fixed the *printing* of an enum's attributes after its braces
   (doc/C23-SURVEY.md), not its layout. **This is a layout bug, not only a check**: a struct holding such an enum gets
   other offsets, and c2r's layout lines are the checker's numbers. KDS22 (the checker over the kernel's units) meets it first.

Gaps 1-3 matter only for KDS12 (b), the port's own preprocessing. K1's path, KDS12 (a), reads gcc's `-E`, where they never arise.
Gap 4 matters on either path. The workarounds were:

- for 1 and 2, a patched copy of `pp.ae`, loaded in the probe's process before the tree's (two conditions changed);
- for 4, the three `static_assert` lines turned into comments in the scratch copy of the tree.

### 3.2 The raise

The probe was a scratch namespace (`k3probe.ae`, not committed, kept with its rows, the configuration files and `gen.sh` in
this worktree's `.tmp/804/keep/`). For each TU it ran:

1. cstruct's `read-tu` (`-std=gnu11 -D__KERNEL__ -funsigned-char -ffreestanding -fno-builtin`, the include path above);
2. `cstruct/raise`;
3. c2r's `translate-program`, with `reachable` redefined to start from every function of external linkage and every file-scope
   object (initcall entries, the console's `struct console`, ops tables), instead of from `main`.

This is the raise-only mode: no Rust is printed to a file, built or run. Every function reached gets c2r's verdict:

- printed, on rung S, V, U or D;
- not yet, with its cause;
- refused, with its class.

The functions reached include the header's `static inline` functions the TU uses, as gcc compiles them into the object (KDS
§4.7). Below, each function is "own" when its name is defined in the TU's `.c` file (a regular expression over the file) and
"hdr" otherwise.

The list was 22 TUs, the path of §2.2 plus the survey's lib leaves (§6.2). It ran in two batches, on CPUs 0-3, one process,
`ulimit -v` 8 GiB and GOMEMLIMIT 6 GiB:

- batch a, 2026-12-18 21:09:46-21:29:42 UTC;
- batch b, 21:29:46-21:46:05 UTC.

In all, 974 s were spent reading and 1,164 s raising. Of the 22 TUs, 21 read and raised: `lib/vsprintf.c` stopped at gap 3, and
`lib/ctype.c` reaches no function (it is a table).

| TU | own: functions / printed / not yet / refused | hdr: functions / printed / not yet / refused |
|---|---|---|
| `arch/x86/kernel/head64.c` | 10 / 6 / 3 / 1 | 29 / 21 / 2 / 6 |
| `init/main.c` | 52 / 36 / 14 / 2 | 100 / 82 / 8 / 10 |
| `arch/x86/kernel/setup.c` | 23 / 14 / 8 / 1 | 52 / 44 / 4 / 4 |
| `arch/x86/kernel/e820.c` | 42 / 32 / 8 / 2 | 11 / 5 / 2 / 4 |
| `kernel/params.c` | 27 / 10 / 17 / 0 | 43 / 15 / 23 / 5 |
| `lib/cmdline.c` | 6 / 4 / 2 / 0 | 1 / 1 / 0 / 0 |
| `kernel/printk/printk.c` | 134 / 81 / 41 / 12 | 146 / 101 / 29 / 16 |
| `kernel/printk/printk_ringbuffer.c` | 41 / 32 / 9 / 0 | 50 / 41 / 2 / 7 |
| `kernel/printk/nbcon.c` | 51 / 16 / 34 / 1 | 87 / 60 / 13 / 14 |
| `kernel/printk/printk_safe.c` | 9 / 6 / 1 / 2 | 18 / 12 / 3 / 3 |
| `lib/string.c` | 29 / 27 / 1 / 1 | 8 / 5 / 2 / 1 |
| `lib/kstrtox.c` | 18 / 15 / 3 / 0 | 20 / 7 / 12 / 1 |
| `lib/hexdump.c` | 5 / 3 / 2 / 0 | 2 / 1 / 1 / 0 |
| `lib/sort.c` | 12 / 8 / 4 / 0 | 3 / 2 / 0 / 1 |
| `lib/bitmap.c` | 34 / 29 / 5 / 0 | 36 / 12 / 15 / 9 |
| `drivers/tty/serial/8250/8250_core.c` | 29 / 17 / 11 / 1 | 86 / 62 / 13 / 11 |
| `drivers/tty/serial/8250/8250_port.c` | 131 / 110 / 19 / 2 | 140 / 101 / 22 / 17 |
| `drivers/tty/serial/serial_core.c` | 104 / 63 / 37 / 4 | 164 / 108 / 39 / 17 |
| `kernel/panic.c` | 40 / 28 / 12 / 0 | 75 / 48 / 11 / 16 |
| `init/do_mounts.c` | 23 / 20 / 3 / 0 | 17 / 11 / 3 / 3 |
| **20 TUs with functions** | **820 / 557 / 234 / 29** | **1,088 / 744 / 204 / 145** (648 distinct names) |

The printed functions by rung:

- own: S 62, V 405, U 82, D 8;
- hdr: S 446, V 261, U 32.

**By class, against round 13's classes:**

| class | own | hdr | note |
|---|---|---|---|
| `c2r-asm` | 22 | 145 (51 distinct) | a non-empty asm statement in the function. The commonest header ones: `native_save_fl` (17 TUs), `__kmalloc_index` (10), `native_irq_enable`/`_disable` (8 each), `__preempt_count_add`/`_dec_and_test` (8), `variable_test_bit` (7), `native_pause`, `get_current`, `instrument_atomic_write` (6). Own: `start_kernel`, `x86_64_start_kernel`, `vprintk_emit`, `console_trylock_spinning`, `strlcat`, ... |
| `c2r-frame` | 3 | 0 | `console_trylock`, `__console_unlock`, `console_unblank`: `__builtin_return_address` (`_RET_IP_`, lockdep's) |
| `c2r-unraised` | 4 | 0 | a jump out of a statement expression cstruct leaves as a `core.form` (`devkmsg_read`, `syslog_print`, `legacy_kthread_func`); a goto into a block as well (`serial_core_remove_one_port`) |
| `c2r-vla`, `c2r-va`, `c2r-wide`, `c2r-setjmp`, `c2r-nested`, `c2r-escape` | 0 | 0 | none reached. The variadic definitions (`vprintk`-family, `panic`) are printed as round 10's V |
| `c2r-address` | n/a | n/a | a run's class. The kernel's equivalent is the transcript's `:layout-address` (KDS §7.1) |

**Not yet, by cause (own and hdr together, 438):**

| cause | count | what it is in the kernel |
|---|---|---|
| shape: a reference to (no name) | 195 | `__func__`: every `pr_*`/`WARN`/`BUG` site names it (checked on a 7-line fixture: `return __func__;` gives exactly this) |
| aggregate: an unnamed member | 128 (+4 initializers) | anonymous struct and union members (`struct page`, `task_struct`, `pid`, `cr4` shadows): KDS §4.1 |
| builtin: `__builtin_constant_p` | 80 | `test_bit`, `kmalloc`'s size class, `__fortify`-free headers: KDS R8 |
| type: an array of no size | 22 | `extern char boot_command_line[]`, the linker script's section bounds (`__setup_start`, `__initcall_start`, `__bss_start`), `extern` arrays |
| builtin: `__builtin_object_size` | 3 | FORTIFY is off: gcc's "unknown" folds (KDS §4.7) |
| the rest | 6 | a block-scope static's non-constant initializer (2), a designated initializer with effects (2), a case label of no constant (1), a bit-field layout member (1) |

**What the real configuration would change (K3-Q2).** It would change:

- which `static inline` functions a TU reaches, so the hdr column. `CONFIG_*` selects alternatives inside the headers, so the
  asm counts move most;
- `bounds.h` and the offsets, which here are placeholders. They feed `static_assert`s and array sizes, so a TU that read here
  could fail the checker with the real ones, or the reverse.

The own column's causes are the C of the TU's file, and they would move little. The order of the causes (`__func__`, anonymous
members, `__builtin_constant_p`, asm) is unlikely to change: each sits in macros every TU uses.

## 4. What c2r lacks for a kernel TU, beyond its refusals

- **The program shape (K3-S1).** It needs:
  - a TU as one Rust object: `#![no_std]`, a library, no `main`;
  - roots as the probe's: external functions and file-scope objects;
  - the TU's undefined functions and objects declared in `unsafe extern "C"` (objects as `static mut`, arrays of no size as
    `[T; 0]`);
  - no musl and no c2r_rt helper that calls libc;
  - a panic handler that is the demo's, calling the kernel's `panic()` (KDS §6.1).
- **The attributes (KDS §4.6-§4.7):**
  - `section` → `#[unsafe(link_section)]`, which initcalls and `__init` need;
  - `used`, `no_mangle` on external definitions, `export_name` for statics that asm names;
  - `weak` and `alias` through `global_asm!`;
  - `noreturn` → `-> !`;
  - `__always_inline`, `noinline` and `cold`.

  c2r prints none of these today: a hosted program never needed them.
- **The runtime's kernel profile.** K2-Q9 (a) made division by zero ci's SIGFPE (c2r_rt's `raise`). In the kernel it is x86's
  `#DE` (KDS §4.2's `:div-zero-check`), and `alloca` and VLAs do not occur (`-Wvla`). The runtime module needs a second profile
  with no libc.
- **The judge.** c2r's check-time judge runs a hosted program on rust-front's route against ci (§15.5). A kernel TU runs only in
  the boot, which is the demo's (rustc, `x86_64-unknown-none`, kdvmm): the oracle tier's tools, not check time (CLAUDE.md). The
  Arbace side therefore needs a hosted stand-in for the TU shape (K3-D2).

## 5. Slices and sizes

The pace so far: c2r is 3,761 lines (`arbace/kernel/c2r.ae`, 221 `defn`s), written over 13 rounds in 2.5 days, with 466 lines
of `bin/lib/core/c2r` and 301 of `test/core/c2r.ae`. Each estimate below counts lines of c2r (and cstruct or the checker) plus
fixtures, and the classes it lifts on §3's list.

| slice | what | lifts (§3) | fixtures | estimate |
|---|---|---|---|---|
| **K3-S0** | the checker's packed enum (gap 4), with a fixture of `test/c/c23/`; KDS22's check over K1's 539 units on the demo's host (gcc `-E` texts) as the census of what else the checker refuses | the `static_assert`s; layout of structs holding packed enums | `gnu_packed_enum.c` (sizes 1/2/4, in structs, `sizeof`) | 20-40 lines; the 539-unit check is a night on the demo's host |
| **K3-S1** | c2r's TU shape: a second program shape beside the hosted one (roots, extern declarations, `[T; 0]` extern arrays, no `main`, the runtime's kernel profile, the demo's panic handler named) | "an array of no size" (22); the hosted-only assumptions | 3 TU-shaped fixtures (an extern array, an initcall-like static of a function pointer, an extern object), judged hosted by a harness `main` (K3-D2) | 400-600 lines c2r, 100 bin |
| **K3-S2** | `__func__` as a static C string per function, as gcc emits it | 195 | `c2r-func.c` | 40-80 lines |
| **K3-S3** | anonymous members (KDS §4.1): mechanical names `S__anon_N`, paths flattened at the use sites from the checker's resolution, initializers by member | 132 | `c2r-anon.c` (struct-in-union, union-in-struct, nested, initializers, bit-fields inside) | 200-350 lines |
| **K3-S4** | `__builtin_constant_p` and `__builtin_object_size` by the checker's fold (K3-D4), classed where gcc's inlining folds otherwise (R8) | 83 | `c2r-constant-p.c` | 60-120 lines |
| **K3-S5** | the attributes of §4 (sections, used, no_mangle/export_name, weak and alias via `global_asm!`, noreturn, inline hints) | none of §3's: the link's and objtool's needs | `c2r-attrs.c`, its Rust text held by rust-front's front and the round trip | 200-300 lines |
| **K3-S6** | asm on the ladder (K3-D3 (a)): every function holding a non-empty asm statement, own or header inline, emitted by repr/c's printer into a C shim TU beside the Rust object, its symbol made external under a mechanical name | `c2r-asm` as a counted C share, not a refusal: 22 own and 51 distinct hdr on this list | a shim fixture: a TU, its Rust, its shim, linked hosted | 150-250 lines (repr/c prints C already; the work is naming and linkage) |
| **K3-S7** | the demo's ladder (KDS9 (a)): object swap and relink, `core.o` and `compiler_builtins.o`, the executed set, the judge and its Rust-mutant control | — | the demo's | the survey's 3-5 days, demo-side |
| (later) | `c2r-frame` (`_RET_IP_`: an `asm!` reading the return address, or a C shim), `c2r-unraised` (cstruct's jump out of a statement expression), gaps 1-3 (KDS12 (b) only) | 7; the pp | | K4 |

**The first ten TUs, by the measurement.** These have no own refusal and few own not-yets on this list, are among the survey's
lib leaves or on the path, and are the cheapest:

- `lib/string.c` (27 of 29 printed);
- `lib/kstrtox.c` (15 of 18);
- `lib/bitmap.c` (29 of 34);
- `lib/sort.c` (8 of 12);
- `lib/cmdline.c` (4 of 6);
- `lib/hexdump.c` (3 of 5);
- `lib/ctype.c` (data only);
- `kernel/printk/printk_ringbuffer.c` (32 of 41);
- `init/do_mounts.c` (20 of 23);
- `kernel/panic.c` (28 of 40).

After S1-S4, their own not-yets are 0-3 each. Their header asm functions go to S6's shims. Whether each runs on the boot path is
K3-Q5's executed set: KDS §6.2 asks for ten that the boot executes.

**In all**, S0-S6 come to about 1,100-1,750 lines of Arbace with 8-9 fixtures. At c2r's pace that is 4-7 days, before S7's
demo-side 3-5 days and the debugging of a silent prefix (§2.2): about two weeks to the first ten, as the survey's 3-5 days for
K3 assumed c2r's TU shape already built.

## 6. Decisions for the user

1. **K3-D1, the TU shape.** Options:
   - (a) A second program shape in c2r (`arbace.kernel.c2r`): a TU as an object, roots external and file-scope, undefined
     names extern, a runtime profile with no libc, beside the hosted shape that K2's judge keeps.
   - (b) A kernel-only translator beside c2r.
   - (c) All of vmlinux as one crate (KDS9 (b)), which loses the per-TU ladder.

   *Recommended: (a).* It is general machinery: any freestanding C library TU has this shape. (b) duplicates 3,761 lines; (c)
   was rejected by KDS9.
2. **K3-D2, Arbace's own judge of the TU shape.** Options:
   - (a) Each TU-shaped fixture linked with a small hosted harness (`main` calling its external functions, its externs defined
     by the harness's C) and judged by §15.5's route against ci. The kernel's objects are judged only by the demo's boot, with
     rustc in the oracle tier.
   - (b) rustc at check time, which CLAUDE.md forbids.
   - (c) No Arbace-side judge of the shape.

   *Recommended: (a).* The TU shape's rules then hold on Arbace's fixtures by run, as every c2r rule does.
3. **K3-D3, asm while K4 is pending.** Options:
   - (a) Every function holding a non-empty asm goes to a C shim printed by repr/c (KDS11 (a)'s leftover path, used wholesale
     until K4), counted as the C share.
   - (b) K4's `asm!` map brought forward for register-operand asm only (`native_save_fl`, the irq flags, `pause`, cr reads), the
     rest shimmed.
   - (c) Only TUs whose reach holds no asm.

   *Recommended: (a) for K3, (b) as K4's first slice.* (c) leaves no TU: 17 of the 20 reach `native_save_fl`.
4. **K3-D4, `__builtin_constant_p`.** Options:
   - (a) The checker's integer-constant-expression rule (1 only when its operand is an ICE in C), with a class where gcc's
     inlining at `-Os` folds to 1 (R8). The kernel's two arms are equivalent by contract, so the difference shows in code
     size, not the transcript.
   - (b) Always 0, gcc's `-O0` answer.
   - (c) Refused.

   *Recommended: (a).* It is the forms' meaning, and (b) loses the constant arms that are ICEs.
5. **K3-D5, the checker's packed enum.** Options:
   - (a) Fixed in Arbace's checker as general GNU C, with a fixture, before c2r prints any kernel struct.
   - (b) A class of the kernel's.

   *Recommended: (a).* It is a layout bug, and c2r's layout lines would carry it.
6. **K3-D6, where K3's reads come from.** Options:
   - (a) KDS12 (a): gcc's `-E` per TU on the demo's host, recorded by digest, as K1 read them.
   - (b) repr/c's own preprocessing with `-include` and the demo's configuration, after gaps 1-3 are fixed.

   *Recommended: (a) for K3*, K1's proven path. Gaps 1-3 are recorded for (b) and fixed when KDS12 (b) starts, each with a
   fixture in `test/c/`.
7. **K3-D7, `__func__` and anonymous members.** Options:
   - (a) Both in c2r's core rules (S2, S3), on Arbace's fixtures and for any C.
   - (b) Classed for the kernel.

   *Recommended: (a).* Both are ordinary C99/C11, and torture has them too.
8. **K3-D8, the first ten.** Options:
   - (a) §5's ten, reordered by the executed set once K3-Q5 answers.
   - (b) The survey's §6.2 list as written (`ctype`, `kstrtox`, `sort`, `string`, `hexdump`, `bitmap`, ...).

   *Recommended: (a).* It is (b)'s lib leaves plus four on the path, each measured.

## 7. Questions for the coordinator (answerable from `/root/kernel-demo` by reading)

1. **K3-Q1, the demo's state.** Which branches exist, and where do they point? Is `k1-print-proof` (`b148736`) merged into the
   demo's main? Are K0's pieces (`bin/fetch-kernel`, the reference build's script, kdvmm, the recorded transcripts and their
   SHA-256, the judge `bin/judge-boot`) committed, and at which paths? *Changes:* whether K3-S7 starts from a K0/K1 base or
   builds it.
2. **K3-Q2, the configuration.** The demo's resolved `.config` (its path and SHA-256), and whether the reference build's
   `include/generated/` (`autoconf.h`, `bounds.h`, `asm-offsets.h`, `rq-offsets.h`) is kept in its store. *Changes:* §3's
   approximation becomes exact, and the hdr column and the asm counts move (§3.2).
3. **K3-Q3, the preprocessed TUs.** Does the demo keep K1's gcc `-E` texts per TU (by digest, with each TU's command line from
   `compile_commands.json`)? *Changes:* with them, §3's measurement can be rerun exactly on this host with no toolchain, and
   gaps 1-3 drop out of K3 (K3-D6 (a)).
4. **K3-Q4, the transcript's head.** The reference transcript's first ten lines. Do any appear before `console_init` by another
   route (an early console from the command line or kdvmm's setup)? *Changes:* whether §2.2's silent prefix holds, which
   decides how far before step 7 a Rust TU can be judged at all.
5. **K3-Q5, the executed set.** Has the `KVM_SET_GUEST_DEBUG` measurement (KDS §6.2) been made, and which TUs does the boot
   execute? *Changes:* K3-D8's ten. A TU that is never executed is linked but proves nothing.
6. **K3-Q6, the ladder's driver.** Does any of KDS9 (a) exist: the object swap, the `.cmd` no-op or the stage after
   `vmlinux.a`, the relink to bzImage? K1 linked "by Kbuild's own steps": is that driver reusable for a foreign object?
   *Changes:* K3-S7's size.
7. **K3-Q7, kdvmm.** Is it committed? Does it have the PVH entry (KDS15 (b)) or a debug channel (a second port, a
   `KVM_EXIT_IO` log of every write) besides the 16550A? *Changes:* how a silent failure in §2.2's steps 1-6 is debugged.
8. **K3-Q8, objtool.** In the reference build, does objtool run per object or on `vmlinux.o`, and with which options (the
   `.cmd` of an object, and the link's)? *Changes:* when a Rust object first meets objtool (R4), and whether S5's attributes
   need more (`.discard.*`, `ANNOTATE_*`).
9. **K3-Q9, rustc for the target.** Is P5's core and compiler_builtins build for `x86_64-unknown-none` scripted in the demo, at
   rustc 1.99.1's pin? *Changes:* K3-S7's first day.
10. **K3-Q10, the checker on the kernel (KDS22).** Has ci's checker run over any of K1's units since K1? With which failures,
    and do the packed-enum assertions (gap 4) appear? *Changes:* K3-S0's size: a census of what else the checker refuses on the
    real texts.
11. **K3-Q11, the `.pi` objects.** How do `arch/x86/boot/startup/*.c` build (the `__pi_` prefix by objcopy, `-fPIC`, their
    flags)? *Changes:* whether step 2 of §2.2 can join the ladder at all, or stays C like the wrapper until K6.
