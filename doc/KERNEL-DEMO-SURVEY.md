# kernel-demo: a minimal Linux kernel translated to Rust by Arbace, survey and plan

Status: survey and plan, 2026-12-07, at the user's request (two messages of 2026-12-07, quoted in §0). This is a design
document with light probes. No code under `arbace/`, `go/`, `bin/`, `tools/` or `test/` changed. The only files written in
the repository are this one and a journal entry. Nothing here is adopted: the decisions are the user's, as proposals KDS1-KDS15
(§11). The milestones are K0-K8 (§8).

Base: branch `kernel-demo-survey-1207` from `mac/n3-1206` (`0968371e5`). The probes ran in the main checkout's
`.tmp/kernel-demo/` (scratch, listed in Appendix A), each under 8 GiB, the kernel's build under `bin/heavy-lock`. They were:

- P1, the pin: kernel.org's `releases.json`, the latest stable's tarball fetched over HTTPS and checked against
  `sha256sums.asc` (§1.1);
- P2, the reference build: `tinyconfig` plus a 16-line fragment, built by the host's gcc 15.2 and binutils 2.45.1 (§1.2,
  §1.3). Three Alpine packages (`flex`, `bison`, `elfutils-dev`) were fetched with `apk fetch` and unpacked into the scratch:
  not installed, see §1.3;
- P3, the boot: no x86 VMM is installed, so a 349-line VMM was written in the scratch on `/dev/kvm` and the bzImage booted
  to the "no init" panic (§1.4);
- P4, repr/c on the kernel: the preprocessed TUs of the build, read by `bin/repr-c parse` and `read` (§1.5);
- P5, the pinned rustc: core built for `x86_64-unknown-none` and a probe crate with the kernel's constructs compiled to an
  object (§1.6).

## Summary

- **The subject.** Linux 7.3.8, kernel.org's latest stable on 2026-12-07, pinned by its tarball (162,697,748 bytes, SHA-256
  `92e118f3...0e22eec`). It is GPL-2.0: pinned and fetched, never vendored or committed.
- **The kernel is small, and it boots.**
  - The configuration is `tinyconfig` plus 64-bit, printk, TTY, the 8250 and its console, the KVM guest and PVH entry. It has
    no modules, no block layer, no network, no initramfs, no mitigations and no printk timestamps.
  - vmlinux is 539 C translation units (535 of the tree, 4 generated) and 27 assembler files. The bzImage's setup and
    decompressor add 30 C and 8 assembler files.
  - The build takes 81 s at `-j8`. vmlinux is 8.4 MB (text 1.67 MB) and the bzImage 918,528 bytes.
  - On `/dev/kvm` the bzImage reaches **"Kernel panic - not syncing: No working init found."** in 0.74 s. The transcript is
    129 lines.
  - Over three boots one line varies (`kvm-clock: using sched offset of N cycles`). A second line varied until the VMM zeroed
    the guest's APIC ID in CPUID.
- **The C is the hardest C, and much of it is in headers.**
  - The 539 TUs preprocess to 1,340 MB, a median of 2.6 MB a TU.
  - That text holds 147,371 `asm` statements (3,376 distinct first template strings) and 877 `asm goto`.
  - The TUs' own `.c` files hold 3,376 `goto` statements in 268 files and 66 variadic definitions.
  - The text names 37 distinct `__builtin_*` functions. `__seg_gs` does not appear: this configuration has no SMP.
- **repr/c reads it after two small fixes.**
  - repr/c's tree parse (`bin/repr-c parse`) ran without an error on the probe's TUs: `lib/string.c`, `kernel/printk/printk.c`,
    `lib/vsprintf.c`. Why the tree parse passes where the read stops on the same text is not yet known (K1 looks).
  - Its read into forms fails on two constructs only: `__typeof_unqual__` (gcc accepts that spelling in `-std=gnu11`, repr/c only
    from C23) and `const __auto_type`. Everything after them is cascades.
  - With those two spelled around in a copy, `lib/string.c` reads whole into forms. The forms hold 150 `c/asm`, 57 statement
    expressions, bit-fields and sections.
  - Extended `asm` is read as **raw text** (`(c/asm "asm volatile(...)")`), not as doc/c/SPEC.md §7.9's structured form. The
    translator needs the structured form: that is a repr/c gap.
  - A read costs 13-55 s and peaks at 6-7 GiB (parse) or 3-4 GiB (read) per TU. The whole kernel is about 7 hours of one
    thread.
- **The pinned rustc 1.99.1 has what a translated TU needs, on stable.**
  - The probe compiled `x86_64-unknown-none`, `code-model=kernel`, `asm!` in AT&T syntax, `asm!` with a `label` (asm goto),
    `#[link_section]`, `#[no_mangle]` statics in `.initcall6.init` and a **variadic definition**, with no feature gate.
  - `c_variadic` is stable since 1.99.0. The main session's "c_variadic is unstable" is out of date.
  - The same source compiled twice gave byte-identical objects.
  - Only core and compiler_builtins for the target need `RUSTC_BOOTSTRAP=1`, as the kernel's own Rust support does.
- **The translator is new, and it is where the work is.** It translates C forms into Rust forms, the analogue of j2g. Its
  hard parts, ranked (§5):
  1. inline asm, with GCC's constraints (`m`, flag outputs, `%c`/`%P` modifiers) and `asm goto` with outputs;
  2. the sections, objtool and the linker-script machinery;
  3. goto, by structuring;
  4. bit-fields and gcc's exact layout;
  5. symbols, for static names that asm strings reference, weak and alias;
  6. constant initializers with addresses;
  7. integer semantics;
  8. builtins whose value is gcc's optimizer's (`__builtin_constant_p`).
- **Plan: K0-K8** (§8):
  - K0 the reference, mostly done here;
  - K1 every TU read and checked, and the kernel built from repr/c's printed C booting the same: 1 week;
  - K2 c2r's core on Arbace's own fixtures: 1.5-2 weeks;
  - K3 the per-TU ladder, the first ten TUs in Rust booting the same: 3-5 days;
  - K4 goto and asm, then K5 all 539 TUs: 4-6 weeks together;
  - K6-K8 the assembler files, the boot wrapper, Arbace's own linker and box, safety: later.
- **Verdict: viable.** The main session's view holds with five corrections (§10):
  - `c_variadic` is stable;
  - asm is read as text, not as forms;
  - two parser gaps exist;
  - "byte for byte with timestamps off" also needs the sched-offset line and the layout lines in classes;
  - the whole kernel is more like 6-9 weeks than "several".

## 0. The request

The user, 2026-12-07:

1. "in the spirit of ghidra-demo, please spawn a survey for a new quest: kernel-demo, that is: grab the latest stable linux
   kernel pinned, configure it as the absolute minimal virtualized adm64 kernel only with an uart for the console, so that it
   can be booted in kvm up to the error message missing the init process"
2. "so this minimal virtualized kernel plays the role of ghidra before: it lives in a separate repo: arbace/kernel-demo, the
   quest is: arbace reads this kernel into forms, then transpiles it to rust, so the rust version compiles with rustc and boots
   in kvm exactly as the original c version. this is a popular current quest: writing linux in rust. we try deterministic
   automated arbace transpilation here."

**In the spirit of ghidra-demo** (`/root/ghidra-demo`: README.md, CLAUDE.md, `plan/STATUS.md`, `plan/G1.md`, `bin/demo`'s
header, `pitch/make_pitch.py`) means its two rules and its method, carried over:

- **The subject is pinned and never edited.** Ghidra's tarball is pinned by SHA-256 and fetched into a store. No Ghidra source
  is committed. A change the subject seems to need is either the demo's own glue or an Arbace gap.
- **Only general machinery goes into Arbace.** A change enters Arbace only if it would serve another program unchanged, tested
  by Arbace's own fixtures. Everything subject-specific stays in the demo repo: pins, plans, references, results, judges.
- **References** (the native toolchain's runs) are recorded once by `bin/ref-gN` in the oracle tier. **Results** (Arbace's
  runs) are recorded the same way by `bin/run-gN`.
- **Judges** compare results with references byte for byte. Each has negative controls: crossed pairs, a tampered output and
  a seeded mutant, all of which must fail.
- Every non-pass is in a recorded class with its reason, added only after the difference is shown not to be a translation
  fault.
- Milestones G1-G5 have plans, and `plan/STATUS.md` holds the table. The public repo has `bin/demo` with three levels: check the
  records, reproduce from scratch, re-record the reference. PITCH.pdf states the benefits and the limits.

For the kernel, the pieces map one to one: the native toolchain is gcc and binutils, the "run" is a boot on KVM, and the
"output" is the serial transcript.

## 1. Measured facts

### 1.1 The pin (P1)

| | |
|---|---|
| source of truth | `https://www.kernel.org/releases.json`: `latest_stable` = 7.3.8 (released 2026-12-06; mainline 7.4-rc6, longterm 6.18.67) |
| tarball | `https://cdn.kernel.org/pub/linux/kernel/v7.x/linux-7.3.8.tar.xz` |
| size | 162,697,748 bytes |
| SHA-256 | `92e118f37ec9971bb20f91144cc5907fac4af7899f60109681ce2462e0e22eec` |
| checked against | `https://cdn.kernel.org/pub/linux/kernel/v7.x/sha256sums.asc` (its line for the tarball equal). **The PGP signature was not checked**: the host has no `gpg`/`gpgv` and no kernel.org keyring. The demo's `bin/fetch-kernel` should verify the signature by a pinned keyring, or pin the SHA-256 alone (KDS2) |
| extracted | 1.6 GB |

### 1.2 The configuration (P2)

`make ARCH=x86_64 tinyconfig`, then `scripts/kconfig/merge_config.sh` with this fragment, then `olddefconfig`:

```
CONFIG_64BIT=y
CONFIG_PRINTK=y
# CONFIG_PRINTK_TIME is not set
CONFIG_TTY=y
CONFIG_SERIAL_8250=y
CONFIG_SERIAL_8250_CONSOLE=y
CONFIG_HYPERVISOR_GUEST=y
CONFIG_PARAVIRT=y
CONFIG_KVM_GUEST=y
CONFIG_PVH=y
# CONFIG_MODULES is not set
# CONFIG_BLOCK is not set
# CONFIG_NET is not set
# CONFIG_BLK_DEV_INITRD is not set
# CONFIG_CPU_MITIGATIONS is not set
# CONFIG_X86_KERNEL_IBT is not set
```

What `tinyconfig` and the fragment leave, and why it matters for the quest:

- **499 options `=y`.** Off: SMP, ACPI, PCI, KALLSYMS, BUG, FTRACE, JUMP_LABEL, FORTIFY_SOURCE, PROC_FS, SYSFS, SHMEM, FUTEX,
  MULTIUSER, BINFMT_ELF, PREEMPT. On: `CC_OPTIMIZE_FOR_SIZE`, `KERNEL_XZ`, `SLUB_TINY`, `UNWINDER_GUESS`, `X86_MPPARSE`,
  `HZ=250`, `INIT_STACK_ALL_ZERO` (gcc's `-ftrivial-auto-var-init=zero`: every uninitialized local is zero, which a translation
  must keep).
- **OBJTOOL is forced on for x86_64.** `HAVE_UACCESS_VALIDATION` and `HAVE_STATIC_CALL_INLINE` select it whatever the
  options. objtool rewrites and annotates the objects (`.static_call_sites`, the uaccess and noinstr validation). A Rust object
  in the link passes through it too (§6.4, risk R4). `X86_KERNEL_IBT` (default y) is off, so there is no `endbr64` at every
  function's entry. `CPU_MITIGATIONS` is off, so there are no retpolines or return thunks.
- **The endpoint follows from `CONFIG_BLOCK=n`.**
  - With no `root=`, `prepare_namespace` (init/do_mounts.c) calls `mount_root`. `ROOT_DEV` is 0 and there is no
    `rootfstype=`, so it falls to `mount_block_root`, which is an empty stub without the block layer.
  - `init_pivot_root(".", ".")` then fails ("VFS: Failed to pivot into new rootfs"). `kernel_init` tries `/sbin/init`,
    `/etc/init`, `/bin/init` and `/bin/sh`, and panics with **"No working init found."**
  - With `CONFIG_BLOCK=y` and no root device, the endpoint would be "VFS: Unable to mount root fs on unknown-block(0,0)"
    instead (KDS5).
- **PVH** (`CONFIG_PVH`) adds the x86/HVM direct-boot entry: a VMM may load vmlinux's ELF and enter it in 32-bit mode without
  the bzImage's setup code (KDS15). **KVM_GUEST** gives kvmclock and the PV EOI. Without it the timing would come from the PIT
  and TSC calibration, which is noisier in the transcript.

### 1.3 The build (P2)

- **Host:** gcc (Alpine 15.2.0) 15.2.0, GNU ld 2.45.1, `make`, `perl`, `bc`. Missing on the host:
  - `flex` and `bison`, which kconfig needs: the kernel ships `lexer.l` and `parser.y` and no generated parser;
  - libelf's headers, which objtool needs (the library itself is installed).

  `apk fetch` downloaded `flex-2.6.4-r8` (SHA-256 `cfe3106d...40be4`), `bison-3.8.2-r3` (`e35020e5...71`) and
  `elfutils-dev-0.195-r0` (`a9ea656b...8e7e`), checked by apk's signatures. They were unpacked into
  `.tmp/kernel-demo/hosttools/root` and put on `PATH`, `BISON_PKGDATADIR`, `HOSTCFLAGS=-I...` and `HOSTLDFLAGS=-L...`.
  **Nothing was installed**: the same practice as repr/rust's rustc apks. doc/ALPINE.md's line would gain `flex bison
  elfutils-dev` if the demo's Level 2 builds the reference (KDS3).
- **Reproducibility knobs:** `KBUILD_BUILD_TIMESTAMP=2026-12-06`, `KBUILD_BUILD_USER=kd`, `KBUILD_BUILD_HOST=kd`,
  `KBUILD_BUILD_VERSION=1`, `O=` an out-of-tree directory. The banner reads `Linux version 7.3.8 (kd@kd) (gcc (Alpine
  15.2.0) 15.2.0, GNU ld (GNU Binutils) 2.45.1) #1 PREEMPT 2026-12-06`.
- **Cost:** `make -j8 bzImage` under `bin/heavy-lock` (`HEAVY_MEM_GIB=4`): 81 s wall, 297 s user and 180 s system, the
  largest process 213 MB. The first attempt, declared at 8 GiB, waited in the lock's queue: the memory rule counts every job
  at 125% of its declaration, and the host had 9 GiB to spare. It was stopped and declared at its true size.
- **Outputs:**

| artifact | size | SHA-256 |
|---|---|---|
| `vmlinux` | 8,369,328 bytes (text 1,667,428, data 1,512,744, bss 335,872) | `62309c94...6539145f` |
| `arch/x86/boot/bzImage` | 918,528 bytes (setup 14,652; `vmlinux.bin.xz` 875,408) | `7c82de26...df253296` |

- **The translation units** (`scripts/clang-tools/gen_compile_commands.py` over the `.cmd` files; vmlinux's by
  `ar t vmlinux.a`):

| part | C | assembler | note |
|---|---|---|---|
| vmlinux | 539 (535 tree + 4 generated: `capflags.c`, the vDSO image, ...) | 27 (`entry_64.S` the largest) | plus `init/version-timestamp.o`; two `.pi` objects (`arch/x86/boot/startup/`, C built position-independent and objcopy'd) |
| the bzImage wrapper (`arch/x86/boot`, `compressed/`) | 30 | 8 | real-mode setup and the xz decompressor: not vmlinux |
| host tools | 14 (`scripts/`) | | kconfig, objtool and others: never translated |

  By directory, vmlinux's C is: arch 160, kernel 98, lib 86, drivers 83, mm 55, fs 51, init 7, security 2 and the generated
  ones. The 535 source files hold 538,916 lines. vmlinux has 12,108 text symbols.
- **Preprocessed** (each TU's own gcc command with `-E`, P4's input): 1,340 MB and 30.9 M lines for the 539 TUs.
  - Per TU: minimum 2.9 KB (`arch/x86/lib/misc.c`), median 2.57 MB (`lib/kfifo.c`), 90th percentile 3.5 MB, maximum 5.6 MB
    (`arch/x86/events/intel/core.c`).
  - The wrapper's 38 add 16.6 MB.
  - Almost all of it is the same headers, preprocessed again in every TU.

### 1.4 KVM and the boot (P3)

- `/dev/kvm` exists (`crw-rw-rw- root kvm`). The host is an AMD EPYC 7763 guest with nested SVM (`kvm_amd`).
- **No x86 VMM is installed.** `qemu-system-x86_64`, `firecracker`, `cloud-hypervisor`, `lkvm` and `crosvm` are all absent.
  Only `qemu-system-aarch64` (with `qemu-aarch64`, `qemu-microblazeel`, `qemu-ga`) is there, for the arm64 box's emulated VM.
  None was installed.
- **A reference VMM in the scratch** (`.tmp/kernel-demo/vmm/main.go`, 349 lines of Go, built by TamaGo's go1.27.1,
  `CGO_ENABLED=0`; scratch, not committed). It is KDS4 (c) measured. What it does:
  - KVM's in-kernel irqchip and PIT;
  - one vCPU with KVM's supported CPUID, the APIC ID zeroed in leaves 1, 0xb, 0x1f and 0x8000001e;
  - 128 MiB with a four-entry e820;
  - the bzImage loaded by the 32-bit boot protocol (Documentation/arch/x86/boot.rst): the protected-mode part at 1 MiB, the
    zero page at 0x7000 with the setup header copied, `type_of_loader` 0xff, the command line `console=ttyS0`, flat
    `__BOOT_CS`/`__BOOT_DS`, `%esi` the zero page;
  - a 16550A at 0x3f8 in the exit loop: registers stored, `LSR` always ready, FIFO reported, loopback honoured, no
    interrupts;
  - other ports read as 0xff, unbacked MMIO as all ones;
  - it stops at `---[ end Kernel panic`.
- **The boot:** 0.74 s wall, 12,375 I/O exits, no other exit. The transcript, 129 lines (`boot/transcript-4.txt`, SHA-256
  `720abab0...a9cb7`), reaches:

```
serial8250: ttyS0 I/O:0x3f8 (irq = 4, base_baud = 115200) is a 16550A
i8042: No controller found
VFS: Failed to pivot into new rootfs
Freeing unused kernel image (initmem) memory: 584K
...
Run /bin/sh as init process
  with arguments:
    /bin/sh
  with environment:
    HOME=/
    TERM=linux
Kernel panic - not syncing: No working init found.  Try passing init= option to kernel. See Linux Documentation/admin-guide/init.rst for guidance.
Kernel Offset: disabled
---[ end Kernel panic - not syncing: No working init found.  Try passing init= option to kernel. See Linux Documentation/admin-guide/init.rst for guidance. ]---
```

- **Determinism, measured over six boots:**
  - The first three differed in two lines: `kvm-clock: using sched offset of N cycles` (host time) and `[Firmware Bug]: CPU 0:
    APIC ID mismatch. CPUID: 0x00NN`. The second line came from the host CPU on which KVM answered the supported CPUID. It was
    the VMM's fault, fixed by zeroing the APIC ID.
  - The next three differ in the sched-offset line alone.
- **Lines that a translated kernel will change**, the transcript's classes (§7.1):
  - one address: `kvm-guest: APIC: eoi() replaced with 0xffffffff8102ad70()`;
  - the image's sizes: `Memory: ...K/...K available (1454K kernel code, 752K rwdata, 324K rodata, 584K init, 232K bss,
    8648K reserved, ...)`, `Freeing unused kernel image (initmem|text/rodata gap|rodata/data gap) memory: NK`, `Write
    protecting the kernel read-only data: 4096k`.
- **Host-dependent but stable on one host:** `tsc: Detected 2445.404 MHz`, the BogoMIPS and `lpj` line, the clocksource
  `max_cycles` lines, `CPU: AMD 19/01`, the TLB, PMU and xstate lines.

### 1.5 repr/c on the kernel (P4)

Run on the tools' host (main's stage 0, `ARBACE_HOST_EXE`), on the gcc `-E` output of each TU (the oracle tier's tool, by
hand): `bin/repr-c parse --std gnu11` (the port of cc's parser, its tree) and `bin/repr-c read --std gnu11` (the forms). The
kernel builds with `-std=gnu11`. The run was stopped after two large TUs at the coordinator's request, to free memory for the
day's essential gate.

| TU | preprocessed | parse | read (forms) |
|---|---|---|---|
| `lib/string.c` | 408 KB, 9,650 lines | accepted, 6 s, 1.4 GB | 16 errors, 2.9 s, 0.97 GB; **with the two workarounds: whole, 521 KB of forms, 15.8 s, 1.5 GB** |
| `kernel/printk/printk.c` | 3.5 MB, 84,293 lines | accepted, 55 s, 5.9 GB | 170 errors, 19 s, 2.7 GB |
| `lib/vsprintf.c` | 4.6 MB, 115,233 lines | accepted, 13 s, 7.4 GB | 288 errors, 28 s, 3.6 GB |
| `8250_core.c`, `init/main.c`, `arch/x86/kernel/setup.c`, `kernel/panic.c` | 2.8-4.3 MB | not run (stopped, above) | not run |

The read's errors by construct (`scripts/classify.py`: the token at each error, the cascades counted under their cause):

| construct | string.c | printk.c | vsprintf.c | what it is | the fix |
|---|---|---|---|---|---|
| `__typeof_unqual__(e)` in gnu11 | 13 | 163 | 282 | gcc accepts the GNU spelling of C23's `typeof_unqual` in every mode. repr/c's reader knows it only from C23 (doc/c/SPEC.md §5.1). The kernel's `READ_ONCE` and `__unqual_scalar_typeof` use it everywhere | the keyword in every GNU mode, as gcc (repr/c's lexer or parser, a few lines) |
| `const __auto_type x = ...` | 3 | 3 | 3 | a qualifier before `__auto_type` (`include/linux/string.h`'s `strtomem`) | the declaration specifiers' rule |
| cascades | 0 | 4 | 3 | after the first errors | none |

With both spelled around (`sed` on a copy: `__typeof_unqual__` → `__typeof__`, `const __auto_type` → `__auto_type`),
`lib/string.c` reads whole. In its forms:

- 351 `c/defn`, 57 `stmt-expr`, bit-fields, 114 sections;
- **150 `c/asm`, each the statement's raw text** (`(c/asm "asm volatile(\"movq %%gs:%c1, %0\" : \"=r\"(v) : \"i\"(16))")`).

The converter writes asm that way for every asm statement (`arbace/repr/c/convert.ae`'s `asm-form`). ci's builder re-parses
the operands from that text for the empty-template case only, and refuses a template ("inline assembly (SPEC §14)"). The
structured form of doc/c/SPEC.md §7.9 (`(c/asm ^:volatile "template" :outputs [["=r" x]] :inputs [...] :clobbers [...] :goto
[:L])`) is specified, but not built. The translator needs the operands as forms, typed by the checker.

A synthetic file of the kernel's GNU constructs (`probe/gnu.c`, 30 lines, accepted by `gcc -fsyntax-only`) reads into forms
whole. Its asm-free part (`gnu3.c`) checks, builds and runs on ci (`bin/ci run`) with gcc's status (24 = 24). That part covers:

- statement expressions, `typeof`, `__auto_type`, `__builtin_choose_expr`;
- `[0 ... 3]` ranges and `case 1 ... 3`;
- labels as values and `goto *`, `__label__`;
- sections, `alias`, `weak`, `__int128`, `_Generic`, `counted_by`;
- `__builtin_va_*`, `volatile typeof` casts, flexible arrays and bit-fields.

The C crop's front end already covers kernel GNU C but for the two spellings and asm's structure.

**Not probed: repr/c's preprocessor on the raw kernel sources.** The kernel's command line is `-nostdinc`, `-I` the arch and
generated include directories, `-include include/linux/compiler-version.h`, `-include include/linux/kconfig.h`, `-include
include/linux/compiler_types.h`, `-D__KERNEL__` and the rest. repr/c's preprocessor takes `-D`, `-U`, `-I` and `-std`
(`bin/repr-c pp`'s header); `-include` and `-nostdinc` are not among its listed options. K1 decides between reading gcc's `-E`
output (the oracle's preprocessing, enough for translation) and the port's own preprocessing with `-include` added (needed to
keep the macro invocations that mode `:full` records, KDS12).

**Cost at scale.** 1,340 MB of preprocessed text costs about 7 hours of one thread for parse and read together. The per-TU
peaks (3-7 GiB) bound the concurrency on a shared host. repr/c's header units (CS30 (a), doc/c/SPEC.md §4.3: a header read
once into `c/h/D.ae`) are the lever: the headers are most of every TU.

### 1.6 The pinned rustc (P5)

`/root/arbace/.tmp/rust-1.99.1/root/usr/bin/rustc` (repr/rust's pin, `tools/rsdump/RUSTC_VERSION`: 1.99.1, `58cf8f9c3`;
Alpine's apk, extracted, not installed). The host's own `/usr/bin/rustc` is 1.100.1 and is not used.

- **Targets:** `x86_64-unknown-none` is listed (as are `-linux-musl`, `-linux-gnu` and `-uefi`). Its standard library is not
  shipped: the sysroot has only `x86_64-alpine-linux-musl`.
- **core for the target** from `rust-src-1.99.1-r0` (the pinned apk, SHA-256 `0849c88c...6cfb`): built with `RUSTC_BOOTSTRAP=1
  rustc --edition 2024 --crate-name core --target x86_64-unknown-none -C opt-level=2 -C code-model=kernel -C
  relocation-model=static -C panic=abort -Zforce-unstable-if-unmarked library/core/src/lib.rs`. It took 50 s and made a 69 MB
  rlib.
- **compiler_builtins** came from a 4-line shim crate (`#![compiler_builtins] #![no_builtins] #![no_std]`), as the kernel's
  `rust/compiler_builtins.rs` does. The kernel provides `memcpy` and its kin.
- **The probe crate** (`rust/probe.rs`) compiled with **no feature gate and no `RUSTC_BOOTSTRAP`**: `-C code-model=kernel -C
  relocation-model=static -C panic=abort --emit obj`. It has:
  - `#[repr(C)]` structs and unions;
  - `#[unsafe(no_mangle)]` functions and `static mut`;
  - `#[unsafe(link_section = ".init.text")]` on a function and `".initcall6.init"` on a static function pointer (the
    initcall pattern);
  - `asm!` with explicit registers (`out dx, al`);
  - `asm!` in **AT&T syntax** (`options(att_syntax)`);
  - **`asm!` with a `label` block** (asm goto, with `.pushsection __jump_table` in the template);
  - a `gs:`-relative read;
  - **a C-variadic definition** `unsafe extern "C" fn kd_sum(n: c_int, mut args: ...)` reading with `args.next_arg::<c_long>()`;
  - an `extern "C" { fn printk(fmt: *const c_char, ...) -> c_int; }` declaration.

  The object's sections are as asked: `.init.text`, `.initcall6.init`, `__jump_table` and a `.text.NAME` per function. Two
  compilations were byte-identical (`2f1c9f87...2854e`).
- **Findings:**
  - `c_variadic` **is stable since 1.99.0**: the compiler warned that the feature attribute was no longer needed. Its method is
    `VaList::next_arg`, not `arg`. `c_variadic_va_arg_safe` and `c_variadic_int128` stay unstable.
  - Labels `0:` and `1:` in Intel syntax are denied by the `binary_asm_labels` lint (an LLVM ambiguity). The kernel's templates
    use `1:` everywhere and are AT&T, so the translator emits `options(att_syntax)`, where the lint does not fire.
  - `-C target-feature=+soft-float` is refused: `x86_64-unknown-none` is already soft-float with no red zone. The kernel's own
    Rust uses a generated `target.json` and `-Ctarget-feature=-sse,...`.
- **The kernel's own Rust support** (`CONFIG_RUST`, `Makefile` line 643): it exports `RUSTC_BOOTSTRAP := 1`, builds core
  itself and needs rustc ≥ 1.85 on x86. The quest does not use `CONFIG_RUST`: its objects are not Rust-for-Linux code but
  translated TUs linked in place of the C ones.

## 2. Arbace's parts

| part | what it gives the quest | what is missing |
|---|---|---|
| repr/c (`arbace/repr/c/`: `lex`, `pp`, `parse`, `convert`, `print`; doc/c/SPEC.md, doc/C23-SURVEY.md C2-C9) | GNU C read into C forms, checked token for token and tree for tree against cc and gcc over gcc's torture suites, SQLite and musl; printed back byte for byte (`:full`) and to objects equal to the original's (round trip level 3) | `__typeof_unqual__` in GNU modes, `const __auto_type` (§1.5); structured extended asm (§7.9 specified, not built); `-include`/`-nostdinc` in the port's preprocessor; scale (1.3 GB) |
| the checker (`arbace/c/check.ae`, `bin/ci annotations`) | every expression's type, conversions, constants, gcc's layout of structs and bit-fields (doc/c/SPEC.md §12: allocation units, `packed`, `aligned`, `ms_struct`), linkage, `_Generic`'s choice, `__builtin_constant_p`'s and `choose_expr`'s folding | asm operands' types, once asm is forms; the kernel's 37 builtins checked against its list (C5's 122 of torture) |
| ci's builder (`arbace/c/build.ae`) and cf2g (`arbace/c/cf2g.ae`) | the precedent of a C-forms translator: cf2g makes Go of the lowered node program, every goto a Go goto, the evaluation order gcc -O0's, refusals by class | cf2g's memory model is ci's (C memory in ci's loader), not native addresses: the kernel needs native layout and real pointers, so c2r is a new translator from the checked forms, not from the node program |
| repr/rust (`arbace/repr/rust/`; doc/rust/SPEC.md) | Rust forms and Arbace's own printer (`rs/unsafe extern "C" fn`, `rs/union`, attributes `(:attr unsafe no_mangle)`, macros as token trees, so `asm!` and `global_asm!`), round-tripped over std, the compiler and rustc's UI suite | nothing for printing; the native reader is not needed by the translator |
| j2g (doc/go/J2G-SPEC.md) | the model: the analyzer decides, the translator translates (§1.2); mechanical stable names (§1.5); output as forms, never text (§1.6); a closed world; refusals with reasons | |
| the asm crops (`arbace/repr/asm`, `arbace/asm/`; doc/asm/AMD64-SURVEY.md AX1-AX10) | x86-64 assembly as forms (AT&T and Intel), the encoder from LLVM's tables, the ELF64 writer, a static linker, x86i | the linker takes "a fixed script (ld's default for the static case)", not the kernel's `vmlinux.lds` (sections by pattern, `AT()`, `ASSERT`, symbol assignments, `/DISCARD/`): K7 |
| the box (`box/`; doc/go/BOX-SURVEY.md) | Arbace's KVM monitor on amd64: `KVM_SET_CPUID2` from the supported CPUID, sregs, an exit loop, seccomp | Linux's boot: no in-kernel irqchip or PIT (`KVM_CREATE_IRQCHIP`, `KVM_CREATE_PIT2`), no `KVM_EXIT_IO` device model (I/O exits other than its alternative port end the run), no bzImage or PVH loader, no e820, no UART. kdvmm (§1.4) is about these 350 lines |

## 3. The design in one paragraph

The demo builds the reference kernel with gcc from the pinned tarball and records its boot. Arbace then works per TU:

- repr/c reads each of vmlinux's C TUs from its preprocessed text into C forms, and the checker types them;
- **c2r**, a new Arbace translator, turns the checked C forms of one TU into the Rust forms of one Rust file, mechanically and
  deterministically, in unsafe Rust with `#[repr(C)]` layout and the C ABI;
- repr/rust prints the file, and the pinned rustc compiles it to one object for `x86_64-unknown-none`, `code-model=kernel`;
- the kernel's own build links that object in place of the C object, with the same linker script, objtool and bzImage
  wrapper.

The ladder moves one TU at a time from C to Rust, and after each step the bzImage boots on KVM to the same transcript. The
score is "N of 539 TUs in Rust, the transcript identical up to its recorded classes". The kernel is never edited, and every
difference is a class with a reason.

## 4. The translator, c2r: C forms → Rust forms

Name: **c2r**, by the naming rule (doc/NAMING-SURVEY.md: c2j, j2g); namespaces `arbace.c2r.*`. Its principles are j2g's (§1):
C's semantics exactly where the boot can observe them; the checker decides and c2r translates; mechanical, stable names;
output as Rust forms printed by repr/rust, never Rust text.

### 4.1 Types and layout

- **Integers.** C's types map to Rust's of the same width and signedness, from the checker's resolved types (`int` → `i32`,
  `long` → `i64`, `char` → `i8` (signed on x86-64 by default; the kernel passes `-funsigned-char` since 6.2, so `u8` from the
  checker's answer), `_Bool` → `bool` (one byte, 0 or 1 in both ABIs), `__int128` → `i128`).
  - `i128` crosses the C ABI correctly with rustc ≥ 1.77 (16-byte alignment). It is checked anyway by a static assertion of
    size and alignment.
- **Enumerations** become their compatible integer type with `const` items for the members. Never a Rust `enum`: C allows any
  value.
- **Structs** become `#[repr(C)]` structs, with `#[repr(C, packed(N))]` and `#[repr(align(N))]` from the checker's layout.
  - Each struct gets a compile-time assertion, `const _: () = assert!(size_of::<S>() == N && align_of::<S>() == A &&
    offset_of!(S, f) == O ...)`, with every number from the checker. A layout disagreement is a compile error, never a boot
    divergence.
- **Bit-fields.** A run of bit-fields becomes one private integer field per gcc allocation unit, at the checker's offset.
  Generated `#[inline(always)]` accessors `get_NAME`/`set_NAME` do the masking and the sign extension. Unnamed padding becomes
  explicit `_pad` fields.
  - c2rust uses a derive crate for this. c2r writes the accessors, so the output needs no crate beyond core.
- **Unions** become `#[repr(C)]` unions; type punning is a field read in unsafe code. Flexible array members become a
  zero-length array `[T; 0]` with pointer arithmetic for access.
- **Anonymous structs and unions** get mechanical names (`S__anon_LINE_COL`), with accessor paths flattened at the use sites,
  as the checker resolved them.
- **Function pointers** become `Option<unsafe extern "C" fn(...) -> R>`. That gives the null niche, with the same size as a C
  pointer, and a null call is translated as C's.
- **Arrays** become `[T; N]`, and a parameter of array type a pointer (the checker's adjustment).
- **VLAs** do not occur in the kernel (`-Wvla`). One that did would be refused with a class.
- **`va_list`** becomes `core::ffi::VaList` as a parameter (ABI-compatible with `__va_list_tag *`). `va_copy` becomes
  `.clone()`, `va_arg` becomes `next_arg::<T>()`, and `va_start`/`va_end` are implicit in the `...` definition.

### 4.2 Integer semantics

The kernel builds with `-fno-strict-overflow` (gcc: signed overflow wraps), `-fno-delete-null-pointer-checks`,
`-fno-strict-aliasing` and `-ftrivial-auto-var-init=zero` here.

- **Arithmetic and conversions.** Every arithmetic operator is `wrapping_add`, `wrapping_sub`, `wrapping_mul` or
  `wrapping_neg` on the checker's promoted type. The usual arithmetic conversions are explicit `as` casts, which have C's
  semantics for integer-to-integer conversion: truncation and sign extension, two's complement.
- **Shifts** become `wrapping_shl`/`wrapping_shr`, whose count is taken modulo the width: x86's behaviour for 32- and 64-bit
  operands. C's shift by the width or more is undefined, and gcc's constant folding may differ. A constant out-of-range shift
  is refused with a class (no occurrence is expected in kernel code built with `-Wshift-count-overflow`).
- **Division** `a / b` becomes `a.wrapping_div(b)`, which keeps Rust's zero-divisor panic. The kernel's `#DE` on division by
  zero and Rust's `panic!` both end the boot, and neither path is in the transcript. A recorded class `:div-zero-check` covers
  the extra branch, which changes code size and nothing visible.
- **Floating point** does not occur in vmlinux's C (`-mno-sse -mno-80387`). One that did would be refused.
- **Locals** are all initialized. Rust requires it, and `INIT_STACK_ALL_ZERO` gives C zero-initialization, so an uninitialized
  C local becomes `core::mem::zeroed()`. That is exactly the configured C semantics.
- **Evaluation order.** C leaves it unspecified and gcc chooses one. c2r makes its temporaries in the checker's order
  (left to right, as ci does since CS31 (a) for calls). The kernel is written not to depend on the order, so a divergence is
  a kernel bug, and a seeded control proves the judge would see it (§7.3).

### 4.3 Pointers and memory

- **Pointers** become raw pointers `*mut T` and `*const T`. Arithmetic becomes `wrapping_add`/`wrapping_offset` (C's
  out-of-bounds arithmetic is defined in the kernel's practice, as in `container_of`). Comparisons are address comparisons, and
  `ptr as usize` with back is what the kernel does with addresses.
- **`volatile`** accesses become `read_volatile`/`write_volatile`. The kernel's `READ_ONCE`/`WRITE_ONCE` are volatile casts
  after preprocessing (`*(const volatile typeof(x) *)&x`), so they translate without knowing the macro.
- **`memcpy`, `memset` and struct assignment** become `ptr::copy_nonoverlapping`, `write_bytes` and plain assignment, which
  lower to calls of the kernel's `memcpy`/`memset` (its own, linked). A large struct copy may be expanded differently by LLVM
  than by gcc. The difference is not observable, and a recorded class `:copy-lowering` covers objtool's view of it if needed.
- **Atomics and barriers** are inline asm in x86's headers (`lock` prefixes, `mfence`) or compiler barriers (`asm volatile(""
  ::: "memory")`), translated as asm (§4.5). c2r does not map them to `core::sync::atomic`: the asm is the C.
- **Strict aliasing** is off in the kernel. Rust's raw pointers carry no type-based aliasing, so nothing is needed.

### 4.4 goto and structured control flow

Rust has no `goto`. The TUs' own files hold 3,376 `goto` statements in 268 files, mostly forward jumps to a cleanup chain.
Inline header functions add more, and `goto *` occurs 4 times. c2r structures each function's control-flow graph in three
tiers, chosen per function, and records which one it took:

1. **Forward jumps to a later label in an enclosing or the same block** become labeled blocks: `'l: { ...; break 'l; ... }`,
   with the code after `'l`'s closing brace being the label's. Nested cleanup labels (`out_free:`, `out_unlock:`, `out:`) nest
   their blocks in reverse order. This covers the kernel's error-unwinding idiom.
2. **Backward jumps** (`retry:`, `again:`) become `'l: loop { ...; continue 'l; ...; break; }` around the region from the label
   to the last jump.
3. **The rest** (jumps into a nested block, `switch` with case labels inside loops as in Duff's device, irreducible flow,
   computed `goto *` through labels as values) becomes a **dispatch loop**: `let mut st: u32; 'd: loop { match st { 0 => {...;
   st = 3; continue 'd} ... } }`. Labels as values become the state numbers, as cf2g's label codes are (`arbace/c/build.ae`:
   the builder already assigns them).

The choice is deterministic (the CFG's shape, never a heuristic with ties) and printed into the record per function. The
relooper of Emscripten and c2rust is the prior art for tier 3; c2r's tiers 1 and 2 keep the C's shape for the common case.

### 4.5 Inline assembly

This is the largest part. The preprocessed text holds 147,371 `asm` statements (3,376 distinct first template strings) and
877 `asm goto`. The C of the TUs themselves has 1,195 lines with `asm`. GCC's extended asm maps to `asm!` as follows:

| GCC | Rust `asm!` | note |
|---|---|---|
| template, AT&T | the same text, `options(att_syntax)` | `%0` → `{0}`, `%[name]` → `{name}`, `%%` → `%`; `{` and `}` doubled |
| `"r"`, `"q"`, `"R"` | `in(reg)`, `in(reg_byte)` | |
| `"a"`, `"b"`, `"c"`, `"d"`, `"S"`, `"D"` | `in("eax")` ... by operand width | |
| `"=r"`, `"+r"`, `"=&r"` | `out(reg)`, `inout(reg)`, `lateout` vs `out` | GCC's early clobber `&` is Rust's `out` (not `lateout`) |
| `"0"` (matching) | `inout(reg) x => y` | |
| `"i"`, `"n"`, `"e"`, `"Z"` (constant) | `const EXPR` | the checker's folded value; `%c0` → `{0}` |
| `"i"(&sym)`, `%P`, `%a`, `%c` on a symbol | `sym NAME` | Rust's `sym` operand emits the symbol (static or fn) |
| `"m"`, `"o"`, `"+m"` (memory) | **no Rust equivalent**: the address in a register, `in(reg) &x`, the template's operand rewritten `%1` → `({1})` with its displacement and segment kept (`%%gs:%1` → `%gs:({1})`) | changes the addressing mode, not the semantics. Templates that need a real memory operand form (`%c1` of an `m`, `lea %1`) are rewritten case by case or refused |
| `"=@ccz"` ... (flag outputs) | **no Rust equivalent**: an appended `setz {tmp}` in the template and a `u8` output | one extra instruction |
| `"Nd"`, `"N"` (I/O port) | `in("dx")` or `const` | |
| clobber `"memory"` | the default (no `nomem`/`readonly`) | Rust assumes memory is touched unless told |
| clobber `"cc"` | the default (no `preserves_flags`) | |
| other clobbers | `out("rcx") _` ... | |
| `asm goto(... : l1, l2)` | `asm!(..., label { goto l1 }, label { goto l2 })`, `%l[l1]` → `{l1}` | stable (1.87); the label blocks become the structured jumps of §4.4 |
| `asm goto` **with outputs** | unstable in Rust (`asm_goto_with_outputs`) | KDS8: rewrite (outputs through memory), or RUSTC_BOOTSTRAP for that feature alone |
| `asm volatile` | `asm!` (Rust's asm is never removed unless `pure`) | non-volatile asm with outputs could be `pure`; c2r keeps every asm, which is safe and sizes-only |
| `asm inline` | nothing (an inlining hint) | |
| file-scope `asm("...")` | `global_asm!("...", options(att_syntax))` | the alternatives, `.pushsection` tables, static call trampolines |

The kernel's asm idioms that ride in template strings (`.pushsection .altinstructions`, `_ASM_EXTABLE` into `__ex_table`,
`__bug_table`, `.discard.*`, `ANNOTATE_*`) are text, so they survive the translation. They reference the asm's own labels
(`1:` ... `1b`) and the TU's symbols by name, which §4.7 keeps stable.

A statement c2r cannot map is a recorded refusal with its class (`:asm-mem-operand-form`, `:asm-goto-outputs`, ...). Its
function then stays C: the ladder keeps that function in a C shim TU (KDS11), so the score counts functions as well as TUs.

### 4.6 Sections, the linker script, objtool, initcalls

- `__attribute__((section("X")))` becomes `#[unsafe(link_section = "X")]`; the probe showed `.init.text` and
  `.initcall6.init`. The preprocessed text names: `.init.text` 29,654 times, `.data..read_mostly` 6,373, `.discard.addressable`
  4,014, `.data..ro_after_init` 1,022, `.init.data` 709, `.data..once` 503, `.init.rodata` 245, `.init.setup` 162,
  `.sched.text` 92, `__param` 75 and others.
- **Initcalls** (`__initcall_fn_id` statics in `.initcallN.init`): `#[used] #[link_section]` statics holding the function
  pointer. The kernel's `CONFIG_HAVE_ARCH_PREL32_RELOCATIONS` makes them 32-bit PC-relative offsets (`.long fn - .`), written
  by `__define_initcall_stub` in asm, so they are `global_asm!` text.
- **The linker script** (`arch/x86/kernel/vmlinux.lds`, generated by cpp from `vmlinux.lds.S`) is the kernel's and is
  unchanged. Rust objects put every function in `.text.NAME` and every static in `.data.NAME`/`.rodata.NAME` (function
  sections). The C objects are built without `-ffunction-sections` (`LD_DEAD_CODE_DATA_ELIMINATION` is not available on
  x86 here, measured in `init/.main.o.cmd`), so the script's `.text.*` handling is less exercised by C than Rust's objects
  will exercise it. LLVM's special names (`.text.unlikely.*`, `.rodata.str1.1`, `.data.rel.ro.*`) need checking against
  the script's patterns (R5). The alternative is `-Z function-sections=no`, which is unstable (KDS8).
- **objtool** runs on every object, or on `vmlinux.o`, as the kernel's build decides. Rust objects must satisfy it:
  - uaccess validation (no call within a `stac`/`clac` region; the translated `__get_user` paths are asm);
  - noinstr validation (`.noinstr.text` functions call only noinstr functions; translated functions keep their sections, but
    LLVM may outline or call `memcpy` differently);
  - `--static-call`, which reads `STATIC_CALL` trampolines.

  The kernel's own Rust code passes objtool with LLVM's code, which is evidence it can be made to. A finding is a class or a
  translator fix (R4).
- **Ordering.** C's statics need no runtime initialization: all are constant initializers. Rust statics with constant
  initializers are emitted in `.data`/`.rodata` the same way. There is no init order to keep beyond the linker's, and initcall
  order is the linker script's section order.

### 4.7 Symbols, linkage, inline functions

- **External definitions** become `#[unsafe(no_mangle)] pub unsafe extern "C" fn NAME` and `#[unsafe(no_mangle)] pub static
  mut NAME`. **External declarations** go into an `unsafe extern "C" { ... }` block of the TU's file, generated from the C forms'
  declarations: no bindgen.
- **Internal (`static`) definitions** are Rust private items whose symbol names are mangled by rustc. A static function or
  variable whose name an asm string references (`asm(".quad sscanf")` in vsprintf's `__ADDRESSABLE`, static call trampolines,
  `__ksymtab` entries) needs its C name. c2r gives such a symbol `#[unsafe(export_name = "NAME")]` when it is unique in vmlinux,
  else a mechanical `NAME.tuN` rename in both the item and the TU's own asm text (R6).
  - Rust cannot emit an `STB_LOCAL` symbol with a chosen name. A recorded class `:local-became-global` covers the symbol table
    (KALLSYMS is off, so the transcript does not see it).
- **`static inline` functions from headers** are translated into each TU's file that uses them, as C compiles them into each
  object. One shared module would change which object holds the code, and the per-TU ladder needs each object
  self-contained. They become `#[inline]` private functions, and `__always_inline` becomes `#[inline(always)]`.
- **`weak`** has no stable Rust attribute (`#[linkage = "weak"]` is unstable). c2r emits the definition under a private name
  plus `global_asm!(".weak NAME\n.set NAME, private_NAME")`.
- **`alias("t")`** becomes `global_asm!(".globl NAME\n.set NAME, t")`. **`__visible`, `__used`** become `#[used]`.
- **`noreturn`** becomes `-> !`; `__cold` becomes `#[cold]`; `noinline` becomes `#[inline(never)]`; `naked` (the kernel's
  `__naked`) becomes `#[unsafe(naked)]` (stable 1.88).
- **Constant initializers with addresses**: `static T *p = &x;` becomes `static mut P: *mut T = &raw mut X;`, which is valid in
  a Rust static. `static unsigned long a = (unsigned long)&x + 4;` (an address as an integer) is not const-evaluable in Rust:
  c2r emits the static as pointer-typed storage with the same bits (`*const u8` via `wrapping_byte_add`), or as `global_asm!`
  data (`.quad x + 4`) when the type must stay an integer. R7 records how often each occurs.
- **Builtins.** The 37 distinct `__builtin_*` map as follows:
  - folded by the checker: `__builtin_constant_p` (R8), `choose_expr`, `types_compatible_p`, `offsetof` (to `offset_of!`);
  - intrinsics: `expect` (dropped, or `core::hint::cold_path` on the unlikely arm), `unreachable` (`unreachable_unchecked`),
    `ctz`/`clz`/`popcount`/`bswap`/`ffs` (the integer methods), `memcpy`/`memset`/`memmove`/`memcmp`/`strlen` (calls of the
    kernel's), `trap` (`ud2` asm);
  - `return_address` and `frame_address`: asm or a class;
  - `object_size` and `dynamic_object_size`: FORTIFY is off, so they are gcc's "unknown" (−1 or 0) folded by the checker.

### 4.8 What c2r does not do

c2r adds no safety and no idiomatic Rust (§10.3), no macros (it translates the preprocessed code; the forms keep the macro
names as metadata, so a later stage could restore them), no cross-TU refactoring, and no translation of the `.S` files (they
are assembler already: K6 moves them into `global_asm!` unchanged).

## 5. The hard parts, ranked

| rank | part | why | measure |
|---|---|---|---|
| 1 | inline asm | 3,376 distinct templates; `m` operands and flag outputs have no Rust form; `%c`/`%P` modifiers; asm goto with outputs unstable | the share of asm statements c2r maps; the functions left in C shims |
| 2 | sections, objtool, the linker script | objtool's validation of LLVM's code; `.text.*` patterns; PREL32 tables; alternatives patched at boot, where the patched bytes must be the same instructions | objtool clean on every Rust object; the transcript |
| 3 | goto | 3,376 in 268 files; tier 3 dispatch loops for the irreducible | the tier per function, recorded |
| 4 | bit-fields and layout | gcc's allocation rules exactly; packed and aligned structs; anonymous members | the static assertions (compile errors, never boot divergences) |
| 5 | symbols | static names referenced from asm; weak and alias via `global_asm!`; duplicate static names across TUs | the link |
| 6 | constant initializers with addresses | Rust's const evaluation cannot make an integer of an address | the count, the `global_asm!` fallbacks |
| 7 | integer semantics | wrapping, shifts, the extra division check | the torture suite's own verdicts (K2) |
| 8 | gcc-decided builtins | `__builtin_constant_p` after inlining; the checker's fold may differ from gcc's -Os | a recorded class when the boot shows it |
| 9 | scale | 1.3 GB of preprocessed text, 3-7 GiB a TU | header units; hours per full read |

## 6. The ladder and the build

### 6.1 One TU at a time

A **ladder step** replaces one C object with a Rust object:

- c2r translates TU `T`'s checked forms into `T.rs`;
- repr/rust prints it, and rustc compiles it to `T.o` with core and compiler_builtins as extern crates;
- the kernel's build is told to take `T.o` from the Rust object.

The kernel's build has no hook for that. The demo's driver runs the C build once (`make O=...`), then replaces `T.o` in the
build tree with the Rust object, touches nothing else, and reruns the link steps: `vmlinux.a`, `vmlinux.o`, objtool, `modpost`,
the final link, `bzImage`. That is `make` again with the object newer than its source: the kernel's `.cmd` files would
rebuild `T.o` from C, so the driver keeps `T.o`'s `.cmd` pointing at a no-op, or links in a stage of its own after `vmlinux.a`
(KDS9).

**core and compiler_builtins once.** Each TU's object refers to core's non-generic functions by their mangled names
(formatting is never used, but `core::panicking` is reached by the division's zero check). One `core.o` and one
`compiler_builtins.o` (from the rlibs, `--emit obj`) are linked into vmlinux once, as the kernel's `rust/` does. `panic_handler`
lives in a small hand-written demo object that calls the kernel's `panic()`. Generic functions are monomorphized into each TU's
object: there is no cross-object generic state.

**rustc's flags** (from the probe and the kernel's `arch/x86/Makefile` for Rust):

```
--edition 2024 --crate-type lib --emit obj --target x86_64-unknown-none
-C opt-level=s -C code-model=kernel -C relocation-model=static -C panic=abort
-C target-cpu=x86-64 -C no-redzone=y -C target-feature=-sse,-sse2,-sse3,-ssse3,-sse4.1,-sse4.2,-avx,-avx2
-C codegen-units=1 -C debuginfo=0 -C overflow-checks=off -C debug-assertions=off
-C metadata=kd -C strip=none --remap-path-prefix=<work>=.
```

`opt-level=s` matches `CC_OPTIMIZE_FOR_SIZE`. `codegen-units=1` and a fixed `-C metadata` with path remapping make the object
reproducible (KDS13). The kernel's `-Ccf-protection` and jump-table options apply only with IBT and retpolines, both off.

### 6.2 The ladder's order

The order is leaf TUs first, chosen by the call graph from the forms (no translation needed to compute it):

1. `lib/` leaves (`ctype.c`, `kstrtox.c`, `sort.c`, `string.c`, `hexdump.c`, `bitmap.c`, ...), which have almost no asm;
2. `kernel/` and `mm/` that boot passes through;
3. `drivers/tty/serial/8250/`;
4. `kernel/printk/` and `lib/vsprintf.c` (the transcript's own writers: a mistake there shows at once);
5. `arch/x86/` last, the asm-heaviest.

A TU that is never executed on this boot is translated and linked like any other, but the boot does not test it. The score
says so: "N of 539 in Rust, of which E executed on the boot path". The executed set is measured once on the reference kernel,
without rebuilding it (no `-finstrument-functions`, no gcov, which would change the subject): the reference VMM sets a
hardware or software breakpoint on each function's entry from `System.map` through KVM's guest debugging
(`KVM_SET_GUEST_DEBUG`), boots once, and records which TUs' functions were hit. This is done in K3.

### 6.3 The whole kernel

At K5 every C TU is Rust. The link is still GNU ld with `vmlinux.lds`, objtool still runs, and the 27 `.S` files and the
bzImage wrapper are still assembled and compiled by the host's toolchain. K6 moves the `.S` into `global_asm!` and translates
the wrapper's 30 C files. K7 replaces ld by Arbace's linker (`arbace.asm.link`, with a linker-script reader) and boots in the
box.

### 6.4 vmlinux and bzImage

vmlinux comes from the kernel's link, and the bzImage from its `arch/x86/boot` steps: `objcopy`, xz, the wrapper's link,
`tools/build`. Both are the kernel's own. The demo's driver records each step's inputs and outputs by digest.

## 7. The judges

### 7.1 The boot transcript

**The reference.** The C kernel's transcript, recorded from three boots by the reference VMM (KDS4) with `console=ttyS0` (KDS5).
It is recorded once per host, because some lines are the host's.

**The result.** A ladder step's transcript, from three boots, compared line by line with the reference after masking, by class:

| class | lines | rule |
|---|---|---|
| `:run-variance` | `kvm-clock: using sched offset of N cycles` | the number masked; varies boot to boot (§1.4) |
| `:host` | `tsc: Detected`, BogoMIPS/`lpj`, `max_cycles`/`max_idle_ns` of tsc and kvm-clock, `CPU: AMD ...`, TLB, PMU, xstate | equal to the **same host's** reference; recorded per host |
| `:layout-address` | `eoi() replaced with 0x...()` | the address masked, the function's name checked against `System.map` (it must be the symbol `kvm_guest_apic_eoi_write`, in both) |
| `:layout-size` | `Memory: ...K ... kernel code, rwdata, rodata, init, bss, reserved`, `available`, `Freeing unused kernel image ...`, `Write protecting ...` | each number masked, and checked against the image it came from (`size vmlinux`, section by section): the transcript must state the translated image's true sizes |
| (none) | the other 113 lines | byte for byte |

"Exactly as the original" is this: every line byte for byte, but those four classes. Each of their numbers is checked
against its own source (the clock, the host, `System.map`, the image), not just ignored. Every masked line stays in the record.

### 7.2 The controls

Each must fail the judge (exit nonzero), or the judge fails:

- **crossed**: the reference against a boot with `console=ttyS0 loglevel=7` (or `quiet`), a different transcript from the same
  kernel;
- **tampered**: one byte of one unmasked line changed in a copy of a result;
- **a mutant in C**: the reference kernel rebuilt with one constant changed in `lib/vsprintf.c` (a digit table) must change the
  transcript. This proves the transcript sees vsprintf;
- **a seeded mutant in Rust**, the controls' core, as G4's and G5's RET mutants:
  - one translated function's Rust forms changed by the demo's mutator (one `wrapping_add` → `wrapping_sub`, or one branch
    inverted in `number()` or in the 8250's `serial8250_console_putchar`);
  - printed, compiled, linked and booted;
  - the transcript must differ. A mutant in a function the boot does not execute must not differ: that run is the executed-set
    measurement's own control (§6.2);
- **a mutant in the masking**: a result whose `Memory:` line's kernel-code number is altered must fail the size check.

### 7.3 Determinism

- **The translation**: c2r run twice on the same forms gives the same Rust forms; repr/rust's print, byte for byte; rustc,
  the same object (the probe's two compilations were identical); the kernel's link, the same vmlinux (with the
  `KBUILD_BUILD_*` knobs, the C build is reproducible; the demo checks it by building twice in two paths at K0).
- **The record**: every ladder step names the Arbace commit, the c2r version, rustc's pin, the kernel's pin, each Rust file's
  SHA-256, each object's and vmlinux's.
- **The knobs** (as G4's): the reference boots with 64, 128 and 512 MiB; the transcript's unmasked lines must not depend on it
  (or the class gains a rule). A slowed VMM (an artificial delay per I/O exit) must not change the transcript either. The
  kernel prints nothing time-dependent once `PRINTK_TIME` is off but for the sched offset.

### 7.4 The Arbace-side checks

The kernel is the demo's, but c2r is Arbace's and needs fixtures of its own, the general machinery's proof:

- **gcc's torture `execute` programs** (repr/c's corpus, 1,632 of them; ci's and cf2g's checks run them) through c2r and rustc
  for the hosted target (`x86_64-unknown-linux-musl`), each judged by its own verdict (`abort()` or exit status 0), as `bin/ci
  check` judges them;
- c2r's unit fixtures (`test/c2r/`): one per §4 rule;
- no REAP row: c2r is a translator, as j2g is, not a crop. REAP and crops-score do not count it, and the demo's numbers are
  not Arbace's records (the ghidra-demo rule).

## 8. Milestones

Estimates are in working days of agent time, by the pace of the C crop (C2-C9) and the Ghidra demo (G1-G5, 2026-11-10 to
12-07).

| | milestone | exit criteria | estimate |
|---|---|---|---|
| **K0** | the subject and the reference (demo repo) | the repo; `bin/fetch-kernel` (the pin, the signature if a keyring is pinned); `bin/ref-k0 config build boot controls`: the fragment, the build twice in two paths with equal vmlinux, the reference VMM (KDS4) in the repo, three boots recorded with the classes; the judge with the crossed, tampered and C-mutant controls; `bin/demo check` Level 1 | 1-2 (most measured here) |
| **K1** | read and check every TU (Arbace: repr/c) | repr/c's two gaps fixed (fixtures in `test/c/`); extended asm as forms (§1.5, KDS12); 539 of 539 TUs read and checked from gcc's `-E` (KDS12), in one night's budget with header units; **the print proof: the kernel built from repr/c's printed C (`:lines` mode) boots to the reference transcript, byte for byte, unmasked** (repr/c's round trip at the kernel's scale) | 4-6 |
| **K2** | c2r's core (Arbace) | types, layout, integers, pointers, unions, bit-fields, statics, symbols, calls, tiers 1-2 of goto, varargs; torture `execute` through c2r on the hosted target, N of 1,632 by their own verdicts, every non-pass classed; determinism | 8-10 |
| **K3** | the ladder (demo) | the driver of §6.1; core.o, the panic handler; the executed-set measurement; **the first 10 leaf TUs in Rust, the transcript identical**; the Rust mutant control fails as it must | 3-5 |
| **K4** | goto and asm (Arbace) | tier 3 of goto; §4.5's asm map with its refusals; `global_asm!`; `lib/`, `kernel/printk/`, `lib/vsprintf.c`, `drivers/tty/serial/8250/` in Rust | 10-15 |
| **K5** | the whole of vmlinux's C | 539 of 539 C TUs in Rust, or every one left in a recorded class; the functions in C shims counted; objtool clean; the transcript identical; Rust built twice byte for byte | 10-15 |
| **K6** | the assembler and the wrapper | the 27 `.S` as `global_asm!` in Rust files, by repr/c's `(c/asm-text ...)` forms of `.S` (doc/c/SPEC.md §9.6); the wrapper's 30 C files translated | 4-6 |
| **K7** | Arbace's own tools | the link by Arbace's linker with a `vmlinux.lds` reader; the box boots Linux (irqchip, PIT, the UART, the boot protocol or PVH: kdvmm's 350 lines as general box machinery) | 10+ |
| **K8** | safety | a separate survey: which unsafe can be removed by rule, with proof by the same transcript | open |

**K0-K3, the first TUs booting: about 3-4 weeks.** The main session said 1-2 weeks, which is too short by K1's scale work and
K2's fixture proof. **K0-K5, the whole minimal kernel: about 6-9 weeks.** K4 and K5 are the uncertain part: asm and objtool.

### 8.1 What goes where

| into Arbace (general machinery, Arbace's fixtures) | into the demo repo (subject-specific) |
|---|---|
| repr/c: `__typeof_unqual__` in GNU modes, `const __auto_type`, structured extended asm, `-include`/`-nostdinc` if KDS12 (b), header units at scale | the pin, `bin/fetch-kernel`, the config fragment and its reasons |
| the checker: asm operands, the kernel's builtins (as general gcc builtins) | the reference build's script, the build's knobs |
| **c2r** (`arbace/c2r/`, `bin/c2r`), its fixtures, the torture check, its spec `doc/c/C2R-SPEC.md` | the ladder's driver, its order, the executed-set record |
| repr/rust: nothing expected; any printer gap found by c2r's output | the reference VMM (KDS4 (c)), until K7 |
| the asm crops' linker-script reader (K7), the box's Linux boot (K7) | the transcript's references, results, classes and judges, the controls, the mutator's choices |
| | `bin/demo` (check, reproduce, re-record), README, PITCH |

The ghidra-demo rule holds: a change enters Arbace only if it would serve another C program unchanged. The linker-script
reader and the box's Linux boot serve any kernel or bare-metal program.

## 9. Risks

| | risk | mitigation |
|---|---|---|
| R1 | asm that `asm!` cannot express (memory operand forms, `asm goto` with outputs, `%c` of a memory operand) | rewrites by rule; C shims per function (KDS11); `asm_goto_with_outputs` behind RUSTC_BOOTSTRAP for that alone (KDS8) |
| R2 | alternatives patched at boot (`apply_alternatives`) compare instruction lengths: rustc's codegen around asm differs from gcc's | the asm text is the C's, so the patch sites are the same instructions; the padding is the template's own. Watch `.altinstructions` sizes in the record |
| R3 | layout disagreement between the checker and gcc on a kernel struct | static assertions in every Rust file; the checker's layout already matches gcc on the torture suites; K1's print proof boots the printed C |
| R4 | objtool rejects Rust objects (noinstr, uaccess, unreachable instructions after `-> !` calls, jump tables) | the kernel's own Rust passes objtool; `-C jump-tables=n`-like flags; classes; as a last resort objtool's `--no-*` per object, recorded |
| R5 | section names from LLVM (`.text.unlikely.`, `.rodata.str1.1`, `.data.rel.ro`) not matched by `vmlinux.lds`'s patterns, or orphan sections | `--orphan-handling=error` on the link to see them; `link_section` on everything c2r places; a linker-script check per object |
| R6 | static symbol names in asm strings, duplicates across TUs | §4.7's rename; the link fails loudly otherwise |
| R7 | address-as-integer constant initializers | `global_asm!` data; counted |
| R8 | `__builtin_constant_p` and other gcc-optimizer-dependent builtins fold differently, changing behaviour (e.g. a different `__fortify`- or `hweight`-path) | the checker's fold is the forms' meaning; a recorded class when the boot shows it, never silent |
| R9 | scale: 1.3 GB read at 3-7 GiB a TU on a shared host | header units; the night budget; one TU at a time under the heavy lock |
| R10 | the endpoint depends on a VMM detail (I/O port answers, the UART's model) | the reference and the result boot in the same VMM; KDS4 (b), a pinned QEMU, as a second witness in the oracle tier |
| R11 | the pinned rustc moves (the host's is already 1.100.1) | the kernel-demo pins rustc 1.99.1 as repr/rust does; a re-pin is a milestone decision |
| R12 | licensing: GPL-2.0 kernel, translated output is a derivative work | the demo commits no kernel source and no translation of it; the Rust files are build outputs in the store, never committed or published (KDS1) |

## 10. Prior art, and what Arbace adds

### 10.1 c2rust

C2Rust (Immunant, BSD-3, https://github.com/immunant/c2rust; from memory, to verify when the demo's README cites it)
translates C to unsafe Rust through clang's AST:

- a relooper for goto;
- a derive crate for bit-fields;
- `c_variadic` for variadic definitions;
- partial inline asm translation;
- a refactoring tool for later cleanup.

It is the closest tool to c2r, and the demo should say so plainly. **What Arbace adds** is not the translation idea but the
proof around it:

- **A checked front end shared with other crops.** The C is read into forms whose round trip to C is proven (K1: the printed C
  boots the same kernel). The same forms feed ci (an interpreter) and cf2g (Go). A translation fault can be told apart from a
  read fault.
- **Determinism as a recorded property.** The same forms give the same Rust and the same object, byte for byte, with every
  pin recorded.
- **The ladder and its judge.** Each step of the translation is proven by booting, with the differences in recorded classes and
  the controls (a seeded mutant in one translated function must change the boot).
- **Independence as a direction.** The asm crops' assembler and linker and the box are Arbace's own. At K7 the toolchain
  between the C forms and the running kernel is Arbace's but rustc and LLVM.

**What it does not claim:**

- safe Rust;
- idiomatic Rust;
- maintainable Rust that kernel developers would merge;
- performance parity (not measured);
- any configuration but this one;
- that the translated kernel is correct where the boot does not go (the executed-set record says how much that is).

### 10.2 DARPA's TRACTOR

TRACTOR ("TRanslating All C TO Rust", DARPA, announced 2024; from memory, to verify) seeks automated translation of legacy C
into safe, idiomatic Rust, with large language models among the approaches. It is relevant context: kernel-demo shows a
deterministic, recorded, non-LLM first stage whose output is a faithful unsafe baseline. A later safety stage (K8), by rules
or by models, can then be judged against that baseline by the same transcript. kernel-demo does not compete on safety.

### 10.3 Rust for Linux

Rust for Linux (`CONFIG_RUST`, `rust/` in the tree) adds new drivers written in Rust beside the C kernel, with bindings
generated by bindgen. kernel-demo replaces the C kernel's own TUs by translations and needs none of it. The two meet only in
rustc's flags and the `core.o` pattern, which §6.1 borrows.

### 10.4 Safety later

The output is unsafe Rust by design: every function `unsafe extern "C"`, raw pointers, `static mut`. That is the honest first
stage: fidelity and reproducibility. Safety is a separate quest (K8) with its own survey. Its judge is ready: any rewrite must
keep the transcript.

## 11. Proposals

- **KDS1: the repo.**
  - (a) A bare repository `/root/kernel-demo` beside `/root/ghidra-demo`, public as `github.com/arbace/kernel-demo` on the
    user's word. EPL 1.0 for the demo's own content, as Arbace and ghidra-demo. The kernel is only pinned: no kernel source,
    no translated source and no built image committed. Results are digests and transcripts. The transcripts are the kernel's
    output, a few kB of boot messages; whether to commit them is noted in LICENSE.md.
  - (b) A directory of ghidra-demo.
  - (c) Inside Arbace's `test/`.

  *Recommended: (a).* (b) mixes two subjects; (c) breaks the rule that subject-specific things stay out. The user creates the
  repository; this survey did not.
- **KDS2: the pin.**
  - (a) Linux 7.3.8's tarball by SHA-256, frozen for the quest. A re-pin to a newer stable only between milestones, by
    decision. Plus kernel.org's signature checked by a pinned keyring (Greg Kroah-Hartman's and Linus Torvalds's keys
    fetched once, pinned by fingerprint).
  - (b) The SHA-256 alone.
  - (c) The latest longterm (6.18.67) for a slower-moving subject.

  *Recommended: (a).* The user asked for the latest stable; the signature adds provenance for a public demo. Without a keyring
  on the host, (b) until the keyring is approved.
- **KDS3: the reference build's host packages.**
  - (a) `flex bison elfutils-dev` added to doc/ALPINE.md's line for the demo's Level 2 and 3.
  - (b) Fetched as apks into the store (as here and as repr/rust's).
  - (c) The generated kconfig parser and libelf headers committed in the demo.

  *Recommended: (b) now, (a) when the user approves the line.* (c) commits GPL'd and LGPL'd generated files.
- **KDS4: the VMM.**
  - (a) Arbace's box extended to boot Linux.
  - (b) A pinned QEMU (`qemu-system-x86_64`) in the oracle tier. It needs an install, which is the user's.
  - (c) A small reference VMM in the demo repo, kdvmm. It is §1.4's prototype: 349 lines of Go on `/dev/kvm`, built by
    TamaGo's pinned Go, with the in-kernel irqchip and PIT, a 16550A, the 32-bit boot protocol. It booted to the panic first
    time.

  *Recommended: (c) for K0-K6, (a) at K7.* kdvmm's parts then move into the box as general machinery: the box gains Linux
  guests. (b) is the second witness when an install is approved.
- **KDS5: the endpoint.**
  - (a) "Kernel panic - not syncing: No working init found." with `CONFIG_BLOCK=n` and `console=ttyS0`, as measured. The VMM
    stops at the end marker.
  - (b) "VFS: Unable to mount root fs on unknown-block(0,0)" with the block layer on (more TUs).
  - (c) An empty built-in initramfs, the same "no init" panic with `CONFIG_BLK_DEV_INITRD` (more TUs: the cpio unpacker).

  *Recommended: (a).* It is the user's "missing the init process", reached with the smallest configuration.
- **KDS6: "exactly as the original".**
  - (a) §7.1: every line byte for byte but four classes, each class's numbers checked against their own source.
  - (b) Byte for byte without classes. Impossible: the translated image's sizes and addresses differ.
  - (c) Masking by regular expression alone.

  *Recommended: (a).*
- **KDS7: unsafe now, safety later.**
  - (a) Mechanical unsafe Rust for K0-K7, safety a separate survey (K8), judged by the same transcript.
  - (b) Safe Rust where the translator can prove it, from K2.

  *Recommended: (a).* Fidelity first; (b) multiplies K2's work and blurs what the ladder proves.
- **KDS8: nightly features.**
  - (a) Stable Rust for every translated file. `RUSTC_BOOTSTRAP=1` only to build core and compiler_builtins for the target,
    as the kernel itself does. Weak and alias symbols through `global_asm!`; `asm goto` with outputs rewritten or left in C
    shims.
  - (b) `RUSTC_BOOTSTRAP=1` everywhere (`linkage`, `asm_goto_with_outputs`, `core_intrinsics`).
  - (c) No `RUSTC_BOOTSTRAP` at all: a prebuilt core for `x86_64-unknown-none`, which Alpine does not ship (rustup's would be a
    fetch).

  *Recommended: (a).* The probe needed no gate. The claim "the Rust compiles with stable rustc" is then true of the
  translation.
- **KDS9: the ladder's mechanics.**
  - (a) One Rust object per C TU, swapped into the kernel's build tree after a C build, the link steps rerun by the demo's
    driver. core.o and compiler_builtins.o linked once.
  - (b) One crate with a module per TU (one object, so not per TU).
  - (c) A patch to the kernel's Kbuild to build `.rs` → `.o`. This edits the subject.

  *Recommended: (a).* It keeps the kernel unedited and the TU as the unit.
- **KDS10: c2r's place.**
  - (a) In Arbace: `arbace/c2r/`, `bin/c2r`, its spec, its own fixtures (§7.4), out of the crops' records and of REAP, like
    j2g.
  - (b) In the demo repo.

  *Recommended: (a).* It is general machinery (any C program through rustc). The ghidra-demo rule puts it in Arbace with
  Arbace's fixtures.
- **KDS11: asm that `asm!` cannot express.**
  - (a) §4.5's map with rewrites by rule. A statement left over keeps its *function* in a C shim TU (the function's C forms
    printed by repr/c and compiled by gcc), counted and classed.
  - (b) Every asm-bearing function left in C.
  - (c) Each such function as `global_asm!` of gcc's assembly. That is gcc's code, not a translation.

  *Recommended: (a).* (b) would leave most of `arch/x86` and every `READ_ONCE`-free header inline untouched. (c) hides the
  translation.
- **KDS12: repr/c's input and its asm.**
  - (a) Read gcc's `-E` output (the oracle tier's preprocessing, recorded once per TU by digest) and structure extended asm in
    the converter, as doc/c/SPEC.md §7.9 specifies.
  - (b) The port's own preprocessor with `-include` and `-nostdinc`, keeping the macro invocations in the forms (mode
    `:full`).

  *Recommended: (a) for K1-K5, (b) later* for readable output and the independence of the read.
- **KDS13: reproducibility of the Rust side.**
  - (a) `codegen-units=1`, a fixed `-C metadata`, `--remap-path-prefix`, rustc pinned, each object's digest in the record,
    built twice at every milestone.
  - (b) Digests only at milestones.

  *Recommended: (a).*
- **KDS14: the link.**
  - (a) The host's ld with the kernel's `vmlinux.lds` until K7, then Arbace's linker with a linker-script reader (general
    machinery).
  - (b) Arbace's linker from K3.

  *Recommended: (a).* One unknown at a time.
- **KDS15: the boot path.**
  - (a) The bzImage by the 32-bit boot protocol (measured), the wrapper (setup and decompressor) staying C until K6.
  - (b) vmlinux by PVH (`CONFIG_PVH` is on), no wrapper, a simpler VMM entry.

  *Recommended: (a)* as the user's "boots in kvm" names the ordinary image. (b) is a cheap second path in kdvmm for K3's
  debugging.

## 12. The main session's view, tested

| claim | verdict |
|---|---|
| repr/c reads C into forms, checked against gcc, including GNU extensions from the torture suites | **true**; on the kernel, two spellings fail (`__typeof_unqual__` in gnu11, `const __auto_type`): small fixes (§1.5) |
| the checker types it | true for the probed constructs (ci ran the asm-free sample with gcc's status); not run on a kernel TU here (the stop at the gate's request) |
| repr/rust prints Rust from forms | true (doc/rust/SPEC.md; Arbace's printer) |
| what is missing is a C-forms→Rust-forms translator | **true, and also structured asm forms** (asm is read as raw text) |
| C and Rust objects link through the C ABI, a per-TU ladder | true in principle; the probe made a `no_mangle` object with kernel sections; the ladder's driver (KDS9) and objtool (R4) are the work |
| the `.S` files and the link could later use Arbace's assembler and linker | true for the assembler; the linker needs a linker-script reader (K7) |
| mechanical unsafe Rust | agreed (KDS7) |
| asm goto: Rust has none | **partly wrong**: `asm!` with `label` blocks is stable and compiled in the probe; asm goto **with outputs** is the unstable part |
| goto everywhere | true: 3,376 in 268 files |
| c_variadic is unstable | **wrong for the pinned rustc**: stable since 1.99.0 (§1.6) |
| weak and alias, per-CPU `%gs` and `__seg_gs` | weak and alias true (`global_asm!`); `__seg_gs` does not occur in this configuration (no SMP) |
| `-fno-strict-overflow` | true: wrapping arithmetic (§4.2) |
| "exactly" needs a definition; with timestamps off the rest is byte for byte | **almost**: the sched offset varies boot to boot, and the host's CPU lines are per host (§7.1) |
| c2rust exists; TRACTOR is context | agreed (§10) |
| the reference and the judge in days | true: done in a day here, but for the repo |
| the translator to first TUs booting in 1-2 weeks | **3-4 weeks** by K1's scale and K2's fixture proof |
| the whole minimal kernel in several weeks | **6-9 weeks** |

**Verdict: viable.** The probes found no blocker:

- the kernel is small and boots in under a second;
- repr/c reads it with two small fixes;
- the pinned rustc compiles every construct the translation needs on stable;
- the judge is a 129-line transcript with one varying line.

The risk sits in asm and objtool (K4, K5), and the plan puts the proofs that cost least first: the print proof at K1 and the
first leaf TUs at K3.

## Appendix A: the scratch

In the main checkout's `.tmp/kernel-demo/` (not committed):

- `src/` (the tarball, `sha256sums.asc`, `releases.json`);
- `ref/linux-7.3.8`, `ref/out` (the build, its `compile_commands.json`, `build.log`), `ref/vmlinux-objs.txt`;
- `scripts/` (`kd.config`, `config-full`, `env.sh`, `pp-all.py`, `classify.py`);
- `hosttools/` (the three apks and their unpacked root);
- `vmm/` (kdvmm);
- `boot/` (transcripts 1-6);
- `pp-census.tsv` (every TU's preprocessed size);
- `i/` (the preprocessed TUs; pruned to the probe's seven after the census);
- `iw/` (the workaround copy);
- `rc/` (repr/c's outputs and errors);
- `probe/` (the GNU sample);
- `rust/` (rust-src, `sysroot/` with core and the compiler_builtins shim, `probe.rs`, `out/`);
- `asm-distinct.txt`.

## Sources

- Linux 7.3.8: https://cdn.kernel.org/pub/linux/kernel/v7.x/linux-7.3.8.tar.xz (SHA-256 above), read in place:
  `init/main.c` (`kernel_init`, line 1627's panic), `init/do_mounts.c` (`prepare_namespace`, `mount_root`, the
  `!CONFIG_BLOCK` stub), `arch/x86/Kconfig` (OBJTOOL's selectors, PVH), `arch/x86/Makefile` and `Makefile` (the Rust
  flags, `RUSTC_BOOTSTRAP`), `scripts/min-tool-version.sh`, `kernel/configs/tiny.config`, `arch/x86/configs/tiny.config`,
  `Documentation/arch/x86/boot.rst` (the 32-bit boot protocol, by its layout of `boot_params`).
- Rust: `rust-src-1.99.1-r0` (`library/core/src/ffi/va_list.rs`: `c_variadic` stable since 1.99.0, `next_arg`).
- Arbace: doc/c/SPEC.md §5, §7.3, §7.9, §9.6, §12; doc/C23-SURVEY.md C3.5, C3b.3; `arbace/repr/c/convert.ae`'s asm form;
  `arbace/c/build.ae`, `arbace/c/cf2g.ae`'s headers; doc/rust/SPEC.md §4; doc/go/J2G-SPEC.md §1; doc/asm/AMD64-SURVEY.md §7;
  doc/go/BOX-SURVEY.md §2.3; `box/go/arbace/box/hv/kvm_linux_amd64.ae`.
- ghidra-demo (`/root/ghidra-demo` at `f4df92e`): README.md, CLAUDE.md, `plan/STATUS.md`, `plan/G1.md`, `bin/demo`'s header.
