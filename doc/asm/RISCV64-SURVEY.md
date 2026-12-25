# RISC-V (riscv64) assembly as a crop: survey and plan

Status: survey and plan, 2026-12-01, at the user's request: RISC-V's 64-bit assembly language as a new crop, read, eval, AOT and
print, beside the two assembly crops (`:asm-amd64`, `:asm-arm64`). This is a design document only. No code under `arbace/`, `go/`,
`bin/`, `tools/`, `asm/` or `test/` changed. The only files written are this one, a journal entry and one AGENDA line. Nothing here is
adopted: the decisions are the user's, as proposals RVS1-RVS21 (§15). The milestones are RV0-RV9 (§14), with four optional ones.

The user's framing (2026-12-01): "RISC-V is nice, but we do not have real hardware for now not even soon, it may have theoretical
value though." §1 and §8 say plainly what a crop with no RISC-V machine can prove and what it cannot. §13 says what the user would get
for the effort.

Base: branch `riscv-survey-1201` from `mac/next` `ba2910069`. The work was reading and light counting:

- this repo's doc/asm/AMD64-SURVEY.md (with "As built: AX10"), doc/asm/ARM64-SURVEY.md, doc/asm/SPEC.md, doc/mlir/MLIR-SURVEY.md (the
  model), doc/CROPS-SCORE.md, `test/crops/{crops,independence,scores}.edn`, `test/gate/crops/asm.edn`, `test/asm/corpora.edn`,
  `arbace/tablegen.ae`, `go/arbace/emu/arm64.ae`, `c/target/abi.edn`;
- the pinned `llvm-project-23.1.5.src.tar.xz` (`test/asm/corpora.edn`'s `:llvmorg-23.1.5`, SHA-256 `fb50b1ea...`), listed whole
  (197,239 entries) and its RISC-V parts extracted into the worktree's `.tmp/rv/` (14 MB): `llvm/lib/Target/RISCV`,
  `llvm/test/MC/RISCV`, `llvm/test/MC/Disassembler/RISCV`, `lld/ELF/Arch/RISCV.cpp`, `lld/test/ELF/riscv*`,
  `llvm/include/llvm/BinaryFormat/ELFRelocs/RISCV.def`, `clang/lib/Basic/Targets/RISCV.h`, the target-independent `.td`;
- the pinned musl 1.2.6 tarball's riscv64 files (38), and gcc 15.2.0's `gcc.target/riscv` already extracted in the main checkout
  (`.tmp/repr-c/gcc-15.2.0`);
- TamaGo's go1.27.1 tree (`/root/tamago-go`, pinned by `seed/goroot.sha256`) and the TamaGo module v1.27.1 in the module cache, read
  in place;
- the host, read only: `apk info`, `apk search --no-network`, `/usr/lib/llvm23/bin`, `/usr/bin`;
- six probes of seconds each (§3), and one run of the host's `llvm-tblgen` 23.1.6 `--dump-json` over `RISCVInstrInfo`'s records
  (43 s, **11.7 GB peak**: heavier than the brief's "nothing heavy" meant; it is recorded so that nobody repeats it, §11).

No Arbace executable was built or run, no Go program was built (one cross-build of a Go hello for linux/riscv64 was attempted and
refused by the session's permissions: §3's P6 is therefore marked **to verify**), no lock was taken, nothing was installed, cloned or
downloaded. A count from a heuristic is marked **approximate**. A fact read from memory and not from the tarball or the host is marked
**to verify**.

Words used throughout:

- **RISC-V forms**: RISC-V assembly text as Arbace's assembly forms (doc/asm/SPEC.md's frame: `asm/unit`, items, `:full`'s layer),
  with RISC-V's instructions, operands and directives (§4).
- **repr/asm**: the bridge, `bin/repr-asm --arch riscv64 read|print|roundtrip|encode-check|...`, the same tool family as amd64's and
  arm64's (SH1/AS1).
- **rv64i**: the evaluator, a user-mode interpreter of riscv64 Linux programs on `go/arbace/emu`, as x86i and a64i are (the name is
  RVS18's: it clashes with the ISA's base name RV64I, which this document always writes in capitals).
- **RV64GC**: RV64I with M, A, F, D, C, Zicsr and Zifencei; in LLVM's profile table the extensions of **RVA20U64**
  (`llvm/lib/Target/RISCV/RISCVProfiles.td`: I, M, A, F, D, C, Zicsr, Zicntr, Ziccif, Ziccrse, Ziccamoa, Zicclsm, Za128rs).
- **The machine**: a RISC-V CPU running an executable natively. **There is none**: not on this host, not on the Mac, not planned.
- **Own verdict**: a test's verdict that no toolchain made (the user's ruling of 2026-11-07): a stated encoding, a stated text or
  message, an exit status, an expected output written in the test.

Contents: Summary · 1 What parity means without a machine · 2 RISC-V, precisely · 3 The host, the sources and the probes · 4 Read and
print · 5 AOT: the encoder, the objects and the linker's relaxation · 6 eval: rv64i · 7 The corpora · 8 The judges and what they
cannot prove · 9 Independence and the oracle tier · 10 Relations to the rest of Arbace · 11 Layout, keys, row, gate and budget ·
12 The standing goal and when the crop enters the scores · 13 What the effort buys · 14 Plan (RV0-RV9) · 15 Proposals (RVS1-RVS21) ·
16 What to decide first · 17 Risks · 18 Sources · Appendix A: the scratch.

## Summary

- **Most of the machinery carries over.** The assembly crops' frame is architecture-neutral: the lexer and GNU's directive language
  (`arbace.repr.asm.{lex,gnu,full}`), Arbace's TableGen (`arbace.tablegen`, which already reads LLVM's X86 and AArch64 `.td`),
  the ELF writer and reader and the static linker (`arbace.asm.{elf,obj,link}`), the emulator's frame (`go/arbace/emu`: address
  space, loader, Linux by name, signals, threads), the judges' readers in `test/reap/main.ae`, the controls and the gate fragment.
  **riscv64 Linux uses the generic system-call table, arm64's** (`asm-generic/unistd.h`), so emu's `Syscall` table and a64i's kernel
  needs serve rv64i almost unchanged. Go's own riscv64 assembler is already Arbace forms (`tamago/cmd/go/cmd/internal/obj/riscv`, from
  the 11,075 lines of `cmd/internal/obj/riscv`), and TamaGo's tree vendors a riscv64 decoder with GNU and Plan 9 printers
  (`golang.org/x/arch/riscv64/riscv64asm`, 7,040 lines, BSD, generated from riscv-opcodes).
- **What is new is what x86-64 and arm64 do not exercise**: the **compressed encoding** (16-bit and 32-bit instructions mixed in one
  stream, 2-byte alignment, the assembler choosing the short form: LLVM's 147 `CompressPat` records), the **modular ISA** (an
  extension string on the command line, in `.option arch`, in `.attribute arch` and in mapping symbols decides what the reader
  accepts), **pseudo-instructions that materialize constants** (`li` up to eight instructions, `la`, `call`, `tail`), and above all
  **linker relaxation**: the assembler marks relaxable sequences (`R_RISCV_RELAX`), pads alignment with NOPs the linker removes
  (`R_RISCV_ALIGN`), writes label differences as relocation pairs (`R_RISCV_ADD*`/`SUB*`, `SET_ULEB128`/`SUB_ULEB128`), and the
  linker **deletes bytes** and moves every symbol and relocation after them. Neither existing crop's linker ever shrinks code.
- **The tests state their own verdicts** (§7): `llvm/test/MC/RISCV` holds 604 test files (66,815 lines), **7,617 stated encodings**,
  4,021 `error:` lines and about 32,000 `CHECK` lines (approximate); `MC/Disassembler/RISCV` 1,565 byte strings with their texts;
  lld's 53 riscv tests (13 of relaxation) state the linked bytes' disassembly; Go's `riscv64.s` states 1,802 encodings and its two
  error files 1,030 errors. Read, print and AOT's encoding and linking can therefore be judged **with no host toolchain and no
  machine**, exactly as the other assembly crops are.
- **eval without a machine** (§6, §8): rv64i, Arbace's own interpreter of RV64GC, judged only by stated verdicts: synthetic programs
  with stated exit statuses, gcc's torture as riscv64 assembly packs (their `abort`/exit 0), and **Go's `$GOROOT/test` programs built
  for linux/riscv64 by TamaGo's go** (the 1,178 programs a64i runs; `.out` files and gc's recorded runs, gc being TamaGo's pinned go,
  judge 1), plus Go's own tools run on rv64i (`compile`'s objects byte for byte equal to the amd64-hosted `compile`'s, a deterministic
  cross-architecture check). A second implementation can be added by hand at the oracle tier (QEMU user mode or Spike, both packaged by
  Alpine, neither installed: RVS6, RVS7).
- **What no machine means** (§8): the crop proves that Arbace reads, writes, encodes, links and runs RISC-V code **as the tests' authors
  and the specification's tables state it**, and that Arbace's several descriptions of the ISA agree with each other (LLVM's `.td`,
  riscv-opcodes through Go's decoder, Go's encoder). It cannot prove agreement with silicon where nothing is stated: implementation-
  defined behaviour (misaligned accesses, the vector unit's agnostic policies, NaN and counter details), the RVWMO memory model under
  real concurrency, Linux kernel behaviour (signal frames, `riscv_hwprobe`, auxv), and performance.
- **The host** (§3.1): LLVM 23.1.6's `llvm-mc`, `llvm-objdump`, `llvm-readelf` and `llvm-tblgen` with riscv32/riscv64 registered;
  `ld.lld` (lld23) with RISC-V relaxation; GNU's **riscv-none-elf** binutils 2.45.1, gcc 16.2.0 and newlib (bare-metal, from
  `gcc-cross-embedded`, rv64imafdc/lp64d among the multilibs); **no qemu-riscv64, no qemu-system-riscv64, no Spike, no OpenSBI, no
  Linux kernel image** (Alpine offers qemu-riscv64 11.1.3, qemu-system-riscv64 11.1.3 and spike 1.1.0 by package).
- **Recommended shape** (RVS1-RVS3): its own crop `:asm-riscv64`, a REAP row of its own in the assembly tool family (as arm64's: one
  tool, one row per architecture); the first row RV64GC for all four cells, with read, print and encoding over every standard
  extension LLVM's table describes (table-driven, nearly free), vendor extensions recorded later and V (the vector extension, 627
  records) after the row.
- **Plan: RV0-RV9, about 30 to 50 working days** to a full row (§14), read and print first (RV0-RV4, about 12-20, none of which needs
  any machine). Optional: V (RV10, 10-18), the RVA22 and RVA23 scalar extensions in rv64i (RV11, 2-4), the oracle tier's emulators
  (RV12, 2-4, with the user's approval of the packages), rv64i's system mode running a TamaGo/riscv64 guest (RV13, 10-20, theoretical).
  arm64's calibration: estimated at 40-66 working days, its AR1-AR10 were built in two calendar days and AR24 in nine, by parallel
  agents; RISC-V reuses that frame.
- **The standing goal**: like MLIR (MLS2 (a)), the crop should enter `test/reap/cells.edn` and `test/crops/crops.edn` only at RV9,
  scored apart on its branch line until then (RVS2 (a); §12).

## 1. What parity means without a machine

The rule of the assembly crops (doc/asm/AMD64-SURVEY.md §1, doc/asm/ARM64-SURVEY.md §1): the subject is the assembly text, any
producer's; the reference is the assembler's and the machine's reading of it, stated by the tests wherever they can. For x86-64 the
CPU is on this host; for arm64 the Mac's M2 is a real CPU and qemu-aarch64 its stand-in here (ARS33; audit 344's DECISION 4 (a)). For
RISC-V **there is no machine at all**: the reference is the tests' stated verdicts and the agreement of independent descriptions.

| cell | in Arbace (proposed) | corpus | own verdict | oracle tier (by hand, records) |
|---|---|---|---|---|
| **riscv64 read** | repr/asm `read` (GNU syntax, Go's Plan 9 syntax), the assembler's checks under an ISA string (an instruction of a disabled extension rejected with LLVM's message) | MC/RISCV, Disassembler/RISCV's texts, musl's 12 `.s`/`.S`, Go's 47 riscv64 `.s` and three testdata files, gcc's packs | the forms read again equal; each stated encoding met; each rejected line rejected with its stated message | llvm-mc 23.1.6 and riscv-none-elf-as 2.45.1 accept and reject the same files |
| **riscv64 eval** | rv64i: the forms laid out by Arbace's assembler and linker, run at user level, Linux by name | synthetic programs, gcc's torture packs, Go's `$GOROOT/test` built for linux/riscv64, Go's tools | exit status and stated output; gc's recorded runs; the tools' outputs equal to their amd64-hosted runs | QEMU user mode or Spike (not installed; RVS6, RVS7) |
| **riscv64 AOT** | Arbace's encoder, ELF writer and static linker with relaxation: objects and executables; the executables' bytes decoded and run by rv64i | MC/RISCV's object tests, lld's riscv tests, every eval program | the stated encodings in the object's bytes; the object tests' and lld's tests' CHECK lines over Arbace's ELF reader; the run's own verdict | llvm-mc's objects and ld.lld's executables, section by section |
| **riscv64 print** | repr/asm `print`: canonical (LLVM's spelling, aliases on or off), `:full` | every read corpus | `:full` byte for byte; the CHECK texts; the print read again to the same forms and encodings | llvm-mc's canonical text |

linux/riscv64 for eval and AOT (ELF, the LP64D psABI, Linux's generic system calls). Read and print take RV32 too (MC's `rv32*`
files), as amd64's take 32-bit and 16-bit code; rv64i runs RV64 only.

**What differs from the other assembly crops.** The CPU judge (x86-64's runs and lockstep; arm64's runs on the Mac and on qemu-aarch64)
has no RISC-V counterpart. What replaces it is weaker for programs that state nothing, and no weaker for everything that states its
verdict, which is nearly all of read, print and AOT and, by the choice of corpora (§7.3), all of eval. §8 lists what stays unproven.

## 2. RISC-V, precisely

### 2.1 The ISA as LLVM describes it

`llvm/lib/Target/RISCV` holds 93 `.td` files (59,406 lines, 2.5 MB; X86's are 4.2 MB, AArch64's 5.1 MB). Read by llvm-tblgen they make
245,043 records, most of them codegen's vector pseudos (§11's memory). The encodable instructions (Instruction records not pseudo, not
codegen-only, with an assembly string), counted from llvm-tblgen's JSON by `.tmp/scripts/insts.py` and `profiles.py` (Appendix A):

| set | instruction records | of which compressed |
|---|---:|---:|
| all, RV32 and RV64 | 3,122 (sizes: 2,984 of 4 bytes, 113 of 2, 25 of 6) | 113 |
| standard extensions | 2,150 | |
| vendor extensions (Xqci, XCV, XTHead, XSf, XAndes, XMIPS, ...) | 972 | |
| RV64GC (RVA20U64's instructions) | 271 | 39 |
| RV64GC with B (Zba, Zbb, Zbs: RVA22U64's instruction core) | 311 | 39 |
| RV64GC with V | 898 | 39 |
| RVA23U64 (approximate: the profile's extensions mapped to LLVM's predicates by hand) | 1,048 | 59 |
| V alone (`HasVInstructions`, `AnyF`, `I64`) | 627 | |

LLVM counts each A-extension ordering as its own record (`amoadd.w`, `.aq`, `.rl`, `.aqrl`): RV64GC's 271 records are about 160
mnemonics. Beside them: 415 `InstAlias` records (the canonical printer's aliases: `mv`, `li`, `ret`, `beqz`, ...), 147 `CompressPat`
records (the compression and decompression mapping, from which LLVM generates both the compressor and the uncompressor), 268
`RISCVExtension` records with their versions and descriptions (the reader's messages quote them: "instruction requires the
following: 'V' (Vector Extension for Application Processors), ..."), 11 profiles, 579 `SysReg` records (CSR names), 54 processor
models.

Compared with the other two: RV64GC is small (x86-64's table runs to about 1,500 mnemonics with AVX-512; arm64's base and NEON to
several hundred), regular (six base formats, R, I, S, B, U, J, and nine compressed ones), with no condition flags. The cost moves
from breadth to the mechanisms of §2.3.

### 2.2 The profiles (from `RISCVProfiles.td`, the tarball's)

- **RVA20U64**: I, M, A, F, D, C, Zicsr, Zicntr, Ziccif, Ziccrse, Ziccamoa, Zicclsm, Za128rs. Go's default (`GORISCV64=rva20u64`,
  `cmd/internal/obj/riscv/doc.go`).
- **RVA22U64**: RVA20U64's base with Za64rs, Zihpm, Zihintpause, B (Zba, Zbb, Zbs), Zic64b, Zicbom, Zicbop, Zicboz, Zfhmin, Zkt.
- **RVA23U64**: RVA22U64 with **V**, Zvfhmin, Zvbb, Zvkt, Zihintntl, Zicond, Zimop, Zcmop, Zcb, Zfa, Zawrs, Supm. RVA23S64 adds the
  supervisor's Svnapot, Sstc, Sscofpmf, Ssnpm, Ssu64xl and Sha (the hypervisor).
- Go builds for all three (`GORISCV64=rva20u64|rva22u64|rva23u64`, `internal/buildcfg/cfg.go`), and with rva23u64 five of its
  runtime's and crypto's assembly files take vector paths (`hasV`: `internal/bytealg/{equal,indexbyte,compare}_riscv64.s`,
  `internal/chacha8rand`, `crypto/internal/fips140/subtle`).

### 2.3 The mechanisms the other crops do not exercise

1. **The compressed encoding (C, Zca, Zcb, Zcd, ...).** A 16-bit instruction is a short form of a 32-bit one. The assembler, when C is
   enabled, chooses the short form whenever the operands fit (llvm-mc's `RISCVMCCodeEmitter` through the generated compressor); the
   disassembler reads 16-, 32- and 48-bit lengths from the low bits. The encoder's choice is visible in every stated encoding. Go 1.27's
   assembler compresses automatically too (`doc.go`, "Compressed instructions"; `-d=compressinstructions=0` disables it).
2. **The modular ISA in the text.** `-mattr`/`-march`, `.option arch, +zba`, `.option push/pop`, `.option rvc/norvc`, `.attribute arch,
   "rv64i2p1_m2p0..."` and the mapping symbols (`$x<isa>`, `$d`) change what the reader accepts mid-file, and the ELF writer records
   them (`.riscv.attributes`, e_flags' RVC, float ABI and TSO bits). A probe's attribute (P5) reads
   `rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zca1p0_zcd1p0`.
3. **Pseudo-instructions that expand.** `li` materializes a 64-bit constant in up to eight instructions (LLVM's `RISCVMatInt.cpp`,
   630 lines: the expansion is the assembler's choice, and gas and llvm-mc choose differently, P2); `la`/`lla`, `call`/`tail` (an
   `auipc`+`jalr` pair under one relocation), `%hi`/`%lo`/`%pcrel_hi`/`%pcrel_lo` (whose `%pcrel_lo` names the *label of the auipc*,
   not the symbol), branch relaxation in the assembler (a conditional branch to an unknown or far target becomes an inverted branch
   over a `j`, P2).
4. **Linker relaxation.** 58 standard relocations (`ELFRelocs/RISCV.def`, plus 64 vendor and custom numbers; x86-64 has 44, AArch64
   235). With relaxation the object is not final: `R_RISCV_RELAX` beside `CALL_PLT`, `PCREL_HI20`/`LO12`, `HI20`/`LO12`, `TPREL_*`,
   `TLSDESC_*` lets the linker shorten `auipc`+`jalr` to `jal` (or `c.j`), `lui`+`addi` to a `gp`-relative access, drop TLS
   sequences; `R_RISCV_ALIGN` marks NOP padding the linker shrinks to the real alignment; label differences become
   `ADD8/16/32/64`+`SUB*` pairs and `SET_ULEB128`+`SUB_ULEB128` (DWARF, `.eh_frame`'s `DW_CFA_advance_loc`) because the distance is
   only known after relaxation. The linker iterates to a fixed point, deleting bytes and adjusting every later symbol, relocation
   and size (lld's `lld/ELF/Arch/RISCV.cpp`, 1,640 lines, 87 lines mentioning relaxation). The probe P4 links a three-instruction
   `call` into a `jal` (text 30 to 26 bytes).
5. **Floating point's state.** NaN-boxing of narrower values in wider registers, the rounding mode in every instruction's `rm` field
   (`dyn` reads `frm`), `fflags` accrued, the canonical NaN. Specified, small, unlike x87.
6. **The vector extension (V).** Vector-length agnostic: `vsetvli` sets `vl` and `vtype` (SEW, LMUL, the tail and mask policies), and
   the code must work for any VLEN. arm64's SVE is the same idea, and a64i does not run it (the M2 has no SVE). The tail- and
   mask-agnostic policies allow an implementation either to keep or to fill with ones: a test that observes them has no single
   verdict.
7. **The privileged ISA is small and open.** M, S and U modes, the CSRs, Sv39/Sv48 paging, traps, CLINT and PLIC: a system-mode
   emulator is a modest step (RV13), unlike x86's or arm64's system architectures.

## 3. The host, the sources and the probes

### 3.1 The host (read only, 2026-12-01)

- LLVM 23.1.6 (`llvm23-23.1.6-r0`) in `/usr/lib/llvm23/bin`: `llvm-mc --version` lists riscv32, riscv32be, riscv64 and riscv64be;
  `llvm-objdump`, `llvm-readelf`, `llvm-readobj`, `llvm-objcopy`, `llvm-tblgen`, `FileCheck`, `not`, `split-file`, `lit`. clang 23.
- `ld.lld` (lld23 23.1.5-r0 in `/etc/apk/world`, `ld.lld --version` LLD 23.1.6): links riscv64 and relaxes.
- GNU's riscv-none-elf toolchain through `gcc-cross-embedded` (in `/etc/apk/world`): `binutils-riscv-none-elf-2.45.1-r0`
  (`riscv-none-elf-as`, `-ld`, `-objdump`, ...), `gcc-riscv-none-elf-16.2.0-r0`, `newlib-riscv-none-elf-4.6.0.20260123-r0`; multilibs
  from rv32e to rv64imafdc_zicsr_zmmul_zaamo_zalrsc_zca_zcd/lp64d. Bare metal (newlib), not Linux: it assembles and links, it does not
  build Linux programs against musl. GPL: run only, never read for porting.
- Emulators: `qemu-aarch64`, `qemu-system-aarch64` 11.1.3. **No riscv64 emulator, no Spike, no OpenSBI firmware** in
  `/usr/share/qemu`, no riscv64 Linux kernel image. Alpine's index (`apk search --no-network`) offers `qemu-riscv64-11.1.3-r1`,
  `qemu-system-riscv64-11.1.3-r1`, `spike-1.1.0-r0`, `binutils-riscv64-2.45.1-r1` (GNU binutils for riscv64 Linux),
  `picolibc-riscv-none-elf`, `g++-riscv-none-elf`; no riscv-pk (Spike's proxy kernel) and no riscv64-linux-musl gcc was found.
- TamaGo's go1.27.1 (`/root/tamago-go`, not a host toolchain): `GOARCH=riscv64` for linux and for `GOOS=tamago` (its runtime has
  `rt0_tamago_riscv64.s`, `os_tamago_riscv64.go`, `sys_tamago_riscv64.s`).
- **No RISC-V machine anywhere**: this host is amd64, the Mac is arm64.

### 3.2 Sources (pinned, offline)

- `llvm-project-23.1.5.src.tar.xz` (§18): RISC-V's `.td`, `AsmParser/RISCVAsmParser.cpp` (4,633 lines),
  `Disassembler/RISCVDisassembler.cpp` (728), `MCTargetDesc/` (5,137: `RISCVAsmBackend.cpp` 1,044 with the fixups and relaxation,
  `RISCVMCCodeEmitter.cpp` 997, `RISCVMatInt.cpp` 630, `RISCVInstPrinter.cpp` 400, `RISCVELFStreamer.cpp` 306), `RISCVProfiles.td`,
  `RISCVFeatures.td`, `lld/ELF/Arch/RISCV.cpp` (1,640), `ELFRelocs/RISCV.def`; the tests of §7.
- musl 1.2.6 (`:musl-1.2.6`): `arch/riscv64/` (13 headers: `bits/signal.h`'s `mcontext_t` and `__riscv_mc_fp_state`,
  `syscall_arch.h`, `crt_arch.h`, `reloc.h`, `atomic_arch.h`, ...) and 12 assembly files (311 lines: `clone`, `syscall_cp`, `vfork`,
  `setjmp`, `longjmp`, `sigsetjmp`, `restore`, `__set_thread_area`, `__unmapself`, `dlsym`, `tlsdesc`, `fenv.S`).
- gcc 15.2.0 (`:gcc-15.2.0`): `gcc.target/riscv`, 5,597 files, 3,603 under `rvv/`, 1,084 `dg-do run` (1,012 of them vector),
  626 `check-function-bodies` files with 15,977 `**` body lines (310 of the files vector). GPL test data: read as data, never ported.
- TamaGo's go1.27.1: `cmd/internal/obj/riscv` (11,075 lines with tests; as forms in `tamago/cmd/go/cmd/internal/obj/riscv`),
  `cmd/link/internal/riscv64` (778 lines in `asm.go`; as forms), `cmd/asm/internal/arch/riscv64.go` (as forms),
  `cmd/vendor/golang.org/x/arch/riscv64/riscv64asm` (7,040 lines: `decode.go`, `gnu.go`, `plan9x.go`, `tables.go` generated "by 'go
  run ../riscv64spec riscv-opcodes'", `vector.go`, `csr_string.go`; not yet forms), 47 `*_riscv64.s` files outside testdata (8,902
  lines), `cmd/asm/internal/asm/testdata/riscv64{,error,validation}.s` (2,191, 460, 605 lines), `runtime/defs_linux_riscv64.go` and
  `signal_linux_riscv64.go` (the Linux ABI as Go states it), `$GOROOT/test` (the programs a64i's goroot check runs; `test/codegen`'s
  278 `riscv64:` asmcheck lines in 10 files, a compiler's checks, not this crop's).
- The TamaGo module v1.27.1 (module cache): `riscv64/` (exception, irq, pmp, smp, timer, features), `soc/sifive/{fu540,clint,uart,
  physicalfilter}`, `board/qemu/sifive_u` ("the QEMU sifive_u emulated machine configured with a single U54 core"), `board/milkv/vega`,
  `board/nuclei/eval_soc`, `board/aifoundry/{sys_emu,erbium_emu}`, `user/linux/syscall_riscv64.s`. `tamago/goos/` converts the
  architecture-neutral packages and amd64's and arm64's, not `riscv64/` (GPS32's rule: what go build builds for the architecture).

### 3.3 Prior art (licences checked where on the host; else to verify)

| project | what | relevance | licence | use |
|---|---|---|---|---|
| **LLVM's RISCV target** (`.td`, AsmParser, MCTargetDesc, Disassembler) and **lld's `Arch/RISCV.cpp`** | the reference assembler's semantics, the table, the compressor, the fixups, the relaxation | the table through Arbace's TableGen; the rest read rule for rule | Apache-2.0 WITH LLVM-exception (in LICENSE.md) | table, reference, port where needed |
| **Go's `cmd/internal/obj/riscv`, `cmd/link/internal/riscv64`** | Go's riscv64 assembler and linker (Plan 9 syntax, automatic compression, its own instruction choices) | the Plan 9 reader's encoder, a second encoder to cross-check | BSD-3 (Go's, in LICENSE.md) | already forms (`tamago/cmd`) |
| **`riscv64asm`** (`golang.org/x/arch`, in TamaGo's `cmd/vendor`) | a decoder generated from riscv-opcodes, GNU and Plan 9 printers | an independent second decoder (another machine-readable source than LLVM's) | BSD-3 | convert by repr/go (as AX5 planned x86asm) |
| **riscv-opcodes** (`riscv/riscv-opcodes`) | the ISA's encodings, machine-readable, the source of riscv64asm's tables | a third description | BSD-3 (to verify) | fetch (RVS13), or through riscv64asm |
| **Sail RISC-V** (`riscv/sail-riscv`) | the formal, executable specification; the golden model of the architecture tests | the semantics' statement for floats, CSRs, traps; read, not run | BSD-2 (to verify) | reference (fetch) |
| **Spike** (`riscv-software-src/riscv-isa-sim`) | the reference ISA simulator; `--log-commits` traces | an oracle-tier second implementation, bare-metal (HTIF) | BSD-3 (to verify) | run by hand (Alpine `spike-1.1.0`) |
| **riscv-tests** (`riscv-software-src/riscv-tests`) | self-checking ISA tests (`RVTEST_PASS`/`FAIL` through `tohost`) | own verdicts for rv64i's breadth, once an env header maps PASS/FAIL to a Linux exit (to verify) | BSD-3 (to verify) | fetch (RVS13) |
| **riscv-arch-test** (ACT) | the architecture compliance tests, signatures against Sail's references | a recorded reference (0.5) | Apache-2.0 / BSD-3 (to verify) | fetch, later |
| **QEMU** (`linux-user`, `target/riscv`) | an emulator, user and system mode, with a gdbstub | an oracle-tier stand-in for the absent CPU | GPL-2.0 | run only (RVS6), never read for porting |
| **GNU binutils** (`gas/config/tc-riscv.c`, `bfd/elfnn-riscv.c`) | the other assembler and linker | run only | GPL-3.0-or-later | oracle tier (riscv-none-elf-as is installed) |
| **The psABI** (`riscv-non-isa/riscv-elf-psabi-doc`) | calling convention, relocations, relaxation's rules | the text the relocations and the C target follow | CC-BY-4.0 (to verify) | reference (fetch, or read through LLVM's and Go's sources) |

### 3.4 The probes (seconds each, in the worktree's `.tmp/rv/probe/`)

- **P1, llvm-mc against gas on musl**: musl's 12 riscv64 files (`.S` through clang's preprocessor), `llvm-mc -triple=riscv64
  -mattr=+m,+a,+f,+d,+c` against `riscv-none-elf-as -march=rv64gc -mabi=lp64d`: the `.text` bytes equal on **10 of 12**.
- **P2, where they differ**: `process/riscv64/vfork.s`: `li a0, 0x4111` is `lui`+`addi` for llvm-mc, `lui`+`addiw` for gas (both
  correct on RV64: two materializations of one constant), and the `j __syscall_ret` under `R_RISCV_JAL` carries different
  in-place bits (llvm-mc 0, gas -16; RELA relocations make both right after linking). `thread/riscv64/syscall_cp.s`: `bnez t0,
  __cp_cancel` to a global symbol: llvm-mc relaxes it in the assembler to `beqz +8; j __cp_cancel` (44 bytes), gas keeps the branch
  under `R_RISCV_BRANCH` (40 bytes) and adds `R_RISCV_RELAX` to the `call`. As on x86-64 (AMD64-SURVEY's P2), **the two reference
  assemblers disagree on ordinary code**, so the encoder's reference is per corpus (MC's tests: llvm-mc's choices) and gas's choices
  are a mode, if ever (RVS9).
- **P3, relaxation in the object**: the same file with `+relax`: `R_RISCV_RELAX` beside the `R_RISCV_JAL`; without it none. llvm-mc's
  default is no relaxation, gas's is relaxation: the MC tests state the option they use.
- **P4, a static program linked by ld.lld**: `_start: call f; li a7, 93; ecall` with `f: lla t0, msg; li a0, 42; ret`: with relaxation
  the `call` becomes `jal` (7 instructions, `.text` 26 bytes), without 8 and 30, `--no-relax` 30. `file`: "ELF 64-bit LSB executable,
  UCB RISC-V, RVC, double-float ABI". **It cannot be run here.**
- **P5, the build attributes**: gas's object carries `.riscv.attributes` with `Tag_RISCV_arch` (the string in §2.3); llvm-mc writes
  the same section (the MC tests `attribute*.s` state it).
- **P6, Go's linux/riscv64 hello (to verify)**: TamaGo's go cross-builds linux/riscv64 as it does linux/arm64 (4 s for arm64, ARM64
  survey §3); not run here (the session refused the build). Expected from `doc.go`: compressed instructions throughout, no vector
  instruction under `rva20u64`, vector paths in `internal/bytealg` under `rva23u64`.

## 4. Read and print

### 4.1 The forms (to settle in doc/asm/SPEC.md, RV1)

The frame is doc/asm/SPEC.md's: `(asm/unit {:arch :riscv64 :syntax :gnu})` (and `:syntax :plan9` for Go's text), one item a line,
`:full`'s layer. What RISC-V adds:

- **Registers** by architectural number with the spelling kept in `:full`: `(reg x 10)` printed `a0` canonically (`-M numeric`
  prints `x10`), `(reg f 8)` (`fs0`, `f8`), `(reg v 4)`, the ABI names an alias table (`fp` is `s0`; `-M emit-x8-as-fp`).
- **Operands**: immediates, `(mem {:base (reg x 11) :disp -2048})` for `-2048(a1)`, relocation operators as forms `(hi sym)`,
  `(lo sym)`, `(pcrel-hi sym)`, `(pcrel-lo label)`, `(got-pcrel-hi sym)`, `(tprel-hi sym)`, `(tprel-lo sym)`, `(tprel-add sym)`,
  `(tls-ie-pcrel-hi sym)`, `(tls-gd-pcrel-hi sym)`, `(tlsdesc-* ...)`, rounding modes `(rm rne)`, fence sets `(fence-set rw)`, AMO
  orderings as part of the mnemonic (`amoadd.w.aqrl`), vector operands (`(vreg 8)`, `v0.t` as `(mask v0)`, `vtype` as
  `(vtype {:sew 32 :lmul 1 :ta true :ma false})`).
- **Pseudo-instructions stay as written** at the forms' level (`(li (reg x 10) 0x4111)`), as `call` and `tail` do; their expansion
  is the encoder's (§5.1). The `.ae` keeps what the author wrote, and the canonical print is LLVM's (pseudo kept where llvm-mc prints
  it, `-M no-aliases` expanded).
- **Directives**: GNU's generic set as the other crops have it, with RISC-V's `.option {push, pop, rvc, norvc, relax, norelax, pic,
  nopic, arch, exact, noexact}`, `.attribute`, `.insn` (raw encodings by format: `insn.s`, `insn_c.s`), `.variant_cc`, `.reloc`.
- **The ISA string** is the reader's state: the file's (`-mattr`, `-march`, `.attribute arch`), changed by `.option arch` within
  push/pop scopes. The acceptance of an instruction is a function of the state. `.option arch, -c` after `+c` takes `c` away but
  leaves `zca`, which `c` implied, so `addi a0, a0, 1` is still emitted as c.addi (the mapping symbol `$xrv64i2p1_zca1p0`): llvm-mc's
  answer, which ours keeps. gas 16.2 refuses the line ("deprecated - extension `c' in .option arch `-c'"), main's oracle run of
  2026-12-24 (dropped-words-2-1224). No cure. Built as main ruled, not ruled by the user.

### 4.2 The reader's acceptance and its messages

MC/RISCV states the message of every rejected line it tests (4,021 `error:` lines), LLVM's wording: operand ranges ("immediate must
be an integer in the range [-2048, 2047]"), the feature list ("instruction requires the following: 'Zbb' (Basic Bit-Manipulation)"),
pseudo misuse, relocation-operator misuse. The vector tests state, for each instruction, the error without `+v`. The messages come
from `RISCVAsmParser.cpp`'s diagnostics (generated predicates' `DiagnosticString`s and hand-written ones) and the extensions'
descriptions in `RISCVFeatures.td` (read by the table, §5.1, as arm64's `showMatchError` messages are read as text, ARS24 (a)).

### 4.3 Print

Canonical (LLVM's `RISCVInstPrinter`: aliases by `InstAlias` priority, `-M no-aliases`, `-M numeric`, hex immediates on request);
`:full` byte for byte; the print read again to equal forms and equal encodings. Plan 9's print through Go's printer forms where the
encoder is Go's (as arm64's AR9).

## 5. AOT: the encoder, the objects and the linker's relaxation

### 5.1 The table and the encoder

Arbace's TableGen (`arbace.tablegen`, lazy: a record's field evaluated when first read) over `RISCV.td` into
`asm/riscv64/table.edn`: each encodable instruction's operands, encoding bits, predicates (extensions), assembly string and
`DiagnosticString`s; the aliases; the `CompressPat`s; the extensions with versions and descriptions; the CSR names; the profiles.
`table check` regenerates it byte for byte; `table oracle` compares with llvm-tblgen by hand (§11's memory warning). The vector
pseudos (most of the 245,043 records) are never read by the generator: laziness means they are parsed but not evaluated.

The encoder: an instruction's forms to its 32-bit word (or 48-bit, Xqci's), then **compression** when C is on and a `CompressPat`
matches (the order of the patterns is LLVM's), then fixups for symbolic operands. Pseudo expansion: `li` by a port of
`RISCVMatInt` (the stated encodings fix its choices; gas's choices, P2, are not the reference), `call`/`tail`/`la`/`lla` by the
psABI's sequences, branch relaxation for far or unknown targets as llvm-mc does (P2).

- **`li` follows llvm-mc, not gas** (measured 2026-12-25, riscv-ordinary-1225): ours expands it as `RISCVMatInt` does, closing with
  `addi`, or with a shorter `lui`/`slli` pair where one exists; gas 16.2 closes with `addiw` (or `c.addiw`). The values are the same.
  On the probe's 80 ordinary programs (its `.tmp/for-main-gas/`, `li` of every width among them) main's llvm-mc 23.1.5 gave the same
  bytes and relocations as ours for all 80, plain and with `+relax`; gas 16.2 gave the same linked image for 59 of the 80 built
  `--no-relax`, and the other 19 differ only by `li`'s expansion.

### 5.2 Objects

The ELF writer gains RISC-V's relocations (58 standard), RELA addends with zero in-place bits (P2), `R_RISCV_RELAX` and
`R_RISCV_ALIGN` when relaxation is on, the label-difference pairs (`ADD*`/`SUB*`, `SET_ULEB128`/`SUB_ULEB128`) for `.word a-b`,
DWARF and `.eh_frame` when relaxation can move either label, `.riscv.attributes`, e_flags (RVC, float ABI single/double/quad, RVE, TSO),
mapping symbols. The judge is the arm64 crop's object verdict (judge-rest): MC/RISCV's 316 object tests' CHECK lines (`llvm-objdump
-d -r`, `llvm-readobj -r`, `llvm-readelf -s`) read as views over Arbace's ELF reader and decoder, and the stated encodings held to
the object's bytes.

### 5.3 The static linker and relaxation

`arbace.asm.link` gains riscv64's relocations and a relaxation pass: candidates from `R_RISCV_RELAX` (call to `jal`/`c.j`/`c.jal`,
`lui`+`addi` to `gp`-relative when `__global_pointer$` is in range, `auipc`-based accesses, TLS LE and TLSDESC), `R_RISCV_ALIGN`'s
padding shrunk, bytes deleted, then every symbol value, symbol size, relocation offset, `ADD`/`SUB` difference and ULEB128 rewritten,
iterated to a fixed point. lld's algorithm (`RISCV.cpp`'s `relax`, `relaxCall`, `relaxHi20Lo12`, `relaxTlsLe`, `finalizeRelax`) is
the reference read for its semantics; GNU ld's (GPL) is never read. The judges: lld's 53 riscv tests (4,561 lines, 13 of relaxation:
`riscv-relax-{align,align-rvc,call,call2,call-intra-sec,call-mixed-rvc,call-stress,emit-relocs,hi20-lo12,hi20-lo12-pie,
synthetic-in-text,wrap}.s`, `riscv-tlsdesc-relax.s`) by their CHECK lines over Arbace's linked image, their inputs assembled by
Arbace; and every eval program linked both with and without relaxation, the two runs' verdicts equal (a differential of the
relaxation pass, own).

## 6. eval: rv64i

### 6.1 Shape

A light driver of hand-written Go forms, `go/arbace/rvi` or `go/arbace/rv64i` (RVS18), on `go/arbace/emu`'s frame, as a64i is
(`go/arbace/a64i`: 12,101 lines of forms with NEON, crypto and the lockstep; x86i 6,304). RV64GC is much smaller than A64 with NEON:
an estimate of **3,000-5,000 lines** for the decoder (a table generated from `asm/riscv64/table.edn` and the `CompressPat`s, as a64i's
`decode.ae` from its table), the integer, multiply, atomic (LR/SC reservations, AMOs) and floating-point (NaN-boxing, the five rounding
modes, `fflags`, `fcsr`) semantics, `Zicsr`'s user CSRs (`fflags`, `frm`, `fcsr`, `cycle`, `time`, `instret` from the driver's
counters), `fence`/`fence.i` (no-ops for one hart with no cache model), and `ecall` into the kernel.

### 6.2 Linux, by the generic table

riscv64's system-call numbers are the generic table's, arm64's: emu's `Syscall` table (by name, generic and x86-64 numbers) serves
both; the open flags are asm-generic's (no arm64-style difference to map). What differs from arm64: the signal frame (`ucontext` with
`__riscv_mc_fp_state`, from musl's `arch/riscv64/bits/signal.h` and Go's `defs_linux_riscv64.go`), `AT_HWCAP`'s letter bits (I, M, A,
F, D, C: bit `'x' - 'a'`, to verify) and `riscv_hwprobe` (syscall 258, to verify), the stack and mmap tops (Sv48's 47-bit user
space with ASLR off, Arbace's stated choice, RVS11), `tp` as the thread pointer (`__set_thread_area`), `clone`'s argument order. arm64
read its layout off the Mac's Linux (`/proc/PID/maps`, auxv), never the kernel's source; with no riscv64 Linux anywhere, the facts
come from musl's and Go's sources (pinned, permissive) and the choices are written as choices (RVS11).

### 6.3 Eval and AOT meet, as on arm64

eval runs the forms: laid out by Arbace's assembler and linker, never encoded, each instruction lowered by rv64i from its forms. AOT
runs the bytes: encoded, compressed, relaxed, linked, decoded by rv64i. Their agreement on every program is a differential check of
the encoder, the compressor, the relaxation pass and the decoder (arm64's AR5 rule).

### 6.4 Breadth, in order

RV64GC (RV7); Go's programs (RV8: the runtime exercises LR/SC, AMOs, `fence`, the FP environment, signals for preemption, `clone`
threads); B and the RVA22 scalars (RV11); V (RV10, a VLEN of 128 first, then a second VLEN to show a program's verdict does not depend
on it); the system mode (RV13).

## 7. The corpora

### 7.1 Read and print

| corpus | files | content | judge |
|---|---:|---|---|
| `llvm/test/MC/RISCV` | 604 (66,815 lines) | by the classifier of Appendix A (approximate): RV64GC and its CSR names 87 files (13,309 lines, 1,368 encodings, 817 error lines); V 96 (10,144; 1,644; 49, its per-instruction errors "requires 'V'" written without `error:`); P 6 (2,991; 774; 150); F-family (Zfh, Zfa, Zfinx, Zdinx, Zhinx, Q) 45 (3,728; 591; 542); Zb 19, Zk 26, Zc 19, H 6, other Zi/Za/Sm 50; directives and attributes 80 (4,561); relaxation and alignment 16 (1,379); relocations 11 (666); **vendor 143 (24,916 lines; 2,503 encodings; 1,845 errors)** | `:full`, stated encodings, CHECK texts, stated errors |
| its RUN lines | 4,186 | 1,400 `llvm-mc`, 452 `not llvm-mc`, 645 `llvm-objdump`, 102 `llvm-readobj`, 10 `llvm-readelf`, 1,862 `FileCheck`; 316 files write objects | |
| `llvm/test/MC/Disassembler/RISCV` | 17 (+ a lit config) | 1,565 byte strings with their texts, 87 CHECK lines beside | the decoder's own verdicts |
| musl 1.2.6 riscv64 | 12 | 311 lines (§3.2) | `:full`; the bytes against P1's view by hand |
| Go's riscv64 assembly | 47 + 3 testdata | 8,902 + 3,256 lines; `riscv64.s` 1,802 stated encodings (`// 9382f27f`), `riscv64error.s` 447 and `riscv64validation.s` 583 `ERROR` lines | Plan 9: `:full`, Go's encodings and errors |
| gcc's `check-function-bodies` | 626 files (310 vector) | 15,977 `**` lines: gcc's riscv64 output stated as text | read and print of gcc's assembly (as arm64's) |
| TamaGo's riscv64 `.s` | 8 | the bare-metal runtime's (`riscv64/*.s`, `goos_riscv64.s`, `reg_riscv64.s`, `user/linux/syscall_riscv64.s`, board timers) | `:full` |

### 7.2 AOT

MC/RISCV's 316 object tests (their CHECK lines over Arbace's objects); lld's 53 riscv tests; every eval program (§7.3) assembled,
relaxed, linked and run; `llvm/test/tools/llvm-objdump/ELF/RISCV` (23 files) where they test object layout Arbace writes.

### 7.3 Eval (every case stating its verdict)

- **Synthetic programs** generated by Arbace (a64i's `test/asm/a64i/gen.ae` shape): each instruction family against computed
  expected values, the program's exit status its verdict. RV64GC's 271 records make a small generator.
- **gcc's torture as riscv64 assembly packs**: the C crop's torture programs compiled by hand to riscv64 assembly by clang 23
  (`--target=riscv64-linux-musl -S`, musl's riscv64 headers assembled by C's sysroot script) and by riscv-none-elf-gcc 16.2.0
  (`-march=rv64gc -mabi=lp64d -S`), committed as pinned packs (LLS27 (a): an input in the crop's own language, not a stand-in for a
  front end). They link against musl for riscv64, whose C must be compiled to riscv64 assembly by the same pack (musl's 12 `.s`/`.S`
  are read as they are); the pack's shape is RVS12's to settle. Verdicts: `abort` or exit 0.
- **Go's `$GOROOT/test` built for linux/riscv64** by TamaGo's go (not a host toolchain): 1,178 run programs in a64i's goroot record;
  the reference is each program's `.out` file and exit status where it has one, else gc's run recorded by goi's check on linux/amd64
  (gc is TamaGo's pinned go: judge 1, CROPS-SCORE's refinement "Go's judge is gc"). Arch-dependent outputs (riscv64 fuses `x*y+z` into
  `fmadd` where amd64 does not, `runtime.GOARCH`, `unsafe` layouts that differ) are classed by reason (to measure at RV8).
- **Go's tools on rv64i** (a64i-go-tools' shape): `gofmt`, `go vet`, and `cmd/compile`, `cmd/asm`, `cmd/link` built for
  linux/riscv64 and run on rv64i over a fixed input, their outputs and objects **byte for byte equal to the same tools' runs on this
  amd64 host** (Go's toolchain is deterministic across host architectures): a strong own verdict that needs no RISC-V machine.
- **Later**: riscv-tests' `rv64u*-p-*` (self-checking, fetched: RVS13), once an env header maps `RVTEST_PASS`/`FAIL` to a Linux exit.

## 8. The judges and what they cannot prove

### 8.1 What the judges prove

- **read, print**: everything a test states. No machine is involved in text.
- **AOT's encoding, objects and linking**: the stated bytes, relocations, sections and disassembly; relaxation's results as lld's tests
  state them. No machine is involved in bytes either.
- **eval and AOT's runs**: that each program computes what its author stated (an exit status, an output, an `.out` file, gc's run, the
  amd64-hosted tool's bytes). Beside it, **N-version agreement** where nothing is stated: rv64i's decoder against riscv64asm's (Go's,
  generated from riscv-opcodes, another machine-readable source than LLVM's); Arbace's encoder against Go's `obj/riscv` on Go's
  syntax; eval's forms against AOT's bytes; relaxed against unrelaxed links. Three descriptions of the ISA written by different people
  from different sources agreeing is the strongest check available without silicon.

### 8.2 What no judge here can prove (stated plainly)

- **Agreement with any real RISC-V core** where a test states nothing. QEMU and Spike, if installed (RVS6), are emulations: a second
  implementation, not hardware (ARS12's words for arm64's qemu).
- **Implementation-defined behaviour**: misaligned loads and stores (trap or not), the vector unit's tail- and mask-agnostic choice,
  VLEN, the counters' values, `fence.i` and self-modifying code with real caches, Zicbo*'s cache effects, WFI. rv64i fixes one choice
  each and states it; programs whose verdicts depend on them are classed `:host` (the 2026-11-20 refinement: out of the judge's cases
  with a reason).
- **The memory model**: RVWMO under real concurrency. rv64i interleaves harts or goroutine threads sequentially-consistently (as a64i
  does); a weak outcome a real core can show is never produced, so a program that is wrong under RVWMO may pass. Only a model checker
  over litmus tests (RVWMO's axiomatic model is formal) or hardware would find it.
- **The Linux kernel's behaviour**: the signal frame's exact layout and alignment, `riscv_hwprobe`'s answers, auxv, the vDSO, the
  address-space limits. Taken from musl's and Go's sources, not observed.
- **Performance**: nothing here measures a RISC-V core.
- **The box on riscv64** with its own monitor: there is no RISC-V hypervisor to run on (KVM/riscv needs the H extension in hardware).
  QEMU's system emulator emulates H, so a nested emulated stack is possible in theory (as `bin/box-arm64-vm` does for arm64); RV13 is
  the in-Arbace alternative.

## 9. Independence and the oracle tier

| stage | pipeline (check time) | judge (check time) | score (proposed) |
|---|---|---|---|
| read | repr/asm and the table, Arbace's (the table generated by Arbace's TableGen from the pinned `.td`) | stated encodings, texts, messages | 1 |
| eval | rv64i on TamaGo's go; Go's programs built by TamaGo's go | stated exits and outputs, `.out`, gc's runs, the amd64-hosted tools' bytes | 1 |
| AOT | Arbace's encoder, compressor, ELF writer, linker with relaxation; rv64i on the bytes | stated encodings and CHECK lines over Arbace's ELF reader; the runs' verdicts | 1 |
| print | repr/asm's printers | `:full` bytes, CHECK texts, the forms | 1 |
| judge | `test/reap/main.ae`'s readers, the crop's check namespaces | | 1 |

- No step at check time runs llvm-mc, llvm-objdump, ld.lld, gas, gcc, QEMU or Spike. The packs (gcc's and clang's `-S` output) are
  inputs in the crop's language (LLS27 (a)); their making is by hand.
- If an object check keeps llvm-mc's recorded objects for files that state nothing (arm64's 31, judge-rest), those cases are 0.5 until
  their own round trip judges them (arm64's `object-roundtrip`), as arm64's judge reached 0.9993 and then 1.
- **The oracle tier** (`:phase :oracle`, `bin/gate --oracle`, host `:llvm-mc` which already carries llvm-mc, llvm-tblgen and ld.lld):
  `asm-riscv64-table-oracle` (Arbace's records against llvm-tblgen's; **11.7 GB peak** for the whole JSON dump, so the step either
  declares `:mem-gib 13` and runs alone or dumps only the instruction classes), `asm-riscv64-object-oracle` (llvm-mc's objects
  byte for byte), `asm-riscv64-link-oracle` (ld.lld's executables), `asm-riscv64-gas-oracle` (riscv-none-elf-as's acceptance and,
  per corpus, its bytes: a new host `:riscv-none-elf`, a toolchain host). With RVS6 (b) or (c), a host `:qemu-riscv64` (user mode:
  Arbace's AOT executables run, their verdicts against rv64i's; its gdbstub as a lockstep tracer, RVS7) and `:spike` (bare-metal images,
  commit logs) as the CPU's stand-ins.

## 10. Relations to the rest of Arbace

- **Go's linux/riscv64 port.** Go's compiler, assembler and linker for riscv64 are already Arbace forms in `tamago/cmd` (`compile`
  imports every back end). rv64i running Go's programs and Go's tools (§7.3) makes Arbace's riscv64 machine an executor of Go's own
  output; goi's `$GOROOT/test` corpus gains a third architecture's runs.
- **TamaGo's riscv64.** TamaGo supports `GOOS=tamago GOARCH=riscv64` (QEMU's `sifive_u` with one U54 core in machine mode, SiFive's
  FU540 drivers, the Milk-V Vega, Nuclei's and AI Foundry's emulated boards). The box's guest could be built for tamago/riscv64 today
  (`tamago/goos` would need its `riscv64/` and `soc/sifive/fu540` converted, GPS32), but run only under an emulator: QEMU's system
  mode (not installed, plus OpenSBI is not needed for TamaGo's machine-mode entry, to verify) or rv64i's own system mode (RV13: M-mode,
  CLINT, the SiFive UART, enough of `sifive_u` for TamaGo). The latter would be Arbace running Arbace's guest on Arbace's own machine
  of an open ISA: theoretical value, no hardware value.
- **LLVM IR (repr/llvm, llvmi).** The intrinsic table already lists `llvm.riscv.*` (`arbace/repr/llvm/intr_table.ae`); llvmi does not
  run target intrinsics. `llvm/test/CodeGen/RISCV` (2,603 files, 79.8 MB) is LLVM's code generator's tests (IR in, RISC-V assembly
  CHECK lines out): not this crop's (a compiler port), but its CHECK lines are RISC-V text a read check could take later. A riscv64
  back end for llvmi's AOT is out of scope.
- **C's own target (an estimate only).** A `riscv64-linux-musl` target beside `x86_64-linux-musl`: `c/target/abi.edn` for LP64D (char
  **unsigned**, long double **IEEE binary128**, `wchar_t` signed int, 16-byte `SuitableAlign`, from `clang/lib/Basic/Targets/RISCV.h`
  and clang's `isSignedCharDefault`), the psABI's struct passing (the hardware floating-point convention's two-field flattening), the
  predefined macros (`__riscv`, `__riscv_xlen`, `__riscv_flen`, `__riscv_float_abi_double`, the extension macros with versions),
  musl's `arch/riscv64` headers into the sysroot; ci would need binary128 `long double`. About **6-12 working days**, not part of this
  crop, and only worth it if the C crop wants a second target or the torture packs are made by Arbace's own C back end some day.
- **The other assembly crops gain**: the linker's relaxation pass and label-difference relocations are LoongArch's too (its ELF
  psABI relaxes likewise, to verify), and they make `arbace.asm.link` a general linker; the ISA-string state is a general mechanism
  (arm64's `.arch_extension` is a smaller one).

## 11. Layout, keys, row, gate and budget

### 11.1 Layout

| piece | proposed |
|---|---|
| reader, printer | `arbace.repr.asm.riscv64.{gnu,enc,encheck,table,tablegen}` (`arbace/repr/asm/riscv64/`), as arm64's |
| assembler, objects, linker | `arbace.asm.riscv64.{gen,obj,objcheck,objrt,relax,eval}` (`arbace/asm/riscv64/`); `arbace.asm.link`'s relaxation generic |
| table | `asm/riscv64/table.edn` (generated, committed, checked by regeneration) |
| engine | `go/arbace/rvi` or `go/arbace/rv64i` (RVS18), on `go/arbace/emu` (`emu/riscv64.ae`: the layout, the stack, the kernel's differences) |
| records | `test/asm/` (`corpora.edn`'s new `:tables` and `:corpora` entries on the existing pins, `*-riscv64.edn` results, `controls-*-riscv64.txt`, `divergences-*-riscv64.edn`, `subsets.edn`'s `:rv64i`) |
| commands | `bin/repr-asm --arch riscv64 ...`, `bin/rv64i check|go-check|table-check`; Makefile `asm-riscv64-*`, `rv64i-*` |

### 11.2 Keys

Every new path in `bin/lib/version.bash`'s `arbace_crop_paths` (repr/asm and `arbace/asm/` are there; `go/arbace/{x86i,emu,a64i}`
too): the new engine directory added. No executable's key moves; `test/gate/gate-key-crops-test.bash` proves it.

### 11.3 The row (at RV9; §12)

`test/reap/cells.edn` gains `:asm-riscv64` ("riscv64 asm") after arm64's row, its four cells reading bin/repr-asm's records through
the readers `:asm-rows`, `:asm-counts` and an `:asm-riscv64` reader shaped as `:asm-arm64`'s. `test/crops/crops.edn` gains the crop
(`:steps #"^(asm-riscv64|rv64i)-"`, `:branches #"^mac/asm-(rv|riscv)"`, a control per check family), `independence.edn` its five
stages.

### 11.4 Gate steps (`test/gate/crops/asm.edn`, the fragment the other two share)

On `[:stage0]` (and `:go` for rv64i's light driver and Go's programs), `:never-loads [arbace.j2g]`, the pin `test/asm/corpora.edn`,
every check with its negative control (GTS81 (a)). Estimates from arm64's measured steps (0.5-1.5 GiB each):

| step | phase | command (sketch) | memory, time (estimates) |
|---|---|---|---|
| `asm-riscv64-essential` | essential (`:essential-when-changed :asm-riscv64`) | `bin/repr-asm corpus ensure && bin/repr-asm --arch riscv64 roundtrip && ... encode-check && ... object-check && ... object-verdict && ... run-check` | 2 GiB, 1-2 min |
| `rv64i-essential` | essential, same chain | `bin/rv64i check --essential && bin/rv64i table-check && bin/rv64i go-check` | 2-3 GiB, 1-2 min |
| `asm-riscv64-table` | full | `bin/repr-asm --arch riscv64 table check` | 2-3 GiB (to measure: RISC-V's records are many), 2-4 min |
| `asm-riscv64-link` | full | lld's riscv tests by their CHECK lines; every program linked with and without relaxation | 1 GiB, 1-3 min |
| `rv64i-check` | full, `:rotate` | the synthetic programs and the torture packs | 1-2 GiB, 5-15 min whole |
| `rv64i-goroot` | full, `:rotate` a seventh nightly | Go's `$GOROOT/test` on rv64i | 1-2 GiB, 15-30 min whole |
| `rv64i-go-tools` | weekly | gofmt, vet, compile, asm, link on rv64i | 1-2 GiB, 10-20 min |
| `asm-riscv64-*-oracle` | oracle | §9 | by hand |

Controls: a case judged against another case's stated encoding, text, message, object CHECK lines or verdict (each must fail); a
compressed instruction's word against its uncompressed twin's; a relaxed link's image against the unrelaxed one's CHECK lines; an
injected fault in rv64i (`add` computing `sub`) the essential programs must catch; a self-pair reported "same" and failing.

### 11.5 The budget

Half a crop's share, as the other assembly crops, LLVM IR's and WebAssembly's (AXS16 (a), ARS15): essential under 2 minutes in one
chain, nightly 30-40 minutes with the rotations.

## 12. The standing goal and when the crop enters the scores

The user's goal since 2026-11-21: 100 on every crop's completeness and independence (memory: goal-comain). `test/crops/scores.edn`
records 100 on all three for both assembly crops. A crop listed in `crops.edn` with a cell of no check scores that cell 0, so a
`:asm-riscv64` row entered at RV1 would show eval and AOT at 0 and the goal unmet until RV9. arm64 entered at 49.9% on 2026-11-10 (the
user's AX10 decision, CSP7 reversed), but that was before the goal. **Recommended (RVS2 (a))**: as MLIR's MLS2 (a), build RV0-RV8 on
a branch line (`mac/asm-rv*`), scored apart (`bin/crops-score --ref`), and add the row to `cells.edn` and the crop to `crops.edn` at
RV9, in one commit, when the four cells are checked with none failing and each non-pass in a class, so that it enters at or near
100. Completeness is measured on the recorded corpora: what is out of scope (vendor extensions until RV4's end, V until RV10) is not
recorded rather than counted n/a.

## 13. What the effort buys

With no hardware, the crop's value is in what it proves about Arbace's machinery and in what it prepares, not in running anything a
user deploys.

1. **A third ISA through the same machinery**, at a measured cost: it shows that repr/asm, the TableGen route, the ELF writer, the
   linker, emu and the judges are architecture-neutral, and what an ISA costs once they exist (RISC-V should cost about half of arm64).
2. **Two mechanisms the other crops never needed**: compressed encodings and linker relaxation. A linker that shrinks code and keeps
   every symbol, size, relocation and DWARF difference right is a real step in Arbace's "own toolchain" (LoongArch relaxes too).
3. **An open ISA down to the metal.** RISC-V is the one ISA with a formal executable specification (Sail), a machine-readable
   encoding source (riscv-opcodes), ratified profiles and no proprietary manual. For CLAUDE.md's long-term goal ("Arbace all the way
   down to the bare metal ISA, in the way of Go plus TamaGo"), it is the ISA Arbace can know entirely; RV13 would make Arbace's own
   machine the "metal" for a TamaGo guest. That is theoretical value, as the user said.
4. **The own-verdict method in its purest form.** With no machine to fall back on, every verdict is stated or comes from the agreement
   of independent descriptions. If it holds at 100 here, it is a demonstration that the crops' judges do not secretly lean on
   hardware.
5. **Go everywhere.** Go's toolchain on rv64i producing byte-identical objects to its amd64 runs extends Arbace's cross-architecture
   determinism check (a64i's, against the M2) to an architecture with no hardware, through Arbace alone.
6. **Readiness.** If RISC-V hardware arrives later (a board, an RVA23 server), the crop's records become the reference its runs are
   checked against on day one, as the Mac's runs were for a64i.

What it does not buy: proof on silicon (§8.2), speed, a deployment target, or any user of Arbace on RISC-V today. Its cost after RV9 is
a permanent half share in the gate and keeping a fifteenth crop at 100.

## 14. Plan (RV0-RV9)

Working days, as the other surveys give them. Each milestone ends with its check green and its records written. Every step light
(under 3 GiB), on stage 0 and TamaGo's go; no heavy lock, no re-seed, no key moved (§11.2).

| milestone | content | exit criteria (measurable) | days |
|---|---|---|---:|
| **RV0** spec and corpora | doc/asm/SPEC.md's riscv64 sections; `test/asm/corpora.edn`'s RISC-V entries on the existing pins (`:riscv-td`, MC/RISCV, Disassembler/RISCV, lld's riscv tests, musl's riscv64, Go's riscv64 `.s`) | `corpus lists` lists 604 + 17 + 53 + 12 + 50 files | 1-2 |
| **RV1** read and `:full` | the RISC-V GNU syntax (registers, relocation operators, `.option`, `.attribute`, `.insn`), Plan 9's lexically | **every file of §7.1 printed `:full` byte for byte and read again to equal forms** | 2-3 |
| **RV2** the table | `arbace.tablegen` over `RISCV.td` (what it lacks for RISC-V's `.td`), `asm/riscv64/table.edn`, `table check`, `table oracle` by hand | the 3,122 encodable records, 415 aliases, 147 compress patterns, 268 extensions equal to llvm-tblgen's | 2-4 |
| **RV3** the encoder and acceptance | encoding with compression, the ISA-string state, pseudo expansion (`RISCVMatInt`'s port), branch relaxation, LLVM's messages; Go's syntax through Go's `obj/riscv` forms | **MC/RISCV's standard files: every stated encoding met, every stated error given with its text; `riscv64.s`'s 1,802 encodings, its error files' 1,030** | 4-7 |
| **RV4** decoder and canonical print | the decoder from the table, the canonical printer with aliases, `-M no-aliases`/`numeric`; riscv64asm as forms, the cross-check; the vendor extensions recorded if the table covers them | **Disassembler/RISCV's 1,565 byte strings; every CHECK text of MC/RISCV's standard files**; rv64i's future decoder equal to riscv64asm's on the corpus | 2-3 |
| **RV5** objects | relocations, RELAX and ALIGN, label-difference pairs, `.riscv.attributes`, e_flags, mapping symbols; the object verdict | **MC/RISCV's 316 object tests by their CHECK lines over Arbace's objects** (the files that state nothing by their round trip) | 3-6 |
| **RV6** the linker's relaxation | `arbace.asm.link` for riscv64, the relaxation pass to a fixed point, `--no-relax` | **lld's 53 riscv tests by their CHECK lines**; P4's program 26 bytes relaxed, 30 not | 4-8 |
| **RV7** rv64i | the engine (§6) for RV64GC, emu's riscv64 part, the synthetic generator, the torture packs (RVS12) | **every synthetic and torture program by its verdict, eval (forms) and AOT (bytes) equal**; the controls | 5-9 |
| **RV8** Go on rv64i | `$GOROOT/test` built for linux/riscv64 and run; Go's tools | **the 1,178 programs: each passes or is classed (arch-dependent outputs by reason)**; the tools' outputs and objects byte for byte the amd64-hosted runs' | 4-7 |
| **RV9** the row | `cells.edn`, `crops.edn`, `independence.edn`, classes, controls, the fragment spliced, Makefile, the budget measured, AGENDA | `bin/reap`: four cells checked, none failing; `bin/crops-score --crop asm-riscv64` 100/100/100 | 2-3 |
| *RV10* (optional) V | rv64i's vector unit (627 records; VLEN 128, then 256 with the same verdicts), Go's `rva23u64` builds, MC's `rvv/` in eval-adjacent checks | Go's programs under `rva23u64` equal to `rva20u64`'s verdicts; the vector synthetic programs | 10-18 |
| *RV11* (optional) RVA22/RVA23 scalars | B, Zicond, Zfa, Zcb, Zicbo* in rv64i; Go's `rva22u64` builds | Go's programs under `rva22u64` | 2-4 |
| *RV12* (optional) the oracle tier's emulators | with the user's approval of `qemu-riscv64` (and `spike`): packs of runs, a GDB-remote lockstep tracer of Arbace's own | the packs recorded; rv64i's runs equal to QEMU's on every program | 2-4 |
| *RV13* (optional) system mode | rv64i's M/S modes, Sv39, traps, CLINT, SiFive UART; a TamaGo/riscv64 `sifive_u` image run on it | a TamaGo guest's hello and the box's smoke subset on rv64i | 10-20 |

**Total RV0-RV9: about 29 to 52 working days**, read and print (RV0-RV4) about 11-19 of them and needing no machine of any kind. With
V and the scalars, about 41 to 74. The least known: RV2 (Arbace's TableGen on RISC-V's record-heavy `.td`), RV6 (relaxation's fixed
point and DWARF), RV8 (how many Go programs are arch-dependent). Re-estimate at RV3's end. Sonnet for RV0, RV1, RV4's printer, RV9;
Opus for RV2's TableGen gaps, RV3's compression and `RISCVMatInt`, RV5-RV6, RV7's floating point and atomics.

## 15. Proposals (RVS1-RVS21)

Each with options, the recommended one named.

- **RVS1 The crop.** (a) its own crop `:asm-riscv64`, its own REAP row, in the assembly tool family (`bin/repr-asm --arch riscv64`,
  shared namespaces), as arm64 is beside amd64 (SH1); (b) a third architecture inside an existing assembly crop's row (one row's
  cells over two ISAs: the scores would mix a machine-backed ISA with one that has none); (c) no row, read and print as a tool beside
  the asm crops. *Recommended: (a)*.
- **RVS2 When it enters `cells.edn` and `crops.edn`.** (a) at RV9, in one commit, once the four cells are checked with none failing,
  scored apart on its branch line before (MLS2 (a)'s precedent); (b) at RV1, eval and AOT 0, the goal visibly unmet until RV9 (arm64's
  AX10 path, before the goal); (c) a `:status :building` in `crops.edn` outside the goal's mean (a crops-score change). *Recommended:
  (a)*.
- **RVS3 The first subset.** (a) RV64GC (RVA20U64) for eval and AOT's runs; read, print and encoding over every standard extension the
  table describes (B, Zk, Zfh, Zfa, Zc*, H, P, V's encodings), all table-driven; (b) RVA22U64 for all four cells; (c) RVA23U64 with V
  from the start. *Recommended: (a)*: Go's default, every widely available core, about 160 mnemonics to run; the profiles follow as
  RV11 and RV10.
- **RVS4 Vendor extensions** (143 files, 24,916 lines, 972 records, 64 custom relocation numbers). (a) recorded in read and print at
  RV4's end when the table covers them, never in eval; (b) never recorded; (c) from RV1. *Recommended: (a)*: the table makes them
  cheap, but Xqci's 48-bit instructions and vendor relocations are their own work.
- **RVS5 The vector extension.** (a) after the row (RV10), VLEN 128 then a second VLEN with equal verdicts, agnostic policies fixed to
  "undisturbed" and stated; (b) in the row from RV7. *Recommended: (a)*: 627 records, the largest single block, and a64i never needed
  SVE.
- **RVS6 eval's judge without a machine.** (a) stated verdicts only (§7.3), with the N-version agreements of §8.1, no emulator at check
  time; (b) (a) plus `qemu-riscv64` installed and run at check time on Arbace's AOT executables, as qemu-aarch64 is for arm64 (ARS33;
  audit 344's DECISION 4 (a): a CPU's stand-in, not a toolchain, so no independence cost); (c) (a) plus QEMU (and Spike) only at the
  oracle tier, recorded by hand. *Recommended: (a) now, (c) at RV12 if the user approves the packages*: with no hardware anywhere,
  QEMU at check time would quietly become the definition of RISC-V for every unstated case; by hand it stays a crossed check.
- **RVS7 A lockstep without ptrace.** x86i and a64i step against the CPU by `ptrace`. (a) none at check time; at the oracle tier an
  Arbace Go program single-stepping `qemu-riscv64 -g PORT` over GDB's remote protocol, register files compared per instruction; (b)
  Spike's `--log-commits` on bare-metal images, recorded; (c) none. *Recommended: (a)* with RVS6 (c), else (c).
- **RVS8 The table's source.** (a) LLVM's `RISCV.td` through Arbace's TableGen (as amd64 and arm64), riscv64asm (Go's, from
  riscv-opcodes) converted as a second decoder for the cross-check; (b) riscv-opcodes fetched as the primary; (c) by hand. *Recommended:
  (a)*.
- **RVS9 Whose choices the encoder makes.** (a) llvm-mc's (the MC tests state them: `RISCVMatInt`, compression's pattern order,
  branch relaxation), gas's never a reference (P2); (b) llvm-mc's, with a gas mode later for gcc-made corpora whose bytes gas fixed.
  *Recommended: (a)*: the packs are judged by their runs, not by gas's bytes.
- **RVS10 Linker relaxation.** (a) Arbace's static linker relaxes (RV6), lld's semantics read, judged by lld's tests' CHECK lines and the
  relaxed/unrelaxed differential, `--no-relax` beside; (b) never relax (relaxation is optional: objects keep their RELAX marks, the
  linker ignores them); (c) relax in the assembler only. *Recommended: (a)*, with (b) as RV6's first slice: relaxation is the
  mechanism that gives the crop its technical value (§13.2).
- **RVS11 The Linux ABI's facts with no Linux.** (a) from pinned permissive sources (musl's `arch/riscv64`, Go's `*_linux_riscv64.go`),
  the address-space layout (Sv48, 47-bit user space, ASLR off) stated as Arbace's choice, programs' verdicts kept independent of it, the
  kernel's source never read (GPL), as arm64's rule; (b) read off an emulated Linux (`qemu-system-riscv64` with a fetched kernel and
  OpenSBI) as arm64's were read off the Mac. *Recommended: (a)*; (b) only with RV12.
- **RVS12 gcc's torture packs.** (a) the C crop's torture programs compiled by hand to riscv64 assembly by clang 23
  (`riscv64-linux-musl`, Arbace's C sysroot with musl's riscv64 headers) and riscv-none-elf-gcc 16.2.0, with musl's C compiled the same
  way, committed as pinned packs (LLS27 (a)), refreshed by hand; (b) no packs: synthetic and Go programs only; (c) packs made later by
  Arbace's own C back end (none exists for riscv64). *Recommended: (a)* at RV7, clang's the primary (its musl target matches eval's
  Linux), gcc's for a second producer.
- **RVS13 Fetches** (each by pin, the user's go-ahead). (a) none before RV7; then riscv-tests (self-checking) and riscv-opcodes; Sail's
  model read as reference; the psABI document; (b) none at all: LLVM's, Go's and musl's sources suffice; (c) all now.
  *Recommended: (b) until RV7, then (a)'s riscv-tests if rv64i's breadth needs more than RV64GC's synthetic programs*.
- **RVS14 The box on riscv64.** (a) not part of the crop: noted as theoretical, RV13 the in-Arbace route; (b) `tamago/goos`'s
  `riscv64/` and `soc/sifive/fu540` converted and a tamago/riscv64 guest built now, run nowhere. *Recommended: (a)*: the box is parked
  (2026-10-26).
- **RVS15 C's riscv64 target.** (a) not in this crop; the estimate (6-12 days, §10) kept for when the C crop wants it; (b) with RV12.
  *Recommended: (a)*.
- **RVS16 RV32.** (a) read, print and encoding take RV32 (MC's `rv32*` files), eval and AOT RV64 only, as amd64's 32-bit files;
  (b) RV64 only everywhere (RV32's files not recorded). *Recommended: (a)*.
- **RVS17 Go's Plan 9 syntax.** (a) in the row: read lexically at RV1, encoded through Go's `obj/riscv` forms at RV3 (amd64's AX9,
  arm64's AR9); (b) after the row. *Recommended: (a)*: the forms exist and `riscv64.s` states 1,802 encodings.
- **RVS18 Names.** (a) `rv64i` (`bin/rv64i`, `go/arbace/rv64i`), as the brief and the family (x86i, a64i) suggest, the ISA's base always
  written RV64I; (b) `rvi`; (c) `r64i`. *Recommended: (a)*, the clash noted; (b) if the user prefers no clash.
- **RVS19 The budget.** (a) half a crop's share; (b) a full share. *Recommended: (a)*.
- **RVS20 The keys.** (a) every new path in `arbace_crop_paths`, no key moving; (b) rv64i embedded in the executable (goi's table) for
  the REPL later. *Recommended: (a)*.
- **RVS21 Whether to start.** (a) parked as MLIR is, design only, until the user unparks it; (b) RV0-RV4 only (read, print, encoding:
  about 11-19 days, no machine question at all) on a branch line as capacity allows, scored apart; (c) the whole plan now.
  *Recommended: (a)*, with (b) as the cheap first step whenever the user wants the crop's theoretical value without committing to
  eval.

## 16. What to decide first

1. **RVS21**: whether to start at all, and how far.
2. **RVS1, RVS2, RVS3**: the crop, when it enters the scores, its first subset.
3. **RVS6, RVS7**: how eval is judged with no machine, and whether QEMU or Spike may be installed for the oracle tier.
4. **RVS10**: relaxation in the linker (the crop's main technical novelty).
5. **RVS12, RVS13**: the packs and the fetches, when eval begins.

## 17. Risks

- **No machine is the risk.** A shared misreading of the specification by LLVM's tables, Go's tables and Arbace would pass every check.
  The N-version agreements reduce it (three sources by different authors); only hardware, or Sail by hand, would remove it.
- **RISC-V's record-heavy `.td`.** llvm-tblgen made 245,043 records and needed 11.7 GB for the JSON dump. Arbace's TableGen is lazy and
  reads only instruction records, but it still parses everything: its time and memory on `RISCV.td` are unmeasured (RV2's first
  measurement; if too heavy, restrict the include set as the AArch64 table restricts its inputs).
- **Relaxation's fixed point.** Deleting bytes moves everything after them; alignment interacts with compression
  (`riscv-relax-align-rvc.s`); DWARF's ULEB128 differences change size. lld's tests are byte-exact, which is good for honesty and
  costly.
- **Version churn.** RISC-V's extensions move fast (Zvfofp8min, Zibi, Zilsd, the P extension's 608 records are 2025-2026 drafts in
  23.1.5). The crop is pinned to 23.1.5; a draft extension's encodings may change at a re-pin. Ratified extensions only in the row
  (the P extension and other drafts outside until ratified, to verify per extension).
- **Arch-dependent Go outputs.** FMA fusion and similar differences may class more of `$GOROOT/test` than expected; each needs a reason.
- **The ABI facts.** Without a riscv64 Linux to observe, a mistake in the signal frame or auxv is found only when a Go program's
  signal path breaks on rv64i. Go's own `defs_linux_riscv64.go` is the best statement available.
- **Scope creep.** 3,122 records, 972 of them vendor; V; the privileged ISA. The tiers (RVS3-RVS5) and recording only what is in scope
  keep completeness meaningful.

## 18. Sources

- `llvm-project-23.1.5.src.tar.xz` (llvmorg-23.1.5, SHA-256 `fb50b1eac93ddeb3aa8dab4cfe324dff74f4a9c2bdee6160c9e36188f8d06a6e`;
  `test/asm/corpora.edn`'s `:llvmorg-23.1.5`, in the main checkout's `.tmp/llvm/`), listed whole and read from the worktree's
  extraction: `llvm/lib/Target/RISCV/*.td` (93 files; `RISCVProfiles.td`, `RISCVFeatures.td`, `RISCVInstrInfo*.td`),
  `llvm/lib/Target/RISCV/{AsmParser,Disassembler,MCTargetDesc}/*`, `llvm/include/llvm/{Target,CodeGen,IR,TableGen}/*.td`,
  `llvm/include/llvm/BinaryFormat/ELFRelocs/{RISCV,AArch64,x86_64}.def`, `llvm/test/MC/RISCV/**` (604 files, counted),
  `llvm/test/MC/Disassembler/RISCV/*`, `llvm/test/tools/llvm-objdump/ELF/RISCV/*`, `lld/ELF/Arch/RISCV.cpp`, `lld/test/ELF/riscv*`
  (53), `clang/lib/Basic/Targets/RISCV.h`, `clang/lib/Driver/ToolChains/Clang.cpp` (`isSignedCharDefault`); counted from the listing:
  `llvm/test/CodeGen/RISCV` (2,603 files), `llvm/test/tools/llvm-mca/RISCV` (312), `bolt/test/RISCV` (40).
- musl 1.2.6 (`.tmp/c1/musl/musl-1.2.6.tar.gz`, SHA-256 `d585fd3b...`, `test/c/corpora.edn`'s `:musl-1.2.6`): its 38 riscv64 files.
- gcc 15.2.0 (`:gcc-15.2.0`, SHA-256 `438fd996...`), `gcc/testsuite/gcc.target/riscv` read in the main checkout's
  `.tmp/repr-c/gcc-15.2.0` (counted only).
- TamaGo's go1.27.1 (`/root/tamago-go`, pinned by `seed/goroot.sha256`): `src/cmd/internal/obj/riscv/*` (`doc.go`'s profiles and
  compression), `src/cmd/link/internal/riscv64/asm.go`, `src/cmd/asm/internal/asm/testdata/riscv64*.s`,
  `src/cmd/vendor/golang.org/x/arch/riscv64/riscv64asm/*`, `src/runtime/*riscv64*`, `src/internal/buildcfg/cfg.go`, the `*_riscv64.s`
  files (counted), `test/codegen` (counted).
- The TamaGo module v1.27.1 (`/root/go/pkg/mod/github.com/usbarmory/tamago@v1.27.1`, BSD-3): `riscv64/`, `soc/sifive/`,
  `board/qemu/sifive_u/README.md`, `board/{milkv,nuclei,aifoundry}`, `user/linux/syscall_riscv64.s`.
- The host's `/usr/lib/llvm23/bin/{llvm-mc,llvm-objdump,llvm-objcopy,llvm-readelf,llvm-size,llvm-tblgen}` 23.1.6, `ld.lld` 23.1.6,
  `riscv-none-elf-as` 2.45.1, `riscv-none-elf-gcc --print-multi-lib` 16.2.0, `clang -E` (the probes); `apk info`, `apk info -r`,
  `apk search --no-network`, `/etc/apk/world`.
- This repo at `mac/next` `ba2910069`: the files named in the Status paragraph.
- Not consulted (unchecked, named for a fetch decision): the RISC-V ISA manuals, the psABI document, riscv-opcodes, Sail RISC-V,
  Spike, riscv-tests, riscv-arch-test, the Linux kernel's riscv64 ABI. Their licences above are **to verify**.

## As built: RV2 (2026-12-02; branch `asm-rv2-1202`, from `mac/next` `a8b0a0073`)

RV2 is built: Arbace's TableGen reads `RISCV.td`, `asm/riscv64/table.edn` is generated from it, `table check` regenerates it byte for
byte, and `table oracle` compares it with llvm-tblgen by hand. The exit criterion holds: the oracle finds **0 differences** over
**3,122 encodable instructions, 415 aliases, 147 compress patterns and 268 extensions** (also 72 pseudo-instructions, 100 other
features, 11 profiles, 157 predicates, 399 registers and 579 CSR names). The commits are `993ed8481` (TableGen) and `5058a7526` (the
table).

**The source.** `test/asm/corpora.edn`'s `:tables` gains `:riscv-td`: `llvm/lib/Target/RISCV/*.td` (93 files) from the existing
`:llvmorg-23.1.5` pin. The target-independent `.td` files come from the `:x86-td` and `:aarch64-td` entries, so `corpus extract`
extracts everything the table needs. Nothing is fetched (RVS13 (b)).

**TableGen's gaps (`arbace/tablegen.ae`).** Four were found, all closed, all after `TGParser.cpp` and `ProgRef.rst`:

1. `let append` and `let prepend`, in bodies and at top level. The current value is concatenated with the new one by the field's
   type (`!listconcat`, `!strconcat`, `!con`); an unset current value takes the new one alone. `RISCVInstrInfoZb.td`'s
   `let append Predicates = [IsRV64]` was the first statement Arbace could not parse.
2. `!range(START, END, STEP)`. The step was ignored, which made 68 vector register groups too many (V1M2, ...).
3. An identifier is resolved where it is written, as TGParser resolves it at parse time. A class's or def's own body fields are
   invisible to its superclasses' arguments. In `class RVKUnary_rnum : RVInstIBase<..., (ins GPR:$rs1, rnum:$rnum)> { bits<4>
   rnum; }`, `rnum` names the operand def, not the field. Every field is invisible to a template argument's default
   (`DAGOperand immtype = stackadj`). The lazy evaluator had resolved both against the finished record, which left 87 operands
   with no type (`uimm2`, `simm5`, `rnum`, `stackadj`). The generator itself also had to take complex operands written as dags
   (XCV's 8 `addr`s).
4. A dropped class's records are registered with their name and classes alone; their fields are never made. Before, they were
   made and then discarded. RISCV.td's vector pseudos (`RISCVVPseudo`) are most of its 245,043 records. `SchedMachineModel` stays
   undropped for RISC-V: `RISCVSchedSiFive7.td` reads `model.Name` in a defm's name.

amd64's `table.edn` and `backend.edn` and arm64's `table.edn` still regenerate byte for byte after these changes.

**Measurements.** The load evaluates 198,466 records (llvm-tblgen makes 245,043; Arbace makes anonymous instantiations only when a
field is read). `table gen` and `table check` take about 1 minute at 1.9 GiB peak (`REPR_ASM_TABLE_MEM`, default 1800MiB). The
oracle's llvm-tblgen `-print-records` takes 10 s and 0.7 GiB. §11's 11.7 GB was the JSON dump, not the records. The oracle's reader
takes about 30 s and 1.6 GiB.

**The table** (`arbace.asm.riscv64.gen`, `asm/riscv64/table.edn`, 1.08 MB, read with the Clojure reader). Its keys:

- `:insns`: `{NAME {:asm :outs :ins :preds :size :enc [MASK VALUE RUNS] ...}}`. Optional keys: `:constraints`, `:decoder-ns`,
  `:decoder-method`, `:parser-only`, `:match-converter`.
  - An operand is `[NAME TYPE]`. A complex operand written as a dag has its TYPE as one: `(CVrr $rs1, $rs2):$addr` gives
    `["addr" ["CVrr" [nil "rs1"] [nil "rs2"]]]`.
  - `:enc` is arm64's shape over Inst's own width (`:size` × 8: 16, 32 or 48 bits). RUNS are `[FIELD FIELD-LO INST-LO WIDTH]`.
    FIELD is the record's operand field, named like its operand, or a tied or complex operand's part (`rd` of `rd_wb`'s tie,
    `rs1`/`rs2` of `addr`).
- `:pseudos`: the assembler's own pseudo-instructions (`li`, `la`, `call`, `tail`, ...), with no encoding.
- `:aliases`: `[{:asm :result :args [[KIND VALUE NAME] ...] :preds :priority ...}]`. KIND is one of `:reg :op :imm :dag :unset`.
- `:compress`: `[{:input [INSN ARGS] :output [INSN ARGS] :preds :compress-only?}]`.
- `:operands`: each operand type with its parser class, `:encoder`, `:decoder` and print method.
- `:classes`: the AsmOperandClasses, with `:diag` and `:diag-string`.
- `:regclasses`: `{NAME {:regs [...] :diag-string :decoder}}`. The members are in allocation order, not encoding order.
- `:regs`: `{NAME [ASMNAME HWENCODING ALTNAMES]}`. The ABI names are in ALTNAMES.
- `:preds`: `{NAME {:cond :asm :name}}`. `:name` is the "'Zba' (Address Generation Instructions)" text of the messages.
- `:extensions`: `{RECORD {:name :version [MAJ MIN] :desc :implies :field :bitmask :experimental?}}`.
- `:features`, `:profiles`, `:processors`.
- `:sysregs`: `[[NAME ENCODING FEATURES FLAGS] ...]`, sorted by encoding.

**The order of aliases and patterns.** `:aliases` and `:compress` keep the `.td`'s order, and this order matters for RV3 and RV4: the
compressor takes the first matching pattern, and the printer the first matching alias among those of equal priority. The oracle
checks that the table's order is llvm-tblgen's creation order (the anonymous records' numbers). LLVM's emitters take the records by
name, but within every group that order can decide (one input instruction; one result and one priority) the numbers have the same
number of digits. Name order is therefore creation order in every such group, and the oracle checks this too.

**For RV3 and RV4.**

- An operand's bits go through its `:encoder` method before they are placed (`getImmOpValue`, `getImmOpValueAsrN`,
  `getRegReg`, ...). C_ADDI's `imm` field is `bits<10>`, but the encoding uses bits 0-5. RV3 ports `RISCVMCCodeEmitter`'s methods
  by name.
- The operands' `MCOperandPredicate`s (C++, which the compressor checks) and the matcher's `Match_*` messages computed in
  `RISCVAsmParser.cpp` (`generateImmOutOfRangeError`'s ranges) are **not in the table**. They are RV3's to port. arm64's table read
  its literal `showMatchError` messages, but RISC-V's messages are computed, not literal.
- For RV4: `:decoder-ns` names the decoder tables (none for the standard one, plus `RV32Only`, `ZcOverlap`, `Xqci`, ...), which
  `RISCVDisassembler.cpp` tries in its own order under predicates.

**The oracle** (`test/asm/table_oracle_riscv64.ae`, `bin/repr-asm --arch riscv64 table oracle`, by hand, never in a gate step: the
oracle tier's rule).

- It compares every kind above, field for field. Anonymous records are compared as multisets, then by order. KIND `:reg` must hold
  exactly where llvm-tblgen's value is a Register.
- It has six negative controls: an encoding, an operand run, an alias's priority, a pattern's predicates, an extension's version,
  and the patterns' order. Each control changes the table and must fail.
- It does not compare the operand types, the AsmOperandClasses, the register classes' members (llvm-tblgen prints the MemberList
  dag unexpanded) or the processors.

**The keys.** `arbace/asm/riscv64/` is under `arbace_crop_paths`' `arbace/asm/*`. `asm/riscv64/` and `test/asm/` are in no key.
gate_key, gate_rest_key, arbace_runtime_key and arbace_javac_key equal `a8b0a0073`'s, and `test/gate/gate-key-crops-test.bash`
passes (RVS20 (a)). The crop is not in `cells.edn` or `crops.edn` (RVS2 (a)), and no gate step was added: §11.4's `asm-riscv64-table`
comes with RV9's fragment.

**Shared files touched.** `bin/repr-asm`: the `--arch` check takes `riscv64`, plus a riscv64 branch in `table` and its header lines.
`test/asm/corpora.edn`: `:tables`' `:riscv-td`. `Makefile`: three targets on a `.PHONY` line of their own. `LICENSE.md` and
`doc/ARBACE.md`: one entry each. `arbace/tablegen.ae`.

## Appendix A: the scratch

In the worktree's `.tmp/` (gitignored, kept until the branch is removed):

- `.tmp/rv/list.txt`: `tar -tvJf` of the LLVM tarball (197,239 lines, 9 s).
- `.tmp/rv/llvm-project-23.1.5.src/`: the extraction (`tar -xJf ... --wildcards` of the paths in §18, 14 MB, 6 s).
- `.tmp/rv/riscv.json` and `tblgen.time`: `llvm-tblgen --dump-json -I llvm/include -I llvm/lib/Target/RISCV RISCV.td` (264 MB, 43 s,
  11.7 GB peak: do not repeat on a busy host).
- `.tmp/scripts/insts.py`, `profiles.py` (`python3 -I SCRIPT riscv.json`, 12 s and 1.5 GB each): the encodable instructions by
  predicate and size, the profiles' subsets (an "A or B" predicate met by either; RVA23U64's mapping approximate); the record counts by
  class were an inline `python3 -I -c`.
- `.tmp/scripts/classify.sh` (`classify.sh MCDIR > classes.tsv`): each MC/RISCV file's group by its name (§7.1's groups,
  approximate), lines, stated encodings (`[0x..,` or `[0b........,`), `error:` lines; instruction-bearing and CHECK lines by `grep`.
- `.tmp/rv/musl/`: musl's riscv64 files; `.tmp/rv/probe/`: P1-P5's sources, objects and the linked P4 executables.

## As built: RV0, RV1 (2026-12-02; branch `asm-rv01-1202`, from `mac/next` `a8b0a0073`)

The user's day plan of 2026-12-02 (RVS21 (b): RV0-RV4, RVS1-RVS20 as recommended). Built on the light lane: stage 0 (the main
checkout's, `ARBACE_HOST_EXE`), under 1.5 GiB, no lock, nothing fetched (RVS13 (b)), the corpora extracted from the pinned tarballs
into the worktree's `.tmp/asm/src`; no assembler, disassembler or linker run. RV2 (the table) was built beside it on its own branch
(`asm-rv2-1202`); nothing here reads the table: the ISA's names RV1 needs (the registers) are taken from `RISCVRegisterInfo.td` by
hand, the rest stays words (below).

**RV0.** doc/asm/SPEC.md §13 (riscv64's dialects, lexer, instructions, directives, the disassembler input, the judges);
`test/asm/corpora.edn`'s `:riscv-td` (the `.td` files, RV2's input) and six corpora on the existing pins; `bin/repr-asm --arch
riscv64`, its lists' flags from each file's RUN lines (`reject`, `other-arch`, `apple` when every triple is Mach-O's, `dis` when an
llvm-mc run disassembles the file, `not-input`). `corpus lists` lists the plan's 604 + 17 + 53 + 12 + 50 files, as 606 + 17 + 122 + 12
+ 50 cases (split-file tests as their `.s` parts: two of MC/RISCV's, 2 parts each; lld's 53 files make 122); it now prints both counts.

**RV1.** `arbace.repr.asm.riscv64.gnu` (RISCVAsmParser's operand grammar: `parseOperand`'s register, parenthesized too, then an
expression and an optional `(BASE)`; `%SPEC(E)`; the custom parsers' shapes that are not expressions, `{ra, s0-s11}`, `v0.t`, `a2(a1)`;
`.insn` by format), `arbace.repr.asm.dis` (llvm-mc's disassembler input), the dispatch in `arbace.repr.asm` on `{:arch :riscv64}`. The
shell (`arbace.repr.asm.gnu`) gained three small things, each inert for amd64 and arm64: the dialect keys `:pct` and `:dollar` (RISC-V
shares arm64's `%NAME(E)` and `$x:`), read-items' option `:dirs` with the printer's `*arch-dirs*` (an architecture's directive read
and printed as its instructions are: `.insn`), and a section's type as a number (`@0x70000003`, lld's attribute tests). amd64's and
arm64's round trips are unchanged: 810 and 444 rows, every one passing as recorded.

| corpus | files (cases) | lines | items | pass (`:full` byte for byte, `.ae` back equal, canonical re-read equal with no layer) | classed |
|---|---:|---:|---:|---:|---|
| `rv-musl`: musl 1.2.6 `src/*/riscv64` (nine `.s`, three `.S`) | 12 | 311 | 271 | **12** | none |
| `mc-riscv`: `llvm/test/MC/RISCV` (Relocations, corev, rvv, rvy with it; six in Mach-O's spelling) | 604 (606) | 66,815 | 15,639 | **606** | none |
| `mc-riscv-dis`: `MC/Disassembler/RISCV` (13 of bytes, `:syntax :dis`; four of assembly) | 17 | 13,573 | 4,117 | **17** | none |
| `lld-riscv`: `lld/test/ELF/riscv*` | 53 (122) | 4,561 | 1,360 | **122** | none |
| `rv-go`: Go 1.27.1's `*_riscv64.s` (Plan 9) | 47 | 8,902 | 6,174 | **47** | none |
| `rv-go-testdata`: `cmd/asm` testdata `riscv64{,error,validation}.s` (Plan 9) | 3 | 3,256 | 2,892 | **3** | none |

So the plan's exit holds: every file of §7.1's corpora RV0 lists prints back byte for byte in `:full` and reads again to equal forms,
807 of 807 cases, none classed. Three of them are not assembly (MC's `large-instructions.test` and `twice.ll`, lld's
`riscv-vendor-relocations2.test`: no RUN line gives them to llvm-mc) and pass as amd64's not-input files do, their statements kept
unread. 318 of the cases are error tests (`not llvm-mc`); 17 of them have statements the reader refuses at the syntax level (64
refusals, `rva-aliases-invalid`'s 33 among them), each at a line the test states an error at (AXS96 (a)'s judge); the rest of their
errors are operands' classes, ranges and extensions, RV3's. Seven negative controls (`controls-riscv64.txt`) and three error controls
(`controls-error-riscv64.txt`) fail as they must. The run takes about 45 s (four threads). Records:
`test/asm/roundtrip-results-riscv64.edn` (807 rows), `divergences-read-riscv64.edn` (one class, `:not-input`, holding nothing at
RV1); the Makefile's `repr-asm-roundtrip-riscv64`, `repr-asm-record-riscv64`. The new namespaces are under `arbace_crop_paths`'
existing `arbace/repr/asm.ae` and `arbace/repr/asm/*` (RVS20 (a)): no key moves, as `test/gate/gate-key-crops-test.bash` now checks
for them by name.

What differs from the plan: §4.1's `(hi sym)` is `(pct hi sym)` (RVS23); `(rm rne)`, `(fence-set rw)` and `(vtype {...})` are not built,
their words stay symbols (RVS24); gcc's check-function-bodies and TamaGo's module's 8 `.s` (§7.1's last two rows) are not corpora yet
(RVS26). Not built: the gate step and the row (RV9, RVS2 (a)); the stated encodings, errors, CHECK texts and bytes (RV3, RV4).

What RV3 and RV4 take from here: the forms of §13; vtype's four words as four operands (the matcher groups them, as `parseVTypeI`
does); `.option`'s text (the ISA-string state is parsed there); `(asm/insn ...)`; the register list's spelling (`parseRegList` refuses
`{x1, s0}`, mixing `x` names and ABI names, which the forms do not keep: the item's text is in the layer); `(dis/bytes ...)` and
`(dis/block ...)`, the decoder's input; the 64 syntax-level refusals and the error tests' other lines, whose messages are RV3's.

### Proposed (RV1)

Taken provisionally as (a), each with options:

- **RVS22 Registers in the forms.** (a) by architectural number, `(reg x 10)`, whatever name was written, printed by the ABI name
  (§4.1's proposal; the spelling in the layer); (b) as written, `(reg a0)`, arm64's ARS17, numbers at RV3. *Recommended: (a)*: the
  canonical print is then RISCVInstPrinter's, and `fp`, `s0` and `x8` are one register; the one place the spelling matters
  (`parseRegList`'s mixed lists, an error) RV3 reads from the item's text.
- **RVS23 Relocation specifiers.** (a) `(pct hi E)`, the shell's form for arm64's `%pltpcrel(f)`, the specifier's name as written; (b)
  §4.1's `(hi E)`, `(pcrel-hi E)`, one head a specifier. *Recommended: (a)*: one form for instructions and data directives on every
  architecture, and the names (RISCV::parseSpecifierName's, vendor ones like `%qc.abs20` included) stay data for RV2's table.
- **RVS24 The custom parsers' words.** (a) bare symbols at RV1 (a CSR, `rne`, `iorw`, `e32, m1, ta, ma`), classed by RV3's matcher
  as arm64's AR2 classed its words; (b) `(rm ...)`, `(fence-set ...)`, `(vtype {...})` now, which needs each mnemonic's operand
  classes, RV2's table. *Recommended: (a)*, the machine-level forms at RV3 (AXS17 (a)'s rule: the recorded forms rewritten then).
- **RVS25 Disassembler/RISCV's byte files.** (a) read as forms of their own dialect, `{:syntax :dis}`, in the read corpus (round trip
  now, the decoder's input at RV4); (b) a decode corpus only, as amd64's `:decode-corpora` (not round-tripped). *Recommended: (a)*: the
  RV0 count names them, and the text round trip is cheap and exact.
- **RVS26 §7.1's other two rows.** (a) later: gcc's check-function-bodies bodies are regular expressions inside C comments, a judge of
  the canonical print against them (RV4's), not files to print `:full`; TamaGo's module's 8 riscv64 `.s` have no pin in
  `test/asm/corpora.edn` (the module cache, not `seed/goroot.sha256`'s tree); (b) a corpus of the module's files now, pinned by its
  `go.sum` line. *Recommended: (a)*.

## As built: RV3 and RV4's Go side (2026-12-02; branch `asm-rvgo-1202`, from `mac/asm-rv01-1202` `9bac1a949`)

The part of RV3 and RV4 that needs no LLVM table (RVS17 (a), RVS8 (a)), built beside RV2 (branch `asm-rv2-1202`). Light lane: stage 0
(the main checkout's, `ARBACE_HOST_EXE`), every process under 2.2 GiB but one conversion (below), no lock, nothing fetched (RVS13 (b));
TamaGo's go1.27.1 (pinned by `seed/goroot.sha256`) builds the light driver and Go's own builds; no LLVM or GNU tool, no QEMU. Neither
AX9 (amd64) nor AR8/AR9 (arm64) built a Plan 9 encoding through Go's obj forms (arm64's AR2 read arm64asm's tables as text): this is
the first, so its shape is new and offered for the other two.

**The light driver `rvgo`** (`test/asm/rvgo-driver/go/cmd/asm/rvgo{.ae,/}`, Arbace's own Go, written as Go and converted by repr/go's
native reader in a scratch GOROOT holding it under `src/cmd/asm/rvgo`): `rvgo asm [-profile 20|22|23] [-compress] FILE.s...` assembles
each file alone as Go's `cmd/asm/internal/asm/endtoend_test.go` does (linux/riscv64, `buildcfg.GORISCV64`, the parser's errors
caught from its `os.Stderr`, obj's through `DiagFunc`) and prints facts: each parsed instruction as the test's printer prints it, each
error line, the parse's status and each instruction's machine code after `obj.Flushplist`, function by function; `rvgo decode` decodes
`ID<tab>HEX` lines with riscv64asm and prints each instruction's GNU and Plan 9 text. `bin/repr-asm --arch riscv64 rvgo light` links
the forms of `go list -deps cmd/asm`'s 26 cmd packages from `tamago/cmd/go` (`cmd/internal/obj/riscv` among them), riscv64asm's and the
driver's into one tree, prints it with `bin/build-go --print-only --module std` (as `bin/toolchain-vendor print` does) into a GOROOT of
its own whose `src/cmd` is the printed packages, and builds `.tmp/rvgo/rvgo` and cmd/asm's own command `.tmp/rvgo/asm` with TamaGo's go
(about 15 s warm, kept by `light_ensure`'s key). The judges are Arbace's: `arbace.repr.asm.riscv64.goasm` (in `arbace/repr/asm/*`,
already a crop path).

**riscv64asm as forms** (`asm/riscv64/go/cmd/vendor/golang_org/x/arch/riscv64/riscv64asm{.ae,/}`; asm/riscv64/go/README.md,
LICENSE.md): golang.org/x/arch at `v0.27.1-0.20260521044007-9c1a596a2c97` as TamaGo's tree vendors it in `src/cmd/vendor`, its eight
files (7,040 lines, BSD-3-Clause) converted unchanged by `bin/repr-go read --goos linux --goarch amd64` in GOROOT/src/cmd: 1 of 1
dumps, 0 failed, 0 checker errors, 79 s, **3.0 GiB peak** with 32 threads (at the light lane's 3 GiB: a rerun should take
`GOMAXPROCS=4 REPR_GO_JOBS=2`, as the driver's three conversions did, 2.1 GiB each). Listed in `arbace_crop_paths` (`asm/riscv64/go/*`, RVS20 (a); no key
hashes `asm/`) and in the audit's `crop-rules`, `test/gate/gate-key-crops-test.bash` passing.

**RV3's Go side: Go's Plan 9 encoded by obj/riscv's forms** (`bin/repr-asm --arch riscv64 go-encode-check`; the testdata read in place,
run in the asm package's directory so the errors carry `testdata/NAME.s:LINE` as Go's test reads them). The three files under
rva20u64, rva22u64 and rva23u64, as `testRISCV64AllProfiles` runs them, judged by their own words as `testEndToEnd` and `testErrors`
read them (their logic restated in Arbace: the comment forms, ` or ` alternatives, `empty`, the spacing canonicalized, `(PC)` made
absolute, the first instruction of a line, one error a line, an error where none is stated a failure):

| level | cases | pass |
|---|---:|---:|
| encode: `riscv64.s`'s stated encodings | 1,853 a profile, 5,559 | **5,559** |
| print: `riscv64.s`'s instruction lines, the printed forms | 1,855 a profile, 5,565 | **5,565** |
| error: `riscv64error.s`'s 447 and `riscv64validation.s`'s 583 `ERROR` lines | 1,030 a profile, 3,090 | **3,090** |

None fails, so the classes file `divergences-goasm-riscv64.edn` is empty and any non-pass fails the check. The plan's "1,802" was a
grep's (§7.1; 1,728 lines end in one 8-digit word): the test's own reading counts 1,853 (multi-instruction expansions, compressed
words, `or` alternatives and `empty` among them). Five negative controls (`controls-goasm-riscv64.txt`: a line's code against another
line's stated encoding, across profiles too, a printed form against another's, an error against another line's fragment) fail as they
must. Go's own tests (`go test -run RISCV64 cmd/asm/internal/asm` on the originals) pass too, and the driver built from the originals
prints the same facts byte for byte as the one built from the forms. Record `test/asm/goasm-results-riscv64.edn`. About 45 s.

**rv-go through the forms' cmd/asm** (`go-std-check`): the 47 `*_riscv64.s` of RV1's `rv-go` assembled in Go's own builds of their
packages (`go build -a -toolexec`: each asm run repeated by `.tmp/rvgo/asm` with the same arguments, the objects compared byte for
byte): linux/riscv64's std (runtime also with the `race` and `asan` tags), freebsd's and openbsd's runtime and syscall, cmd's
`x/sys/unix` for the three, tamago/riscv64's runtime and os/signal. **45 of 47 identical**; the two cgo files
(`runtime/cgo/asm_riscv64.s`, `cmd/cgo/internal/test/issue9400`) are not built (`CGO_ENABLED=0` everywhere). A control (the forms'
runtime object against Go's math object) differs as it must. Record `test/asm/goasm-std-results-riscv64.edn`. About 50 s, 0.5 GiB.

**RV4's Go side: riscv64asm, the second decoder** (`go-decode-check`; agreement is data for RV4's cross-check, not a verdict, RVS8 (a)):

- Disassembler/RISCV's **4,083 byte strings** (the plan's 1,565 was approximate: `c_lui_disasm.txt` and `c_slli.txt` alone hold
  4,032), each paired with the CHECK texts beside it (before it when the file's first byte string has one before it, else after) and
  its GNU text compared with blanks, `, `, the ABI register names (`a0` as `x10`) and hexadecimal immediates folded: **119 agree**;
  3,843 `c-as-base` (a compressed word printed as its base instruction, riscv64asm's `convertCompressedIns`, where the tests' runs ask
  `-M no-aliases` for `c.NAME`); 99 `undecoded` (riscv64asm refuses the HINT encodings of `c.lui`/`c.slli` with rd x0 or a zero
  immediate, Zfa's `fli`, vendor and Zclsd words); 21 `mnemonic` (Zcmp's `cm.*` share `c.fsdsp`'s encoding space; `vmask-carry-in`'s
  texts are `--show-inst` dumps); 1 `decodes-invalid` (`fadd.s` with the reserved rounding mode 5 decoded).
- `riscv64.s`'s met encodings, 1,886 (line, bytes) pairs (33 lines encode differently by profile): **1,845 decoded**, 41 not (40
  vector-crypto words of lines 1994-2035, which riscv64asm's riscv-opcodes subset lacks, and a compressed half at line 2049).
- Every decoded instruction (5,885) printed in Plan 9 syntax by riscv64asm and **assembled again by obj/riscv** (each a file of its own:
  obj assembles nothing after a function's error; the 4-byte words as Go's tests assemble, the 2-byte ones with compression on; under
  rva20u64 and rva23u64, `same` when either gives the word back): **4,668 same** (1,936 of riscv64.s's, 2,732 of the byte strings');
  911 `reasm-imm-range` (riscv64asm prints `LUI`/`AUIPC`'s immediate unsigned, obj wants it signed in [-0x80000, 0x7ffff]); 256
  `reasm-reg-name` (riscv64asm prints `X4` and `X27`, which Go's assembler names `TP` and `g`); 33 `rm-dropped` (the Plan 9 printer
  leaves an OP-FP instruction's rounding mode out, `FCVTLS F0, X5`); 9 `reasm-unknown-op` (`UNIMP`, `FNESD`); 4 `reasm-error` (`CALL
  0(PC)`, `CALL (X5)` and `ADD X6, X0, X5` for `c.jalr`/`c.mv`); 3 `pcrel-compressed` (a compressed branch's `(PC)`, which counts 4
  bytes an instruction, cannot be written); 1 `length` (`c.jr`'s `JMP (X5)` assembled as a 4-byte `jalr`).

Four controls (`controls-rv64asm-riscv64.txt`: a byte string's text against another's CHECK texts, a word re-assembled against
another's word) fail as they must. Record `test/asm/rv64asm-results-riscv64.edn` (the counts by case, every row not `agree`/`same`
with its texts); a run is held to it (a recorded agreement must stay one). About 15 s, 1.2 GiB.

**What the LLVM side of RV3 and RV4 can reuse**: riscv64asm's decodings of every Disassembler/RISCV byte string and of riscv64.s's
words (`rvgo decode`, the record's rows) as the second decoder RV4 cross-checks LLVM's against; `goasm/dis-cases` (a byte string with
its CHECK texts) and `goasm/canon` (the folding of ABI names and radixes) for RV4's own judge of the CHECK texts; the 1,845 words Go's
encoder and riscv64asm agree on (and the 4,668 decode-print-encode fixpoints) as a corpus LLVM's encoder and decoder must also meet;
the per-file isolation and the facts format of `rvgo asm` if LLVM-side checks want Go's encoder as a third opinion on MC/RISCV's lines
written in Plan 9.

Not built: the gate steps and the row (RV9, RVS2 (a): `cells.edn`, `crops.edn` untouched); rv-go's objects' words through the decoder
(the std check compares objects only); Plan 9's own print through obj's printer beyond the testdata's print level; any change to Go's
code: riscv64asm's divergences above are recorded, not fixed.

Shared files touched: `bin/repr-asm` (the verbs `rvgo`, `go-encode-check`, `go-std-check`, `go-decode-check`, their header lines),
`bin/lib/version.bash` (`asm/riscv64/go/*`), `test/gate/audit.ae` (its `crop-rules`), `test/gate/gate-key-crops-test.bash` (the new
paths), `test/gate/caches.edn` (`.tmp/rvgo`), the Makefile (`repr-asm-go-riscv64`), LICENSE.md.

### Proposed (RV3 and RV4's Go side)

Numbered from RVS41 (RV2's branch may take RVS27-RVS40); taken provisionally as (a):

- **RVS41 The Go side in the gate (at RV9).** (a) `go-encode-check` and `go-std-check` in `asm-riscv64-essential` (about 1.5 minutes
  warm, under 1.3 GiB), `go-decode-check` in the full tier; (b) all three in the full tier; (c) by hand only. *Recommended: (a)*: the
  encode check is the Plan 9 cell's own verdict.
- **RVS42 Where riscv64asm lives.** (a) `asm/riscv64/go/`, the crop's data beside its table, built only into the light driver; (b) under
  `tamago/cmd/` with the toolchain's forms (then `bin/toolchain-vendor verify` must convert it too); (c) renamed under `go/arbace/`.
  *Recommended: (a)*.
- **RVS43 riscv64asm's disagreements.** (a) recorded as data of RV4's cross-check, Go's code unchanged; (b) the Plan 9 printer's three
  (unsigned U-immediates, `X4`/`X27`, the dropped rounding mode) patched in Arbace's copy so the fixpoint closes. *Recommended: (a)*: the
  copy stays the vendored text, and the differences are what an independent decoder is for.

## As built: RV3, LLVM's side (2026-12-02; branch `asm-rv3-1202`, from `mac/asm-rv-1202` `153f7cecc`, `7641b73b8` merged)

RV3's LLVM side is built: riscv64's assembler over RV2's table, judged by MC/RISCV's own verdicts with no llvm-mc. Go's side of RV3
(obj/riscv's forms, `go-encode-check`) is the section above's; the decoder and the canonical printer are RV4's.

**The exit criterion, measured** (`bin/repr-asm --arch riscv64 encode-check`; about 15 s, 1.0 GiB peak, four threads). The standard
files are MC/RISCV's 450 `.s` files that are not a vendor's (RVS4 (a): 153 vendor files, CORE-V's directory and every `x*` extension,
recorded later), not another architecture's, not llvm-mc's disassembler input; 305 of them state an encoding or an error.

| file group | files | stated encodings | equal | stated errors | matched |
|---|---:|---:|---:|---:|---:|
| I, M, A, E, H, Zi*, Za*, CSRs, privileged | 81 | 1,445 | 1,445 | 865 | 865 |
| F, D, Q, Zfh, Zfa, Zfinx, Zdinx, Zhinx, Zfbfmin | 45 | 713 | 713 | 593 | 593 |
| C, Zc* (compression) | 40 | 335 | 335 | 293 | 285 |
| B, Zk (Zba, Zbb, Zbs, Zbc, Zbk*, Zk*) | 32 | 110 | 110 | 89 | 89 |
| P (draft) | 4 | 774 | 774 | 150 | 150 |
| V (`rvv/`) | 73 | 1,586 | 1,586 | 1,564 | 1,562 |
| Y (`rvy/`, experimental) | 3 | 37 | 37 | 21 | 15 |
| directives, relocations, attributes, options, data, fixups | 27 | 103 | 103 | 160 | 116 |
| **total** | **305** | **5,103** | **5,103** | **3,735** | **3,675** |

Every stated encoding is equal. 60 stated errors do not match, all classed (`test/asm/divergences-encode-riscv64.edn`):

| class | status | rows | why |
|---|---|---:|---|
| `:object-level` | deferred (RV5) | 41 | the errors llvm-mc gives when it writes the object: fixups out of range or misaligned, `expected relocatable expression`, `%pcrel_lo`'s missing `%pcrel_hi`, data relocations, `.uleb128` differences, `.option exact`'s unrelaxed long branch |
| `:rvy-base` | deferred | 6 | the experimental Y (CHERI) base in an ISA string (`rv64y0p98_...`) and its incompatibilities |
| `:unchecked-prefix` | by design | 4 | `rv64dc-valid`'s `CHECK-NO-EXT-DC`: no RUN line checks it, the test states nothing |
| `:reader-syntax` | deferred | 3 | RV1's reader refuses at the syntax level in its own words where AsmParser says `unknown token in expression` |
| `:unanchored-fuzz` | by design | 3 | `rv32c-fuzzed-invalid`'s CHECK lines name no line (FileCheck finds them in order anywhere); the check ties each to its line |
| `:rvv-constraints` | deferred | 2 | validateInstruction's register-group overlap checks need the instructions' RVVConstraint (TSFlags), not in the table |
| `:spell-suggestion` | deferred | 1 | RISCVMnemonicSpellCheck's `did you mean: ...` |

Five negative controls (`test/asm/controls-encode-riscv64.txt`) fail as they must: an encoding line given another's bytes, a compressed
encoding given a 32-bit one's, an `.option arch` file's encoding swapped, an error given another range, an error given the vector
extension's message. The record is `test/asm/encode-results-riscv64.edn` (each file's counts, every non-pass by ID).

**Branch relaxation** (`bin/repr-asm --arch riscv64 relax-check`): `long-conditional-jump.s` (without and with C), `rv32-relaxation.s`
and `rv64-relaxation.s` lay their sections out to a fixed point; **82 of 82 stated branch and jump targets** of their objdump runs
(no linker relaxation) are the layout's, and a control (the C run's targets against a layout without C) fails as it must. These are
object tests: the layout is the part of RV5 that MC does before the object (RVS9 (a)).

**How a stated line is judged** (`arbace.repr.asm.riscv64.encheck`). Each llvm-mc run of the RUN lines (its triple, `-mcpu`, `-mattr`,
`--defsym`) assembles the whole file once, item after item, with the ISA string's state. A stated encoding is held to the run that
first checks its prefix (a line no run checks is still judged, under the file's first run). Its statement: the CHECK lines of a run
form blocks (no statement between); each block is paired with the statements after it up to the next block (or before it, as the
file writes its checks, by a vote over the blocks), their emitted instructions in order against the block's lines, when the counts
agree; else the statement next to the line. The bytes are compared on every bit the line states (`A` and `0bAAAA...` are a fixup's).
A stated error is an `error:` line (with `[[@LINE]]`, `[[@LINE+N]]`, `[[#@LINE-N]]` or `N:M:` its statement's line, else by place)
or, under a prefix only `not llvm-mc` runs check, a line that is an error's text alone: the vector tests' 1,573 `CHECK-ERROR:
instruction requires the following: ...` lines, which the survey's count of 4,021 `error:` lines left out. The message must contain the
line's text as FileCheck matches it (`{{...}}` regular expressions). **Not judged**: an error's column, the `note:` lines, the
`fixup A - offset ...` lines of `-show-encoding`, the CHECK texts (RV4's printer), the object and objdump lines (RV5).

**What was built** (`arbace/repr/asm/riscv64/`; all under `arbace_crop_paths`' `arbace/repr/asm/*`, RVS20 (a)):

- `enc.ae`, the assembler. The operands are parsed as RISCVAsmParser parses them: the custom parsers that the mnemonic's matchables
  have at an operand's index first (ParseForAllFeatures), with their messages (CSRs by name, number and `.set` symbol, with their
  features and RV32-only rule; rounding modes; fence sets; vtype's words grouped; `v0.t`; register lists and stack adjustments; call,
  bare and jump symbols; GPR-as-FPR for Zfinx; even register pairs; zero-offset memory operands; fli's constants; `.insn`'s opcodes),
  then a register or an expression with `(BASE)`. The match is the generated MatchInstructionImpl with ReportMultipleNearMisses, read
  from `llvm/utils/TableGen/AsmMatcherEmitter.cpp`: the matchables (instructions, pseudo-instructions and InstAliases) in ClassInfo's
  order, the formals padded with InvalidMatchClass, optional operands, validateOperandClass with the register classes' diagnostics
  (also for a non-register operand), the near misses (one way wrong, else not reported) and LLVM 23's MultiMismatchFallback (the first
  mismatch of each opcode that missed more than once, when nothing else is near), FilterNearMisses' duplicates and messages, getCustomOperandDiag's ranges.
  Then validateInstruction (`cm.mvsa01`, `vmsge`'s), processInstruction (li by `matint.ae`; la, lla, lga, `la.tls.ie`, `la.tls.gd`;
  the load and store to a symbol; sext and zext; vmsge{u} and the vmslt/vmsge immediates; c.addi's nop; pack's zext.h), compression
  of each emitted instruction by the CompressPats in the `.td`'s order with the operand types' MCOperandPredicates (ported by name),
  and the encoding: `:enc`'s fixed bits and runs through each operand's EncoderMethod, with the code emitter's own expansions (call,
  tail, jump, tprel_add, tlsdesc_call; 8-byte calls as `-show-encoding` prints them). The ISA string: the triple, `-mcpu`, `-mattr`
  with implications, RISCVMCTargetDesc's C and Zce implications (Zcd from C and D, Zcf on RV32, C from Zca, Zce), `.option`
  (push, pop, arch with `+`, `-` and a full string, rvc, norvc, pic, nopic, relax, norelax, exact, noexact; its messages), `.attribute`
  (tags, `arch` resetting the extensions), an ISA string's parse in outline (`rv32`/`rv64`, `i`/`e`/`g`, single letters, multi-letter
  extensions, versions, the experimental versions' rule); `.insn` in both forms (its formats' Inst layouts from the codegen-only
  `DirectiveInsn*` classes, which the table does not hold); data directives' range errors; `.equ`/`.set` symbols folded as
  `parseExpression` folds them.
- `matint.ae`: RISCVMatInt (generateInstSeq with every optimization: the shifted, leading-zeros, inverted, pack, Zbs, Zba and Zbb
  variants), as li's expansion.
- `relax.ae`: RISCVAsmBackend's relaxation (C.B*/C.J/C.JAL to their 32-bit forms, conditional branches to PseudoLongB*,
  expandLongCondBr's inverted branch over JAL, 6 bytes when compressible) over a section's layout to a fixed point.
- `encheck.ae`: the check above.

**Findings.** LLVM 23's matcher reports a near miss also from opcodes that mismatched twice (MultiMismatchFallback), so `hfence.vvma
zero, a1, a2` without H says `unexpected extra operand` while `sfence.inval.ir 0x10` says `invalid instruction`. Missing features are
listed by their predicates' record names in order (`'Zbb' ..., 'Zcb' ...`), not by definition. `.insn j` puts `imm20` (after
getImmOpValueAsrN<1>) straight into Inst{31-12}, unlike JAL. A register-class formal gives its diagnostic to an operand that is not
a register (`register must be sp (x2)` for an integer). The forms keep no parentheses and no register spelling, so the operands' text
is read again where a custom parser's message depends on it (register lists' `x1`/`ra`, `(foo)` against `foo`, an odd register of a
pair in a statement the reader refuses).

**Shared files touched**: `bin/repr-asm` (the riscv64 branch of `encode-check`, the verb `relax-check`, their header lines), the
Makefile (`repr-asm-encode-riscv64`, `repr-asm-relax-riscv64`), `test/gate/gate-key-crops-test.bash` (the four new namespaces by name;
it passes: no key moves), LICENSE.md and doc/ARBACE.md (one entry each). New: `test/asm/encode-results-riscv64.edn`,
`divergences-encode-riscv64.edn`, `controls-encode-riscv64.txt`. Not touched: `cells.edn`, `crops.edn` (RVS2 (a)), the table, its
generator, RV1's reader.

**For RV5 (objects).** `enc/assemble-items` gives each item's emitted instructions with their MCInst (`:mc`: the instruction, its
operands by name, an expression operand with its specifier `:spec` and its value as MCValue `:rel`) and the state they were made under
(`:st`: features, pic); `:known` marks the bits left to a fixup. `relax/layout` gives each instruction's offset, final size and word
with resolved in-section targets written. What RV5 still needs: each fixup's kind (getImmOpValue chooses it by the instruction's
format, TSFlags' InstFormat, which the table does not hold yet: a field RV2's generator can add), R_RISCV_RELAX and R_RISCV_ALIGN,
the label differences' relocation pairs, `.riscv.attributes`, e_flags and the mapping symbols, and the 41 object-level errors above.

**Not done.** The vendor extensions (RVS4 (a)); the object-level errors (RV5); the RVV overlap constraints; the Y base; spell
suggestions; the errors' columns and notes; the `-show-encoding` fixup lines; Go's corpus of words both of Go's descriptions agree on
assembled by LLVM's encoder (RV4's cross-check); a gate step (RV9).
## As built: RV4 (2026-12-02; branch `asm-rv4-1202`, from `mac/asm-rv-1202` `153f7cecc`, merged with `7641b73b8` for the cross-check)

RV4 is built for LLVM's side: the decoder made from `asm/riscv64/table.edn`, the canonical printer with aliases, `-M no-aliases`,
`-M numeric` and `-M emit-x8-as-fp`, and the cross-check against Go's riscv64asm. Light lane: stage 0 (`ARBACE_HOST_EXE`), under 1.3
GiB, no lock, nothing fetched; the corpora read from RV1's extraction (`REPR_ASM_SRC`).

**The decoder** (`arbace.asm.riscv64.decode`, after `RISCVDisassembler.cpp` and TableGen's `DecoderEmitter.cpp` and
`InstructionEncoding.cpp`): getInstruction's lengths (16 bits when the low two are not `11`, 32, then 48 for `011111`, the longer
ones refused with their sizes); the `:decoder-ns` tables in `DecoderList16`, `DecoderList32` and `DecoderList48`'s order, a vendor
table tried only when one feature of its group is on (the groups copied from the C++); within a table the matching encodings tried
most specific first (DecoderEmitter's tree puts an encoding with a known bit before one with that bit unknown), a failed predicate
trying the next, a failed operand decoder ending the table (RISC-V has no incomplete decoder). Each operand from its field, else its
tied operand's field, else its constant: the table's runs hold variable bits only, so the six operand types whose field is a
constant or empty (`VMaskCarryInOp`, `VScaleOp`, `rtzarg`, `SP`/`SPMem`, `GPRX1`/`GPRX5`, `immthree`/`immfour`) are a list in the
decoder with their .td values; an operand outside it is the decoder's error. The operand decoders are RISCVDisassembler.cpp's, by
name (the register classes by their enum families, the immediates' sign-extensions, shifts, non-zero and XLEN checks, decodeFRMArg,
the Zcmp lists). The features: `-triple`, `-mattr` (implications both ways), `-mcpu` and updateCZceFeatureImplications.

**The printer** (`arbace.asm.riscv64.print`, after `RISCVInstPrinter.cpp`, AsmWriterEmitter's printAliasInstr and the
CompressPats' uncompressor): with aliases, the compressed instruction uncompressed first (the first pattern in .td order whose
compressed side matches, the pattern's and the uncompressed instruction's predicates holding), then the aliases of priority 1 or more
by priority and .td order, their conditions as AsmWriterEmitter writes them (register, immediate, class, tied operand, features; a
tied operand of the same type skipped; ambiguous aliases dropped), else the instruction's AsmString by its operands' print methods
(the eighteen of RISCVInstPrinter, printVType from RISCVTargetParser.cpp, fli's table). The operands' MCOperandPredicates are C++
the table does not hold: `imm-ok?` reads them from the operand type's name (`uimm10`, `simm6nonzero`, `uimm8_lsb000`,
`XSfmmVTypeOp`, ...), the printer's one assumption (it decides `qc.pcoredump` against `qc.psyscalli 1536`, and `sf.vsettnt` against
`vsetvli`).

**The decode check** (`bin/repr-asm --arch riscv64 decode-check [--record] [dis|enc]`, `arbace.asm.riscv64.decode-check`, 50 s):

| level | cases | met | the rest |
|---|---:|---:|---|
| dis: Disassembler/RISCV's 17 tests, each run's CHECK lines against the decoded and printed output (FileCheck's subset of amd64's check, CHECK-COUNT-N as N CHECKs, --match-full-lines, --cdis's colours, -show-inst's MCInst) | 8,258 (4,083 byte strings) | **8,216** | 42 `:assembler`: the four tests that run `llvm-mc -assemble \| llvm-objdump` (branch-targets*.txt, riscv-mapping-symbols.s), RV3's and RV5's |
| enc: MC/RISCV's stated encodings, each decoded under its run's features and printed under its options against the text the same run states (or, when it states none, the text an llvm-objdump run states in its block) | 10,520 (606 files) | **10,237** | 111 `:fixup`, 107 `:insn`, 24 `:same-bits`, 21 `:option-state`, 15 `:reloc-text`, 5 `:no-text` |

So the exit criterion holds: **every one of Disassembler/RISCV's 4,083 byte strings decodes and prints to its stated texts** (the
survey's 1,565 was a heuristic count; the stream holds 4,083, as RV4's Go side counted too), every CHECK line of the 13 tests that
disassemble met; of MC/RISCV's stated encodings, the standard files' **7,292 of 7,553** and the vendor files' **2,945 of 2,967**
(RVS4 (a): the table covers them, so they are recorded, read and printed only). None fails: no case is a mismatch, a crash, an
unpaired line or a wrong size. The classes (`test/asm/divergences-decode-riscv64.edn`): `:fixup` (by design: the bits a relocation
sets, the object's, RV5), `:insn` (by design: `.insn`'s text is the directive, the bytes decode to the instruction or, for a reserved
or longer format, to nothing), `:same-bits` (by design: `ori zero, t0, -2048` is also prefetch.i's word, and the decoder takes the
more specific encoding as LLVM's does; the test's own CHECK-OBJ says prefetch.i), `:reloc-text` (by design: Xqci's
`%qc.access(...)`), `:no-text` (by design), `:option-state` (deferred: `.option arch`, `rvc`, `exact` change a file's ISA mid-file,
the reader's state, RV3), `:assembler` (deferred, RV3/RV5). Five negative controls (`test/asm/controls-decode-riscv64.txt`: two
tests' bytes against each other's CHECK lines, two files' encodings against each other's texts) fail as they must. Records:
`test/asm/decode-results-riscv64.edn` (623 rows); `bin/repr-asm --arch riscv64 decode` prints any bytes' decoding.

**The cross-check against riscv64asm** (`bin/repr-asm --arch riscv64 decode-cross [--record]`, RVS8 (a)): after merging
`mac/asm-rv-1202` (the Go side, `7641b73b8`), decode-check's 11,557 cases (every byte string; every stated encoding without fixups,
under its file's first run) decoded by both, Go's GNU text compared after goasm's `canon` with Arbace's texts aliased, unaliased and
uncompressed. Agreement is data, recorded in `test/asm/decode-cross-riscv64.edn` with one negative control:

| corpus | agree | both undecoded | vendor | RV32-only | Arbace only | Go only | operands | mnemonic |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| dis (4,083) | 2,920 | 34 | 0 | 0 | 160 | 4 | 960 | 5 |
| enc (7,474) | 2,653 | 15 | 2,192 | 377 | 1,221 | 19 | 846 | 151 |

The disagreements are descriptions, not errors of either side: riscv64asm decodes RV64 with riscv-opcodes' extensions (no vendor
ones, no P, Zfa, Zabha, Zcb, Y: the Arbace-only rows), prints `lui`'s immediate as 32 bits sign-extended (most `:operands`), the
compressed hints and Zcmp/Xqccmp words otherwise (`:mnemonic`), and decodes four `c.*` reserved words LLVM refuses. The cross-check
built `.tmp/rvgo` with `GOMAXPROCS=4 REPR_GO_JOBS=2` (31 s, 1.2 GiB peak).

**The keys** (RVS20 (a)): `arbace/asm/riscv64/{decode,print,decode_check}.ae` are under `arbace_crop_paths`' `arbace/asm/*`, named
in `test/gate/gate-key-crops-test.bash`, which passes. `cells.edn` and `crops.edn` untouched (RVS2 (a)); no gate step (RV9).

**Shared files touched**: `bin/repr-asm` (the verbs `decode` and `decode-check` take `--arch riscv64`, `decode-cross` new; the header),
the Makefile (`repr-asm-decode-riscv64`, `repr-asm-decode-record-riscv64`, `repr-asm-decode-cross-riscv64`),
`test/gate/gate-key-crops-test.bash`. RV4 reuses `arbace.asm.amd64.decode-check`'s stream reader and FileCheck and
`arbace.asm.amd64.check`'s RUN-line readers unchanged.

**Not built**: the llvm-objdump views of MC/RISCV's object runs (the CHECK-OBJ texts are read only where the llvm-mc run states
none: addresses, labels and relocations are RV5's); the decoded instructions as RV1's forms (`(addi (reg x 10) ...)`: the printed
text read back by RV1's reader is a small step left); rv64i's decoder (RV7) held to this one.

## As built: RV5 (2026-12-02; branch `asm-rv5-1202`, from `mac/asm-rv-1202` `efdaf0e0e`)

RV5 is built: riscv64's objects, written by the shared object assembler with RISC-V's part, and their verdict by MC/RISCV's own
CHECK lines over Arbace's views of them, no LLVM tool. Light lane: stage 0 (`ARBACE_HOST_EXE`), nothing fetched (RVS13 (b)), the
check at 2.1 GiB peak (`REPR_ASM_OBJ_MEM`, default 1800MiB), about 7 to 8 minutes with four threads. llvm-mc and llvm-objdump 23.1.6
ran by hand only, on a few samples, as the oracle (the objects byte for byte llvm-mc's, with and without `+c`, `+relax`,
`-riscv-align-rvc=0`, LEB fragments); no check runs them.

**The object interface** (`arbace.asm.riscv64.obj`, RISC-V's `*arch*` of `arbace.asm.obj`; first commit `2aaaa4988`, RV6's input):

- `(assemble-file PATH OPTS)` and `(assemble ITEMS OPTS)` give `{:bytes BYTES}`: an ELF32 (riscv32) or ELF64 (riscv64)
  relocatable object, little-endian, `EM_RISCV`, RELA relocations with zero in-place bits, as `llvm-mc -filetype=obj` writes it,
  read back by `arbace.asm.elf/read-object`; else `{:error MESSAGE :errors [...]}` (`arbace.asm.obj/diagnostics` prints them as
  llvm-mc does) or `{:unsupported CLASS :what TEXT}`.
- OPTS are llvm-mc's options, `(options-of "COMMAND LINE")` reads them: `:rv64` (`-triple`), `:mattr`, `:cpu`, `:abi`
  (`-target-abi`), `:defsym`, `:build-attributes` (`-riscv-add-build-attributes`), `:align-rvc` (`-riscv-align-rvc=0`),
  `:uleb128-reloc` (`-riscv-uleb128-reloc=0`), `:relax-all` (`--mc-relax-all`). Linker relaxation is off unless `+relax`.
- `bin/repr-asm --arch riscv64 object FILE.s OUT.o [LLVM-MC OPTIONS]`, `object-dump OBJ`.

**What an object holds** (each rule after the source named):

- Fixups by getImmOpValue: the specifier's kind, else the instruction's format (RV2's table gains `:format`, TSFlags' InstFormat;
  `.insn`'s formats from the DirectiveInsn classes), adjustFixupValue's fields with its range and alignment errors, getRelocType's
  types, every relocation against its symbol (needsRelocateWithSymbol), `.LpcrelN`/`.Lpcrel_hiN` labels at the AUIPC, `%pcrel_lo`
  resolved from its `%pcrel_hi`'s target when local in the section (evaluateFixup), TLS symbols STT_TLS.
- Linker relaxation: `R_RISCV_RELAX` after each linker-relaxable fixup's relocation (and a new fragment after the instruction,
  MCObjectStreamer), a PC-relative fixup resolved only when nothing linker-relaxable lies between it and its target
  (isPCRelFixupResolved), a difference across a linker-relaxable instruction or an LEB fragment not folded but in a set
  (attemptToFoldSymbolOffsetDifference's slow path) and written as `R_RISCV_ADD*`/`R_RISCV_SUB*`, LEB fragments with
  `R_RISCV_SET_ULEB128`/`SUB_ULEB128` (relaxLEB, its padding), `R_RISCV_ALIGN` with `align - MinNopLen` bytes of NOPs after a
  section's first linker-relaxable instruction (relaxAlign; MinNopLen 2, or 4 without Zca under `-riscv-align-rvc=0`).
- Branch relaxation as relaxInstruction (C.BEQZ/C.BNEZ/C.J/C.JAL to 32 bits, B* and Zibi's BEQI/BNEI to their long forms), none
  under `.option exact`, all at once under `--mc-relax-all`.
- `$d` and `$x<ISA string>` mapping symbols per section (the ISA string RISCVISAInfo::toString's canonical order),
  `.riscv.attributes`, e_flags (RVC from Zca, the float ABI from `-target-abi` or the ISA, RVE, TSO), `.variant_cc`, `.reloc` (the
  standard and vendor names, BFD_RELOC_*), `R_RISCV_VENDOR` with its local symbol before a vendor relocation, `.float`/`.double`,
  the FDE's pc_begin as `R_RISCV_32_PCREL`, `.text`'s alignment 2 with Zca, MCContext's names (`.LtmpN` local labels, `.L0 ` for `.`
  and the frames' labels).

**The verdict** (`arbace.asm.riscv64.objcheck`, `bin/repr-asm --arch riscv64 object-verdict [--record] [--only LIST]`; Makefile
`repr-asm-objverdict-riscv64`): every MC/RISCV `.s` with an llvm-mc `-filetype=obj` RUN line (398 files: the plan's "316" counted
the files that write an object without `not`), each run's object assembled under the run's llvm-mc options (split-file parts on their
own text), the run's CHECK lines held by FileCheck's subset (amd64's, with its variables) to Arbace's view of the object in the
viewer's format: llvm-objdump -d with RV4's decoder and printer (RISCVPrettyPrinter's words and tab stop, the labels SymbolInfoTy's
order picks, `$x<ISA>` regions decoded under that ISA, `$d` regions as `.word`, zero blocks, RISCVMCInstrAnalysis's branch targets
` <sym+0x..>`, inline relocations, `-M no-aliases`, `--no-print-imm-hex`, `--no-show-raw-insn`, `--mattr`), -r, -s, -t,
--section-headers; llvm-readobj -h, -S, -r, --symbols, --sd, -x, -A; llvm-readelf -h, -S, -r, -s, -x; an error run's lines held
to the object assembler's diagnostics (line, column, message).

| group | files | met whole | CHECK lines | met | the rest |
|---|---:|---:|---:|---:|---|
| standard extensions | 307 | **300** | 12,939 | **12,856** | `:view-symbolize-operands` 19, `:mc-dump` 15, `:cfi-relax` 14, `:subsection` 11, `:big-endian` 8, `:view-llvm-dwarfdump` 8, `:unsupported-directive` 8 |
| vendor extensions (RVS4 (a)) | 86 | 68 | 3,362 | 2,823 | `:vendor` 539 |
| Mach-O (`riscv32-apple-macho`) | 5 | 0 | 94 | 0 | `:mach-o` 94 |
| **total** | **398** | **368** | **16,395** | **15,679** | none failing |

So the exit criterion holds for the standard files' objects but seven of them: every CHECK line of 300 is met, and the 83 unmet
lines of the other seven are classed, each a view or a mechanism not built, none a wrong byte: `--symbolize-operands`'s labels;
llvm-mc's `-debug-only=mc-dump` (by design: a debug build's fragment dump, no object view); relaxDwarfCFA's SET6/SUB6 advances and the
FDE range's ADD32/SUB32 under `+relax` (cfi-advance); numbered subsections (`.text 1`, align-after-relax); big-endian triples
(bigendian-data-directives, elf-bigendian); llvm-dwarfdump's frame view; `.prefalign`. The classes are
`test/asm/divergences-objverdict-riscv64.edn`; the record `test/asm/objverdict-results-riscv64.edn` (each file's stated and met lines
and unmet classes; a run is held to it: every file recorded, none meeting fewer lines). Five negative controls
(`test/asm/controls-objverdict-riscv64.txt`: a test's object held to another's CHECK lines: texts, relocations, symbols, alignment,
e_flags) fail as they must.

**RV3's deferred object-level errors**: the 41 rows of `:object-level` (`test/asm/encode-results-riscv64.edn`) are judged by the
verb: each file assembled under its error run, an error of the object assembler at the row's line with the row's message: **41 of
41** met (fixups out of range and misaligned, `expected relocatable expression`, `could not find corresponding %pcrel_hi`, 1- and
2-byte data relocations, `.uleb128 expression is not absolute`, `%pltpcrel`/`%gotpcrel` outside `.word`, an unknown `.reloc` name,
and `.option exact`'s unrelaxed long branches). RV3's class keeps its status in its own record and names the verdict.

**Fixes to RV3 and RV4 the objects found**: the mnemonic aliases `move`, `scall`, `sbreak`, `frsr`, `fssr`, `fmv.s.x`, `fmv.x.s`
(RISCVInstrInfo{,F}.td's MnemonicAlias); `lla rd, imm`'s destination (`dst`); tied matchables ordered by their assembler predicates
(MatchableInfo::operator<'s last rule: `zext.w` with Zba is ADD_UW's alias); `.Lpcrel_hiN`'s counter per assembly; RV4's negative
branch targets printed as 64-bit hexadecimal. RV3's encode check, RV4's decode and relax checks pass unchanged.

**Shared files touched** (each change inert for amd64 and arm64; their object checks and object verdicts pass unchanged):
`arbace/asm/obj.ae` (the `*arch*` hooks `:fold-diff?` with `*in-set*`, `:eval-fixup`, `:fixup-resolved?`, `:sub-types`,
`:reloc-extra`, `:eflags`, `:text-align`, `:llvm-temp-names`, `:fde-pcrel`; a fixup's `:diag`); `arbace/asm/elf.ae` (`:eflags`);
`arbace/asm/arm64/objcheck.ae` (its views' st_other name and a relocation's own name from `*target*`, ELF32's addends and
`readelf -r` columns); `arbace/asm/amd64/decode_check.ae` (FileCheck's POSIX bracket classes); `bin/repr-asm`, the Makefile,
LICENSE.md, doc/ARBACE.md, `test/gate/gate-key-crops-test.bash` (the two new namespaces under `arbace_crop_paths`' `arbace/asm/*`;
it passes, no key moves). Not touched: `cells.edn`, `crops.edn` (RVS2 (a)); no gate step (RV9).

**Not built**: the vendor extensions' objects (Xqci's 48-bit instructions, relocations and long branches, CORE-V's, T-Head's,
SiFive's, SpacemiT's), Mach-O, big-endian objects, subsections, relaxDwarfCFA and the DWARF line table's relaxed advances,
`.prefalign`, llvm-dwarfdump's and `--symbolize-operands`' views, llvm-nm; the verdict is a `--full`-sized check (7 to 8 minutes), not
yet a gate step (RV9 will want its essential subset).

### Proposed (RV5)

Taken provisionally as (a):

- **RVS44 The vendor extensions' objects.** (a) deferred with RVS4 (a), their lines classed `:vendor`; (b) Xqci's relocations and long
  branches now (most of the 539 lines). *Recommended: (a)*.
- **RVS45 The verdict in the gate (RV9).** (a) an essential subset of the standard files (a list, about a minute) and the whole check in
  the full tier; (b) the whole check essential. *Recommended: (a)*.

## As built: RV6 (2026-12-02; branch `asm-rv6-1202`, from `mac/asm-rv-1202` `efdaf0e0e`)

RV6 is built as RVS10 (a) asks: Arbace's static linker relaxes riscv64 code, with lld's semantics read and lld's riscv tests'
CHECK lines as the judge, `--no-relax` beside. Light lane: stage 0 (`ARBACE_HOST_EXE`), under 1.5 GiB, no lock, nothing fetched;
lld's tests extracted from the pinned tarball into the worktree's `.tmp/asm/src` (`REPR_ASM_SRC`). RV5's objects had not landed
when this was written: the development inputs were llvm-mc 23.1.6's objects of the same RUN lines, made by hand
(`bin/repr-asm --arch riscv64 lld-objects DIR`, the oracle tier's), never at check time.

**The linker** (`arbace.asm.riscv64.link` over `arbace.asm.link`, after lld 23.1.5's `Arch/RISCV.cpp`, `InputSection.cpp`,
`Relocations.cpp`, `Writer.cpp`, `LinkerScript.cpp`, `ScriptParser.cpp`, `OutputSections.cpp`): `arbace.asm.link` gains the riscv64
target (image base 0x10000, 4 KiB pages, zero fill; RISC-V's `.sdata`/`.sbss` rank, the GOT's header entry and postScanRelocations'
order, `_GLOBAL_OFFSET_TABLE_` at `.got`, `__global_pointer$` at `.sdata`+0x800, TLS variant I without a gap, e_flags merged with
calcEFlags' errors) and the options lld's tests use: `--defsym` (symbols and numbers added and subtracted), `-Ttext`/`--section-start`,
`-e` (a name or an address), `--undefined`, `-z now`, `-z max-page-size=`, `-z separate-code`, `--gc-sections` (MarkLive's roots and
the relocations' targets), `--wrap`, `--emit-relocs` (each output section's `.rela` with the relaxed relocations at their addresses,
the output's section symbols, addSectionSymbols' order), a linker script's subset (SECTIONS with output sections, their addresses,
input section descriptions and assignments, assignments outside; expressions of numbers, symbols, `.`, + - * /; orphans by rank; no
headers' segment, as lld's allocateHeaders decides), and `-r` (`link-relocatable`: the inputs by name, the relocations renumbered, a
section symbol's addend moved, RISCV::synthesizeAlign's NOPs and R_RISCV_ALIGN after a section with R_RISCV_RELAX, the NOP filler,
c.nop with RVC). RISC-V's relocate is `apply!`: every standard relocation of a static link (the branches and jumps with lld's range and
alignment errors, gathered and all reported as lld does, located `FILE:(SECTION+0xOFF)` or `(function F: ...)`; `%pcrel_lo` through
its `%pcrel_hi` at the label, getPCRelHi20's errors; the ADD/SUB/SET pairs and SET/SUB_ULEB128; GOT, TLS IE, TLS GD's constant pair, LE;
TLSDESC to local exec in place), `.riscv.attributes` merged (mergeAttributesSection: stack_align, unaligned_access, arch through
RISCVISAInfo's parse, implications from the table and canonical order, atomic_abi's rules, the deprecated and unknown tags kept when
equal, DenseMap's order of the tags, `invalid tag` warnings) with its PT_RISCV_ATTRIBUTES.

**The relaxation** is lld's: the objects laid out by `arbace.asm.link` (`:probe`), each executable section's relocations relaxed against
that layout (relax: R_RISCV_ALIGN's padding to the real alignment; with R_RISCV_RELAX, call to `jal`/`c.j`, `lui`+`addi`/load/store of a
12-bit or gp-relative (`--relax-gp`) address to the second instruction alone, local exec's `lui` and `add` removed and its `addi` on
`tp`, TLSDESC's four instructions to local exec's one or two), the anchored symbols' values and sizes moved as the pass goes, laid out
again, until no delta changes (a call's removal may only shrink from pass 4, lld's guard against oscillation; 30 passes the limit);
then finalizeRelax: the bytes deleted, a NOP cut by an alignment rewritten, the short forms written, the relocations moved by the
deltas before them and retyped. `--no-relax` drops R_RISCV_RELAX and R_RISCV_TPREL_ADD as lld's scan does; the alignment still shrinks.

**The views** (`arbace.asm.riscv64.linkview`, Arbace's readers only: `arbace.asm.elf`'s reader, RV4's decoder and printer):
llvm-objdump `-d` (the symbols as SymbolInfoTy sorts them, the label shown, the `$x<ISA>` mapping symbols' features over the arch
attribute and RVC, RISCVPrettyPrinter's columns, skippable zeros, the branch target's symbol with RISCVMCInstrAnalysis' auipc state,
`-r`'s relocations under the instruction), `-t`, `-h`, `-s`, `--no-show-raw-insn`, `-M no-aliases`, `--section`; llvm-readelf `-h`,
`-S`, `-l` (with the section to segment mapping), `-s`, `-r`, `-x`, `--arch-specific`; llvm-readobj `-r`, `--arch-specific`;
llvm-nm. An option a view does not take classes its lines (`:view-readelf-n`, `:view-readobj-option`) rather than printing nothing.
(The printer's branch target became an unsigned address: `jal 0xfffffffffff11124`, as llvm-objdump prints it.)

**The check** (`bin/repr-asm --arch riscv64 lld-check [--record] [--only NAME,...]`, `arbace.asm.riscv64.lldcheck`, 25 s, under 1.5
GiB; Makefile `repr-asm-lld-riscv64`): each test's RUN lines run as lit runs them in a directory of its own (rm, mkdir, cd,
split-file, echo, count, not, pipes, `2>&1`, `>`), llvm-mc by Arbace's assembler (RV5's `arbace.asm.riscv64.obj/assemble-file` with its
`options-of`; with `REPR_ASM_LLD_OBJS`, by hand only, llvm-mc's objects), ld.lld by Arbace's linker, the views by `linkview`, FileCheck
by amd64's subset (string and numeric variables, `-D`, `--implicit-check-not`, `-COUNT-N`, `[[#%x,]]`). A command that cannot run
classes the lines its output reaches (the class of the first: `:rv32` for riscv32's objects, RVS16 (a); `:ld-shared`, ...). RV6's own
test `test/asm/lld-riscv64/p4.s` is the probe P4 with its verdicts stated: **26 bytes of `.text` relaxed (the call one `jal`), 30
with `--no-relax`**, and the code of both. Four negative controls (`test/asm/controls-lld-riscv64.txt`): two tests' runs judged by
each other's CHECK lines, two relaxation tests linked with `--no-relax` and judged by their own; each fails as it must.

On llvm-mc's objects (by hand, the development record `test/asm/lld-dev-results-riscv64.edn`, which `lld-check` holds when
`REPR_ASM_LLD_OBJS` is set): **812 of 1,527 CHECK lines met, none failing**, 19 tests met whole
(riscv-attributes-place, riscv-attributes (296 lines), riscv-call, riscv-flags, riscv-hi20-lo12, riscv-pcrel-hilo, its two error
tests, riscv-relax-align, riscv-relax-align-rvc, riscv-relax-call-intra-sec, riscv-relax-call-stress (the oscillation guard),
riscv-relax-emit-relocs, riscv-relax-hi20-lo12 (gp relaxation), riscv-relax-synthetic-in-text, riscv-relax-wrap, riscv-reloc-plt32,
riscv-split-stack, and P4) and three more whole on their RV64 runs (riscv-branch, riscv-jal, riscv-reloc-rvc: their other lines are
RV32's). The rest by class (`test/asm/divergences-lld-riscv64.edn`):

| class | lines | status | what |
|---|---:|---|---|
| `:ld-shared` | 593 | deferred | `-shared`, `-pie`, a `.so` input: dynamic linking (PLT, `.dynamic`, `.dynsym`, dynamic relocations, TLS through `__tls_get_addr`, TLSDESC to IE) is not built |
| `:rv32` | 44 | by design | riscv32's runs (RVS16 (a): AOT is RV64's; lines shared with riscv64 runs count once, met there) |
| `:view-readobj-option` | 30 | deferred | llvm-readobj's `-x` and `-d` (riscv-reloc-leb128, whose links are `-shared` too) |
| `:ld-z-zicfi`, `:ld-gnu-property` | 19, 4 | deferred | Zicfilp/Zicfiss's GNU properties not merged (the linker refuses an input with `.note.gnu.property`) |
| `:ld-crel` | 12 | deferred | `llvm-mc --crel`'s SHT_CREL: the ELF reader does not decode it |
| `:ld-ifunc` | 11 | deferred | STT_GNU_IFUNC (the IPLT, R_RISCV_IRELATIVE) |
| `:ld-binary` | 2 | deferred | `-b binary` |

So RV6's exit criterion holds for what a static linker with relaxation states (every relaxation test that does not need a shared
object: align, align-rvc, call-intra-sec, call-stress, emit-relocs, hi20-lo12, synthetic-in-text, wrap, the TLSDESC to local exec
runs of riscv-tlsdesc-relax), and **not for lld's 53 tests whole**: 593 lines wait for dynamic linking, the largest piece left.

**On Arbace's own objects** (RV5 merged at `0e8956dfd`; the record `test/asm/lld-results-riscv64.edn`, `lld-check` without
`REPR_ASM_LLD_OBJS`): **663 of 1,527 CHECK lines met, none failing**, 17 tests met whole (those of the development record but
riscv-attributes and riscv-attributes-place, whose sources RV5 refuses, with P4), the four controls failing as they must. Against
the development record: riscv-attributes 227 of 296 (69 `:mc-section-type`: RV5 refuses `.section NAME,"",@0x70000003`, the
hand-written attributes; the other 227 met once the arch merge added updateImplication's conditional Zcd, which RV5's arch string
omits and llvm-mc's carried), the TLSDESC and TLS GD tests' static runs (`:mc-directive` 82: RV5 refuses `.tbss`), riscv-tls-ld's
five GOT lines (`:mc-la-got`: RV5 writes `la` as `lla`, llvm-mc through the GOT), and riscv-relocatable-align's CREL run met (RV5
writes RELA for `--crel`, so `:ld-crel` has no lines here). Two faults of the check found on RV5's objects were fixed: llvm-mc's input
was taken from the wrong word after a valued option (`--defsym PAD=0`), and llvm-objdump's branch target in a relocatable object
looked beyond the instruction's own section.

**Not done**: dynamic linking (`:ld-shared`); IFUNC; CREL; Zicfilp/Zicfiss properties; `-b binary`; RV32's ELF32
output (by design); a linker script beyond the subset; the relocations of non-allocated sections (`.debug_*`'s ULEB128 pairs); every
eval program linked with and without relaxation (RV7's differential, §5.3).

## Decided 2026-12-02: parked at RV6, and what the row's 100% leaves out

The user's decisions after RV6 (doc/JOURNAL.md, "RISC-V parked at RV6"), each as recommended:
- lld's CHECK lines that need dynamic linking (`-shared`, `-pie`, `.so` inputs; 593 lines) are not applicable (`:na`). The crop's
  linker is static.
- Vendor extensions are read and printed only (RVS4 (a)). Their object cases (539 lines) are not recorded.
- Mach-O (94 lines) and lld's RV32 runs (44 lines) are not applicable (RVS16 (a)).
- The crop is paused after RV6. RV7, RV8 and RV9, with RVS12 (a)'s torture packs, follow the goal and the Ghidra demo.

When the line resumes, apply the `:na` marks in the records. Estimate to 100/100/100: RV7 (5-9 working days), RV8 (4-7), RV9
(2-3), RV5's and RV6's remaining gaps (about 1). That is 2-4 calendar days of agents.

## As built: RV7, the synthetic programs (2026-12-07; branch rv7-synth, from mac/asm-rv-1207 df0101ed3)

§7.3's first bullet is built: a seeded, self-checking generator of RV64GC programs, a64i's `test/asm/a64i/gen.ae` shape, every
expectation computed by the generator, every verdict the program's own exit status. Light lane: stage 0 (`ARBACE_HOST_EXE`), no
emulator, no host toolchain, about 1.3 GiB peak; merged with `mac/rv7-core` (5cb572bfd) and `mac/rv7-fp` (9ded09ff8) for the runs.

**The generator** (`test/asm/rv64i/gen.ae`, namespace `asm.rv64i-gen`, seed `0x52563634`): 19 programs, 3,571 cases (1,849
integer, 1,722 floating point), at most 250 a program so a case number never wraps to an exit status of 0. Each program is RISC-V
assembly with no libc: `_start`, the cases, `ecall` 93 with 0; each case loads its operands with `li`, runs the instruction under
test, sets a0 to the result and a1 to its expectation (a2 and a3 to fflags and their expectation; 0 and 0 for the integer
families), t0 to the case's number, and calls `check`, which exits with t0 on a difference. The families:

| program | cases | what |
|---|---:|---|
| synth-int-alu | 220 | add sub sll srl sra slt sltu xor or and; rd = rs1, rs1 = rs2, rd = x0 (discarded), rs1 = x0 |
| synth-int-imm | 210 | addi slti sltiu xori ori andi slli srli srai; neg not seqz snez sltz sgtz zext.b mv |
| synth-int-w | 210 | addw subw sllw srlw sraw addiw slliw srliw sraiw negw sext.w |
| synth-branch | 202 | beq bne blt bge bltu bgeu, bgt ble bgtu bleu, beqz bnez bltz bgez blez bgtz, taken and not; backward loops |
| synth-jump | 56 | lui, auipc (against the label's absolute address by lui/addi), jal (the skipped instructions not run), jalr with positive and negative offsets, an odd target, rd = rs1, c.jalr |
| synth-mem | 200 | lb lh lw ld lbu lhu lwu sb sh sw sd at positive and negative offsets, over a 64-byte memory model |
| synth-m | 247 | mul mulh mulhsu mulhu div divu rem remu mulw divw divuw remw remuw; division by zero, the overflows (64 and 32 bits) |
| synth-a | 144 | lr/sc in one thread: an SC with no reservation fails (1), lr then sc succeeds (0) and stores, a second SC fails, lr.w/sc.w on each word (lr.w sign-extends, sc.w writes 32 bits), an SC outside the reservation set fails (another page), an SC after a later LR elsewhere fails; every AMO (swap add xor and or min max minu maxu) .w and .d with aq/rl and rd = x0: the old value and memory's |
| synth-c | 131 | the compressed forms the encoder makes with C on (and some written as c.*): the header names the 36 compressed instructions the program must hold |
| synth-csr | 229 | csrrw csrrs csrrc csrrwi csrrsi csrrci over fflags, frm and fcsr (the masks, the views of one register), fscsr fsrm fsflags frcsr frrm frflags fsrmi fsflagsi |
| synth-fs-rne, synth-fd-rne | 216 each | fadd fsub fmul fdiv fsqrt fmadd fmsub fnmsub fnmadd in RNE (by the rm field, frm set to another mode first, or by frm and `dyn`): result and flags |
| synth-fs-rm, synth-fd-rm | 216 each | the same in RTZ, RDN, RUP and RMM |
| synth-fs-cvt, synth-fd-cvt, synth-fd-cvt-2 | 240, 250, 66 | fcvt.{w,wu,l,lu}.{s,d} (Table 11.4's saturation, -0.5 to an unsigned, NaN and infinities) and fcvt.{s,d}.{w,wu,l,lu} in all five modes; fcvt.s.d in all five, fcvt.d.s |
| synth-fs-misc, synth-fd-misc | 163, 139 | fmin fmax (-0 < +0, one NaN, two NaNs, sNaN), feq flt fle (quiet and signaling), fclass of every class, fsgnj[nx], fmv fneg fabs; S: fmv.w.x boxes, fmv.x.w sign-extends the low word, an unboxed operand is the canonical NaN (fadd.s, fsgnj.s, fclass.s, the compares, fcvt.d.s, fcvt.w.s), flw boxes, fsw stores the low word; D: fmv.d.x/fmv.x.d with payloads, fsd/fld, fadd.s of a double's register |

The model is exact: integers in 64-bit two's complement; floating point as rationals of BigIntegers, rounded by `round-rat`
under the five modes with RISC-V's rules (tininess after rounding: the value rounded to the format's precision with an unbounded
exponent below 2^emin; UF only when tiny and inexact; the canonical NaN for every NaN result; overflow's result by the mode;
the exact zero's sign, -0 under RDN; fma's invalid for inf*0 even with a quiet addend; minimumNumber/maximumNumber; the
saturations). `fsqrt` takes the integer square root of the scaled significand with the remainder's sticky bit (at least fb + 8
bits, so it rounds as the irrational root does). The host's double operations decide nothing.

**The model's judges** (`audit`, run by the generator before it writes: a fault stops it): 85 hand-derived known answers (the
fmul (1+2^-23) x max-subnormal case that rounds to the minimum normal with NX alone, where a before-rounding machine adds UF; the
ties to even and away; overflow per mode; tiny exact results; Table 11.4's corners; fcvt.s.d's 2^-150 to 0 or the minimum
subnormal with UF|NX; fmin/fmax's zeros and NaNs; the compares' NV); the M model against BigInteger arithmetic written again
(4,000 pairs); each of the 1,606 audited FP cases against the host's IEEE result in RNE (+ - * / sqrt, D's fma, the conversions;
S's fma excepted: double rounding) and, in every mode, against its bracket (the result is the mode's neighbour of the exact
value, found by stepping the result's bits, and NX holds exactly when the two differ; fsqrt by squares). One fault was found and
it was the known answer's (fmadd (1+u)^2-1 needs 25 bits).

**The static proofs** (`test/asm/rv64i/synth_check.ae`): each program assembled by RV5's object assembler (`-triple=riscv64
-mattr=+m,+a,+f,+d,+c`, no linker relaxation) and linked by RV6's linker; the executable's `.text` decoded by RV4's decoder, none
undecodable, (1) the decoded sequence equal to the instructions RV3's encoder emits for the source (MCInst names, sizes, the bits
no fixup sets: no branch was relaxed), (2) each decoded instruction printed with `-M no-aliases` and assembled again under
`.option exact` to the same bytes, (3) synth-c's 36 compressed instructions present; the source read in `:full` and printed back
byte for byte (repr/asm's `check-one`: ok). **All 19 programs hold** (3,518 to 19,460 bytes of `.text`; 97 s, 1.3 GiB).

**The entry point** `test/asm/rv64i/synth.bash DIR [--record] [--no-build] [--run [--only NAME,...]]` (`bin/rv64i synth` is the
main session's to wire): the programs written and their digests held to `test/asm/rv64i/synth-digests.edn` (`--record`), the
model's audit, the static proofs, the controls; `--run` runs each program on rv64i in both routes, AOT (the proven executable's
bytes decoded, `bin/rv64i run EXE`) and eval (the forms laid out by `bin/rv64i eval-build` and lowered, `bin/rv64i run --forms`),
a failure reported with the case's description, a panic or an exit over 250 as no verdict.

**The controls** (`test/asm/controls-rv64i-synth.txt`, each fails as it must): a wrong digest (synth-a's); an altered known answer
(the model's audit faults); synth-jump's executable with one register field changed (the decode proof: `LUI 7924e4b7`, want
`7924e5b7`); synth-jump's forms printed against synth-c's text (differ); with `--run`, synth-int-alu with case 5's expectation
off by one, which rv64i ends with exit 5 on both routes.

**On rv64i** (merged `mac/rv7-core` fbff432ee and `mac/rv7-fp` f0c7822f0): **all 19 programs pass on both routes, 38 runs, 3,571
cases a route, none failing**, and the control exits 5 on both routes. rv7-fp's arithmetic (`go/arbace/rv64i/fp.ae`, written
apart from this model) agrees with the generator's on every one of the 1,722 FP cases: results, NaN-boxing and flags, in every
rounding mode. (Before rv7-fp's arithmetic reached rv64i, at rv7-core 5cb572bfd, the 10 non-FP programs passed on both routes and
the 9 FP programs stopped at `fp.go`'s stubs.) No rv64i fault was found.

### Proposed (RV7, the synthetic programs)

- **RVS58 The synthetic programs in the gate (RV9).** (a) all 19 programs, both routes, in the crop's essential step (about 2
  minutes of runs after the 2-minute build and proofs, under 1.5 GiB) with the digests and controls; (b) the integer programs and
  every fourth FP case essential, everything in the full tier. *Recommended: (a)*: the whole check is light.
- **RVS59 The SC's failure code and the reservation set.** synth-a holds a failed SC's rd to 1 (the ISA's only defined failure
  code) and requires an SC to another page to fail (a reservation set no larger than a page: a choice, the ISA allows larger).
  (a) keep both as stated, rv64i's reservation being its LR's bytes; (b) hold rd to non-zero and drop the other-page case.
  *Recommended: (a)*.
- **RVS60 A second machine judge of the FP model.** The model's judges are its known answers, the host's RNE and the brackets;
  the directed modes' flags rest on the model and the hand-derived answers alone. (a) as built; (b) with RV12's approval, the
  programs' runs on qemu-riscv64/Spike recorded in the oracle tier. *Recommended: (a) now, (b) with RV12*.
- **RVS61 The relaxation differential (§5.3).** (a) each program also assembled with `+relax` and linked with and without
  relaxation (its `lla`s relaxable), the three executables' verdicts equal; (b) leave it to the torture packs. *Recommended: (a)*,
  a small addition to `synth_check.ae`.

## As built: RV7, floating point (2026-12-07; branch rv7-fp, from mac/asm-rv-1207 df0101ed3)

rv64i's F and D arithmetic, on the interface rv7-core's skeleton fixed (`go/arbace/rv64i/fp.ae`'s header; `fpexec.ae` unboxes,
resolves the rounding mode, raises SIGILL for a reserved one, boxes the results and accrues the flags). Merged with `mac/rv7-core`
at `e0c7d2d57` (the skeleton) and `5cb572bfd` (both routes running).

- **`go/arbace/rv64i/fp.ae`** (632 lines; written as Go and converted by repr/go's native reader, `--goos linux --goarch amd64`,
  40 s, `REPR_GO_JOBS=1`; `fmtS fmtD fpHalf` added to the package header's `:init-order`): FAdd, FSub, FMul, FDiv, FSqrt, FMAdd,
  FMSub, FNMSub, FNMAdd, FMin, FMax, FEq, FLt, FLe, FClass, the eight conversions to an integer, the eight from one, FCvtSD and
  FCvtDS, each 32 and 64; the skeleton's Box32, Unbox32, NaN32, NaN64, the Flag constants and the sign injections kept as they were.
  The rules, from the ISA manual's F and D chapters: every NaN result the canonical NaN (no payload); RNE, RTZ, RDN, RUP and RMM;
  tininess after rounding (the exact value rounded to the format's precision with an unbounded exponent lies strictly between
  -2^emin and 2^emin), UF only when tiny and inexact, no flush to zero; overflow to infinity or the largest finite by the mode; an
  exact zero sum +0, -0 rounding down; one rounding for the fused operations, and NV for infinity times zero even when the addend
  is a quiet NaN; fmin and fmax as minimumNumber and maximumNumber (-0 < +0, one NaN gives the other operand, NV for a signalling
  one); feq quiet, flt and fle signalling; the conversions saturated with NV (a NaN and +inf the largest, -inf the least), NX in
  range when inexact, a 32-bit result sign-extended (WU's too). The technique is a64i's (`go/arbace/a64i/fp.ae`): exact values as
  math/big floats at 3,328 bits, rounded once by `big.Float`'s modes with the subnormal range by integer rounding; the quotient and
  the root are integer division and integer square root with a sticky bit (exact, and cheaper than a 3,328-bit quotient). No host
  floating-point arithmetic. The differences from a64i: the default NaN always, no FPCR.FZ, tininess after rounding, RMM, the
  2019 fmin/fmax. Speed: about 1.3 µs an operation on this host (647,216 vectors in 0.83 s).
- **The reference, `test/asm/rv64i-fp/ref/main.go`** (fpref, plain Go, built by TamaGo's go): written independently of fp.ae, every
  value a `big.Rat`, every rounding integer arithmetic on the value scaled to an integer (floor and the rest's class: exact, below
  a half, a half, above), the root decided by squaring the half point, never `big.Float` and never the host's floating point; the
  special cases written again from the manual. Its vectors (`OP RM A B C RESULT FLAGS`, singles as the 64-bit registers that hold
  them, one in sixteen not properly boxed) cover 58 operations: for each operation and mode a pool of specials and boundaries
  (zeros, the least and largest subnormals, the least normal, the largest finite, 1 and its neighbours, quiet NaNs with and without
  a payload, signalling NaNs, the conversions' limits 2^31, 2^32, 2^63, 2^64 and their neighbours and halves), crafted cases
  (products and fused sums at 2^emin less and more than the unbounded and the subnormal spacings: tiny after rounding or not by the
  mode; overflow by a hair; exact cancellations; the invalid product with a quiet NaN addend; signed zeros, NaNs and infinities in
  both orders), then 400 random ones (random bits, values near 1, 2^31, 2^63, the subnormals, the largest, values of few bits for
  ties). 122,016 vectors at the seed 20261207: 51,530 raise NX, 2,840 UF, 4,339 OF, 176 DZ, 18,387 NV.
- **`bin/rv64i fp-check [--record] [--no-programs]`** (`test/asm/rv64i-fp/check.bash`): fpref built and run; the driver
  `test/asm/rv64i-fp/go/arbace/rv64ifp` (Go forms, printed by repr/go with `go/arbace/{crt,emu,rv64i}` and built by TamaGo's go)
  runs every vector through fp.ae's functions as fpexec.ae calls them; the vectors' digest and counts held to
  `test/asm/rv64i-fp/results.edn`; the generated programs current; the programs on both routes. **122,016 of 122,016 vectors met.**
  Controls: one vector's expected result altered and one's flags (`-control result|flag`), each failing with 1 vector differing.
  Mutations of fp.ae tried by hand during development (on the vector sets of the time, 102,816 and 122,016), each caught: tininess before rounding (132 vectors), RMM as RNE (71), no NaN-boxing (4,567),
  -0 and +0 equal in fmin (7), feq signalling on a quiet NaN (365), an exact zero sum +0 under RDN (231), no NV for the invalid
  product with a quiet NaN addend (685), no sign extension of a 32-bit conversion (2,971), the quotient's sticky bit lost (1), a
  quotient too short (1,708). About 15 s with `--no-programs`, 40 s with them, under 1 GiB.
- **The programs, `test/asm/rv64i/fp-*.s`** (self-checking, the exit status the verdict, assembled and linked by Arbace's riscv64
  assembler and linker through `bin/rv64i eval-build`): seven written by `fpref -asm GROUP` (one in twelve of the vectors and each
  loop's last few, a loop an operation and static mode plus a DYN loop whose frm comes from the vector; fflags cleared before and
  read after each instruction): `fp-arith-s`, `fp-arith-d`, `fp-fma-s`, `fp-fma-d`, `fp-cmp` (fmin, fmax, the compares, fclass,
  the sign injections, the moves), `fp-cvt-int`, `fp-cvt-fp` (5,896 vectors in 238 loops, 566 KB); four by hand: `fp-csr` (fflags
  accrued and swapped, frm, fcsr's view, fsrmi and fsflagsi, csrs and csrc on fflags, DYN against a static rm, feq quiet and flt
  and fle signalling, fcsr's reserved bits reading zero), `fp-box` (flw and fmv.w.x boxing, fsw and fmv.x.w taking the low half,
  an unboxed operand as the canonical NaN through fadd.s, fclass.s, fsgnjn.s, fcvt.d.s, fmin.s, feq.s, fld and fsd), and the two
  illegal rounding modes (`fp-rm-dyn-illegal`: frm 5 written and read back, a static rm running under it, then DYN: SIGILL;
  `fp-rm-static-illegal`: rm 101 as a `.word`: SIGILL). **All 11 by their verdicts on both routes (22 runs)**; forms-check equal
  over them (fp-csr 153 of 153, fp-arith-d 706 of 706). Two control programs, made by fp-check from fp-cvt-int (a vector's flags
  31) and fp-fma-s (a result's low bit flipped), fail on both routes (exits 12 and 8, their loops).
- **Keys**: nothing outside `go/arbace/rv64i/` (a crop path since rv7-core) and `test/`; no key moves. No gate step yet (RV9).

### Proposed (RV7, floating point)

- **RVS50 The FP check in the gate (at RV9).** (a) `bin/rv64i fp-check --no-programs` in `rv64i-essential` (15 s; the programs run
  by `bin/rv64i check` with the others), the whole `fp-check` in `rv64i-check`; (b) the whole `fp-check` in the essential step (40
  s). *Recommended: (a)*: the programs are rv64i check's cases; the vectors are the cheap, broad part.
- **RVS51 A second reference.** (a) as built: fpref, Arbace's own exact reference (rationals and integer rounding), the verdicts
  the manual's, no outside oracle; (b) also Berkeley TestFloat's generated cases (BSD-3, `testfloat_gen` with `-tininessafter`)
  as a pinned pack in the oracle tier. *Recommended: (a)* now, (b) only if RV8's Go programs find an FP disagreement fpref missed.
- **RVS52 Speed.** (a) as built: math/big for every operation (about 1.3 µs); (b) a soft-float fast path on uint64 significands
  for normal operands at RNE, math/big for the rest, the self-check over both. *Recommended: (a)* until RV8 measures Go programs
  FP-bound on rv64i.
- **RVS53 The generated programs.** (a) as built: committed (566 KB), fp-check requiring them equal to what fpref writes now; (b)
  written into `.tmp/` at check time. *Recommended: (a)*: the programs are readable inputs of rv64i's check and of RV8's coverage,
  and their equality check keeps them in step with the reference.

## As built: RV5 and RV6 closed (2026-12-07; branch `rv56-close`, from `mac/asm-rv-1207` `df0101ed3`)

The 2026-12-02 decisions are applied to the records by their writers, and RV5's and RV6's gaps are closed but seven mechanisms,
each classed with its reason and a proposal below. Light lane: stage 0 (`ARBACE_HOST_EXE`), every run under 2.2 GiB, no LLVM tool,
the corpora extracted from their pins into the worktree's `.tmp/asm/src` (the main checkout's extraction lacked lld's tests although
its stamp was current: `REPR_ASM_SRC` names the worktree's).

**The decisions in the records.** The classes carry kinds: `test/asm/divergences-lld-riscv64.edn` moves from `:status` to `:kind`
(test/goi/divergences.edn's format), `:ld-shared` and `:rv32` `:na`; `test/asm/divergences-objverdict-riscv64.edn`'s `:mach-o` `:na`,
`:vendor` `:na` and never recorded: `arbace.asm.riscv64.objcheck/file-row` leaves a vendor extension's unmet lines out of the row
(the run prints how many), so the record states 15,856 lines, not 16,395. Each judge prints the sum by kind, `STATED = met + n/a + by
design + deferred`, and says when it does not add up.

| check | CHECK lines | met | n/a | by design | deferred | applicable met |
|---|---:|---:|---:|---:|---:|---:|
| lld-check (`lld-results-riscv64.edn`) | 1,527 | **882** (663 before) | 634 (`:ld-shared` 593, `:rv32` 41) | 0 | 11 (`:ld-ifunc`) | 882 of 893 |
| object-verdict (`objverdict-results-riscv64.edn`) | 15,856 (+539 vendor, not recorded) | **15,706** (15,679 before) | 94 (`:mach-o`) | 15 (`:mc-dump`) | 41 | 15,706 of 15,762 |
| encode-check reject (`encode-results-riscv64.edn`) | 3,735 | **3,716** (3,675 before) | | | 19 (RV3's other classes) | |

`:rv32` holds 41 lines, not the survey's 44: three of RV32's lines are met by the riscv64 runs of the same FileCheck now that the
Zicfilp/Zicfiss tests link (a line several runs judge counts once). 16,395 = 15,856 recorded + 539 vendor; 1,527 = 882 + 634 + 11.

**RV6's closing** (`arbace.asm.riscv64.link`, `linkview`, RV5's `obj`; lld 23.1.5's `Driver.cpp`, `InputFiles.cpp`,
`SyntheticSections.cpp`, `Writer.cpp` read for each):
- RV5 assembles `.tbss`, `.tdata`, `.rodata` (ELFAsmParser's shorthands) and a section type by number (`@0x70000003`): the TLS tests'
  static runs and the hand-written attribute tests now link (`:mc-directive` 82 and `:mc-section-type` 73 lines met).
- `llvm-mc -position-independent` (MCObjectFileInfo's PIC): `la` goes through the GOT as RISCVAsmParser's IsPicEnabled says
  (`:mc-la-got`'s 5 lines met; MC/RISCV's option-pic, option-nopic and rvi-pseudos unchanged).
- `.reloc`'s relocations merge with a section's own by offset (`:reloc-directives-merged`, as x86-64's and AArch64's): MC/RISCV's
  reloc-directive and custom_reloc unchanged, riscv-reloc-leb128's object as llvm-mc writes it.
- `-b binary` (BinaryFile::parse: `.data`, `_binary_NAME_start/_end/_size`), `llvm-readobj -h` and `-x`.
- GNU properties (readSecurityNotes for RISC-V): each input's `.note.gnu.property` read (GNU_PROPERTY_RISCV_FEATURE_1_AND), a file
  with both landing-pad kinds an error, `-z zicfilp=`/`zicfiss=` policies and the three `-report=` options with lld's words, the
  AND then the policies, the inputs' notes dropped and the output's own note (GnuPropertySection) added with PT_GNU_PROPERTY before
  PT_GNU_STACK and a PT_NOTE after it (arbace.asm.link, RISC-V only: inert for amd64 and arm64); `llvm-readelf -n`
  (`:ld-z-zicfi` 19 and `:ld-gnu-property` 4 lines met).

**RV5's closing** (`arbace.asm.riscv64.objcheck`): `llvm-objdump --symbolize-operands` (collectLocalBranchTargets: a region's
branch targets in it named L0, L1, ... in address order, a label line before each, the label or symbol in place of the address;
symbolize-operands.s 20 of 20) and `llvm-dwarfdump --debug-frame` (arm64's call frame view with RISC-V's CallFrameString, its
X registers and resolveRISCV's relocations; cfi-advance's 8 lines met). RV3's 41 `:object-level` rows are now the encode check's
own: `encode-check` judges each by the object assembler's diagnostics (`objcheck/rv3-object-judge`, the old verb kept by hand),
with a control (`_control/object-message`: the first row held to another file's message must go unmet); `object-verdict` no longer
runs them. `object-verdict --only LIST` is judged on what it ran (`--partial`), for RV9's essential list
`test/asm/essential-objverdict-riscv64.txt` (19 files, the controls' among them; 79 s).

**Left, each classed** (proposals RVS71-RVS73): `:ld-ifunc` (11, riscv-relax-call2's static run: the IPLT), `:cfi-relax` (14:
relaxDwarfCFA's SET/SUB pairs under +relax), `:subsection` (11: `.text 1`), `:big-endian` (8: riscv32be/riscv64be),
`:unsupported-directive` (8: `.prefalign`, LLVM 23's preferred function alignment); `:mc-dump` (15) by design. The development record
`test/asm/lld-dev-results-riscv64.edn` (2026-12-02, llvm-mc's objects, by hand) is not re-recorded: its classes that the check no
longer gives stay in the classes file, marked as its.

**Every check run, with its controls:** `lld-check` (31 s, the four controls failing, the record holds), `object-verdict` whole (8
min, 2.1 GiB, the five controls failing, recorded) and `--only` the essential list, `encode-check` (18 s, six controls failing,
recorded). Shared files: `arbace/asm/link.ae` (RISC-V's notes and PT_GNU_PROPERTY under `riscv?`), nothing of `arbace/asm/obj.ae`
(RV5's changes are in RISC-V's hooks): amd64's and arm64's checks not rerun, nothing of theirs reads what changed.

**RV9's gate steps, drafted** in `test/gate/crops/asm.edn` (not spliced, RVS2 (a)): the group `:rvgo`; `asm-riscv64-essential`
(round trip, encode-check, relax-check, the essential object verdict, lld-check, go-encode-check, go-std-check; `:mem-gib 2`, about
4 minutes), and in `--full` `asm-riscv64-decode` (decode-check, decode-cross, go-decode-check), `asm-riscv64-objverdict` (whole,
`:mem-gib 3`), `asm-riscv64-table`; each check with its controls (inline ones waived with their reason); `:crops :asm-riscv64`.
`gate.crops check` takes a table, not a fragment: spliced (`gate.crops splice`) into a scratch copy of `test/gate/steps.edn` with
`:asm-riscv64` among `:new-crops` (share 0.5, `:crops 12.0`), it finds 0 problems, and 1 when a riscv64 step's control is taken
out. rv64i's steps (RV7, RV8) are their line's to add.

### Proposed (RV5 and RV6 closed)

- **RVS70 The riscv64 essential step's length.** It measures about 4 minutes, above the crops' `:chain-s 120`. (a) as drafted, with
  `:chain-s-by {:asm-riscv64 240}`; (b) go-std-check and lld-check moved to a `--full` step `asm-riscv64-link` (essential about 2.5
  minutes); (c) the essential list cut to the controls' ten files (about 50 s saved). *Recommended: (b)*: the essential step keeps
  the cells' own checks, the Go builds and RV6's links the night's.
- **RVS71 IFUNC in a static link (`:ld-ifunc`, 11 lines).** (a) built before RV9: the IPLT entry, its `.got.plt` slot, R_RISCV_IRELATIVE
  in `.rela.iplt` with `__rela_iplt_start/_end`, a call to an IFUNC relaxed to the entry (half a day, `arbace.asm.link` shared with
  amd64); (b) left deferred; (c) `:na`. *Recommended: (a)*: a static executable may hold an IFUNC, it is the linker's own work.
- **RVS72 Big-endian RISC-V (`:big-endian`, 8 lines).** (a) `:na`: riscv32be and riscv64be have no Linux ABI (RVS11 (a)'s facts are
  little-endian), the crop is RV64GC on Linux (RVS3 (a)); (b) built (the shared ELF writer's byte order). *Recommended: (a)*.
- **RVS73 The object mechanisms left (`:cfi-relax` 14, `:subsection` 11, `:unsupported-directive` 8).** (a) built at RV9 in the
  shared object assembler (relaxDwarfCFA's pairs, numbered subsections, relaxPrefAlign), amd64's and arm64's object checks rerun; (b)
  left deferred. *Recommended: (a)*: the three are the standard ISA's assembler, about a day.

## As built: RV7, the Linux layer (2026-12-07; branch `rv7-emu`, from mac/asm-rv-1207 df0101ed3)

rv64i's Linux layer (§6.2, RVS11 (a)): what a static linux/riscv64 executable asks of Linux, as emu and a64i answer it for arm64
(`go/arbace/emu/arm64.ae`, `go/arbace/a64i/{signal,thread}.ae`). No riscv64 Linux exists here and the kernel's source is never
read: each fact below cites a pinned permissive source, musl 1.2.6's tree (`test/asm/corpora.edn`'s `:musl-1.2.6`, the tarball C's
sysroot uses, `.tmp/c1/musl/musl-1.2.6.tar.gz`, sha256 `d585fd3b...`) or TamaGo's go1.27.1 GOROOT (`/root/tamago-go`, read only);
what neither states is written as Arbace's choice.

### What was built

| file | what |
|---|---|
| `go/arbace/emu/riscv64.ae` | `EM_RISCV` (243, Go's `debug/elf/elf.go:384`; `LoadELF` takes it, `emu/elf.ae`); the layout constants; `NewKernelRV64`; `RV64Aux`, `StackRV64`; `SyscallRV64` with riscv64's own calls (`rv64Only`); `RV64HWProbe`, `RV64HWProbeValue`; `RV64FlushIcache`. emu's `SyscallByName` (`emu/arm64.ae`) answers the two riscv64 calls that have no x86-64 number |
| `go/arbace/rv64i/signal.ae` | the frame's constants, `deliver`, `deliverPending`, `signalled`, `trampoline` (its two instructions also as forms in eval), `sigreturn`, the injected faults `RV64I_LINUX_INJECT` (`injLinux`: `nodeliver`, `notls`) |
| `go/arbace/rv64i/thread.ae` | `proc`, `sigaction`, `sigprocmask`, `sigaltstack`, `kill`, `clone`, `threadExit`, `thread`, `run` (the quantum, clearing the reservation), `ended`, the poller (epoll, eventfd). The dispatch (`ecall`, `sysCall`), `statGeneric`, `Run` and `RunToSys` are the core's `cpu.ae` (rv7-core), the CPU's fields too |
| `test/asm/rv64i/linux-signal.s`, `linux-clone.s` | two self-checking programs with no libc (7 and 3 steps): the frame, delivery, rt_sigreturn, a fault's handler, SA_ONSTACK, the mask, the D state; clone with CLONE_SETTLS, CLONE_PARENT_SETTID, CLONE_CHILD_CLEARTID and the futex wait. In rv64i check's set (eval and AOT equal, their record in `known.edn`) and run again by `linux_programs.bash` with the injected faults |
| `bin/rv64i linux-check`, `go-check` | the two verbs (above and below) |
| `test/asm/rv64i/linux_check.ae` | the data check: every number of the layer recomputed from the sources (below) |
| `test/asm/controls-rv64i-linux.txt` | its six negative controls |
| `test/asm/rv64i-go/{hello,goroutines,preempt,ossignal,timers}/` | the Go programs (a64i's, `test/asm/a64i-go/`), `want.txt` each |
| `test/asm/rv64i-go/check.bash` | the go-check: build for linux/riscv64 by TamaGo's go, run on rv64i, judge by `want.txt`; `--record` |
| `test/asm/controls-rv64i-go.txt` | its four negative controls |

### The facts and their sources

- **System calls.** The generic table's, arm64's: musl's `arch/riscv64/bits/syscall.h.in` against `arch/aarch64/bits/syscall.h.in`
  differ by `renameat` (38, aarch64's alone) and riscv64's `__NR_sysriscv` (= `__NR_arch_specific_syscall`, 244; lines 328-330):
  `riscv_hwprobe` (+ 14 = 258) and `riscv_flush_icache` (+ 15 = 259). `SyscallRV64` takes riscv64's own first (`rv64Only`:
  `riscv_hwprobe`, `riscv_flush_icache`, which the machine answers itself, and `renameat2` 276, crt's 316, since Go's
  `syscall_linux_riscv64.go:42-43` renames by it), refuses 38, else arm64's table (`SyscallA64`). `renameat2` is riscv64's alone
  in the table: arm64's calls stay as they were (RVS54).
- **ecall.** a7 the number, a0-a5 the arguments, a0 the result (musl's `arch/riscv64/syscall_arch.h:4-71`).
- **The open flags.** asm-generic's (`arch/generic/bits/fcntl.h`), which riscv64 and x86-64 both take (neither has a
  `bits/fcntl.h` of its own), so crt's flags need no mapping (arm64's `moveOpenFlags` is not wanted); Go's
  `syscall/zerrors_linux_riscv64.go` and `zerrors_linux_amd64.go` agree on every O_ constant both name.
- **struct stat.** The generic 128-byte one: musl's `arch/riscv64/kstat.h` is `arch/aarch64/kstat.h` byte for byte, so
  `statRV64` is a64i's `statA64`.
- **The auxiliary vector.** `AT_HWCAP` the letters I, M, A, F, D, C as bit `'x' - 'a'` (0x112d; x/sys's
  `src/vendor/golang.org/x/sys/cpu/cpu_linux_riscv64.go:89`, `hwcap_RISCV_ISA_C = 1 << ('C' - 'A')`); `AT_PLATFORM` "riscv64"
  (a choice: no source states riscv64's string; RVS55); no `AT_SYSINFO_EHDR` (no vdso: Go's `vdso_linux_riscv64.go:20-21` keeps
  `vdsoClockgettimeSym` 0 and `sys_linux_riscv64.s`'s walltime and nanotime1 take their `fallback`; musl's `VDSO_CGT_SYM`,
  `syscall_arch.h:73-75`, finds no vdso and calls); no `AT_HWCAP2`, `AT_HWCAP3`, `AT_MINSIGSTKSZ` or cache geometry (a choice);
  the generic entries in arm64's order as Linux 6.18 gave them on the Mac (`StackA64`; RVS55).
- **riscv_hwprobe** (258; Go's `runtime/os_linux_riscv64.go:24-35` and `internal/cpu/cpu_riscv64_linux.go:79-114` ask keys 4 and 5,
  x/sys's `ztypes_linux_riscv64.go:736-793` names them all): the stated RVA20U64 machine (RVS3 (a)): mvendorid, marchid, mimpid 0
  (a choice), base behaviour IMA, IMA_EXT_0 `FD | C` (3), CPUPERF_0 `MISALIGNED_UNKNOWN` (a choice: Go then takes no misaligned
  fast path), any other key -1 with value 0 (as `cpu_riscv64_linux.go:83` states the kernel does); flags other than 0 EINVAL.
- **riscv_flush_icache** (259): 0 (a choice: no instruction cache is modelled).
- **The address space** (a choice, RVS11 (a)): Sv48's user space below 1<<47, the stack's top there, 8 MiB of it, mmap's area from
  128 MiB below the top (arm64's gap), no vdso or vvar; Go's `malloc.go:588-593` reads the layout off its stack ("the bottom half of
  virtual memory is user space. This should result in 39, 48 or 57") and counts 48.
- **clone** (flags, stack, ptid, tls, ctid): musl's `src/thread/riscv64/clone.s:4-5`; CLONE_SETTLS sets tp, x4, the thread
  pointer (`__set_thread_area.s:4`, `pthread_arch.h:1-6`). Go's runtime clones without CLONE_SETTLS (its g is x27).
- **sigaction**: riscv64's struct is handler, flags, mask: no `sa_restorer` (musl's `src/internal/ksigaction.h:6-16` keeps none when
  the arch defines no `SA_RESTORER`, and `arch/riscv64` defines none; Go's `defs_linux_riscv64.go:32` `_SA_RESTORER = 0`, its
  `sigactiont`, lines 116-123, a restorer word after the mask that the kernel does not read).
- **The signal frame.** `struct ucontext`: uc_flags 0, uc_link 8, uc_stack 16 (ss_sp, ss_flags +8, ss_size +16), uc_sigmask 40 (128
  bytes), uc_mcontext 176 (16-aligned: the q-state's `__aligned__(16)`, `bits/signal.h:22`; Go's `uc_pad_cgo_0`): `__gregs[32]`
  (pc, then x1-x31: Go's `user_regs_struct`, lines 174-207), then `__fpregs` at 432, whose D variant is f0-f31 and fcsr at 688, in the
  union's 528 bytes; 960 bytes in all. Computed by the data check from both musl's C (`bits/signal.h:9-36, 59-72`,
  `include/alltypes.h.in:76`'s sigset_t) and Go's struct (`defs_linux_riscv64.go:174-236`): the two agree. siginfo is 128 bytes (Go's
  `os_linux.go:472` `_si_max_size`), si_addr at 16 (Go's `siginfoFields`, lines 125-131).
  Choices: the frame is siginfo then the ucontext (1,088 bytes) below sp (or the alternate stack's top), 16-aligned; the handler
  starts with a0 the signal, a1 and a2 siginfo's and the ucontext's addresses, sp the frame, ra the trampoline: a page mapped at its
  first use holding musl's `__restore_rt` (`src/signal/riscv64/restore.s:9-10`, `li a7, 139; ecall`: 93 08 b0 08 73 00 00 00), since
  Linux's return is its vdso's; rt_sigreturn restores pc, x1-x31, f0-f31, fcsr, the mask and the alternate stack. MINSIGSTKSZ 2048
  (musl's `bits/signal.h:5`).

### The checks

- **`bin/rv64i linux-check`** (`test/asm/rv64i/linux_check.ae`, on stage 0, seconds): the layer's go/const forms read as data and
  recomputed from the sources: the ucontext's offsets laid out twice, from Go's structs by Go's rules and from musl's C by the
  psABI's (the q-state's alignment kept), the two equal and the layer's constants theirs (`ucStackOff` 16, `ucMaskOff` 40, `mcOff`
  176, `fpOff` 432, `fcsrOff` 688, `ucSize` 960, `frameSize` 1,088), the gregs' order, siginfo's size, sa_flags and Go's
  `_SA_RESTORER` 0, MINSIGSTKSZ; 85 system calls by name (emu's table and `rv64Only`) against musl's riscv64 numbers and Go's
  `zsysnum_linux_riscv64.go`; the O_ flags riscv64's = x86-64's (24 both name); AT_HWCAP's bits from its letters and x/sys's C bit;
  hwprobe's keys and bits x/sys's. **All hold; 6 of 6 controls fail as they must** (`test/asm/controls-rv64i-linux.txt`: a64i's
  frame constants, Go's ucontext without its pad, renameat among riscv64's own calls, AT_HWCAP without C, arm64's open flags,
  musl's table given renameat). Then the two linux programs, built by Arbace's assembler and linker and run on rv64i: **2 of 2 by
  their stated status; 2 of 2 controls fail** (linux-signal under `nodeliver`: status 2; linux-clone under `notls`: status 3).
- **`bin/rv64i check`** (rv7-core's): with the two linux programs, 34 programs, eval and AOT equal, the forms whole (320/320,
  73/73), 19 controls failing; recorded (`--record`) into `test/asm/rv64i/known.edn`.
- **`bin/rv64i go-check`** (`test/asm/rv64i-go/check.bash`): Go programs built for linux/riscv64 by TamaGo's go1.27.1
  (`GOOS=linux GOARCH=riscv64 CGO_ENABLED=0`, GORISCV64's default rva20u64), run on rv64i to their end, judged by their own output
  (`want.txt`, written by `--record` from the same programs' linux/amd64 runs on this host: the outputs do not depend on the
  architecture, and the four that a64i also runs have its want.txt byte for byte). **5 of 5**, in the brief's order:
  `hello` (about 0.47 million instructions; the counts vary from run to run with the threads' timing), `goroutines` (16 goroutines, channels, select, GC over clone's threads: about 5.2 million), `preempt`
  (two rounds of asynchronous preemption by SIGURG, tgkill to the spinning thread, Go's pushCall of asyncPreempt in the frame:
  0.6-2.2 million), `ossignal` (Notify, kill, tgkill, SIGTERM, Ignore, Reset: about 0.38 million), `timers` (Sleep, Timer, Ticker, After, a context's
  deadline: 0.45-0.61 million). **4 of 4 controls fail** (`test/asm/controls-rv64i-go.txt`: goroutines judged by hello's want, timers by
  ossignal's; preempt and ossignal under `nodeliver`, which print nothing and end at the control's timeout).

### Hooks the frame provides (rv7-core, rv7-fp)

The skeleton's (rv7-core, `e0c7d2d57`) as the layer uses them: the CPU's fields `X`, `F`, `PC`, `FCSR` (uint32: fflags and
frm), `AS`, `K`, `Steps`, `Done`, `Code`, `Signal`, `Reason`, `FaultAddr`, `Pid`, `Tid` and the Linux state's (`P`, `SigMask`,
`AltSP`, `AltSize`, `AltFlags`, `Pending`, `pendInfo`, `Delivered`, `Ignored`, `task`, `threaded`, `exited`); `raise`, `Status`,
`Step` (which calls `signalled(pc, fetch)` after a fault and `deliverPending` when a signal is pending), `clearReservation`;
`ecall` with the pc already the next instruction's. No fault found in the core or the floating point: the five Go programs
needed no change to either. One note for the core: `ecall`'s trace prints `PC - 4` as the call's address, which after
rt_sigreturn is the restored pc's, not the ecall's (the trace only).

### Left

- RV8's `$GOROOT/test` on rv64i, and a nil dereference's SIGSEGV through Go's handler (a64i's `nilderef`; the layer delivers faults,
  linux-signal proves it, no Go program of this set exercises it), `os.Root`'s `*at` calls (a64i's `osroot`) and Go's tools.
- What is not modelled, as on a64i: a pending signal interrupting a blocking system call, the real-time signals' queue, V's state in
  the frame (no V: RVS5 (a)).
- The rows in the gate (RV9): `linux-check` and `go-check` in `rv64i-essential` (RVS56).

### Proposed (RV7, the Linux layer)

Numbered RVS54-RVS57; taken provisionally as recommended:

- **RVS54 renameat2 in emu's table.** (a) riscv64's alone (`rv64Only`), arm64's table unchanged (as built); (b) in the shared table,
  so a64i answers `renameat2` (276) too, which arm64's Linux has and a64i now refuses with ENOSYS. *Recommended: (a) now, (b) with
  a64i's next go-check run* (a change to a64i's answers needs its checks).
- **RVS55 The auxiliary vector's choices.** (a) as built: `AT_PLATFORM` "riscv64", no `AT_MINSIGSTKSZ`, no cache geometry, the
  generic entries in arm64's order; (b) `AT_PLATFORM` left out too, since no source states riscv64's string and neither Go nor musl
  reads it. *Recommended: (a)*, a choice written as one; (b) if the user prefers only sourced entries.
- **RVS56 The layer in the gate (RV9).** (a) `bin/rv64i linux-check` and `go-check` in `rv64i-essential` (seconds and about a
  minute: the five builds cached by Go's cache, the runs under a second each, the two `nodeliver` controls their timeout each, 20 s by default);
  (b) go-check in the full tier only. *Recommended: (a)*, the controls' timeout cut to 5 s there.
- **RVS57 The Go programs' wanted output.** (a) each program's own output on linux/amd64 (`--record`, as built: no riscv64 machine,
  RVS6 (a)), the programs chosen to print nothing architecture-dependent; (b) RV12's `qemu-riscv64` runs by hand, recorded beside, if
  the user approves the packages. *Recommended: (a)*, (b) only with RV12.

## As built: RV7, the core (2026-12-07; branch rv7-core, from mac/asm-rv-1207 df0101ed3)

rv64i, RISC-V's machine (RVS18 (a)), runs static RV64GC Linux executables on `go/arbace/emu`'s frame, a64i's shape: the light
driver `test/asm/rv64i-driver` built alone by TamaGo's go from `go/arbace/{crt,emu,rv64i}`'s forms (`bin/rv64i light`, kept by
key). This part is the frame of the package and everything but floating point's arithmetic (rv7-fp's `fp.ae`, "As built: RV7,
floating point") and the Linux layer (rv7-emu's `emu/riscv64.ae`, `signal.ae`, `thread.ae`). Light lane: stage 0 and TamaGo's go,
every run under 1.6 GiB (the conversions by repr/go's native reader, about 45 s and 1.5 GiB a package); nothing fetched, no host
toolchain, no emulator.

**The package** (`go/arbace/rv64i`, written as Go in a scratch module and converted by repr/go's native reader for linux/amd64,
AXS68 (a)'s way; 2,603 lines of Go for the core's seven files):
- `dectab.ae`, generated as forms by `arbace.asm.riscv64.dgen` from `asm/riscv64/table.edn` (`bin/rv64i gen`, `gen-check`): the
  set is RV64GC's 271 records of the standard decoder table (232 of 32 bits, 39 compressed: no :decoder-ns, the predicates
  holding under `+m,+a,+f,+d,+c,+zicsr,+zifencei`), as two strings parsed at init (x86i's dgen's way). A row is a record's mask
  and value, its operation (the record less `_AQ`/`_RL`/`_AQRL`, the bits kept apart) and its fields, each from its runs through
  its operand type's decoder method (RISCVDisassembler.cpp's by name: the register classes, GPRC and FPR64C as x8/f8 plus the
  field, the signed, unsigned, non-zero and shifted immediates, decodeCLUIImmOperand, decodeFRMArg) into a slot (rd, rs1, rs2,
  rs3, imm, imm2 for CSR*I's 5 bits, rm, pred, succ). A compressed record's fields are its expansion's: its CompressPat (the first
  in the .td's order, not compress-only, predicates holding, as RV4's printer uncompresses) maps each operand of the 32-bit
  instruction to the compressed operand of the same name or to a constant (x0, x1, x2, an immediate); C_NOP_HINT, which no pattern
  uncompresses, is `addi x0, x0, imm`. So the decoder gives a compressed word as its 32-bit instruction, which is all execution
  knows; the record decoded is kept (`Inst.Rec`) for the coverage and the forms. The rows of a size are tried most specific first
  (DecoderEmitter's order, RV4's), bucketed by the major opcode; a failed operand decoder makes the word illegal (RV4's rule).
- `decode.ae` (Decode), `forms.ae` (FromForm), `inst.ae` (the 166 operations, Inst, Key, the families), `cpu.ae` (the hart:
  X[32], F[32] NaN-boxed, PC, FCSR, the LR/SC reservation, Steps; the fetch, 16-bit aligned, a 32-bit instruction across a page
  read from both, each page's decoded entries checked against the bytes at every fetch so fence.i needs nothing; the step; the
  system call), `exec.ae` (I, M, A, Zicsr, fences, ecall, ebreak), `fpexec.ae` (F and D's loads, stores, moves and sign
  injections, the rest by fp.ae after the rounding mode's resolution: DYN by frm, 5, 6 or frm 5-7 SIGILL), `claim.ae` (Claimed:
  270 names, c.nop's two records one).
- The semantics, from the ISA manual's Volume I (20250508), no code copied: M's division by zero (all ones, the dividend) and
  overflow (the most negative value, 0) without an exception; the W operations sign-extending; LR/SC with a reservation of an
  address and a size, an SC succeeding only on it, every SC clearing it, the exception returns (a system call, the quantum's
  end in rv7-emu's `run`, a signal's delivery) breaking it as Linux's trap return does, so an SC after an ecall fails; the AMOs
  read-modify-write with rd the old value (W sign-extended); aq and rl order nothing for one hart at a time; an AMO, LR or SC not
  naturally aligned SIGBUS (Linux emulates only misaligned scalar accesses, which rv64i allows); the user CSRs fflags, frm, fcsr
  (their masks), cycle and instret (the instructions retired before this one, one a cycle), time (10 MHz from the CPU's origin
  plus 1000 s, never back; RVS47); any other CSR, or a write to a read-only one, SIGILL; fence, fence.tso, fence.i and the
  prefetches no-ops; ebreak SIGTRAP; unimp and the privileged instructions SIGILL. The injected faults `RV64I_INJECT=FAMILY:x|f|r`
  (rd's low bit, fflags' NV, every SC failing) are the controls'.
- `bin/rv64i`: `light`, `run [--stats] [--coverage FILE] [--forms FORMS]`, `decode-text`, `decode-hex`, `decode-list`,
  `forms-check`, `claimed`, `gen`, `gen-check`, `eval-build`, `decode-check`, `check` (rv7-emu's `linux-check`, `go-check` and
  rv7-fp's `fp-check` beside).

**Both routes** (a64i's AR5 rule; RVS46): AOT is `arbace.asm.link build LIST WORK - riscv64` (RV5's assembler under RV64GC,
RV6's linker, linker relaxation off as llvm-mc's default without `+relax`; RVS48), the bytes decoded. eval is
`arbace.asm.riscv64.eval`: RV5's object assembler with RISC-V's part, but each machine instruction RV3 chose (after its
pseudo-instructions' expansion and the compression) a placeholder of its size in zero bytes with no fixup, its MCInst kept; a
relaxable branch keeps RV5's relax chunk so its size is the relaxation's, its bytes zeroed after the layout; the linker's
`:layout` places everything; each instruction is then its record's form in RV1's vocabulary (`(c.addi (reg x 10) 1)`, `(lw (reg x
12) (mem {:base (reg x 2), :disp 8}))`, `(fadd.d (reg f 10) (reg f 11) (reg f 12) rtz)`, `(fence rw w)`), its symbolic values
at the layout (`(addr V)`, `(pct hi|lo|pcrel_hi (addr V))`, `(pct pcrel_lo (addr V) (addr L))` with V the target of the
%pcrel_hi at L), a call or tail its auipc and jalr, a long branch its inverted branch over a jal (compressed `c.bnez`/`c.beqz` as
expandLongCondBr compresses it). rv64i lowers each form through dectab's `formRecs` (the record's operands in its assembly
string's order and the slots they fill): no encoder, no decoder. `forms-check` holds every form's Inst to the AOT word's decoded
Inst at its address.

**The proof**:
- `test/asm/rv64i/hello.s`: hello, world assembled and linked by Arbace's own riscv64 assembler and linker, on both routes
  (forms check 9 of 9).
- `bin/rv64i check` (`test/asm/rv64i/check.bash`, `judge.ae`, `controls.txt`, the record `known.edn`): 22 hand-written
  self-checking programs (`lib/check.s`'s CHECK macro: a failing check prints `FAIL N` and exits N): alu-imm, alu-reg, mul, div,
  branch (every branch both ways, jal and jalr's link, bit 0 cleared, rd = rs1, call, tail, a long branch and a relaxed c.j
  over `.skip`), ldst (extensions, negative and misaligned offsets), atomic (LR/SC's success and four failures, every AMO W and D
  with aq/rl forms), thread-atomic (two threads by clone, 20,000 increments each by an LR/SC loop, amoadd.d and amoadd.w: the
  totals exact and some SC failed across the turns), compressed (each C instruction written as itself), csr, fp-move, misc
  (fences, system calls), exit-code and eight faults (ebreak, c.ebreak, unimp, an unknown CSR, a misaligned AMO and LR, a load
  from page 0, a store to .rodata: status 128 + the signal); with rv7-fp's eleven `fp-*.s` and rv7-emu's `linux-signal.s` and
  `linux-clone.s` merged in (mac/rv7-emu e104ffe04), 35 programs: **35 pass on both routes, eval and AOT equal, the forms check
  whole** (8,732 forms). A failure recorded as it is now is reported, not failed (the judge's rule while another line writes a
  program; none at the record). The 19 controls
  fail as they must: 12 injected faults (each family's programs catch a flipped rd, a flipped flag, an SC that never succeeds),
  two on the eval route held to AOT's run, two forms checks against another program's executable, three verdicts of other
  programs. Coverage: 204 of the 270 claimed instructions executed (the rest the aq/rl variants not written, the privileged ones,
  a few FP).
- `bin/rv64i decode-check` (`test/asm/rv64i/decode_check.ae`): the generated decoder held to RV4's (arbace.asm.riscv64.decode
  with the printer's uncompressor) over 77,191 words (all 49,152 compressed words, RV64GC's records at eight fillings, 30,000
  seeded random words): **76,797 the same, 394 hints, 0 differ**; the hints are compressed words RV4 decodes and no CompressPat
  uncompresses (c.li, c.lui, c.mv, c.add with rd x0, c.addi and the shifts with a zero immediate, c.nop's hints), which the ISA
  makes HINTs and rv64i executes as their 32-bit forms, no-ops. Its control (each word against the next word's answer) fails.
- About 19 million instructions a second (thread-atomic, 200,333 instructions in 10 ms), a64i's range.

**Shared files touched**: `arbace/asm/link.ae` (`build`'s riscv64: RV5's assembler under RV64GC, the riscv64 target),
`go/arbace/emu.ae` and `emu/elf.ae` (EM_RISCV; the layer's file itself rv7-emu's), `bin/lib/version.bash`
(`go/arbace/rv64i` in `arbace_crop_paths`), `test/gate/audit.ae` (its crop-rules), `test/gate/gate-key-crops-test.bash` (passes:
no key moves, RVS20 (a)). New: `arbace/asm/riscv64/{dgen,eval}.ae` (under `arbace/asm/*`), `bin/rv64i`, `go/arbace/rv64i{.ae,/}`,
`test/asm/rv64i/`, `test/asm/rv64i-driver/`. Not touched: `cells.edn`, `crops.edn` (RVS2 (a)); no gate step (RV9).

**Not built**: the eval of TLS and GOT specifiers (`%tprel_*`, `%got_pcrel_hi`: a program using them is the class
`eval-specifier`), `.insn` in eval, linker relaxation in either route (RVS48), a synthetic generator and the torture packs
(other lines of the burst), a lockstep (no riscv64 CPU here; RVS6 (a)).

### Proposed (RV7, the core)

- **RVS46 The eval's forms.** (a) as built: the machine instructions RV3's assembler chose (after the pseudo-instructions'
  expansion, the compression and the branch relaxation), each its record's form with its values at the layout; the sizes and
  choices are the assembler's, the bits never made; (b) the source forms (`li`, `call`, `la` as written), rv64i expanding and
  compressing them itself (RISCVMatInt and the CompressPats ported to Go). *Recommended: (a)*: the expansion and the compression
  are the assembler's decisions, which (b) would duplicate in a second language; the forms check still holds every form to the
  word AOT made.
- **RVS47 The counters.** (a) as built: cycle and instret the instructions retired, time at 10 MHz (QEMU virt's
  timebase-frequency), all readable from user mode (Linux with `perf_user_access` 2, or before 6.6); (b) cycle SIGILL, as Linux
  6.6's default. *Recommended: (a)*: Go's runtime and musl read time, not cycle; a program that reads cycle gets a count.
- **RVS48 Linker relaxation in rv64i's builds.** (a) off in both routes now (llvm-mc's default); (b) at RV9, the relaxed link
  (`+relax`) for AOT beside, the eval taking the relaxed MCInsts from RV6's pass (finalizeRelax's short forms), the survey's §5.3
  differential ("every eval program linked with and without relaxation"). *Recommended: (a) now, (b) at RV9*.
- **RVS49 The checks in the gate (RV9's fragment).** (a) `bin/rv64i check` (about 45 s, 1.1 GiB peak: the two builds) an essential step of the crops
  tier, `decode-check` (about 1 minute, 1 GiB) and `gen-check` in the full tier; (b) all three essential. *Recommended: (a)*.

## As built: RV8, the preparation (2026-12-07; branch `rv8-go`, from `mac/asm-rv-1207` `df0101ed3`; `mac/rv7-emu` `129fd6b42` and `mac/rv7-core` `5cb572bfd` merged)

RV8 (§7.3's third and fourth bullets, §14) needs rv64i, which RV7's other agents were building when this was written. Everything
up to the run was built and checked first (below); rv64i then ran Go within the hour, on `mac/rv7-core` + `mac/rv7-emu` + `rv7-fp` merged
into this branch, and the first runs are in "The first runs on rv64i" at the end of this section. Built first: the corpus
built for linux/riscv64 and pinned, the references, Go's tools built with their wants recorded from native runs, the runners, their
negative controls and a test of the runners' own plumbing. a64i's `goroot-check` and `go-check --tools` (AR19-AR24) are the model;
the one difference that shapes everything is that **this host is amd64 and has no riscv64 CPU**, where a64i took its reference from
the M2's own run of the arm64 binary.

**The files.**
- `bin/lib/rv64i/goroot-check.bash`, `go-check.bash`, `env.bash` (path `bin/lib/rv64i/*` added to `arbace_crop_paths`,
  `test/gate/audit.ae`'s `crop-rules` and `test/gate/gate-key-crops-test.bash`: RVS20 (a), no key moves) and the dispatch hunk in
  `bin/rv64i` (rv7-core's: one `case` line, `go-check|goroot-check`, and their usage text; rv7-emu's own `go-check` line, which ran
  `test/asm/rv64i-go/check.bash`, is replaced by it, bin/rv64i merged by union with rv7-emu's `fp-check`). The scripts also run alone.
  The driver is `RV64I_EXE`, else `.tmp/rv64i/rv64i` (what `bin/rv64i light` builds), run as `rv64i run --stats EXE ARG...` with the
  statistics line `rv64i: N instructions in ...` last on stderr, as a64i's.
- `test/asm/rv64i-goroot/{check.bash,one.bash,judge.ae,controls.txt,known.edn,plain.bash,built.sha256}`,
  `test/asm/rv64i-goroot-results-riscv64.edn` (empty until a whole run), `test/asm/divergences-rv64i-goroot.edn`.
- `test/asm/rv64i-go/{compile,gofmt,vet,maps,nilderef,osroot,selectpanic,smc}/` and `test/asm/controls-rv64i-go-tools.txt`
  (hello, goroutines, ossignal, preempt and timers are `rv7-emu`'s, with its own `test/asm/rv64i-go/check.bash` and
  `controls-rv64i-go.txt`: the two scripts' programs are one set of directories and run under either).

**1. The corpus for linux/riscv64** (`goroot-check --build-only`). The run, rundir, buildrundir and runindir programs of
`test/goi/check-linux-amd64.edn` in its order: **1,179**, a64i's 1,178 and one more (the record grew). Built by TamaGo's go (no cgo,
`GOOS=linux GOARCH=riscv64`, GORISCV64 its default rva20u64: RVS3 (a)) as `cmd/internal/testdir` builds them (`one.bash` is a64i's
with arm64 replaced: `go tool compile` and `link` with the driver's flags, `go build` where the action has flags or arguments, the
.dir programs compiled in file order, buildrundir's asm and pack, runindir in a module). **1,174 built, 5 excluded by their own
`//go:build`** (fixedbugs/issue15002, issue15277, issue37513, issue74648, linknameasm: amd64 only; class `:not-riscv64`), none failing
to build. 1.5 GB, in `.tmp/rv64i/goroot/built/KEY`, out of git, 23 s on this host from a warm Go cache. Deterministic: a second build
with a cold, separate Go cache gave the same 1,174 SHA-256 digests; one rebuild exposed a checkout-path dependence in the seven runindir
programs (their copy of the directory is in the work directory) and `go build -trimpath` fixed it (the driver's own directory is a
temporary one no test can name); a copy of the checkout at another path then gave the same digests. The digests are pinned in
**`test/asm/rv64i-goroot/built.sha256`** (`--build-only --record` writes it, `--verify` holds a fresh build to it, with the control
`goroot-5`: the manifest with one digest changed must differ). The pin names GOROOT `/root/tamago-go` (a build-path of the runtime).

**2. The references.** There is no riscv64 CPU, so the reference is, in order (RVS66):
1. the test's own standard, as Go's driver judges a `run` test: status 0 and standard output and error (cat) equal to the `.out`
   file, or empty without one (an `.out` that differs with both streams written taken as passing, the interleaving not known:
   goi's `gc_ref_fails` rule). A program of goi's `:pass` rows is exactly one whose gc run on amd64 meets this, so for them rv64i has
   to meet it;
2. where rv64i's run does not, gc's own run of the same program built for linux/amd64 and run on this host, built then
   (`GOAMD64=v1`, the driver's environment). Equal to it (status, stdout byte for byte, stderr up to the goroutines' traces, a
   `[signal` line's addresses masked) and neither meeting the standard: `:gc-amd64` (a64i's `:gc-arm64`). Not equal: `differs`, which
   must be a class of `known.edn`: the arch-dependent ones by reason (`:arch-fma`, `:arch-goarch`, `:arch-layout`: by design) and
   rv64i's faults as `:rv64i-fault` (pending, the reason naming the fault precisely), else the row is `failing-differs`.
The other results are a64i's: `timeout` (rv64i over its budget, CPU time by `ulimit -t`, 120 s, the wall clock a cap of three times;
`GOMAXPROCS=1`), `speed` (known over the budget, not run), `skip` (`-goexperiment`/`-godebug` actions as goi's, or the amd64 run timed
out), `constraint`, `build`. Class `:one-process` for the programs that run the go command (rv64i emulates one process). The record
`test/asm/rv64i-goroot-results-riscv64.edn` and the judge `judge.ae` are a64i's with those changes; `--record` only from a whole run
without failures, a partial run (`--only`, `--from N --count M`) held to the recorded rows, `--resume` to run in pieces.

**The runner's own test** (no rv64i): `RV64I_GOROOT_TARGET=amd64` builds the "riscv64" programs for amd64 and `RV64I=plain.bash` runs them
plainly, in a copy of the checkout with its own work directory (`RV64I_GOROOT_W`), never the checkout's record. Whole corpus, 24 jobs,
80 s: **1,172 of 1,179 pass, `:gc-amd64` 1 (fixedbugs/bug369), `:not-riscv64` 5, and linkobj.go, which `differs` from a second run of
itself (it prints a timestamped command line) and is classed `:one-process` in the copy's `known.edn`**; recorded in the copy, re-run
whole and as a slice (`--from 100 --count 40`) against it: ok. Its controls: `goroot-1` to `goroot-3` (the digests: helloworld's run
against 235.go's, 235.go's output against helloworld's golden, helloworld's against issue19028's), `goroot-4` (rv64i's budget is CPU
time: a shim that sleeps 3 s passes under a 2 s budget, one that spins times out), `goroot-5` (the pin); with the fault
`PLAIN_FAULT=status` (status 7 for every run) on four programs the check fails with `failing-differs` for each and "recorded :pass"
for each, exit 1.

**3. Go's tools for riscv64** (`go-check --tools`, `test/asm/rv64i-go/NAME/{tool,inputs,runs,want}`, a64i's formats and its AR21-AR23
inputs with arm64 replaced by riscv64): `gofmt`, `go vet` (`cmd/vet`, with the configurations `go vet -a -work` makes in a cross
vet), `cmd/compile`, `cmd/asm`, `cmd/link` and `cmd/pack`, built by TamaGo's go for linux/riscv64 (`-trimpath`) from GOROOT: the
riscv64 binaries' digests are pinned in each `want/tools.sha256` (`asm` c993116b, `compile` 30cc5a95, `link` 2f055321, `pack`
b748d78a, `gofmt` 777057e1, `vet` 8b24c13b) and compared on every run, with the control `go-t`. **The wants are the same tools built for
linux/amd64 and run natively here**, both sides with `GOOS=linux GOARCH=riscv64 GOFLAGS= GOENV=off` and no GOROOT (cmd/compile,
cmd/asm and cmd/link choose their target at run time from GOARCH, and cmd/vet sizes by it, so an amd64-built compiler compiles for
riscv64 as the riscv64-built one does): 42 runs, each judged by `want/ID.{out,err,status,files}` (the files' SHA-256: objects,
archives, the listing, the linked executable, vet's facts). `compile` has 17 runs (the version, the symabis, p's package with Go and
riscv64 assembly, r, the listing, the unoptimized build, the Go errors, two assembler error files, a missing file, pack, m, the link,
the linked program's run and its run with an argument, the linker's version); the linked executable is an ELF riscv64 as
`file(1)` says. Where a run names the executable cmd/link made (`./out/m`), the native side cannot run a riscv64 binary and runs its
amd64 build of the same package (`compile/ref`; p has an `add_amd64.s` beside `add_riscv64.s`), whose output is the same. `gofmt` 9 runs,
`vet` 16. Recorded from the native runs (`--record`, no riscv64 CPU needed) and held on a second whole run (the Go builds rerun, the
inputs rebuilt): all as wanted. rv64i's side must equal them byte for byte: the strong claim of §7.3 (met: below).

**The programs** (`go-check`, a64i's AR19-AR20): maps, nilderef, osroot, selectpanic (copied from a64i's with a64i/arm64 replaced) and
`smc`, written anew for riscv64: code written at run time and run (`jalr` through t0), rewritten, self-modifying (auipc, lw, lui, add, sw,
fence, fence.i, then the changed `li`), unmapped and mapped again, protected again, and a file mapped over the running page by the
code's own `ecall` (mmap, a7 = 222). Go's assembler has no mnemonic for `fence.i`, written as `WORD $0x0000100f`; the 16 words were
decoded by Arbace's own decoder (`bin/repr-asm --arch riscv64 decode`) and read back as intended. Each program built for riscv64
and amd64, the amd64 run native against `want.txt` (all pass; smc is riscv64-only and not run natively: the build is its check
here). Controls `go-1` to `go-15` (`controls-rv64i-go-tools.txt`): a program's or tool's run judged by another's want must fail; judged on
rv64i's runs, under `--native-only` on the native's (13 of them judged there, smc's on rv64i's run only); `go-check` also reads rv7-emu's
`controls-rv64i-go.txt` (with its `RV64I_LINUX_INJECT` column) and `--record` writes a program's `want.txt` from its native run.

### The first runs on rv64i (the same day, `mac/rv7-core` `5cb572bfd` + `mac/rv7-emu` `129fd6b42` merged)

`bin/rv64i light` built the driver; hello, world ran in 274,667 instructions (24 M/s). **`goroot-check`, the whole corpus, 12 jobs: 1,144 of 1,179
pass, `:not-riscv64` 5, `:one-process` 19, `:speed` 11, none failing; recorded** (`test/asm/rv64i-goroot-results-riscv64.edn`), then
re-run whole against the record (under the load of six other long runs): ok, the same numbers. About 10 G guest instructions, 750 s
of CPU, 2 to 4 minutes of wall time; the slowest passing programs about 3 G instructions. The classes, by reason:
- **`:one-process` 19**: const7, bug369, issue11771, issue14636, issue16037_run, issue19658, issue21317, issue21576, issue22660,
  issue22662b, issue33555, issue52127, issue54542, issue9355, issue9862_run, linkmain_run, linkobj, linkx_run, nosplit: the same 19
  programs a64i has, all importing `os/exec` and failing with `fork/exec /root/tamago-go/bin/go: function not implemented`: rv64i is
  one process (fork, vfork, execve, CLONE_VFORK clone are ENOSYS). By design/deferred as on arm64.
- **`:speed` 11**: abi/uglyfib, finprofiled, issue13169, issue78081, issue79186 ran over 120 s of CPU time; abi/fibish, fibish_closure,
  divmod, issue39541, issue80188, heapsampling are within a third of it (90 to 135 s) and flipped between runs (a64i's queue 308 case:
  known, so not run). Measured once with a 900 s budget, alone on the machine: the six near ones pass (fibish 127 s of CPU,
  fibish_closure 136, heapsampling 130, divmod 100, issue39541 90, issue80188 90), uglyfib passes at 369 s of CPU (9.1 G instructions), finprofiled at 305 s (8.4 G), issue13169 at 872 s (22.7 G); issue78081 and issue79186 are still running at 900 s.
- **`:not-riscv64` 5**: issue15002, issue15277, issue37513, issue74648, linknameasm (`//go:build amd64`).
- **arch-dependent 0, rv64i faults 0**: no program in the corpus passes on amd64 and fails on rv64i, so no row needed
  `:arch-fma`, `:arch-goarch`, `:arch-layout` or `:rv64i-fault` (the classes stay declared, empty). Every pass is the program meeting its
  own `.out` standard on rv64i; no row is `:gc-amd64` (every program meets the standard).
`go-check`: the programs (hello, goroutines, maps, nilderef, osroot, ossignal, preempt, selectpanic, smc, timers) **10 of 10 as wanted**,
smc included (code written at run time, fence.i, a file mapped over the running page), preempt's signal preemption and ossignal's
delivery included; rv7-emu's `go-3` (preempt under `nodeliver`) fails as it must. **`--tools`: 42 of 42 runs byte for byte as the amd64
builds' native runs** (stdout, stderr, status, the files' SHA-256): gofmt 9 runs (38 M instructions), vet 16 (893 M), compile 17 (1.68 G:
cmd/compile, cmd/asm, cmd/link and cmd/pack: p and r compiled, the listing, the assembler's object, the packed archive, **the linked
riscv64 executable equal to the one the amd64-hosted linker wrote, and then run on rv64i**), all the controls failing as they must.

**Faults of rv64i found: none by this check.** Observations for rv7: the `--stats` line counts instructions, no memory; nothing was refused.

### On the arm64 host (queue 610, 2026-12-07; branch `610-rv64i-arm64`, from `mac/asm-rv-1207` `45646a0d9`)

Every check of rv64i run on an arm64 host (Alpine aarch64, TamaGo's go1.27.1 at `/root/tamago-go`, its src/ and test/ at their pins),
none with `--record`: rv64i's verdicts and records do not depend on the host. `check` 36 of 36 with the 21 controls and the 204
executed instructions of `known.edn`; `synth` the 19 digests and 40 runs; `fp-check` the 122,016 vectors' digest; `linux-check`;
`decode-check` 77,191 words, 0 differ; `goroot-check` 1,144 of 1,179 pass, the record's classes row for row; `go-check` rv64i's side
10 of 10, `--tools` 42 of 42 byte for byte the amd64 wants, the riscv64 tools' digests the pinned ones. Three faults of the harness,
none of rv64i's, fixed on the branch:
- `go-check`'s native side was linux/amd64 executables whatever the host (Exec format error, every native run failing): it runs only
  on an amd64 host now (a64i's go-check needs an arm64 one likewise); elsewhere rv64i's side alone, judged by the amd64-recorded wants,
  and `--record` and `--native-only` are refused there.
- runindir's `go build` stamped the checkout's commit into the six runindir programs (`vcs.revision`, `vcs.time`, `vcs.modified`:
  their copy of the directory is inside the checkout's git tree), so `built.sha256` held at no commit but the recording one, on any
  host (the copy of the checkout at another path above had the same commit): `-buildvcs=false` (the driver's temporary directory is
  in no repository). The pin's six runindir lines are recorded again on the main host (`--build-only --record`).
- `one.bash` took an amd64 run that cannot execute (status 126) as the reference of a run meeting no standard: off an amd64 host there
  is no amd64 reference (`differs`, "no amd64 reference on this host"), and a whole run's `--record` is refused there.

### Proposed (RV8)

- **RVS66 The reference with no riscv64 CPU.** (a) the test's own standard, then gc's amd64 run of the same program (as built); (b) a
  recorded riscv64 reference from QEMU user mode or a board in the oracle tier (RV12: the user's approval of `qemu-riscv64`, §14),
  which would also settle the arch-dependent rows by an independent riscv64 run; (c) goi's amd64 run alone. Recommended: (a) now, (b)
  at RV12 to confirm the arch-dependent classes.
- **RVS67 rv64i's budget.** (a) a64i's: 120 s of CPU time a program, `GOMAXPROCS=1`, the programs over it named `:speed` in
  `known.edn` and not run again; (b) a higher budget once rv64i's speed is measured, or a native-CPU cut-off as a64i's (programs
  whose amd64 run is over 1 s are not run); (c) a fast path in rv64i. Measured (the first whole runs): 5 programs over 120 s and 6 within a third of it (11 of 1,179, 0.9%; a64i: 12 of 1,178); with a 900 s budget
  9 of the 11 pass (the slowest 872 s), two do not. Recommended: (a), the 11 named `:speed`; (b) only if the user wants them judged (a `speed` tier at 900 s, hours of CPU).
- **RVS68 The built programs.** (a) pinned by digest (`built.sha256`), the 1.5 GB of binaries out of git, rebuilt in 23 s; (b) the
  binaries kept as a release asset; (c) built by the gate's step each time. Recommended: (a).
- **RVS69 The gate steps (at RV9).** (a) essential `rv64i-go-native` (`go-check --tools --native-only` plus `goroot-check --build-only
  --verify`: about 2 minutes, no rv64i, the wants and the pins held to fresh builds), `rv64i-go-essential` (the programs and the tools'
  small runs on rv64i) and a weekly `rv64i-goroot` (the whole corpus in `:parts` of slices) with the record's judgment light; (b) only
  the weekly step; (c) the corpus in `--full`. Recommended: (a), the weekly step `:subsumes` the essential ones, as the cover rule does.

## As built: RV9's IFUNC (2026-12-07; branch `rv9-ifunc`, from `mac/asm-rv-1207` `1e502c98c`)

RVS71 (a), the user's decision of 2026-12-07: STT_GNU_IFUNC in the static link, before RV9. Written again from llvm-project 23.1.5's
lld/ELF (the corpus tarball's, `.tmp/llvm/llvm-project-23.1.5.src.tar.xz`, pinned by `test/asm/corpora.edn`): Relocations.cpp
(RelocScan::process, processR_PC, processR_PLT_PC, handleNonPreemptibleIfunc, addPltEntry, postScanRelocations, getIRelativeSection),
RelocScan.h, SyntheticSections.cpp (IpltSection, IgotPltSection, RelocationSection::writeTo and finalizeContents, createSyntheticSections'
order), Symbols.cpp (getPltVA, getGotVA, getGotPltOffset), Writer.cpp (addRelIpltSymbols, updateRelIpltSymbols, fixSectionAlignments),
LinkerScript.cpp (assignOffsets' .relro_padding), Arch/RISCV.cpp (writePlt, writeIgotPlt, ipltEntrySize 16, scanSectionImpl's
expressions, relaxCall's getPltVA, initSymbolAnchors' irelativeSyms), Driver.cpp (writeAddends). No code copied.

**What the link does** (`arbace/asm/link.ae`, every addition behind `riscv?` or inert without an IFUNC; `arbace/asm/riscv64/link.ae`):
- The scan classes each reference of an allocated section to a defined STT_GNU_IFUNC (global or local; never preemptible here) by its
  original type (a relaxed call is still a call): GOT_HI20 and GOT32_PCREL NEEDS_GOT, CALL, CALL_PLT and PLT32 NEEDS_PLT, any other
  HAS_DIRECT_RELOC. Each referenced IFUNC gets an IPLT entry in postScanRelocations' order (the globals in the symbol table's order,
  then each file's locals); an unreferenced one none.
- Three synthetic sections, created in lld's order: `.rela.dyn` (SHT_RELA, SHF_ALLOC, entsize 24, link and info 0: no `.dynsym`),
  `.got.plt` (IgotPltSection, 8 bytes an entry, no header) and `.iplt` (16 bytes an entry, alignment 16). **lld 23 writes the
  IRELATIVEs into `.rela.dyn` in a static executable too** (getIRelativeSection: `.rela.plt` only with Android's packed relocations),
  not `.rela.iplt` as older linkers and the brief named; `__rela_iplt_start` and `__rela_iplt_end` (hidden, defined only when
  referenced) mark it, else the ELF header's address.
- The entry (RISCV::writePlt, which writeIplt is): `auipc t3, %pcrel_hi(slot); ld t3, %pcrel_lo(slot)(t3); jalr t1, t3; nop`; the
  slot 0 (writeAddends is off for RELA); the IRELATIVE's offset the slot, its addend the resolver's address after relaxation (the
  resolver's symbol keeps its anchor in its section, as lld's irelativeSyms clone does).
- A call reaches the entry (`target-value`'s `:plt-pc`, the relaxation's `va` through the layout's `:iplt-va`: relaxCall's getPltVA, so
  `tail ifunc@plt` relaxes to `jal`/`c.j` toward `.iplt`). An IFUNC with a direct reference is canonical: its address is its entry's
  everywhere (`sym-va`), its symbol written STT_FUNC, size 0, in `.iplt`, and its GOT relocations take a `.got` entry holding that
  address; the others' GOT relocations take the `.got.plt` slot itself (gotInIgot).
- Found on the way, fixed behind `riscv?`: `.relro_padding` grows its section to the page but leaves the location counter
  (LinkerScript::assignOffsets' expandOutputSection), so the next PT_LOAD starts at dot's page offset (`.got.plt` at 0x132d0, not
  0x13000). amd64 and arm64 keep the old rule: RVS74. linkview's `llvm-readelf -r` prints a symbol-less RELA row's addend at the name's
  column, as llvm-readelf does.
- riscv64's eval (`arbace/asm/riscv64/eval.ae`): its objects keep no fixups, so it names its instructions' references to the linker
  (`:ifunc-refs`, a call's or tail's `:plt`, else `:direct`), renders an IFUNC's call at its entry, and writes the linker's IPLT entries
  as forms (`:iplt-entries`).

**The checks** (stage 0, every run under 2 GiB):

| check | result |
|---|---|
| `bin/repr-asm --arch riscv64 lld-check --record` | 1,585 CHECK lines = **951 met** + 634 n/a, 951 of 951 applicable met (882 + riscv-relax-call2's 11 `:ld-ifunc` lines + own/ifunc-static.s's 58); every other test's row unchanged (the record's diff is those two rows); the five controls fail as they must, `_control/no-relax-ifunc` new |
| `bin/rv64i check --record` | 36 programs pass both ways, `ifunc` new (forms 43/43, exit 42), every other row unchanged; the 21 controls fail, c20 (`inject ifunc ldst:x`) and c21 (`eval-inject ifunc ldst:x`) new |
| `bin/repr-asm run-check` (amd64), `--arch arm64 run-check`, `bin/a64i check --essential` | unchanged: 19 of 19, 17 of 17 and a64i's essential set meet their verdicts, their controls failing (the shared linker's changes are inert without riscv64) |

`test/asm/lld-riscv64/ifunc-static.s` is lld's riscv-ifunc-nonpreemptible.s without -pie (its own runs are all PIE, `:ld-shared`), with
a call and `__rela_iplt_start/_end` and an unreferenced local IFUNC: its CHECK lines (`.rela.dyn`'s four IRELATIVEs, the zero slots,
the sections' addresses, the symbols, the code and the IPLT) were taken by hand from ld.lld 23.1.7 (the host's, the oracle tier's) and
pass under the host's FileCheck against ld.lld's own output; Arbace's views of Arbace's link equal ld.lld's but `.comment` (the linker's
line). `:ld-ifunc` stays in the classes for the development record (by hand, not re-recorded), with no line of the check.

**rv64i needed no change.** The brief expected rv64i's loader to apply IRELATIVE as musl's static startup does; musl 1.2.6 has no
IFUNC support (no IRELATIVE, `__rela_iplt` or ifunc anywhere in `ldso/`, `src/env/` or `arch/riscv64/`; `__libc_start_main` only calls
`__init_libc`), and Linux applies no relocation: a static libc that supports IFUNC (glibc's csu/libc-start.c, `apply_irel`) walks
`__rela_iplt_start..__rela_iplt_end` in the program. So `test/asm/rv64i/ifunc.s` does that itself in `_start`, then calls `pick`
through its entry and through its canonical address; its resolver picks `impl_b` from `choice` at run time; the exit status 42 is the
verdict, on both routes (AOT and eval).

Left: IFUNC on amd64 and arm64 (RVS75); PIE's IFUNC (`.rela.dyn` beside RELATIVE, `-z ifunc-noplt`) is `:ld-shared`.

### Proposed (RV9's IFUNC)

- **RVS74 `.relro_padding` and the next segment on amd64 and arm64.** arbace.asm.link advances the location counter past
  `.relro_padding`; lld does not (expandOutputSection), so a section after it starts at dot's page offset: for an amd64 object with a
  GOT reference and `.data`, ld.lld 23.1.7 puts `.data` at 0x2031d0 (offset 0x1d0), Arbace at 0x203000 (offset 0x1000), checked by hand
  today. (a) the rule for every architecture, amd64's and arm64's linker checks rerun (their records may move where a test states such
  an address); (b) riscv64 only, as built. *Recommended: (a)*: it is lld's layout, and the riscv64 fix moved no other line.
- **RVS75 IFUNC on amd64 and arm64.** (a) the same machinery for R_X86_64_IRELATIVE (`.iplt`'s x86-64 entry, `jmp *slot(%rip)` with
  its padding) and R_AARCH64_IRELATIVE (adrp/ldr/add/br), behind each architecture, with their linker checks; (b) refused there
  (`{:unsupported :ifunc}`, as riscv64's linker refused before today) until a corpus line or a program needs it; (c) left as it is: an
  IFUNC links there as a plain function, its references the resolver's address, silently wrong. *Recommended: (b)*: no amd64 or arm64
  test of the crops states an IFUNC today (`gnu_indirect_function` appears only in riscv64's files), and a refusal is never wrong.

## As built: RV9's CFA relaxation, subsections and .prefalign (2026-12-07; branch `rv9-mech`, from `mac/asm-rv-1207` `1e502c98c`)

RVS73 (a), decided 2026-12-07: the three object mechanisms RV5's closing left (33 lines) built where MC builds them, in the shared
object assembler `arbace/asm/obj.ae` with RISC-V's hooks in `arbace/asm/riscv64/obj.ae`; `arbace/asm/riscv64/link.ae` unchanged
(below). Sources read: llvm-project 23.1.5's `MCObjectStreamer.cpp` (changeSection, newFragment, addSpecialFragment,
emitInstToData, emitPrefAlign), `MCAssembler.cpp` (layout's chaining, relaxAlign, relaxPrefAlign), `MCStreamer.cpp`
(switchSection, addFragment), `MCSection.h`, `MCExpr.cpp` (attemptToFoldSymbolOffsetDifference), `MCParser/ELFAsmParser.cpp`
(parseSectionSwitch, parseDirectiveSubsection, `.pushsection`'s subsection), `MCParser/AsmParser.cpp` (parseDirectivePrefAlign),
`MCParser/MCTargetAsmParser.cpp` (copySTI), `RISCVAsmBackend.cpp` (relaxAlign, relaxDwarfCFA), `RISCVAsmParser.cpp` (the
`.option` cases), `MCDwarf.cpp`'s FDE; lld 23.1.5's `ELF/Arch/RISCV.cpp` (SET/SUB relocate). Light lane: stage 0, every run under
2.2 GiB.

**Numbered subsections** (`:subsection`, 11 lines; the arch's `:subsections`, RISC-V's alone): a section keeps one chunk list per
subsection (MCSection's Subsections, sorted by number), `.text N`, `.data N`, `.bss N`, `.subsection N`, `.pushsection NAME, N`
switch to one (MCStreamer::switchSection's number check and its errors), `.previous` and `.popsection` restore the pair, and
the lists are chained in their numbers' order before the arch's finish (MCAssembler::layout's first step). RISC-V's R_RISCV_ALIGN
rule needed MC's fragment numbering: RISCVAsmBackend::relaxAlign compares an alignment's layout order in the chained section with
the first linker-relaxable fragment's order within its own subsection ("alignments in a lower-numbered subsection may be
unnecessarily treated as linker-relaxable", align-after-relax's two runs). The chunks now carry `:lorder`, MC's fragment order:
a data chunk the current fragment's fixed part, an alignment, relaxable instruction, LEB or preferred alignment its variable
tail (one order), a fill, org, nops or boundary alignment a special fragment with a fresh one after it (two orders), and
MCObjectStreamer::newFragment counted where RISC-V makes one: after a linker-relaxable instruction, on entering a section or
subsection again (addFragment), and for each MCTargetAsmParser::copySTI of RISCVAsmParser (an `.option` that toggles a feature,
`.option pop`, `.option arch`'s each extension, `.attribute arch`; `copy-sti-count`). The chunk order alone (RV5's) parts from
MC's there: align-after-relax's run without LATE kept its alignment unrelaxed. How MC counts was measured, not guessed, with the
host's llvm-mc 23.1.7 by hand (the oracle tier's tool, no check runs it): the threshold of `.org`s (two orders each), `.balign`s
and `.uleb128`s (one), and `.option norelax` (one, copySTI) before the call that made the lower subsection's alignment relaxed.

**Frame advances under linker relaxation** (`:cfi-relax`, 14 lines; the arch's `:cfi-relax`): when the difference of a CFI
instruction's label and the one before does not fold as a fixup's (a linker-relaxable instruction or R_RISCV_ALIGN between them),
the advance is RISCVAsmBackend::relaxDwarfCFA's: DW_CFA_advance_loc with R_RISCV_SET6/SUB6 on its low six bits, else advance_loc1,
2 or 4 (chosen by the value at the layout) with SET8/SUB8, SET16/SUB16, SET32/SUB32 over a zero field; the FDE's range is a fixup
of end less begin (makeEndMinusStartExpr), folded when it can, else ADD32/SUB32. The temporary labels the pairs name enter the
symbol table as `.L0 `, in their order. Two frame facts of RISCVMCAsmInfo found by the comparison and fixed in RISC-V's hooks: the
CIE's data alignment factor is -8 on RV64 (CalleeSaveStackSlotSize; -4 before, which cfi-advance's RV32 did not show) and the
last FDE is padded to the code pointer's size, 4 on RV32 (`:code-ptr-size`; 8 before). RV6's linker needed nothing: it relocates
SET/SUB already (lld's relocate), and a relaxed object's frames linked by `arbace.asm.riscv64.link` give ld.lld 23.1.7's advances
(104, 4, 4 in the probe), by hand.

**`.prefalign`** (8 lines, the class `:unsupported-directive`'s): AsmParser's `.prefalign LOG2, END, FILL|nop`, a prefalign chunk
(FT_PrefAlign), its padding relaxPrefAlign's in each relaxation pass: the body from the chunk to END summed, the alignment its size
rounded up to a power of two, at most the preferred one, never below the last pass's (the monotone cycle break), the section
aligned to it; an END outside the section LLVM's error with no place; written as NOPs, zeros or the fill byte. Generic (no arch
key): no amd64 or arm64 test writes it.

**Every check run, with its controls:**

| check | before | after |
|---|---:|---:|
| object-verdict whole (`objverdict-results-riscv64.edn`, `--record`) | 15,706 of 15,856 met | **15,739** of 15,856 (94 n/a, 15 by design, 8 deferred `:big-endian`) |
| encode-check | 5,103 encode; reject 3,716 of 3,735 | the same, record unchanged |
| lld-check | 882 of 1,527 (882 of 893 applicable) | the same, "the record holds" |
| relax-check | 4 runs, every stated target | the same |

Only the three rows moved (align-after-relax, cfi-advance, prefalign, each whole); every control failed as it must (object-verdict's
5, encode-check's 6, lld-check's 4, relax-check's 1). The classes `:subsection` and `:cfi-relax` and their marks in
`arbace.asm.riscv64.objcheck` are gone (a regression there is a failure now); `:unsupported-directive` stays for a directive the
object assembler refuses, no line. Differential probes against llvm-mc 23.1.7 by hand (scratch, not a check): 77 subsection files
(orgs, aligns, LEBs, `.option arch`, `.data`, `.pushsection`, `.subsection`, `.previous` in three subsections) byte for byte but 7
(below), 30 frame files under +relax and -relax on RV64 and +c,+relax on RV32 and 12 `.prefalign` files byte for byte, and
cfi-advance, prefalign and align-after-relax themselves byte for byte.

**amd64 and arm64.** What changed in `arbace/asm/obj.ae` for them: `add-chunk!` records `:sub` and `:lorder` (read by RISC-V alone),
the section switches carry a subsection that is always 0 without `:subsections`, `.prefalign` (none of their tests), the FDE range,
advances and last padding unchanged without `:cfi-relax` and `:code-ptr-size`. Their object checks rerun with `--record`, the
records unchanged (git shows no difference): amd64 `object-check musl` (32 of 32 byte for byte), `synthetic` (8 of 8, obj-err 3 of
3), `mc-x86-obj` (49 of 49) and `object-verdict` (1,224 of 1,243 lines, as recorded), every control failing; arm64 `object-check`
(a64-musl 13 of 13 and a64-synthetic 3 of 3 by round trip), `object-check mc-aarch64-obj` (108 of 108 by their own words) and
`object-verdict` (2,890 of 2,890 lines, 1,975 stated encodings, 2,337 texts), 28 controls failing.

**Found, outside the three classes** (RVS77): `.uleb128 A-B` registers its symbols when written (`visit-syms!`), MC's
emitULEB128Value does not, so a label referenced before it is defined takes an earlier place in the symbol table (the probes' 7
files; no recorded line shows it); and ld.lld keeps a ZERO terminator after a static link's last FDE where RV6's linker drops it
(with or without relaxation).

### Proposed (RV9's mechanisms)

- **RVS76 Subsections for amd64 and arm64.** The mechanism is the shared assembler's, enabled by RISC-V's `:subsections` alone
  (the brief: amd64's and arm64's results kept). (a) enable it for both at their next object round, their checks rerun (MC/X86's
  and MC/AArch64's ELF tests with `.text N` would move only toward met); (b) RISC-V's alone. *Recommended: (a)*: it is
  MCObjectStreamer's, not RISC-V's.
  Built as (a) by asm-ordinary-1225 (doc/asm/AMD64.md §7.1).
- **RVS77 The two divergences found.** (a) fix both: `.uleb128`'s symbols registered at their labels and relocations only (the
  object assembler, RISC-V's directive), the static link's .eh_frame terminator as ld.lld writes it (`arbace/asm/link.ae`, after
  rv9-ifunc merges); (b) leave them until a test's line shows them. *Recommended: (a)*: both are small and the probes give their
  references.

## Decided 2026-12-07: RVS46-RVS73 as recommended

The user's decision of 2026-12-07: every proposal raised that day by RV7's, RV8's and RV5/RV6's agents is taken as its
recommendation says. One line a proposal, the option taken (the proposal's text is in its section above):

- **RVS46** (a): the eval's forms are the machine instructions RV3's assembler chose; rv64i expands and compresses nothing itself.
- **RVS47** (a): cycle and instret the instructions retired, time at 10 MHz, all readable from user mode.
- **RVS48** (b) at RV9: the relaxed link for AOT beside the unrelaxed one, the eval taking the relaxed instructions from RV6's pass.
- **RVS49** (a): `bin/rv64i check` essential; `decode-check` and `gen-check` in the full tier.
- **RVS50** (a): `bin/rv64i fp-check --no-programs` in `rv64i-essential`, the whole `fp-check` in `rv64i-check`.
- **RVS51** (a): fpref, Arbace's own exact reference, the only reference of the FP vectors.
- **RVS52** (a): math/big for every FP operation.
- **RVS53** (a): the generated FP programs committed, `fp-check` holding them to what fpref writes.
- **RVS54** (a) now, (b) with a64i's next go-check run: renameat2 riscv64's alone.
- **RVS55** (a): the auxiliary vector as built (`AT_PLATFORM` "riscv64", a choice written as one).
- **RVS56** (a): `bin/rv64i linux-check` and `go-check` in `rv64i-essential`, the controls' timeout cut to 5 s there.
- **RVS57** (a): the Go programs' wanted output their own linux/amd64 output.
- **RVS58** (a): the 19 synthetic programs, both routes, in the crop's essential tier with their digests and controls.
- **RVS59** (a): a failed SC's rd 1, an SC to another page fails.
- **RVS60** (a) now, (b) with RV12: the FP model's judges as built.
- **RVS61** (a): the relaxation differential: each synthetic program also assembled with `+relax`, linked with and without
  relaxation, the verdicts equal.
- **RVS62-RVS65**: the torture packs' block (agent `rv7-torture`); not written in this survey at RV9's base, taken as recommended by
  the same decision when they land.
- **RVS66** (a) now, (b) at RV12: the test's own standard, then gc's amd64 run.
- **RVS67** (a): a64i's budget, 120 s of CPU a program, the 11 over or near it `:speed`.
- **RVS68** (a): the built Go programs pinned by digest, out of git.
- **RVS69** (a): essential `rv64i-go-native` and `rv64i-go-essential`, a weekly `rv64i-goroot` that `:subsumes` them.
- **RVS70** (b): lld-check and go-std-check move to a full-tier step `asm-riscv64-link`.
- **RVS71** (a): IFUNC in a static link built (agent `rv9-ifunc`).
- **RVS72** (a): big-endian RISC-V (riscv32be, riscv64be) `:na`.
- **RVS73** (a): `:cfi-relax`, `:subsection` and `.prefalign` built in the shared object assembler (agent `rv9-mech`).

## As built: RV9, the row (2026-12-07; branch `rv9-row`, from `mac/asm-rv-1207` `1e502c98c`; `mac/rv7-torture` `c36c2d970` merged)

RV9 (§11.3-§11.5, §12, §14): the crop `:asm-riscv64` ("riscv64 asm") enters `test/reap/cells.edn` and `test/crops/crops.edn` in one
commit (RVS2 (a)), with the decisions of 2026-12-07 applied (the section above). Modelled on AX10 (doc/asm/AMD64-SURVEY.md, "As built:
AX10"). Light lane: stage 0 (`ARBACE_HOST_EXE`), TamaGo's go, every run under 1.5 GiB, the corpora extracted from their pins into the
worktree (`REPR_ASM_SRC`); the host was loaded (load average 75-85, other agents), so the times below are high, about three times the
quiet ones rv56-close measured.

**The row** (`test/reap/cells.edn`, after arm64's; the readers of `test/reap/main.ae`):
- read: the round trip (807 files), encode-check's encode level (MC/RISCV's 5,103 stated encodings), its reject level (3,716 of 3,735
  error lines with LLVM's message; 12 deferred, 7 by design), decode-check's dis level (8,216 of 8,258 CHECK lines; 42 `:assembler`
  deferred): 17,842 / 7 / 54.
- eval: `bin/rv64i check`'s eval route (35 programs), `synth --run`'s eval route (19), `go-check` (10 Go programs), `go-check --tools`
  (42 runs of gofmt, vet, compile, asm, link, pack), `goroot-check` (1,144 of 1,179: 5 `:not-riscv64` by design, 19 `:one-process`
  deferred, 11 `:speed` over budget, in the denominator); beside, the forms check (35) and fp-check's vectors (122,016 met):
  1,250 / 5 / 19 (11 over budget).
- AOT: `bin/rv64i check`'s AOT route (35), `synth --run`'s AOT route (19) and the relaxation differential (38: RVS61 (a)), the torture
  packs' AOT path (6,278 of 6,332 programs linked; 52 by design, 2 `:undefined-libgcc` deferred) and runs (6,183 of 6,278 exit 0; 6
  `:ref-fails` by design, 89 deferred: `:abort` 46, `:segv` 40, `:exit-nonzero` 2, `:timeout` 1), the object verdict (15,706 of 15,856
  CHECK lines; `:mach-o` 94 and `:big-endian` 8 n/a, `:mc-dump` 15 by design, `:cfi-relax` 14, `:subsection` 11 and
  `:unsupported-directive` 8 deferred), lld-check (882 of 1,527; 634 n/a, 11 `:ld-ifunc` deferred); beside, encode-check's encode
  level: 29,141 / 73 / 135 (736 n/a).
- print: decode-check's enc level (10,237 of 10,520 CHECK texts; 262 by design: `:fixup` 111, `:insn` 107, `:same-bits` 24,
  `:reloc-text` 15, `:no-text` 5; 21 `:option-state` deferred) and the round trip's mode `:full` (807): 11,044 / 262 / 21.

New readers and records: `:rv64i-fp` (fp-check's record, which now states `:met`); `:asm-rows` takes `:class-of :third` (rows `[ID :pass]`
or `[ID :fail CLASS REASON]`, the torture packs'), `:rows-key` (a map's rows) and `:forms` (a file of one row a line); `:asm-arm64` takes a
class's `:id-match` (riscv64's encode classes); a class's `:status` is its kind when it has no `:kind` (the encode and torture classes).
rv64i's checks write records by route: `bin/rv64i check --record` also `test/asm/rv64i-results-riscv64.edn` (eval/, aot/, forms/ rows,
held on every whole run), `synth DIR --run --record` `test/asm/rv64i-synth-results-riscv64.edn` (eval/, aot/, relax/, norelax/),
`go-check [--tools] --record-results` `test/asm/rv64i-go-results-riscv64.edn` (go/, tools/; the programs and the tools by two runs, each
replacing its own rows); their classes `test/asm/divergences-rv64i.edn` (none).

**RVS61 (a), the relaxation differential** (`test/asm/rv64i/synth_check.ae`'s `build-relaxed`, `synth.bash`): each synthetic program with
its cases' `jal ra, check` written as `call check` (auipc and jalr, R_RISCV_CALL_PLT with R_RISCV_RELAX, as a compiler writes a call),
assembled with `+relax` and linked by RV6's linker relaxed and with `--no-relax`: the relaxed .text is the jal program's size (each call
relaxed to a jal, everything after it moved and every branch fixed), the unrelaxed 4 bytes a call larger (synth-int-alu 10,006 against
10,886); both run on rv64i to exit 0, and the control program (a wrong expectation) exits 5 on all four routes. A first try on the
programs as written (`jal`) relaxed nothing (equal sizes): the call form is what makes the differential bite.

**RVS48 (b), the relaxed link's eval, is not built** (estimate 1 to 1.5 days): the eval lays out placeholders with no fixups
(`arbace.asm.riscv64.eval`), and RV6's relaxation decides by the distances of the final layout and deletes bytes; the eval would need
the relaxation pass run over its placeholders' layout (or the linker's relaxed MCInsts mapped back to forms, finalizeRelax's short
forms) and rv64i's forms check over the moved addresses. The row's cells hold the AOT differential only.

**The crop** (`test/crops/crops.edn`: steps `^(asm-riscv64|rv64i)-`, branches `^mac/(asm-(rv|riscv)|rv\d)`, a control rule for each of
the 18 check families; `test/crops/independence.edn`: five stages at 1, no host at check time, RVS6 (a); the torture packs, made by
hand by clang 23 and riscv-none-elf-gcc 16.2, are inputs in the crop's language, LLS27 (a)'s rule).

**The gate** (`test/gate/crops/asm.edn`, its riscv64 part spliced into `test/gate/steps.edn` by `gate.crops splice` from a fragment of
that part alone, the amd64 and arm64 steps being there since AX10; `gate.crops check`: 0 problems). The groups `:rvgo` and `:rv64i`. Essential,
each step its own chain (GTS215's `:chain-s` is per chain): `asm-riscv64-essential` (round trip, encode-check, relax-check,
go-encode-check; RVS70 (b): lld-check and go-std-check out), `asm-riscv64-obj-essential` (the object verdict's essential list, a chain of
its own so that the first stays under 120 s), `rv64i-essential` (RVS49 (a), RVS50 (a), RVS56 (a): `check`, `fp-check --no-programs`,
`linux-check` with the controls' timeout 5 s), `rv64i-synth-essential` (RVS58 (a), with RVS61's differential), `rv64i-go-essential` and
`rv64i-go-native` (RVS56 (a), RVS69 (a): the Go programs and gofmt's runs on rv64i; the tools and `$GOROOT/test` built and held to their
pins, no rv64i). Full: `asm-riscv64-decode`, `asm-riscv64-link` (RVS70 (b)), `asm-riscv64-objverdict` (`:subsumes` the essential list),
`asm-riscv64-table`, `rv64i-check` (`decode-check`, `gen-check`, the whole `fp-check`). Weekly: `rv64i-goroot` (RVS69 (a): the builds
verified, the corpus run, the Go programs and every tool: `:subsumes` both Go essential steps), `rv64i-torture` (the torture packs'
verify, check and run; weekly until the torture line measures it). `:budgets`: `:asm-riscv64` among `:new-crops`, half a share (RVS19
(a)), `:crops` 12; `:crop-paths :asm-riscv64`; `:crop-pins` (the corpora's tarballs). `bin/lib/rv64i-torture/` joins `arbace_crop_paths`
and the audit's crop rules (RVS20 (a)); `test/gate/gate-key-crops-test.bash` passes.

**The budget, measured by hand under the load** (`/usr/bin/time`, wall, peak RSS): round trip 130 s (1.0 GiB), encode-check 48 s, relax-check
41 s, go-encode-check 54 s, decode-check 165 s (1.4 GiB), lld-check 97 s; `rv64i check` 81 s (1.1 GiB, the driver built cold),
`fp-check --no-programs` 26 s, `linux-check` 52 s (the controls at 5 s), `fp-check` whole 89 s; `synth --run` 11 min 15 s (1.3 GiB:
proofs, the relaxed builds and 80 runs), `go-check` 3 min 17 s (with the two `nodeliver` controls at 60 s each), `go-check --tools`
11 min 0 s (1.5 GiB), `go-check --tools --native-only` 68 s and `goroot-check --build-only --verify` 47 s (cached builds). Quiet,
rv56-close measured the first essential step's checks at 77 s together (here 273 s under the load). **Two essential steps are over
GTS215's 120 s even quiet**: `rv64i-synth-essential` (RVS58 (a) estimated 4 minutes; the differential adds the relaxed builds) and,
under load, `rv64i-go-essential`; RVS78 below.

**Records run and held** (none re-recorded but those named): roundtrip, encode-check, relax-check, go-encode-check, decode-check and
lld-check hold their records; `rv64i check --record` (known.edn unchanged, the route rows new), `fp-check --record` (`:met` added), `synth
--run --record` (digests unchanged, the rows new), `go-check --record-results` and `--tools --record-results` (the rows new). After the
torture packs' merge (their `obj.ae` change: the FP registers' ABI names and `.base64`): the whole object verdict holds (20 min 7 s under
the load, 2.0 GiB; 15,706 met, 102 n/a with `:big-endian`), `rv64i check` holds (73 s), `goroot-check --jobs 4` holds (11 min 4 s, 0.5
GiB). `go-check --tools --native-only` 68 s.

**A fault of RV8's pin, fixed**: `goroot-check --build-only --verify` failed here on 6 programs, all `runindir` (fixedbugs issue11656,
issue15609, issue29612, issue44732, issue46653, issue68526): `go build` in a module stamps the version control state of the directory it
builds in, and the copy of the test's directory lives in the work directory inside the checkout's git tree, so each binary held the
checkout's commit and `vcs.modified` (`go version -m`: `vcs.revision=fe6bb6b5e...`), the pin then rv8-go's commit's. `one.bash` builds them
with `-buildvcs=false` now; `built.sha256` re-recorded (`--build-only --record`: those 6 digests changed, the 1,168 others equal), the 6
run again on rv64i (pass), `--verify` holds.

### Proposed (RV9)

- **RVS78 The synthetic programs' essential step's length.** `rv64i-synth-essential` measured 11 minutes under the load (about 4
  quiet), over GTS215's `:chain-s` 120 s. (a) as built, with `:chain-s-by {:asm-riscv64 300}`; (b) the essential step runs the 19
  programs on the two routes with the digests, the proofs and the controls (RVS58 (a)), and the relaxation differential (the relaxed
  builds and their 38 runs) moves to `rv64i-check` in the full tier (a `synth --no-relax-diff` option and a `--relax-diff-only` run);
  (c) the essential step the integer programs and the controls, every program at night. *Recommended: (b)*: RVS58 (a)'s content stays
  essential, the differential is the night's; then measure quiet, and (a) for what remains over.
- **RVS79 The torture packs in the gate.** `rv64i-torture` is weekly and whole as placed here, unmeasured. (a) as built until the torture
  line measures it; (b) nightly by pack (six packs, `:rotate` over `--producer`/`--level`), the AOT path's essential list in the crops
  tier. *Recommended: (a)*, then the torture line's own proposal.
- **RVS80 RVS48 (b)'s eval of the relaxed link.** Not built (about 1 to 1.5 days: the relaxation pass over the eval's placeholder layout,
  the forms check over the moved addresses). (a) build it after RV9, the differential then three-way (eval relaxed, AOT relaxed, AOT
  unrelaxed); (b) leave the AOT differential as the row's. *Recommended: (a)*, after the goal's other work.
- **RVS81 The oracle tier's riscv64 steps** (§9: `asm-riscv64-table-oracle`, `-object-oracle`, `-link-oracle` on the host `:llvm-mc`) are
  not written; llvm-tblgen, llvm-mc and ld.lld run only by hand (`table oracle`, `lld-objects`). (a) write them in
  `test/gate/crops/asm-oracle.edn` beside arm64's; (b) leave them by hand. *Recommended: (a)*: the oracle tier is where the crop's
  agreement with LLVM's own tools is seen again at each tag.

## As built: RVS74, RVS75, RVS77 (2026-12-07; branch `asm-follow-1207`, from `mac/asm-rv-1207` `7dd78c2e4`)

The user's decisions of 2026-12-07 on RV9's three follow-ups for the amd64 and arm64 crops (RVS74 (a), RVS75 (b), RVS77 (a)), and,
added the same day (13:10 UTC), the Mac's review 613's F1 (a) and L2 (a). RVS76 (subsections for amd64 and arm64) waits for their next
object round. Sources read at the pin, llvm-project 23.1.5: lld/ELF/LinkerScript.cpp (expandOutputSection), SyntheticSections.cpp
(EhFrameSection::finalizeContents), InputSection.cpp and InputSection.h (EhInputSection::split, relocateNonAlloc, relocate,
isDebugSection), Arch/X86_64.cpp, Arch/AArch64.cpp and Arch/RISCV.cpp (getRelExpr), Writer.cpp (updateRelIpltSymbols); llvm/lib/MC's
MCObjectStreamer.cpp (emitULEB128Value), MCAssembler.cpp (registerSymbol) and ELFObjectWriter.cpp. No code copied.

**What changed** (`arbace/asm/link.ae`, `arbace/asm/obj.ae`, `arbace/asm/riscv64/obj.ae`):
- **RVS74 (a)**: `.relro_padding` grows its section to the page and leaves the location counter on every architecture (RV9 had it
  behind `riscv?`), so the next PT_LOAD starts at dot's page offset. Checked by hand against ld.lld 23.1.7: an amd64 object with a GOT
  entry and `.data` now puts `.data` at 0x2031e0 (lld's; 0x203000 before), an arm64 one at 0x230210, every section, segment and symbol
  equal to lld's but `.comment`'s and the offsets it moves.
- **RVS75 (b)**: on x86-64 and AArch64 a defined STT_GNU_IFUNC symbol in an input is refused, `{:link/unsupported :ifunc}`, "STT_GNU_IFUNC
  is not supported for this target (no IPLT or IRELATIVE): NAME in FILE", where it linked silently as a plain function.
- **RVS77 (a)**: the static link's `.eh_frame` ends with lld's 4-byte ZERO terminator on all three architectures (EhFrameSection adds
  one unconditionally; an input's own is dropped at split, as before). RISC-V's `.uleb128 A-B` no longer registers its symbols when
  written (emitULEB128Value makes no visitUsedExpr): a label takes its symbol-table place where it is defined, a symbol named only by an
  LEB's relocation pair at its relocation. A probe (`.uleb128 b - a` before `c:`, `a:`, `b:`) is byte for byte llvm-mc 23.1.7's object
  now and differed before (the order b, a, c).
- **F1 (a), review 613**: the relocations of non-allocated sections are applied as relocateNonAlloc does, on amd64, arm64 and riscv64
  (they were dropped, so every `.debug_*` section of a `-g` link kept the assembler's zeros): the place has no address (P its offset in
  the output section); each type's RelExpr is the target's getRelExpr (x86-64: 8/16/32/32S/64 absolute, SIZE32/64, DTPOFF32/64, PC8-64,
  GOTOFF64; AArch64: ABS32/64, PREL32/64, TLS_DTPREL64; RISC-V: 32/64, ADD/SUB/SET, 32_PCREL, SET_ULEB128 with SUB_ULEB128), anything
  else lld's "unknown relocation (N) against symbol S"; a symbol that is not Defined (a discarded COMDAT's or `--gc-sections`'
  section's, an undefined one, the null symbol) referenced by an absolute or DTP-relative type, or by a ULEB pair, in a `.debug*`
  section gives the tombstone (1 in `.debug_loc` and `.debug_ranges`, -1 in `.debug_names`, else 0), outside them its address 0; a
  PC-relative type is relocated as at address 0 with lld's warning ("has non-ABS relocation"), GOTPC an error.
- **L2 (a), review 613**: `__rela_iplt_end` referenced without `__rela_iplt_start` keeps Arbace's value (the IRELATIVE block's end);
  the class `:rela-iplt-end-alone` (`:design`, lld's line quoted) in `test/asm/divergences-lld-riscv64.edn`, no line of the corpus.
- `bin/repr-asm --arch riscv64 link OBJ... -o OUT` links with `arbace.asm.riscv64.link` (ld.lld's command line, its options too).

**The probe of F1** (`test/asm/link-nonalloc/`, the oracle tier's, by hand: `oracle.bash`): per architecture two objects, one with a line
table, `.debug_info`, `.debug_ranges`, `.debug_loc`, `.debug_names` and a non-debug `.comment.x` referencing its code, a COMDAT function
and an undefined weak symbol, the other the same COMDAT (discarded) referenced from its own `.debug_*` sections; each assembled by
llvm-mc and by Arbace, each linked by ld.lld 23.1.7 and by Arbace: 42 of 42 comparisons equal (six sections and the line table's rows,
for both objects' sources, on three architectures; riscv64 under +relax). Its control: the same objects linked by the line's
`7dd78c2e4` differ at `.debug_info` and `.debug_line`. lld's own riscv-reloc-leb128.s input linked statically with `--gc-sections`:
Arbace's nine ULEB128 errors are ld.lld 23.1.7's, word for word (its lines stay `:ld-shared`).

**Every check run at `4615066f3`, with its controls** (stage 0, every run under 3 GiB):

| check | result |
|---|---|
| amd64 `run-check` | 19 of 19 meet their verdicts, the record unchanged; 5 controls fail |
| amd64 `object-check musl`, `synthetic`, `mc-x86-obj` | 32 of 32, 8 of 8, 49 of 49 byte for byte; 3 + 3 + 3 controls fail |
| amd64 `object-verdict` | 1,224 of 1,243 lines, as recorded; 18 controls fail |
| amd64 `x86i-check` | 46 of 46 programs meet their verdicts and equal the CPU's runs (sys and step lockstep), the record unchanged; 30 controls fail |
| arm64 `object-check`, `mc-aarch64-obj` | 16 of 16, 110 of 110; 13 + 3 controls fail |
| arm64 `object-verdict` | 2,890 of 2,890 lines, 1,975 stated encodings, 2,337 texts; 12 controls fail |
| arm64 `run-check` | 17 of 17 meet their verdicts, the record unchanged; 4 controls fail |
| `bin/a64i check --essential` | 113 of 113 programs, eval and AOT, by their own verdicts; 65 controls fail |
| riscv64 `lld-check` | 951 of 951 applicable met (1,585 lines, 634 n/a), "the record holds"; 5 controls fail |
| riscv64 `object-verdict` | 15,739 of 15,754 applicable met (15,856 lines), as recorded; 5 controls fail |
| riscv64 `relax-check` | every stated target; 1 control fails |
| `bin/rv64i check` | 36 programs pass, the record unchanged; 21 controls fail |

No record moved: the run checks judge their programs' verdicts, not their addresses, and no recorded line of amd64's or arm64's checks
states a linked address, an `.eh_frame` size, a non-allocated section's bytes or an IFUNC. `bin/reap` judges the matrix unchanged (x86-64 asm, arm64 asm and riscv64 asm rows as before) and `bin/crops-score --judge --strict` holds `test/crops/scores.edn` (0 problems): the amd64 and arm64 crops' scores did not move (100.0% completeness, maturity and independence each), nor riscv64's (98.7%).

Left: review 613's F2-F5 and L1, L3-L7 (not decided here); AArch64's GOT relaxation (lld rewrites `adrp`+`ldr` of a GOT entry to `adr`
or `adrp`+`add`, Arbace keeps the GOT load; seen in the RVS74 probe, outside these decisions).

### Proposed (RVS90-RVS91)

- **RVS90 AArch64's GOT relaxation.** ld.lld rewrites `adrp`+`ldr` of a GOT entry (ADR_GOT_PAGE, LD64_GOT_LO12_NC) to `adr`, or
  `adrp`+`add` (AArch64::relaxGot), where Arbace's linker keeps the GOT load: a static arm64 link's code differs from lld's though it
  runs the same. (a) build it, arm64's run and a64i checks rerun; (b) leave it until a test states it. *Recommended: (b)*: no recorded
  line states it and the program's behaviour is the same.
- **RVS91 The non-allocated sections' probe in the oracle tier.** `test/asm/link-nonalloc/oracle.bash` runs by hand. (a) make it a step
  of the oracle tier (beside RVS81's), the host's llvm-mc and ld.lld named as hosts; (b) leave it by hand. *Recommended: (a)*, with
  RVS81.

## As built: RV7, the Linux layer's fixes (612) (2026-12-07; branch `rv7-crt`, from mac/asm-rv-1207 7dd78c2e4)

The Mac's review 612 of rv64i's Linux layer (`queue:reports/612-review-rv64i-linux.md` on `/root/arbace-mac.git`, at `45646a0d9`)
found three faults in the layer rv64i shares with a64i and x86i (`go/arbace/emu`, `go/arbace/crt`) and with C's ci (crt is ci's
runtime). The user decided on 2026-12-07 each as 612 recommends: F1 (a), F2 (a), F3 (a), and the lows fixed where small and clearly
right. crt is embedded in the executable, so this moves `gate_key` (accepted by the user). The review's probes were on the Mac; they
were written again here as Go programs, each failing before the fix (the drivers of `7dd78c2e4`) and passing after, on rv64i and a64i.

### What was built

| file | what |
|---|---|
| `go/arbace/crt/syscall.ae` | F1: `doRead`/`doWrite` (read, readv, write, writev) of a description whose host call may block (`mayBlock`: a pipe, a terminal, a socket; a regular file, a directory or a stream in memory never), while the program has several threads, run on a goroutine of their own (`startIO`, `ioOp`) into or from a private buffer, the ops on one host object in the order the threads asked (`ioTail`); the thread waits as the poller's waits do (`awaitIO`: `Yield`, else a real wait of 200 µs); a read a signal interrupts returns -ERESTARTSYS, its op kept on the description (`pend`) for the restarted or the next read (`takeRead`); a write is not interrupted (a choice). F2: nanosleep, clock_nanosleep (with rem) and pselect6 interrupted: EINTR. F3: fchmod 91, fchown 93, fchdir 81, truncate 76, statfs 137, fstatfs 138 (x86-64's numbers, crt's). `Sys.SyncIO` (the injected fault of F1's controls), `ClockNs` (the wall clocks for emu's timers) |
| `go/arbace/crt/sched.ae` | F2: `Task.Intr`, `Sys.Interrupt` (a waiting task made runnable, as Linux's `signal_wake_up`), `ClearInterrupt`; `futexWait` -EINTR when timed, -ERESTARTSYS (`ERestartSys`, 512) when not; `sleep` returns the time left and whether it was interrupted |
| `go/arbace/crt/sys_linux.ae`, `sys_other.ae` | `hostStatfs` (the 120-byte struct statfs, x86-64's and the generic 64-bit layout alike; the descriptor through `SyscallConn`); ENOSYS on TamaGo |
| `go/arbace/emu/arm64.ae` | the table's new rows: statfs 43, fstatfs 44, truncate 45, fchdir 50, fchmod 52, fchown 55, getitimer 102, setitimer 103, timer_create 107, timer_gettime 108, timer_getoverrun 109, timer_settime 110, timer_delete 111 (riscv64 and arm64 alike: `bin/rv64i linux-check` holds each to musl's and Go's numbers, 98 calls) |
| `go/arbace/emu/timers.ae` | F3: `Timers`, the itimers and the POSIX timers of a machine's process (SIGEV_SIGNAL, SIGEV_NONE, SIGEV_THREAD_ID; TIMER_ABSTIME; overruns), `Due` at a thread's quantum |
| `go/arbace/rv64i/{cpu,signal,thread}.ae` | `pend` (a signal made pending, the target's wait interrupted), `restartable`/`restartCall` (pc back at the ecall, a0 its first argument), `deliver` turning a restart into the restart or -EINTR by SA_RESTART, `deliverPending` restarting a call whose signals were all ignored; the poller's `epollWait` EINTR; a signal sent while a thread waited its turn delivered before its next instruction; `timers`, `timerTick`; L1, L2, L3; the injected faults `syncio`, `nointr`, `nof3` |
| `go/arbace/a64i/{cpu,signal,thread}.ae` | the same for arm64 (pc back at the svc, x0); its comment calling the late signal "a delay, which Linux allows" corrected (612 F2); the injected faults `y`, `i`, `3` (`A64I_INJECT=sys:y`, ...) |
| `test/asm/rv64i-go/{pipewait,sigwait,allthreads,fileops,cpuprof}/` | the probes, `want.txt` each from their linux/amd64 runs (`bin/rv64i go-check --native-only --record`) |
| `test/asm/a64i-go/{pipewait,sigwait,allthreads,fileops,cpuprof}/` | the same programs and wants for a64i (on the M2, `bin/a64i go-check` also runs them natively against these wants) |
| `test/asm/controls-rv64i-go.txt` (go-5 to go-9), `controls-a64i-go.txt` (u612-go-1 to -5) | each probe under the fault that undoes its fix, judged by its own want: must fail |

### The fixes and their probes

- **F1 (pipewait).** A goroutine reads an `os.Pipe` while main ticks three times, then writes; then a goroutine writes 1 MiB into a pipe
  nobody reads yet while main ticks, then drains it. Before: no output, killed at the 40 s timeout, on rv64i and a64i (the reader's host
  read held the baton). After: the ten lines of Linux's run. Control: under `syncio` (`sys:y`) the program hangs again. Only a run with
  several threads takes the new path, so x86i (one thread) and every single-threaded ci program are as before.
- **F2 (sigwait, allthreads).** sigwait: tgkill(SIGUSR1) 200 ms into a 3 s nanosleep, clock_nanosleep, timed FUTEX_WAIT and epoll_pwait
  on a locked thread, then into an untimed FUTEX_WAIT. Before: `err=none early=false` for the sleeps, the timed futex and epoll waits ran
  out, and the untimed wait's handler ran only after its wake. After: EINTR, early, handled, rem not zero; the untimed wait handled while
  it waits and restarted (SA_RESTART), returning only after its wake. allthreads: `syscall.AllThreadsSyscall` (getpid, getppid) with
  four idle locked threads: before, killed at the timeout (the caller spinning in sched_yield); after, `true true` twice. Control: under
  `nointr` (`sys:i`) both fail again. Linux's rule, as modelled: a handler interrupting nanosleep, clock_nanosleep, a timed futex wait,
  epoll_pwait or pselect6 gives EINTR whatever SA_RESTART says; an untimed futex wait, a pipe's read and a blocking eventfd read are
  ERESTARTSYS, restarted after a handler with SA_RESTART, else EINTR, and restarted silently when no handler runs (an ignored signal, a
  fatal one ends the process). rt_sigreturn's own a0 is never taken for a restart.
- **F3 (fileops, cpuprof).** fileops: `File.Chmod`, `File.Chown`, `os.Truncate` (and of a directory, EISDIR), `syscall.Statfs`,
  `Fstatfs`, `File.Chdir` (and of a file, ENOTDIR). Before: ENOSYS from each. cpuprof: `pprof.StartCPUProfile` over a busy 1.5 s, the
  profile's samples counted from its protocol buffer. Before: `false`; after: `true` (8 SIGPROFs on rv64i: the CPU clock counts
  instructions, a nanosecond each, a choice, so a busy wall second on rv64i is tens of milliseconds of CPU). Control: under `nof3`
  (`sys:3`) both fail again.

### The lows

- **L1 fixed** (rv64i, a64i): sigaltstack takes SS_AUTODISARM (and SS_ONSTACK as mode 0, as Linux's do_sigaltstack), reports it back
  in ss_flags; a delivery onto the alternate stack with it disables the stack (Linux's `__save_altstack`), and rt_sigreturn's uc_stack
  restores it with its flag.
- **L2 documented** (rv64i): `threadExit`'s doc states the choice a64i's states (the main thread's exit with others alive ends the process).
- **L3 fixed** (rv64i, a64i): an eventfd read of a zero counter without EFD_NONBLOCK waits as epollWait waits (a signal: ERESTARTSYS),
  EFD_SEMAPHORE reads 1 and takes 1; a write of 2^64-1 is EINVAL.
- **L4 left** (proposal RVS86): a process-directed signal every thread blocks stays in the calling thread's pending set; a shared set
  changes both machines' delivery and the kill path, and nothing Go or the checks run depends on it.

### Left, and why

- A blocking **write** is not interrupted (a signal waits for its end): interrupting it would need the write's bytes taken back or its
  partial count reported, and a restart that knows the write it repeats. A thread blocked writing a full pipe keeps AllThreadsSyscall
  waiting until the write ends (RVS87).
- **poll and ppoll** still report every descriptor ready (crt's model): a musl program that polls a pipe then reads it now waits in the
  read without stopping the other threads, which F1 asked; a real readiness is RVS87's other half.
- **The CPU clocks**: emu's timers count instructions, while crt's clock_gettime(CLOCK_PROCESS_CPUTIME_ID, CLOCK_THREAD_CPUTIME_ID)
  answers the wall time since the start (RVS88).
- **A wall-clock timer** (ITIMER_REAL, a CLOCK_MONOTONIC timer) is looked at every quantum of a running thread: with every thread
  waiting its signal waits for one to run (musl's `alarm` then `pause` would not wake).
- **musl's signal waits** (rt_sigsuspend 133, rt_sigpending 136, rt_sigtimedwait 137, rt_sigqueueinfo 138) remain ENOSYS (RVS89); musl's
  SIGEV_THREAD timers need rt_sigtimedwait.
- A timer's siginfo carries its si_code alone (no si_timerid, si_overrun, si_value: Go reads the code only).

### The checks (no regression)

On the drivers of this branch, on this host (the load at times above 100: another agent's builds and the Rust ticket's):
- `bin/rv64i go-check`: 15 of 15 programs (the ten of before and the five probes), each also native on linux/amd64; 13 controls fail
  as they must (go-5 to go-9 new). `--record-results` wrote the five rows into `test/asm/rv64i-go-results-riscv64.edn`; `bin/reap
  --record` (riscv64's eval cell 1,251 to 1,256 passes) and `bin/crops-score --record` (`test/crops/scores.edn`) followed.
- `bin/rv64i linux-check`: 98 system calls by name, every number musl's and Go's; its 6 data controls and 2 program controls fail as they must.
- `bin/rv64i check`: ok, 21 controls; `bin/rv64i synth .tmp/synth --run`: 80 runs, 0 failing.
- `bin/rv64i goroot-check --jobs 8` (whole): 1,144 of 1,179 pass, the rest `{:not-riscv64 5, :one-process 19, :speed 11}` as recorded,
  its 4 controls failing; 5 min.
- `bin/a64i go-check`: 15 of 15 programs, 13 controls (u612-go-1 to -5 new); `bin/a64i check --essential`: eval and AOT 113 of 113, 64
  controls judged and the slice-foreign one failing; `bin/a64i table-check`: goi's checker over crt, emu and a64i in linux/arm64, no error.
- x86i: `bin/repr-asm x86i-check` (whole, the `x86i-check` step's): 46 of 46 programs meet their verdicts and the CPU's runs, decoded,
  lockstep-equal in the sys and step modes, loaded as Linux loads them; its controls fail as they must.
- ci, on its light path (`tools/cirun` built from this crt; the gate's `c-check-essential` and `c-aot-essential` run on stage 0 and Go
  alone, so no gate build was needed or made): `bin/ci check --only test/c/essential-check.txt` passed every program but
  `compcert/fft.c`, which timed out at a load of 118 (twice, the second alone); run again alone at a load of 50 it passes (42 s), as the
  base `7dd78c2e4`'s cirun does (a single-threaded program: no new path is taken); its controls differ as they must.
  `bin/ci check --aot --only test/c/essential-aot.txt`: 10 of 10 pass, 4 controls.

### Proposals

- **RVS86 L4, the process-wide pending set.** (a) a shared pending set beside each thread's, kill's process-directed signals into it and
  `deliverPending` taking from it (Linux's `shared_pending`), in rv64i and a64i: about half a day with a probe (a signal every thread
  blocks, unblocked by another thread); (b) record it as a divergence. Recommended: (b) until a program needs it (Go never blocks a
  signal in every thread; musl's sigwait, which would, waits on RVS89).
- **RVS87 The interruptible write and poll's readiness.** (a) a pipe's write kept as a pending op like a read's (the restarted write
  answered from it) and poll/ppoll asking a pipe's readiness of the host (a zero-timeout poll of the host descriptor); (b) leave both,
  recorded. Recommended: (b) now, (a) with RVS89.
- **RVS88 The CPU clocks.** (a) rv64i and a64i answer clock_gettime and clock_getres of CLOCK_PROCESS_CPUTIME_ID and
  CLOCK_THREAD_CPUTIME_ID from the instructions (emu's timers' clock), so a program's CPU time and its timers agree; (b) keep crt's wall
  time. Recommended: (a), small (an hour).
- **RVS89 musl's signal waits.** (a) rt_sigsuspend, rt_sigpending, rt_sigtimedwait and rt_sigqueueinfo in rv64i and a64i over F2's model
  (a wait crt's Interrupt ends; rt_sigsuspend's mask swapped and restored at the handler's return); (b) leave them ENOSYS. Recommended: (a)
  when a C program on the machines needs them (the C crop's riscv64 programs, RV12).

## As built: 613's fixes (line table, Zcd, EI_OSABI, CFA folding) (2026-12-07; branch `rv9-dwarf`, from `mac/asm-rv-1207` `7dd78c2e4`)

The Mac's review 613 (`queue:reports/613-review-rv-link-obj.md`, against llvm-mc and ld.lld 23.1.7) and the user's decisions of
2026-12-07: F2 (a), the three mediums fixed, the lows fixed where small and clearly right, L2 (a) (asm-follow records it). Sources read
at llvm-project 23.1.5: `RISCVAsmBackend.cpp` (relaxDwarfLineAddr, relaxDwarfCFA), `MCAssembler.cpp` (relaxDwarfLineAddr, layout's
HasFinalLayout), `MCExpr.cpp` (attemptToFoldSymbolOffsetDifference), `MCObjectStreamer.cpp` (emitDwarfAdvanceLineAddr,
emitDwarfLineEndEntry, absoluteSymbolDiff, emitInstruction, emitValueImpl, emitBytes, emitFill), `MCStreamer.cpp` (endSection),
`MCDwarf.cpp` (MCDwarfLineEntry::make, emitOne), `MCELFStreamer.cpp` and `ELFObjectWriter.cpp` (markGnuAbi), `RISCVELFStreamer.cpp`
(the mapping symbols), `RISCVAsmParser.cpp` (setFeatureBits, resetToArch, `.option exact`), `RISCVMCTargetDesc.cpp`
(updateCZceFeatureImplications), `RISCVISAInfo.cpp` (updateImplication); lld 23.1.5's `Driver.cpp` (inferMachineType) and
`Arch/RISCV.cpp` (the vendor relocations). The oracle: the host's llvm-mc and ld.lld 23.1.7, by hand.

**F2, the line table under linker relaxation** (`arbace/asm/obj.ae`'s `emit-debug-line!`, RISC-V's `:line-relax`): an advance whose
label difference does not fold while relaxing (`relaxed-diff?`, the frame's test made shared) is relaxDwarfLineAddr's: DW_LNS_advance_line
(not for the end), DW_LNS_fixed_advance_pc over a two-byte fixup of the difference (R_RISCV_ADD16/SUB16; written resolved when the
final layout folds it, as MC's data fixup), above 60,000 bytes DW_LNE_set_address over a code pointer's (ADD64/SUB64), then DW_LNS_copy
or DW_LNE_end_sequence. The sequence's end is MCStreamer::endSection's label, an empty fragment at the end of subsection 0 (its TODO:
with subsections, not the section's last byte; join-subsections! keeps `:sub0-end`). Found by the probes and fixed with it: a negative
address advance (entries in two subsections out of layout order) is MC's unsigned delta, advance_pc's ULEB128 of 64 bits (shared:
only RISC-V has subsections); RISC-V's line entry's label is registered after the mapping symbol and the operands' symbols
(`:mc-line-order`: RISCVELFStreamer then MCStreamer::emitInstruction/emitValueImpl, then MCDwarfLineEntry::make), and `.fill` (the
three-operand emitFill RISCVELFStreamer does not override) makes no `$d` (`:fill-no-mapping`): without them the symbol table's order
and its mapping symbols differed from MC's on every `.loc` probe. The linked result: with asm-follow's F1 (`mac/asm-follow-1207`
`4615066f3`, merged in a scratch worktree only), the three line probes' objects, MC's and Arbace's, linked by Arbace give ld.lld's rows
after relaxation, row for row (llvm-dwarfdump); without F1 their addresses stay the assembler's zeros.

**F5, the CFA's folding** (`relaxed-diff?` binds `o/*final-layout*` false; riscv64's `foldable?`): a decision made while relaxing (the
frame's and the line table's advances) sizes only data and a fill of a constant count, as the slow path before hasFinalLayout; an
alignment, `.nops` or a relaxable instruction stops it. The fixups at the final layout keep today's walk. A `:cfa` fixup is never
resolved (relaxDwarfCFA's SET/SUB are literal relocations), even when the final layout would fold it.

**F3, Zcd** (`arbace/repr/asm/riscv64/enc.ae`'s `reset-to-arch`): the string's extensions with RISCVISAInfo::updateImplication's C
rules under its own XLEN (Zcd from C and D, Zcf from C and F on RV32), set under the XLEN before the string's with
updateCZceFeatureImplications, then 64bit. Left: an `.attribute arch` string of the other XLEN (rv64 on riscv32) gives MC features by
the old XLEN but its mapping symbol and attribute from RISCVISAInfo's string; ours names both from the features (the probe `z9` on
riscv32: `.text` equal, the strings not; RVS96).

**F4, EI_OSABI** (`arbace/asm/obj.ae`: `:gnu-abi`, set by `.type ... @gnu_indirect_function` and by entering a SHF_GNU_RETAIN section,
the header's ELFOSABI_GNU, for every arch as MCELFStreamer's; `arbace/asm/link.ae`'s header, one line, coordinated with asm-follow:
without `-m` the first input's EI_OSABI that is not NONE, inferMachineType's, `-m` recorded by riscv64's parser as `:emulation`).

**L1, copySTI's count** (riscv64's `copy-sti-count`): a whole ISA string replayed over the extension features in their keys' order
(each still set cleared with what implies it, each of the string's not set yet set with its implications and the C rules, 64bit when
it changes); `.option exact` and `noexact` count each of exact-asm and relax that changes. **L7, the vendor relocations**
(`arbace/asm/riscv64/link.ae`): R_RISCV_VENDOR and 192-255 in lld's words; on lld's riscv-vendor-relocations.s input (riscv64, static)
ours gives lld's seven errors, lld then two more for the namespace `undef` (an undefined symbol), which ours does not.

**Not fixed, with reasons** (all in `arbace/asm/link.ae`, shared by the three arches and being edited by asm-follow today): L3
(SHN_ABS for `__ehdr_start` where lld gives section 1), L4 (`__global_pointer$` LOCAL HIDDEN ABS where lld keeps it GLOBAL DEFAULT in
`.sdata`), L5 (a global of a discarded section left UND in `.symtab`), L6 (MarkLive's LSDA and CIE under `--gc-sections`): each moves
`.symtab` or the kept sections of every arch's links and their lld checks; RVS95. L2: the user's (a), asm-follow's class.

**The probe** (`test/asm/obj-613/`, the oracle tier's, by hand like asm-follow's `test/asm/link-nonalloc/`): 18 probe files (the
line table's six, the frame's three, F3's five, F4's one, L1's three) and RV9's `test/asm/lld-riscv64/ifunc-static.s`, assembled
by the host's llvm-mc 23.1.7 and by Arbace under one to three `-mattr` sets each, the objects compared byte for byte (43 runs), and
the F4 objects linked by ld.lld and by Arbace with and without `-m`, EI_OSABI compared (8): every one `same`. Its control: the same
script on `7dd78c2e4` (`ARBACE_CHECKOUT`) differs at 41 of its 52 comparisons (with z9 on riscv32; every F2, F3, F4 and F5 probe, L1's imac and attribute probes; the
three under `-relax` with no relaxable code the same, as they must be). L1's thresholds were probed further by hand: 7 option
lines x 11 alignment positions, the R_RISCV_ALIGN decision equal to MC's in 77 of 77 (the review's MC 4 against ours 8 and 3
against 1 gone); 11 of them (`.option arch, +zbb, -c`) differ in their mapping symbol alone (RVS96).

**Every check run, with its controls** (stage 0, light lane; records unchanged, git shows no difference):

| check | result |
|---|---|
| riscv64 object-verdict whole | 15,739 of 15,754 applicable met (15,856 lines: 102 n/a, 15 by design), the record holds; 5 controls fail |
| riscv64 encode-check | encode 5,103 of 5,103; reject 3,716 of 3,735 (classed), the record holds; 6 controls fail |
| riscv64 relax-check | 4 runs, every stated target equal; 1 control fails |
| riscv64 lld-check | 951 of 951 applicable met (1,585 lines, 634 n/a), the record holds; 5 controls fail |
| `bin/rv64i check` | ok, 21 controls fail |
| amd64 object-check musl, synthetic, mc-x86-obj; object-verdict (`--record`) | 32, 8, 49 rows; 1,224 of 1,243 lines; unchanged |
| arm64 object-check, mc-aarch64-obj; object-verdict (`--record`) | 16, 110 rows; 2,890 of 2,890 lines; unchanged |

(55 controls of amd64's and arm64's object checks fail as they must.) No recorded row moved: no MC/RISCV, MC/X86 or MC/AArch64 CHECK
line looks at what changed (RVS97).

### Proposed (613's fixes)

- **RVS94 MC's registration order and `.fill`'s mapping symbol for arm64.** `:mc-line-order` and `:fill-no-mapping` are RISC-V's
  alone here (the brief: amd64's and arm64's records kept); AArch64ELFStreamer emits its mapping symbol before MCObjectStreamer's
  line entry as RISCVELFStreamer does. (a) enable both for arm64 at its next object round, its checks rerun; (b) leave them
  RISC-V's. *Recommended: (a)*: they are MC's streamer order, not RISC-V's.
- **RVS95 L3-L6 in the shared linker.** `__ehdr_start`'s section index, `__global_pointer$`'s binding, a discarded section's
  globals in `.symtab`, MarkLive's LSDA and CIEs under `--gc-sections`: all in `arbace/asm/link.ae` (asm-follow's file today), each
  moving every arch's `.symtab` or kept sections. (a) fix them as lld in one round of the shared linker, the three arches' lld checks
  rerun; (b) record them as classes with lld's lines. *Recommended: (a)*, after asm-follow's F1 merges.
- **RVS96 RISCVISAInfo's string for the mapping symbols and the arch attribute.** MC names `$x<ISA>` and Tag_RISCV_arch from
  RISCVISAInfo (its updateImplication, under the string's XLEN, or from the feature bits for `.option arch, +/-`), ours from the
  feature set: `.option arch, +zbb, -c` (MC keeps `c2p0`: Zca without D implies C) and an rv64 string on riscv32 differ in their
  names alone. (a) keep RISCVISAInfo's extension set beside the features and name from it; (b) leave them (no MC test shows them).
  *Recommended: (a)*: small, and the probes give the references.
- **RVS97 A check that sees 613's fixes without LLVM.** No MC/RISCV test's CHECK line looks at a relaxed line table, the GNU OSABI,
  a pre-final CFA fold or resetToArch's Zcd, so object-verdict cannot see them; only the oracle probe does. (a) Arbace's own object
  tests in MC's form (RUN and CHECK lines, `test/asm/obj-613/`'s probes with the bytes and relocations they must give) judged by
  `arbace.asm.riscv64.objcheck` beside MC/RISCV's, each with a control; (b) the oracle probe alone, at each tag. *Recommended: (a)*.
- Not handled, noted: MCStreamer::endSection's switch adds a fragment to subsection 0 at the end, which moves later subsections'
  layout orders by one, RISC-V's R_RISCV_ALIGN quirk counting it, in a file with `.loc` and subsections (no probe shows it).

## As built: RV7, the torture packs (2026-12-07; branch rv7-torture, from mac/asm-rv-1207 df0101ed3; mac/rv7-core 2acfed5e0 merged for the run level)

RVS12 (a)'s packs: gcc's torture programs as riscv64 assembly made by two independent compilers, musl 1.2.6 and compiler-rt's builtins
made the same way, every program assembled and linked into a static ELF by Arbace's own assembler (RV5) and linker (RV6), and every
ELF run on rv64i (rv7-core's machine). Light lane: stage 0 (`ARBACE_HOST_EXE`), under 2 GiB, no lock, nothing fetched (the pinned tarballs
and Go's module cache were on the host already). Written by `bin/rv64i-torture` (`make`, `verify`, `check`, `controls`, `run`; Makefile
`rv64i-torture-*`), `arbace.asm.riscv64.torture` (assemble, link, judge) and `arbace.asm.riscv64.torture-run` (the run's judge),
`bin/lib/rv64i-torture/cc-wrap`; the data in `test/asm/rv64i/`.

**The corpus** is the C crop's: `test/c/corpora.edn`'s `:torture-execute` (gcc 9.1.0's `gcc.c-torture/execute` with `ieee/` and
`builtins/`, modernc.org/ccorpus2 v1.6.0 in TamaGo's go's module cache, its ziphash checked against the pin), the 1,618 programs that
are not `-lib.c` support files; a `builtins/` program is linked with its `NAME-lib.c` and `builtins/lib/main.c`, as `builtins.exp` does.
The verdict is the C crop's (`test/c/selfref.ae`: `execute.exp`'s, exit 0 passes, a failure calls `abort`). The `.x` files' flags are not
applied (46 files, the epiphany/spu/arm xfails and 3 `-fno-trapping-math`).

**The packs** (RVS62; `test/asm/rv64i/packs/`, 2.3 MB of tar.xz and 1.1 MB of manifests): for each producer, `clang23` (clang 23.1.7,
`--target=riscv64-linux-musl -march=rv64gc -mabi=lp64d -fno-pic -fno-pie -fno-addrsig`) and `gcc16` (riscv-none-elf-gcc 16.2.0,
`-march=rv64gc -mabi=lp64d -fno-pic -fno-pie -D__linux__=1 -D__unix__=1`), four packs, each a deterministic tar.xz (sorted, owner 0, mtime 0,
`xz -9e -T1`; all eight made again by `make` in another work directory have the same SHA-256, which needed `-ffile-prefix-map` and, for gcc's line markers around an inline `asm`, one `sed` of the work directory's name in the text: the only change made to a compiler's output) with `.tar.xz.sha256` and a `.manifest.edn` (the compiler's version line, the flags,
the pins, every member's SHA-256 and size, every program's units, every compile that failed with the compiler's first error):
- `PRODUCER-torture-O0` and `-O2` (the C crop's reference levels): `-std=gnu17 -w -nostdinc -isystem COMPILER-HEADERS -isystem
  MUSL-HEADERS -O0|-O2 -S`, plus the `-Wno-error=` list of the manifest's `:old-c` (gcc 14 and clang 16 turned implicit declarations,
  implicit int and pointer mismatches into errors, and these programs are 1990s C), `-fno-builtin` on a `-lib.c`, and gcc's own
  `-fno-tree-loop-distribute-patterns -fno-tracer` on `builtins/` (`builtins.exp`'s). Members `ID.s`, directories as the corpus's;
  1,552 programs for clang (66 did not compile: 29 GNU nested functions, 18 `__builtin_setjmp`/`longjmp` clang's riscv64 does not have,
  `fields must have a constant size` and `array element size not a multiple of its alignment`, `-Wreturn-mismatch`, a vector assignment, an
  `asm` constraint, a 4G-element array ...: clang's refusals, each in `:failed`), 1,614 for gcc (4: x87's `st(1)` in an `asm`, two array
  alignments, a decimal float type).
- `PRODUCER-musl`: musl 1.2.6 (tarball by the pin of `test/c/corpora.edn`, `./configure --target=riscv64` run with each producer as its
  `CC` for its flags, `make` run with the compiler wrapped by `cc-wrap` to write assembly, so musl's own Makefile chooses the files, the
  riscv64 replacements (`src/*/riscv64/`) and each file's flags): 1,351 units, the 12 riscv64 assembly files taken as they are (a `.s`
  copied; the three `.S` run through the compiler's preprocessor only, the object assembler reading no `#define`) and `crt/crt1.s`.
- `PRODUCER-rtlib`: compiler-rt's builtins from llvm-project 23.1.5 (the pin of `test/asm/corpora.edn`; 149 units, GENERIC_SOURCES,
  GENERIC_TF_SOURCES and `riscv/{fp_mode.c,muldi3.S,save.S,restore.S}` as its CMake lists them for riscv64), the binary128 and 128-bit
  routines (`__addtf3`, `__multi3`, ...) the compilers call; gcc's own libgcc is GPL with the runtime exception and not vendored (RVS64).
The sysroot is `bin/rv64i-torture`'s `sysroot` (the riscv64 variant of `bin/lib/repr-c/sysroot.bash`: musl's `include/`, `arch/generic/bits`,
`arch/riscv64/bits` and the three generated headers by musl's Makefile rules, no host install); each compiler reads its own builtin headers.
`bin/rv64i-torture make` is the oracle tier's, by hand (about 3 minutes a producer); nothing at check time runs a compiler.

**The AOT path** (`bin/rv64i-torture check`, 40 minutes whole, mostly the linker, under 1.5 GiB): each unit assembled by
`arbace.asm.riscv64.obj` (`+m,+a,+f,+d,+c,+zicsr,+zifencei`), each program linked with `crt1.o`, its units and the members of musl's and
compiler-rt's objects it needs (ld's archive rule done on the objects' symbols, there being no `.a`: an object is taken when it defines a
symbol still undefined) by `arbace.asm.riscv64.link` with relaxation. **9,524 of 9,524 units assembled** and **6,278 of 6,332 programs
linked** into static ELFs (the ELFs byte for byte the same on two runs; the record holds each one's SHA-256):

| pack | programs | linked | not linked (class) |
|---|---:|---:|---|
| clang23, -O0 | 1,552 | 1,530 | undefined-support 12, undefined-link-error 3, undefined-builtin 7 |
| clang23, -O2 | 1,552 | 1,540 | undefined-support 3, undefined-link-error 2, undefined-builtin 7 |
| gcc16, -O0 | 1,614 | 1,599 | undefined-support 12, undefined-link-error 2, undefined-libgcc 1 |
| gcc16, -O2 | 1,614 | 1,609 | undefined-support 3, undefined-link-error 1, undefined-libgcc 1 |

Every one of the 54 is a program the producer or the corpus leaves with an undefined symbol (`test/asm/rv64i/torture-divergences.edn`:
a function the test does not define, the `link_error` family that only an optimizing build removes, a `__builtin_` the compiler left as a
call, `__clrsbdi2` of libgcc): **none is an assembler or linker gap**. The gaps the first runs found, now closed, were three, all in the
assembler (RV5's `arbace/asm/riscv64/obj.ae`, shared file, RVS64): `.cfi_offset fs0` (the FP registers' ABI names `ft0-ft11`, `fs0-fs11`,
`fa0-fa7` were not in the DWARF register table: 19 clang programs), gcc 16's `.base64 "..."` directive for long string literals (gas 2.46's;
34 musl units, 31 torture units: decoded in place, the table the RFC 4648 alphabet) and clang's `.addrsig` (every clang unit; llvm-mc writes
`SHT_LLVM_ADDRSIG` for it, lld uses it only for ICF; **not closed**: the clang packs are made with `-fno-addrsig`, RVS63).
The record is `test/asm/rv64i/torture-aot-results.edn` (`bin/rv64i-torture check --record`; each program `[ID :pass BYTES SHA-256 OBJECTS]` or
`[ID :fail CLASS REASON]`, the units by pack), held by `check`: a failure out of every class, a row different from the record's, a program
recorded and not run, each fails the run. **Eight negative controls** (six of the AOT path, two of the run level) (`test/asm/rv64i/controls-torture.txt`, run by `bin/rv64i-torture controls`
and by every whole `check`): a pack with one byte flipped against its pin; a manifest naming one unit by another digest; an assembly file with an
instruction that does not exist (a good file beside it assembles); a compiled program linked with no libc (undefined, as it must); a failure in no
class; a run whose ELF digest is not the record's. Each fails as it must.

**The run level** (`bin/rv64i-torture run`, 1.5 to 2.5 minutes, 4 jobs; rv7-core's `bin/rv64i light` driver, each ELF checked against the AOT
record's SHA-256 first, 20 s a program): **6,183 of 6,278 linked programs exit 0** (the torture's own verdict); 95 do not, none refused by the
machine as unimplemented:

| pack | exit 0 | abort | fault (139) | timeout | other status | gcc 15.2 x86-64 does not pass it either |
|---|---:|---:|---:|---:|---:|---:|
| clang23, -O0 | 1,514 of 1,530 | 7 | 7 | 0 | 0 | 2 |
| clang23, -O2 | 1,505 of 1,540 | 24 | 7 | 1 | 1 | 2 |
| gcc16, -O0 | 1,586 of 1,599 | 1 | 11 | 0 | 0 | 1 |
| gcc16, -O2 | 1,578 of 1,609 | 14 | 15 | 0 | 1 | 1 |

(the last column is a class of its own, `:ref-fails`: 20031003-1 and eeprof-1, which `test/c/ref-gcc15.edn` records failing with gcc on x86-64.)
Of the failing programs, 9 at -O0 and 15 at -O2 fail with both producers, 7 and 20 with clang alone, 4 and 16 with gcc alone: the ones failing
in all four builds are the least likely to be a producer's code, `builtins/abs-1`, `fprintf-2`, `printf-2`, `user-printf`, `ipa-sra-2`,
`pr84339`, `pr84478` (and eeprof-1). **A reproducer**: `int main(){ void *p = malloc(24); free(p); return 0; }` (clang -O0, musl's mallocng) exits
139 on rv64i, `malloc(24)` alone exits 0: musl's `free` of a small block faults, which would explain `ipa-sra-2` (calloc, free), `pr84339`
(malloc, free) and the family; the cause (rv64i's Linux layer, an instruction, mallocng's `madvise`/`munmap`) is not found: nothing here
triages the rest, the classes are `:abort`, `:segv`, `:timeout`, `:exit-nonzero` (`:deferred`, `test/asm/rv64i/torture-run-divergences.edn`), and
`bin/rv64i-torture run` prints the producers' failures set against each other as the triage's input. The record is
`test/asm/rv64i/torture-run-results.edn`; `run` holds the run to it (a passing program that fails, a failure's class that changes).

**What differs from the plan.** §7.3 said "committed as pinned packs ... the pack's shape is RVS12's to settle": settled as above, with two
producers' four packs each, and a third kind (compiler-rt) §7.3 did not name. The `-O0`/`-O2` pair is the C crop's reference pair (`ref-gcc15.edn`'s
`-O0` judge and `:o2` witness); the unoptimized builds are where the compiler's own code is most ordinary, and `-O2` where the optimizer's is not.
The check is 40 minutes whole, over the §11.5 budget: it needs a rotation or a parallel link (RVS65). The relaxed link against the unrelaxed one (§5.3's
differential) is a sample: every 20th clang -O2 program (77, `check --no-relax --only LIST`) linked with `--no-relax` and run on rv64i beside
its relaxed ELF, 73 of them with both ELFs linked: the same exit status in all 73 (the relaxed ones are not smaller as files, the segments' 4 KiB
pages hiding the shrinkage); every program is not done. Not done: `-Os`, `-O3`, `-flto`
and `-fPIC` builds; the `.x` flags; a gate check that `make` reproduces the packs (it did, by hand, into a second work directory: oracle tier's by nature); the run on rv64i's eval route (forms) beside the AOT one.

**Proposals.**
- **RVS62 The packs' shape and place.** (a) as built: `test/asm/rv64i/packs/PRODUCER-{musl,rtlib,torture-O0,torture-O2}.tar.xz`, each with a
  pin and a manifest, 2.3 MB of archives and 1.1 MB of manifests (the manifests list every unit's SHA-256: they could be dropped to the
  archive's pin alone, 0.2 MB, by loss of the member-level check `verify` makes); (b) one archive per producer with the four packs inside (the
  same size, one pin, less to look at, an all-or-nothing update); (c) the `.s` files themselves committed (about 40 MB raw, 8,000 files,
  readable in review, no archive). *Recommended: (a)*; the size is well under the ~30 MB line.
- **RVS63 The producers' flags and clang's `.addrsig`.** (a) as built: clang with `-fno-addrsig` (its default output does not assemble: `.addrsig`
  and `.addrsig_sym`), gcc with `-D__linux__=1 -D__unix__=1` (its ELF target lacks the Linux macros the headers and some programs test), both
  with the `-Wno-error=` list for old C; (b) the assembler takes `.addrsig` and `.addrsig_sym` (writing `.llvm_addrsig` as llvm-mc does, or
  ignoring them) and the clang packs are made again with clang's default flags: the pack then holds what clang writes by default; (c) as (a)
  and also one pack with clang's defaults, kept as a negative case. *Recommended: (b)* when the assembler's owner next touches `obj.ae` (a
  small change: `SHT_LLVM_ADDRSIG` 0x6fff4c03 with the symbols' indexes, which the linker drops); the flags stay as (a) until then.
- **RVS64 Two changes to shared files, and the support library.** (a) as built: `arbace/asm/riscv64/obj.ae` (RV5's) takes `.base64` and the FP
  registers' ABI names in `.cfi_*` (a dozen lines each, `arbace.asm.riscv64.obj`'s own directive hook and register table, nothing else of the
  shared assembler), and the builtins are compiler-rt's for both producers (Apache-2.0 with the LLVM exception; libgcc's soft-fp is GPL with
  a runtime exception, not vendored, so `__clrsbdi2` and a few libgcc-only routines stay undefined: 2 programs); (b) revert the two
  changes and class what needs them `:asm-*` (every gcc 16 program that prints, through musl's `vfprintf`, and 19 clang ones), the packs then showing the gaps only (little of the gcc 16 packs could be run); (c) also
  compile libgcc's soft-fp and `__clrsb` from the gcc 15.2.0 tarball (GPL, pinned) into a fourth pack. *Recommended: (a).*
- **RVS65 The check's budget, and the packs' licenses.** The AOT check is 40 minutes whole (the linker's 6,278 runs; one process, no
  parallelism, `GOMEMLIMIT` 2 GiB) and the run level 1.5: (a) a gate step `rv64i-torture` in the full tier rotated a seventh a night over
  the programs (`:rotate`, the lists `test/asm/rv64i/torture-subsets.txt` made by `bin/gate-subsets`' rule) and an essential subset of
  about 100 programs (clang and gcc, both levels, every class of the corpus) under 2 minutes; (b) the check made parallel (the link jobs
  split into `GOMAXPROCS` processes, about 8 minutes whole) and run whole in `--full`; (c) the AOT check by hand only, the gate holding
  `verify` and `run` (2 minutes). Licenses: the packs are derived from GPL-3.0-or-later programs (as `test/llvm/ir/tx.tar.xz` already
  is), MIT musl and Apache-2.0 compiler-rt; `LICENSE.md` has an entry (the GPL text is in the section of the IR). *Recommended: (b) then
  (a)'s essential subset*; the user's to confirm that committing the torture-derived assembly is as acceptable as the IR was (it is the same
  kind of file).

**Shared files touched.** `arbace/asm/riscv64/obj.ae` (`.base64`, the FP ABI names in `dwarf-regs`), `Makefile` (four targets),
`LICENSE.md` (an entry), `bin/lib/version.bash` (`'bin/lib/rv64i-torture/*'` in `arbace_crop_paths`, RVS20 (a); this one edit moves the gate
key once, as every such list's edit did), `doc/JOURNAL.md`, this file. New: `bin/rv64i-torture`, `bin/lib/rv64i-torture/cc-wrap`,
`arbace/asm/riscv64/{torture,torture_run}.ae`, `test/asm/rv64i/{packs/,torture-*.edn,controls-torture.txt}`. No gate step and no row (RV9,
RVS2 (a)).

## As built: RVS80, the eval route over relaxed links (2026-12-07; branch `614-rv64i-eval-relaxed`, from `mac/asm-rv-1207` `9870988ea`; `mac/rv7-torture` `54c480693` merged)

RVS48 (b) and RVS80 (a), decided 2026-12-07 (queue 614): the eval route links relaxed as AOT does, its layout the linker's
relaxation's: the same deletions, the same final addresses. No second relaxation: RV6's pass (`arbace/asm/riscv64/link.ae`'s
`relax-pass`, lld 23.1.5's `ELF/Arch/RISCV.cpp` relax, relaxCall, relaxHi20Lo12 and initSymbolAnchors as RV6 ported them) runs on
the eval's objects and hands its result to the eval's layout. Light lane: stage 0 (`ARBACE_HOST_EXE`), every run under 1.3 GiB.

**The interface** (`arbace.asm.riscv64.link/link`, two options):
- with `:layout`, the layout also holds `:relax`: `{[FILE SECTION] {:offsets [...] :orig [...] :deltas [...] :types {INDEX TYPE}}}`,
  each relaxed input section's relocations in offset order, their original types, the cumulative bytes deleted through each, and the
  types the pass gave them (R_RISCV_JAL or R_RISCV_RVC_JUMP for a relaxed call, R_RISCV_RELAX for a removed instruction, GPREL_I/S
  or X0REL_I/S for a rebased %lo);
- `:call-rd (fn [FILE SECTION OFFSET])`: relaxCall reads the jalr's rd from the bytes (a c.j only for rd x0); an eval object's
  placeholder is zero, so the eval names it from its MCInst.

**The eval's object** (`arbace.asm.riscv64.eval/assemble-file PATH true`): RV5's assembler under `+relax`, each instruction still a
zero placeholder (AR5's rule: no bits made), but with RV5's fixups of its MCInst kept (`insn-fixups`, their kinds read off the
operands), so the object's relocations, its R_RISCV_RELAX and its R_RISCV_ALIGN are AOT's, as arm64's eval keeps its GOT relocations
on placeholders; a resolved instruction fixup writes nothing; a linker-relaxable instruction marks its fragment and ends it as RV5's
emit-one! does (MCObjectStreamer::emitInstToData), so the alignments' padding and the differences across relaxable code are AOT's.

**The layout** (`forms-text`): each instruction and local symbol at its offset less the bytes deleted by the relocations before it
(lld's anchors: a symbol at x moves by the deletions of the relocations at offsets below x); each instruction the pass changed as it
left it: a call's auipc its `(jal (reg x RD) ...)` (RD the jalr's) or `(c.j ...)` and its jalr dropped, a removed lui dropped, a %lo's
instruction rebased on x0 (X0REL) or on gp (GPREL, under `--relax-gp`, its value less gp); any other deletion (relaxTlsLe's) is the
class `:eval-relax`. The modes (`build-one SRCS MODE`): nil, rv7-core's route unchanged (no `+relax`, `arbace.asm.link`); `:relax`;
`:no-relax` (the same objects linked `--no-relax`, the alignments still shrunk as lld does); `:relax-blind`, the relaxed link's forms
laid out without `:relax` (the controls').

**The checks** (both routes, relaxed and `--no-relax`; each control fails as it must):
- `bin/rv64i check --relax` (`known-relax.edn`): 36 of 36 programs pass on both routes, eval's forms whole against the relaxed AOT
  executables (8,771 forms; branch's calls become jal and its tail c.j, ifunc's calls jal), the runs equal; controls.txt's 21 and
  controls-relax.txt's three fail: r1, r2 (branch's and ifunc's forms laid out blind to the relaxation against their relaxed
  executables) and r3 (ifunc's blind eval run against its AOT run). `--no-relax` (`known-no-relax.edn`): 36 of 36, 8,775 forms, 21
  controls. The default route: 36 of 36, its 36 forms files byte for byte the base's.
- `bin/rv64i synth DIR --run`: rv9-row's relaxation differential (each program's `call check`, `+relax`; `synth_check.ae`'s
  `build-relaxed` taken as is) and the eval of both its links: 19 programs and the control on six routes (aot, eval, relax, norelax,
  eval-relax, eval-norelax), 120 runs, none failing; eval-relax's and eval-norelax's forms whole for all 20 (synth-int-alu: 2,991
  relaxed, 3,211 unrelaxed); the controls fail, with the new `relax-blind` (synth-int-alu's blind layout: 2,819 of 3,211 forms differ).
- `bin/rv64i-torture eval` (`arbace.asm.riscv64.torture-eval`; Makefile `rv64i-torture-eval`): the sample
  `test/asm/rv64i/torture-eval-sample.txt` (every 50th passing program of each pack, 126) with its units, musl and compiler-rt
  assembled with `+relax`, each program linked relaxed and `--no-relax` by torture's own `link` and laid out for eval from the same
  sources in the same order: **126 of 126 both ways, the forms whole but for crt1's gp pair (F1 below), the eval's status and output
  the AOT's**, 164,170 of 164,422 relaxed forms equal (the 252 others the gp pairs), 168,679 of 168,931 unrelaxed; the relaxed and
  unrelaxed AOT runs exit alike in all 126 (all exit 0); X0REL's rebase is met in musl's references to weak undefined symbols. The
  control `relax-blind` (controls-torture.txt): the sample's first program laid out blind, 490 of 1,296 forms differ. 4 minutes 20 s,
  1.1 GiB. By hand, a second sample, disjoint (every 10th passing program from the 6th, 618, `--only`): 618 of 618 both ways, 826,253
  of 827,489 relaxed forms equal and 850,473 of 851,709 unrelaxed (the others the gp pairs), every run the AOT's; 8 minutes, 1.5 GiB.

**Found.**
- F1: RV6's static link leaves a PC-relative reference to a weak undefined symbol the linker defines (crt1's `.weak .hidden
  __global_pointer$`, `lla gp`) at 0: `undef-weak?` in `arbace/asm/riscv64/link.ae` asks the symbol table's state, not the linker's
  reserved symbols (`made` in `arbace/asm/link.ae`), while the layout's `:global` (and ld.lld 23.1.7, by hand: `.sdata` + 0x800)
  gives the reserved value. Every musl program's gp differs between the routes; nothing reads gp (no `--relax-gp`), so the runs agree.
  RVS83.
- F2: the torture packs' AOT path (`bin/rv64i-torture check`) assembles without `+relax` (rv64i's RV64GC), so its objects hold no
  R_RISCV_RELAX and its "relaxed" link relaxes nothing: the relaxed-against-unrelaxed sample of rv7-torture compared two links of the
  same layout. RVS82.

**Not built.** relaxTlsLe in the eval (no TLS specifier in the eval: `eval-specifier`); S-type X0REL and GPREL met in no program (the
code is there; GPREL needs `--relax-gp`); rv7-triage's eval changes (code as data, the aliases) merge when it lands (`build-one` is
where `code-as-data` goes); no gate step (RV9's row).

**Shared files touched.** `arbace/asm/link.ae` (`build`'s riscv64 mode: `relax`, `no-relax`), `arbace/asm/riscv64/link.ae` (`:relax`,
`:call-rd`), `bin/rv64i` (`eval-build`, `check`: `--relax`, `--no-relax`), `bin/rv64i-torture` (`eval`), `Makefile` (one target),
`test/asm/rv64i/{check.bash,judge.ae,synth.bash,synth_check.ae,controls-torture.txt}`, `test/asm/controls-rv64i-synth.txt`. New:
`arbace/asm/riscv64/torture_eval.ae`, `test/asm/rv64i/{controls-relax.txt,known-relax.edn,known-no-relax.edn,torture-eval-sample.txt}`.

### Proposed (RVS80)

- **RVS82 The torture packs' AOT path with `+relax` (F2).** (a) assemble the packs with `+relax`, as their producers' drivers do by
  default (clang and gcc for riscv64-linux relax unless `-mno-relax`), the records written again on the host (`check --record`, `run
  --record`); (b) keep RV64GC without `+relax`, the eval sample the relaxed coverage. *Recommended: (a)*: the packs are what the
  compilers emit for a relaxing assembler; without it the AOT path never tests RV6's relaxation.
- **RVS83 A weak reference to a linker-defined symbol (F1).** (a) `undef-weak?` false for a name the linker defines (`made`, lld's
  addOptionalRegular defines a weak undefined one too), every torture ELF's digest moving once (the records written again on the host);
  (b) leave it, the eval sample holding the gp pair apart. *Recommended: (a)*: ld.lld defines it; the gp pair is then whole.
- **RVS84 The relaxed checks' place.** (a) `bin/rv64i check --relax` beside `check` wherever `check` runs (about 25 s more),
  `--no-relax` and `bin/rv64i-torture eval` in the full tier; (b) all by hand. *Recommended: (a)*.

## As built: RV7, the torture triage (2026-12-07; branch rv7-triage, from mac/asm-rv-1207 9870988ea with mac/rv7-torture 54c480693 and mac/614-rv64i-eval-relaxed 28530bbfa merged)

The 95 failing runs of the torture packs ("As built: RV7, the torture packs") triaged: **one fault, in Arbace's assembler, not in
rv64i**, fixed (26 runs); the other 69 failures are the producers' or the tests', each classed with its reason and, for 52 of them, with
a native x86-64 build of the same program by the same producer failing with the same status. Then, by the coordinator's and the user's
decisions: the guest's /tmp confined (the Mac's review 615), report 614's two findings fixed (crt1's gp, `+relax`; the Mac's RVS83
and RVS82, which `+relax` turned into one more linker gap, fixed too) and review 611's lows.

**The fault: a relocation against a weak alias.** musl's `src/malloc/lite_malloc.c` makes `__libc_malloc_impl` a weak alias of its
static `__simple_malloc` (`weak_alias(__simple_malloc, __libc_malloc_impl)`: `.weak __libc_malloc_impl; __libc_malloc_impl =
__simple_malloc`) and calls it (`tail __libc_malloc_impl`); mallocng's `malloc.c` defines it strongly. `arbace.asm.riscv64.obj`
evaluated the call's fixup through the alias (`arbace.asm.obj/value` follows a variable symbol unless the arch's `*keep-var*` says
not), so the relocation named `__simple_malloc` (a local, in its own section) and the link could not take mallocng's definition:
`malloc` was the bump allocator and `free`'s `get_meta` read a zero `meta` (`ld a4, 16(a0)`, a fault at 0x10). Bisected from the
packs' reproducer (`malloc(24); free(p)`) with `RV64I_STRACE` (two `brk` calls, no mmap: lite_malloc's pattern), the ELF's symbols
(`__libc_malloc` jumps to `__simple_malloc`) and the object's relocations. llvm-mc's rule (MCExpr::evaluateAsRelocatableImpl's
`canExpand`: outside a set a variable whose value is in a section is kept; the ELF writer then keeps a global or weak one and resolves
or relocates a local one as a label) is now `arbace.asm.riscv64.obj/keep-var?`, the object assembler's and the eval's (whose operands
are evaluated as fixups, `*in-set*` false). Four probes (weak, global, local, undefined and `f+2` aliases; calls, `lla`, `.quad`; `+c`
and `+c,+relax`) assemble byte for byte as llvm-mc 23.1.7 writes them. Regression program `test/asm/rv64i/weak-alias.s` with
`lib/strong-alias.s` (exit 1 under the old rule, checked by reverting it for one run). **The amd64 and arm64 object assemblers have the
same fault** (no `*keep-var*` for their ELF writers: on a probe `call wk` / `bl wk` is relocated against `.text.impl`): not changed
(RVS98).

**The 26 fixed**: fprintf-2, ipa-sra-2, pr84339, pr84478, printf-2, user-printf in all four builds, pr42614 at -O0 in both (builtins/abs-1,
the brief's other suspect, is `:x-flags`). 6,183 of 6,278 runs exit 0 before, **6,209** after: clang -O0 1,521 of 1,530 (1,514 before),
clang -O2 1,511 of 1,540 (1,505), gcc -O0 1,593 of 1,599 (1,586), gcc -O2 1,584 of 1,609 (1,578).

**The 69 left, by class** (`test/asm/rv64i/torture-run-triage.edn`, `[ID EXIT CLASS WHY]` a program; the run's judge puts a failure with
that exit status in the class, any other status falls back to the symptom's class and the record shows it; the classes in
`torture-run-divergences.edn`, all `:by-design`; none is rv64i's):

| class | runs | what |
|---|---:|---|
| `:ref-fails` | 6 | as before: gcc 15.2 on x86-64 fails 20031003-1 and eeprof-1 too |
| `:dg-options` | 15 | the test's own `dg-options` (`-fwrapv`, `-fno-strict-overflow`) not applied by the packs: 20040409-{1,2,3}w, 920612-1, 930529-1, pr22493-1, pr23047 (both producers at -O2), pr57124 (gcc) |
| `:gcc-only` | 22 | a GCC behaviour clang lacks: bit-fields wider than int (bitfld-3, bitfld-5, pr32244-1, pr34971 at both levels), the builtins tests' folding (strchr, strncat, strrchr, memops-asm, strstr-asm), `__attribute__((optimize))` (alias-1, pr79043), a label's address in inlined copies (990208-1), the `__*printf_chk` folding (four tests) |
| `:exec-stack` | 8 | gcc's nested functions (nestfunc-3, -5, -6, 20000822-1, both levels): the trampoline on the stack, PT_GNU_STACK RW (the link is lld's), a fetch fault as on Linux (RVS99) |
| `:gcc-version` | 6 | gcc 9.1's expectations the later gccs do not meet: the -chk tests' counts (memcpy, memmove, memset, strcpy, strncpy) and frame-address |
| `:libc-interposition` | 5 | lib/chk.c's vsnprintf over vsprintf, which musl implements by vsnprintf: an endless recursion to the stack's end (pr23484-chk, snprintf-chk, sprintf-chk, vsnprintf-chk, vsprintf-chk) |
| `:x-flags` | 4 | builtins/abs-1: abs-1.x's `-fno-builtin-abs` not applied (all four builds) |
| `:producer-ub` | 2 | clang -O2: 950704-1 (a signed overflow folded away), pr79286 (an out-of-bounds index: clang emits `main` as no instruction, the run falls into the next function) |
| `:frame-pointer` | 1 | clang -O2 20010122-1: `__builtin_return_address (1)` through s0 without frame pointers (the test's dg-skip-if) |

**The timeout** (clang -O2 930529-1) is a real hang, not rv64i's speed: without `-fwrapv` clang makes the loop endless, and the native
x86-64 build times out too. gcc 16 makes the same overflow `__builtin_trap` (an `ebreak`, status 133).

**The evidence** is `bin/rv64i-torture native [--record]` (`bin/lib/rv64i-torture/native`, Makefile `rv64i-torture-native`; the oracle
tier's, by hand: the host's compilers): each failure of the run record but `:ref-fails` built for x86-64 by the host's clang 23.1.7 (the
packs' clang) or gcc 15.2.0 (for gcc 16.2: no gcc 16 for x86-64 here) with the packs' flags but the target's, linked statically with the
host's musl 1.2.6 and run, `[ID STATUS]` held to `test/asm/rv64i/torture-native-results.edn`: 52 of the 63 fail natively with rv64i's
status; the 11 that pass natively are the 8 `:exec-stack` runs (the host's GNU ld honours `.note.GNU-stack "x"`), 20010122-1 and pr79286
(the frame chain and the fall-through differ by target) and gcc's 930529-1 (gcc 15 on x86-64 does not trap), each read in its assembly.
Its control: the record with one status altered must differ. rv64i was also bisected the other way: a call trace (`RV64I_CALLTRACE`: the
last 32 call sites, printed by the light driver after a signal, `rv64i.CallTrace`) named the caller of every `abort` and the recursion of
the -chk tests.

**The guest's /tmp confined** (the coordinator's must-fix, the Mac's review 615: musl's `P_tmpdir` is `/tmp`, and tmpnam's and tmpfile's
files of the torture runs landed in the host's /tmp). `RV64I_TMPDIR` names a host directory that stands for the guest's /tmp:
`emu.MapTmp` maps `/tmp` and `/tmp/X` (after `path.Clean`; `/tmp/../etc` is not under /tmp; a trailing slash kept) and
`emu.TmpPathArgs` lists the generic table's path arguments (openat, mkdirat, unlinkat, symlinkat's target and name, linkat,
renameat2, faccessat, chdir, fchmodat, fchmodat2, fchownat, readlinkat, newfstatat, utimensat, execve); rv64i's `sysCall` puts a mapped
name in the guest's memory 8 KiB below the stack pointer for the call alone (the bytes kept and put back, statGeneric's way; a name that
cannot be placed so becomes NULL, EFAULT, never the host's /tmp). crt is untouched: every absolute path reaches crt's `resolve` already
mapped. Set by `bin/rv64i` (default `.tmp/rv64i/guest-tmp`), `test/asm/rv64i/check.bash` (a directory a run,
`WORK/tmp/NAME.TAG`) and `bin/rv64i-torture run` (a directory a program). `test/asm/rv64i/linux-tmp.s` creates `/tmp/rv64i-tmp-probe`
and reads it back as `/tmp//./rv64i-tmp-probe`; check.bash makes its run's status 99 unless the file is in the run's directory and none
is in the host's /tmp; control c25 (`tmp-missing`) runs it with RV64I_TMPDIR a missing directory and fails as it must. The torture runs
since leave nothing in /tmp.

**Report 614** (`mac/614-rv64i-eval-relaxed` 28530bbfa merged: the eval route over relaxed links; `code-as-data` applied in its
`build-one`, `keep-var?` beside its `*relax*`, both lines' controls in check.bash and judge.ae):
- *Its F1, the Mac's RVS83, decided (a)*: RV6's `undef-weak?` is false for a name the linker defines (`rv-ctx`'s `:made?`, lld's
  addOptionalRegular), so crt1's `lla gp, __global_pointer$` gives `.sdata + 0x800`, ld.lld's value, not 0. `test/asm/rv64i/gp-init.s`
  checks gp against `.sdata + 0x800` (exit 1 when gp is 0: so it ran under the old rule). `bin/rv64i-torture eval` is whole now: 126 of
  126 programs' forms whole with no gp exception (0 programs), 164,422 of 164,422 forms relaxed and 168,931 of 168,931 --no-relax, the
  runs the AOT's, its control relax-blind failing.
- *Its F2, the Mac's RVS82, decided (a)*: `bin/rv64i-torture check` assembles every unit with `+relax` (the producers' default).
  Relaxation then put clang -O2's pr70460 (a computed goto's table of label differences in `.rodata.cst8`, ADD32/SUB32 pairs across
  relaxable calls) in a mergeable section with relocations, which RV6 refused (`:merge-relocs`, AX4's deferred class): **a linker gap,
  fixed** for riscv64 as lld does it (InputFiles.cpp's initializeSections: "We simply handle mergeable sections with relocations as
  non-mergeable", `toRegularSection`), in `arbace.asm.link`'s `read-input`, amd64 and arm64 keeping their refusal (RVS98).
  `test/asm/rv64i/merge-relocs.s` (the pattern by hand under `.option relax`; its object holds the four relocations) passes on both
  routes in the three modes. The torture link rows also name an `:unsupported` failure's reason now (it was empty).
- After both: `check --record` (9,524 units, 6,278 of 6,332 linked, every ELF's digest new) and `run`: **the run record held unchanged**,
  6,209 of 6,278 exit 0, the same 69 failures with the same statuses (nothing newly failing with `+relax` and gp-relative code). The
  relaxed and unrelaxed links compared on a sample (`test/asm/rv64i/torture-relax-sample.edn`: every 20th program of the corpus but
  builtins/ and ieee/, in all four packs, 298 linked both ways): the same exit status in all 298 (295 exit 0; 950704-1 and 20000822-1's
  two builds fail alike, their classes), every relaxed ELF smaller (51,192 bytes in all): the layouts now differ, as the report wanted.

**Review 611's lows** (the Mac's review of rv64i's F and D, `queue:reports/611-review-rv64i-fp.md`):
1. *The eval route SIGILLed any `.word`.* Fixed by decoding (the coordinator's first option): the eval names the code as data of an
   executable section, every non-zero halfword no form covers, `(.word 0x...)` or `(.half 0x...)` (`arbace.asm.riscv64.eval/code-as-data`,
   over the linked ELF's SHF_EXECINSTR sections: an alignment's nops too), and rv64i's `FromForm` decodes it with `Decode`, the instruction
   AOT's route runs; a zero halfword keeps no form (the defined illegal instruction on both routes). The forms check counts such a form
   both routes refuse alike as equal. `fp-rm-static-illegal.s` SIGILLs on eval because its word decodes to a reserved rounding mode
   (`:illegal`, not `:code-as-data`), and its twin `fp-rm-static-legal.s` (the same `fadd.d`, rm 000) exits 1 on both routes; controls
   c22 (`verdict`) and c23 (the new kind `eval-verdict`) hold the twin to the illegal one's verdict and fail, as they must.
2. *fpexec.ae's docstring said the ISA requires SIGILL for a reserved rounding mode*: reworded (the manual makes it reserved; rv64i
   raises SIGILL, as the earlier manual required).
3. *fp-check's 1,832 vectors of the four moves exercise the driver's own copies* (`test/asm/rv64i-fp/go/arbace/rv64ifp/main.ae:118-122`),
   not fpexec.ae's: noted, not changed; the real moves are covered by the programs (fp-box.s, fp-move.s, fp-cmp.s).

**Checks run** (light, under 2 GiB): `bin/rv64i check`, `--relax` and `--no-relax`, 41 of 41 programs each on both routes (five new:
weak-alias, fp-rm-static-legal, linux-tmp, gp-init, merge-relocs; 36 at the merge), controls 25, 28 and 25 failing as they must
(c22-c25 new); `known.edn`, `known-relax.edn`, `known-no-relax.edn` re-recorded; `synth --run` 120 runs, 0 failing; `fp-check` 122,016
vectors, 0 differ, its controls; `go-check` ok, controls go-1..go-4; `bin/repr-asm --arch riscv64 object-verdict` 15,739 of 15,762
applicable (unchanged, its 5 controls) and `lld-check` 951 of 951 after each linker change; `bin/rv64i-torture check --record`, `run
--record`, `eval`, `native`, `controls` (nine, `triage-unclassed` new; relax-blind in `eval`).

**Proposals** (my block, RVS98-RVS101; the Mac's RVS82 and RVS83 are report 614's, decided above).
- **RVS98 Two RV6/RV5 rules for the other ELF arches.** (a) as built: riscv64's alone (the alias rule in `arbace.asm.riscv64.obj`, the
  mergeable section with relocations in `read-input` under EM_RISCV); amd64's and arm64's object assemblers keep resolving a weak or
  global alias's relocation to its target (shown on a probe; their musl programs would meet lite_malloc's fault) and their links keep
  `:link-merge-relocs`; (b) both made the shared default (the alias rule for every ELF writer, Mach-O and COFF keeping theirs), with the
  amd64 and arm64 object checks and runs re-recorded by the asm crop's owner. *Recommended: (b)*, in the asm crop's next window.
- **RVS99 Nested functions' trampolines.** (a) as built: `:exec-stack` by design, the link lld's (PT_GNU_STACK RW whatever the
  objects' `.note.GNU-stack`); (b) GNU ld's rule for riscv64 (an object's `.note.GNU-stack "x"` makes PT_GNU_STACK RWX) and emu's stack
  mapped executable under PF_X as Linux maps it: the 8 runs would then test the trampolines and `fence.i`. *Recommended: (a)*; nested
  functions are GNU C's alone and lld is the model.
- **RVS100 The tests' own options.** (a) as built: `make` gives the corpus's common flags only, 19 runs classed `:dg-options`/`:x-flags`;
  (b) `make` applies each test's `dg-options`, `dg-additional-options` and `.x` `additional_flags` (the packs re-made and re-pinned), as
  gcc's harness does. *Recommended: (b)*: 19 runs become real verdicts at the next `make`.
- **RVS101 The triage's form.** (a) as built: a hand classification (`torture-run-triage.edn`, as the divergences files are) backed by a
  scripted native record (`torture-native-results.edn`); (b) the class computed: a failure whose native status is the same is
  `:native-same` without a row. *Recommended: (a)*: the reasons are the triage's value, and (b) would also pass a fault shared by both
  targets' libc.

**Shared files touched**: `arbace/asm/riscv64/obj.ae` (`keep-var?`), `arbace/asm/riscv64/eval.ae` (fixup evaluation, code as data),
`arbace/asm/riscv64/link.ae` (`undef-weak?`), `arbace/asm/link.ae` (`:made?` in riscv64's context, the mergeable section with
relocations under EM_RISCV), `arbace/asm/riscv64/torture{,_run}.ae`, `go/arbace/rv64i/{forms,cpu,fpexec}.ae`, `go/arbace/emu/riscv64.ae`
and `emu.ae` (MapTmp), the light driver, `bin/rv64i`, `bin/rv64i-torture`, `Makefile` (one target). New: `bin/lib/rv64i-torture/native`,
`test/asm/rv64i/{weak-alias,fp-rm-static-legal,linux-tmp,gp-init,merge-relocs}.s`, `lib/strong-alias.s`, `torture-run-triage.edn`,
`torture-native-results.edn`, `torture-relax-sample.edn`. No key moves (every path a crop path, RVS20 (a); crt untouched); no gate step
(RV9).

## As built: RVS63, clang's `.addrsig` (2026-12-07; branch `615-asm-addrsig`, from `mac/asm-rv-1207` `9870988ea` with `rv7-torture` `54c480693` merged; queue 615)

RVS63 (b), the user's decision of 2026-12-07: the object assembler takes clang's `.addrsig` and `.addrsig_sym`, and the torture packs'
clang side is made again with clang's default flags. Written again from llvm-project 23.1.5 (the corpus tarball's, pinned by
`test/asm/corpora.edn`): `llvm/lib/MC/MCParser/AsmParser.cpp` (parseDirectiveAddrsig, parseDirectiveAddrsigSym), `MCObjectStreamer.cpp`
(emitAddrsig, emitAddrsigSym), `ELFObjectWriter.cpp` (executePostLayoutBinding's AddrsigSyms loop, writeObject's section,
writeAddrsigSection, writeSectionHeaders' sh_link), `include/llvm/BinaryFormat/ELF.h` (SHT_LLVM_ADDRSIG), and lld/ELF's
`InputFiles.cpp` (the SHF_EXCLUDE rule). No code copied.

**The assembler** (`arbace/asm/obj.ae`, `arbace/asm/elf.ae`; target-independent as MC's, so every ELF arch has it; nothing of
`arbace/asm/riscv64/obj.ae` was needed): `.addrsig` asks for the table; `.addrsig_sym NAME` makes the symbol (getOrCreateSymbol: not
registered) and lists it. After the layout each listed symbol, a `.L` one defined in a section replaced by its section's symbol, is
marked used in a relocation, so it is in `.symtab` (with or without `.addrsig`: a section symbol appears). With `.addrsig`,
`.llvm_addrsig` (SHT_LLVM_ADDRSIG 0x6fff4c03, SHF_EXCLUDE, alignment 1, sh_link `.symtab`) enters the section table before `.symtab`,
its bytes after the relocations, unaligned: each listed symbol's index in `.symtab` as ULEB128, duplicates kept, a name never
registered (index 0) left out. A format with a writer of its own (x86-objs' Mach-O and COFF) refuses both directives as before
(`unsupported :directive`). An object with neither directive is written as before.

**The views.** `arbace.asm.arm64.objcheck`'s section-type names, which riscv64's verdict shares, had SHT_LLVM_ADDRSIG at 0x6fffff4c;
ELF.h's is 0x6fff4c03, so llvm-readobj -S's view printed `Unknown (0x6FFF4C03)` and llvm-readelf -S's `0x6fff4c03: <unknown>`; fixed.

**The link.** `arbace/asm/link.ae`'s `ignored?` already drops every SHF_EXCLUDE section, as lld does in any link but `-r`
(InputFiles.cpp: the section discarded whether or not `--icf` reads it); unchanged. A probe: Arbace's link writes the same ELF from an
object with and without `.addrsig` (a `.L` symbol's section symbol among the table's), and so does ld.lld 23.1.7, neither keeping the
section.

**Checks.** Probes byte for byte against the VM's llvm-mc 23.1.7 (a hand oracle; the pinned 23.1.5 is the host's): MC/ELF/addrsig.s
assembled for riscv64, riscv32, x86-64 and AArch64, and riscv64 and riscv32 files with a COMDAT group, indexes past 127, duplicates,
`.L` symbols in two sections, a section's name, a symbol named before it is defined, `.addrsig_sym` without `.addrsig` and an empty
table: every object equal. No file of the object verdicts' corpora has `.addrsig` (MC/RISCV none; MC/ELF is no corpus of Arbace's), so
no class goes and no row moves: riscv64's object verdict 15,739 of 15,762 applicable lines before (the merge, `dde89139f`) and after,
the rows identical, the record unchanged under `--record`; amd64's 1,224 of 1,243 and arm64's 2,890 of 2,890 (1,975 stated encodings,
2,337 texts), each held to its record, every control failing; amd64's `object-check musl` 32 of 32, `synthetic` 8 of 8 (obj-err 3 of 3),
`mc-x86-obj` 49 of 49, arm64's `object-check` (a64-musl 13 of 13, a64-synthetic 3 of 3 by round trip, obj-err 2 of 2) and
`mc-aarch64-obj` 110 of 110 (108 by their own words), as recorded.

**The packs** (`bin/rv64i-torture`): clang23's flags without `-fno-addrsig`. The VM's clang is the packs' (Alpine clang 23.1.7, the
manifests' `:compiler`): made on the VM with the committed flags, the four clang packs had the committed SHA-256s, so the VM made them
again. The new packs differ from the old by added lines alone: `.addrsig` in every compiled unit (musl 1,339 of 1,351, its 12 assembly
files without; rtlib 146 of 149, the three `.S` without; torture 1,593 at -O0 and 1,593 at -O2) and 615, 6, 8,337 and 604 `.addrsig_sym`
lines; the failed compiles are the same 66 a level. `make`'s failure reasons drop the corpus's directory before the 200-character cut
(before, after it: a reason's length depended on where Go's module cache is; the VM's longer path cut 34 reasons a level shorter than
the host's, and with the directory out first 11 a level are longer than the host's cut left them); gcc16's manifests keep the host's
cut until they are made again. `verify`: the eight packs agree with their pins and manifests.

**The records.** `check --record` (whole, 11 minutes on the VM, 1.6 GiB): 9,524 of 9,524 units assembled, 6,278 of 6,332 programs linked,
the same 54 classed failures, the eight controls failing; the AOT record's rows the same but the 3,070 clang23 ELFs' digests (sizes and
object counts unchanged), and those moved with the merge, not with `.addrsig`: at rv7-torture's own commit the VM links clang23 -O0's
20000112-1 to the record's digest, at the merge (`dde89139f`, the old packs) to the new one, its `.eh_frame` CIE's data alignment factor
-8 where it was -4 (RV9's mechanisms: `rv9-mech`'s CalleeSaveStackSlotSize); the merge with the old packs and this branch with the new
link all 3,070 clang23 programs to the same bytes. gcc16's 3,208 are unchanged (its packs have no CFI). `run --record`: 6,183 of 6,278
exit 0, the 95 others in their classes, the record unchanged.

## As built: the line with the torture triage, 615 and 610 (2026-12-07; branch `asm-rv-1207`, from `c385fce52`)

`mac/rv7-triage`, `mac/615-asm-addrsig` and `mac/610-rv64i-arm64` merged into the line (doc/JOURNAL.md, the entry of this date). What
changed beyond the three branches: `bin/rv64i check`'s routes record (test/asm/rv64i-results-riscv64.edn) is the default mode's alone,
`--relax` and `--no-relax` held to known-relax.edn and known-no-relax.edn (the line's RV9 record and the triage's modes met here);
`bin/rv64i synth --run`'s record holds six routes a program (aot, eval, relax, norelax, eval-relax, eval-norelax; reap's cells read
the first four). The torture AOT cell: 6,278 of 6,332 linked with 615's clang23 packs (`-faddrsig`) and the triage's linker; the run:
6,209 of 6,278, the 69 others `:by-design` in torture-run-triage.edn's classes. The crop's scores: completeness 98.71% (99.50% of
what is meant to pass), maturity 100%, independence 100%.

## Plan to 100% completeness (2026-12-07)

The user's goal of 2026-12-07: `asm-riscv64` at 100% completeness in `bin/crops-score`. A plan, read-only at `mac/asm-rv-1207`
`daefce80e`; nothing built. Three agents start the same day on the deferred items, and this plan does not repeat their work:
**read/print** (the reader's 12, `:assembler` 42, `:option-state` 21), **torture** (RVS100 (b)'s flags, `:undefined-libgcc` 2) and
**processes** (`:one-process` 19, `:speed` 11).

### How the score counts

`test/crops/score.ae`: a cell is pass / (pass + design + deferred + pending), and the crop is the mean of its four cells.
**`:budget` is in no denominator of the score.** `cases` leaves it out, although `bin/reap` prints it "in the denominator" of the
matrix. Check: the four cells today are 99.659, 98.132, 99.531 and 97.502, a mean of 98.706. With eval's 11 `:budget` counted, the
crop would be 98.498. WebAssembly's eval cell (3 `:budget`) also scores 100 because of this rule. `:na` is outside both
denominators. So the score needs every `:design`, `:deferred` and `:pending` case to become a pass or a reasoned `:na`. `:speed`
does not move the score, though it stays a real gap in the matrix.

### Precedent

- **arm64's goroot check is not a source of arm64's eval cell.** `test/reap/cells.edn`'s `[:asm-arm64 :eval]` reads only
  `test/asm/a64i-results-arm64.edn`: `bin/a64i check`'s 140 programs on four routes, plus the loader and the forms beside them.
  AR24 recorded `bin/a64i goroot-check` (`test/asm/a64i-goroot-results-arm64.edn`: 1,141 of 1,178; 5 `:not-arm64`, 19
  `:one-process`, 13 `:speed`, the same classes as rv64i's), and ARS94 (a) made it a `--full` step. No row ever named it as a
  source, and a64i's go-check has no record at all. RV9 put rv64i's go-check, go-check `--tools` and goroot-check in RISC-V's eval
  cell. **The two rows are therefore inconsistent:** arm64's 100 does not include the same 24 non-passes. ARS95 (a) kept a64i
  "one process by design". The two rows differ in other places too:
  - arm64's reject level is `:role :beside` (848 non-passes), and RISC-V's is counted;
  - amd64's object verdict is beside, and arm64's and RISC-V's are counted;
  - arm64's and amd64's print cells count the encode check's print level (the CHECK text read, then printed from its forms), and
    RISC-V's print cell counts the decoder's output of the stated bytes, which amd64 keeps beside (`decode-check rt`).
- **`:na` precedent** (doc/CROPS-SCORE.md, the decisions of 2026-11-22 and OC222 (a)). Every precedent is a rule over a verdict
  that a record holds, never a copied list:
  - C's `:dg-unsupported`: a dg selector that is false on the target means "not a test here" (CS195 (a), CP260 (a)).
  - OCaml's `:config-skipped`: ocamltest's own skips, `arch_riscv` and `arch_arm64` among them, checked by `crops.edn`'s
    `:na-rules`.
  - C's run check leaves out the programs that `test/c/ref-gcc15.edn` records `:no-build` (`bin/lib/ci/check`'s
    `no-build.txt`). This is the same torture corpus.
  - C's `:ub-na` and `selfref-out.edn`: no outcome follows from the source. `20031003-1` is already listed there.
  - C++'s `:gcc-dialect`, `:gxx-only-rules` and `:musl-libc`: a GCC behaviour, or a libc assumption, that the target lacks.
  - x86-64's six cross-syntax classes: "nothing defines a round trip llvm-mc's own Intel syntax cannot make".
  - Python's `:fork` and Haskell's `:process` are `:na` for **fork**, the copy of a process image. Spawning by exec is built
    and counted in both (pyi's PY6e, hsi's HE5). The 19 `:one-process` programs use os/exec, which is a vfork followed by an
    execve: a spawn.
  - C's `synth-c23`: a case with no verdict is left out.
- **`:by-design` precedent.** No other crop keeps a by-design case: every other cell in `test/reap/matrix.edn` has design 0 and
  deferred 0. a64i's `:gc-arm64` and rv64i's `:gc-amd64` classes (a reference that fails too) are by design, with 0 rows. C's
  `:speed` keeps its timeouts by design. CS216 (a) gives measured programs a longer budget, `test/c/check-budget.edn`.

### A finding: two `:undefined-support` rows are an assembler fault

`930702-1` (clang -O0 and gcc -O0, "undefined symbol: s0") defines a function named `fp`. Both producers write `call fp` and
`%hi(fp)`/`%lo(fp)`. Arbace reads `fp` as the register s0 and so links against `s0`. gcc 15.2 builds and passes the program
(`ref-gcc15.edn`: status 0), and llvm-mc takes a bare symbol in these operands. These 2 rows are `:pending`, not by design. RVS109
fixes them. They are also the control for RVS105: their reference builds the program, so the rule must refuse them.

### The classes

Count: rows today. Rec.: (a) build, (b) `:na`, (c) by design stays. Agent-days are one agent's working days. "Agent" means the
row is in the scope of one of the three agents above.

| cell | class | count | rec. | approach (rule for `:na`) | precedent | estimate |
|---|---|---:|---|---|---|---|
| read | `:assembler` | 42 | (a) | Run `llvm-mc -assemble \| llvm-objdump -d` as Arbace's object assembler (RV5) followed by the object verdict's objdump view, which the object verdict already uses. 28 lines are generic or mapping symbols. 14 are vendor (`branch-targets-xqci` 9, `-xcv` 5): built where no vendor relocation is needed, else `:vendor` `:na` under RVS4 (a) (RVS111) | arm64 and amd64 dis levels, all passing | agent (read/print): 0.5-1 |
| read | `:reader-syntax`, `:rvv-constraints`, `:rvy-base`, `:spell-suggestion` | 12 | (a) | LLVM's token message; the RVVConstraint flags in the table; RISCVISAInfo's Y base; RISCVMnemonicSpellCheck's edit distance | arm64's reject level is beside, so there is no counted precedent | agent (read/print): 1.5 |
| read | `:unanchored-fuzz` | 3 | (a) | Judge these CHECK lines as FileCheck does: each error found in order after the previous match, not tied to its own line | the test's own verdict (2026-11-07) | 0.25 |
| read | `:unchecked-prefix` | 4 | (b) R1 | The test states no verdict: no RUN line's FileCheck reads the prefix | C's synth-c23 with no verdict; arm64's 59 (beside) | rule |
| eval | `:one-process` | 19 | (a) | See "processes" below | Python and Haskell spawn counted | agent (processes): 3-5 |
| eval | `:not-riscv64` | 5 | (b) R2 | The program's `//go:build` excludes linux/riscv64 by Go's driver's own `shouldTest`, which the judge already evaluates | C's `:dg-unsupported`, OCaml's `arch_*` skips; a64i's `:not-arm64` | rule |
| eval | `:speed` | 11 (`:budget`) | (a) | rv64i decoded-instruction pages (a64i's queue 303: 2.15x on the same corpus). For any program still measured over the limit, a per-program budget list in the weekly step (CS216 (a)), which revisits RVS67. The score does not count these 11 | C's CS216 (a); WebAssembly's 3 | agent (processes): 1-2 |
| AOT | `:undefined-libgcc` | 2 | (a) | `__clrsbdi2` (and `si2`, `ti2`) as Arbace's own clean-room unit, `clz(x ^ (x >> 63)) - 1`, in a support pack beside compiler-rt (RVS64 kept libgcc out). The 2 programs then link and run | compiler-rt as the packs' library | agent (torture): 0.25-0.5 |
| AOT run | `:dg-options`, `:x-flags`, and `:ref-fails`' 4 `eeprof-1` runs | 15 + 4 + 4 | (a) | RVS100 (b): `make` applies `dg-options`, `dg-additional-options` and `.x` flags. `eeprof-1`'s `-finstrument-functions` makes it pass by its own verdict, as C's derived note says. The packs are made again and pinned again by hand | gcc's harness | agent (torture): 1 |
| AOT | `:undefined-support` (930702-1) | 2 | (a) | The `fp` fault above (RVS109) | none needed: a fault | 0.25 |
| AOT run | `:exec-stack` | 8 | (a) | RVS99 (b) (RVS108): for EM_RISCV, an object's `.note.GNU-stack "x"` makes PT_GNU_STACK RWX, as GNU ld (gcc16's own linker) does. emu then maps the stack executable under PF_X. `riscv_flush_icache` (259) and `fence.i` must make the decode cache see the trampoline | GNU ld for GNU's output; a64i's SMC control | 0.5-1 |
| AOT | `:undefined-support` (28), `:undefined-link-error` (8), `:undefined-builtin` (14) | 50 | (b) R3 | The producer, or the reference, does not make a linkable program on any target: `ref-gcc15.edn`'s `:no-build`, or the same producer's native link failing on the same symbols (`bin/rv64i-torture native` extended to link rows). This is the C crop's own exclusion on the same corpus. clang's other refusals are already out of the pack | C's `no-build.txt`; C++'s `:gcc-dialect` | 0.5 (rule, native record) |
| AOT run | `:gcc-only` (22), `:gcc-version` (6), `:libc-interposition` (5), `:producer-ub` 950704-1 (1) | 34 | (b) R4 | The producer's own program fails the test's standard natively, with the same status (`torture-native-results.edn`), and the triage's reviewed reason names a GCC-only behaviour, another gcc version's expectation, or a glibc assumption. Both conditions are required | C++'s `:gcc-dialect`, `:gxx-only-rules`, `:musl-libc`; x86-64's cross classes | rule |
| AOT run | `:ref-fails` 20031003-1 (2), `:producer-ub` pr79286 (1) | 3 | (b) R5 | Undefined behaviour: no outcome follows from the source. Each case is entered in `selfref-out.edn`'s format with its clause (20031003-1 is already there: C23 6.3.1.4) | C's `:ub-na`, `selfref-out.edn` | rule |
| AOT run | `:frame-pointer` | 1 | (b) R2 | The test's own `dg-skip-if` for `-fomit-frame-pointer` holds for clang -O2 (the manifest's flags) | C's `:dg-unsupported` | rule |
| AOT | `:mc-dump` | 15 | (b) R2 | `# REQUIRES: asserts`: lit marks the test UNSUPPORTED on the pinned release llvm-mc 23.1.5. Its text is MCAssembler's internal debug dump, not an object | C's `:dg-unsupported`; the brief's example | rule |
| print | `:option-state` | 21 | (a) | `.option arch/rvc/norvc/exact/push/pop` state in the decode check | none needed | agent (read/print): 0.5-1 |
| print | `:same-bits` | 24 | (a) | Pair the bytes with the test's own disassembly-run text (`rvzicbop-valid`'s CHECK-OBJ states `prefetch.i`) where the file states one; else as `:fixup` below | LLVM's decoder tables | 0.25 |
| print | `:fixup` (111), `:insn` (107), `:reloc-text` (15) | 233 | (a) | RVS107: build the encode check's print level (the CHECK line read, then printed from its forms; `.insn` printed back as llvm-mc's Insn* does), as arm64's AR2 does. A decode row in these classes passes when the print level passes the same line (C's CR1 (a) `:own-elsewhere`, with per-line ids in the decode record) | arm64's and amd64's print levels; C's CR1 (a) | 1.5-2.5 |
| print | `:no-text` | 5 | (b) R1 | No run states a text for the encoding: there is no verdict | as `:unchecked-prefix` | rule |

**Processes (`:one-process`)**: os/exec's child is `clone(CLONE_VFORK|CLONE_VM)` followed by `execve`. No copy of the image is
needed. The plan:
- In `emu.Kernel`, which rv64i, a64i and x86i share, run the vforked child as a thread on the parent's address space with its own
  descriptor table, the parent suspended, until `execve`.
- `execve` then loads the named ELF into a new address space in a new emulated process, a goroutine with its own pid, and the
  parent resumes.
- `exit_group` makes the status that `wait4` and `waitid` return, with SIGCHLD. Pipes are shared across processes. `pidfd_open`
  stays ENOSYS, so Go falls back to wait4.
- The programs run `go`, `go tool compile` and `go tool link`. A riscv64 build of the go command joins go-check `--tools`' pinned
  builds, and the emulated GOROOT's `bin` maps to them, so the whole tree runs on rv64i (ARS95 (c)). Handing the child to the host
  instead (ARS95 (b)) would run an amd64 process at check time.
- Risk: a nested build on rv64i takes tens of seconds, so some of the 19 may become `:speed` (`:budget`). The score does not count
  those, but the matrix does.
- Built in `emu`, the same work closes a64i's 19 (RVS102).

### Totals

| | read | eval | AOT | print | crop |
|---|---:|---:|---:|---:|---:|
| today | 99.659 | 98.132 | 99.531 | 97.502 | **98.71** (99.50 without by design) |
| the three agents' builds alone | 99.961 | 99.611 | 99.616 | 97.687 | 99.22 |
| every build in the table (a) | 99.978 | 99.611 | 99.650 | 99.956 | **99.80** |
| builds and the `:na` rules R1-R5 | 100 | 100 | 100 | 100 | **100.00** |

The builds row assumes that every row a build reaches passes. The cases are: the 4 newly linked programs (`930702-1`,
`builtin-bitops-1`) linked and run, RVS100's 23 runs exiting 0, the 42 `:assembler` lines including the vendor 14, and the print
level meeting all 233. The figures without by design are 100 in both of the last two rows. Variants:
- R4 and R5 left by design (37): 99.97.
- RVS107 not taken: 99.49.
- `:exec-stack` not built: 99.99.

Estimate beyond the three agents: about 4.5 to 6.5 agent-days. This covers RVS107 (1.5-2.5), RVS108 (0.5-1), RVS109 (0.75) and the
`:na` rules with their record keys and controls (1-1.5, including R3's native link rows). The `:na` rules mark 50 + 34 + 3 + 21 + 9
= 117 cases, whose rows and reasons are kept.

### Why the `:na` rules do not hide a gap

Each rule is keyed on a verdict that a record or the test itself holds:
- R1: the RUN lines and the stated texts;
- R2: the `//go:build` line, `dg-skip-if` against the pack's manifest, `REQUIRES:` against the pinned build;
- R3: `ref-gcc15.edn`'s `:no-build`, or the native link record;
- R4: the native run record, plus the triage's reason;
- R5: an entry in `selfref-out.edn`.

`crops.edn` gains `:na-rules :asm-riscv64`, as OCaml's OC222 (a) did. `crops.score` checks every `:na` class of the row against its
key. Its negative controls must fail:
- `930702-1` classed R3 (its reference builds it);
- an `:exec-stack` run classed R4 (it passes natively);
- a test without `REQUIRES: asserts` classed `:mc-dump`.

A row that its record passes is never `:na`. The finding above is the demonstration: an honest key turned up a fault that a class
had hidden.

### Proposals (RVS102-RVS111)

- **RVS102 The goroot source, and arm64's row.**
  - (a) Count it in both rows: arm64's eval cell gains `bin/a64i goroot-check`'s record in the commit that lands the process work
    for both machines, with R2 applied to `:not-arm64` too. arm64 holds 100 then; if the source were added earlier, arm64 would
    be 99.65.
  - (b) Make RISC-V's goroot-check `:role :beside`, as arm64's is by omission: eval reaches 100 at once, and the 19 and 11 stay
    visible but uncounted.
  - (c) Leave both as they are.
  *Recommended: (a).* Consistency means one rule for both rows. (b) would remove a real gap from the count. a64i's records need
  the Mac (its reference is the M2's CPU).
- **RVS103 R1, no stated verdict (`:na`)**: `:unchecked-prefix` 4 and `:no-text` 5, plus arm64's `:unchecked-prefix` (beside) for
  consistency. (a) `:na`; (b) by design. *Recommended: (a).*
- **RVS104 R2, the test's own exclusion (`:na`)**: `:not-riscv64` 5 (and a64i's `:not-arm64` 5), `:frame-pointer` 1 and
  `:mc-dump` 15. (a) `:na`, keyed as above; (b) by design; (c) build `:mc-dump`, which means porting MCFragment's debug dump,
  1-2 days of matching an internal format. *Recommended: (a).*
- **RVS105 R3, a program its producer or reference does not build (`:na`)**: 50 torture links. (a) `:na`, keyed on
  `ref-gcc15.edn`'s `:no-build` or the native link record; (b) take them out of the AOT path's program list, as `bin/lib/ci/check`
  does for C (the same effect, less visible); (c) by design. *Recommended: (a).*
- **RVS106 R4 and R5, the producer's program fails natively, or has undefined behaviour (`:na`)**: 34 + 3 runs.
  - (a) `:na` with both keys (native same status and the triage's reason; `selfref-out.edn` for UB);
  - (b) pass by the native verdict (RVS101 (b)'s form), not recommended: it would pass a fault that both targets' libc share;
  - (c) by design, which leaves the crop at 99.97.
  *Recommended: (a).* These are the producers' programs, and no assembler or machine could pass them.
- **RVS107 The print cell's text that bytes cannot carry**: 233.
  - (a) Build the encode check's print level beside, and let a decode row pass by the print level's verdict on the same line (C's
    CR1 (a)).
  - (b) Make the print level a counted source and mark the decode classes `:na`.
  - (c) Move `decode-check enc` beside, as amd64's `rt` is, and count the print level.
  *Recommended: (a).* It keeps the decoder's 10,237 counted and judges each of the 233 lines.
- **RVS108 Nested functions' trampolines (RVS99 again)**: (a) build RVS99 (b) (GNU ld's PT_GNU_STACK rule under EM_RISCV, an
  executable stack under PF_X, `riscv_flush_icache`); (b) keep RVS99 (a): 8 by design, 99.99. *Recommended: (a).* The producer's
  own linker honours the note, and the runs then test `fence.i` against the decode cache.
- **RVS109 The small by-design builds**: the `fp` symbol fault (2 rows reclassed `:pending`, then fixed), `:unanchored-fuzz` by
  FileCheck's order rule (3), and `:same-bits` paired with the test's disassembly text (24). (a) Build all three, 0.75 day, one
  small task. *Recommended: (a).*
- **RVS110 `:speed` and the budget.** The score ignores `:budget` (see "How the score counts"). (a) Build the decode cache
  (processes agent), then a per-program budget list in the weekly `rv64i-goroot` for the programs still over the limit (CS216
  (a)'s form). This revisits RVS67 for those programs only. (b) Also make `crops.score` count `:budget`, a question for every
  crop (WebAssembly's eval would be 99.995). *Recommended: (a)* now, with (b) as a separate question.
- **RVS111 The 14 vendor lines of `:assembler`.** (a) Build them with the 28 where the assembler resolves the branches without a
  vendor relocation; (b) `:vendor` `:na` under RVS4 (a) (vendor objects not recorded), as the object verdict does. *Recommended:
  (a), with (b)* for any line that needs Xqci's relocations or relaxation.

Order: the three agents' work and RVS109 first. Then RVS107 and RVS108 (new tasks). Then the `:na` rules with their controls,
in one commit after the user's decisions, with `bin/reap --record` and `bin/crops-score --record` re-run.

### Decided 2026-12-07: RVS102-RVS111 as recommended

The user's decisions of 2026-12-07 (doc/JOURNAL.md, "the plan to 100%"):

- **RVS102** (a), the user, 2026-12-07: count the goroot check in both rows. arm64's eval cell gains `bin/a64i goroot-check`'s
  record in the commit that lands process emulation for both machines, with R2 applied to `:not-arm64`.
- **RVS103** (a), the user, 2026-12-07: R1 (no stated verdict) is `:na`: `:unchecked-prefix` 4, `:no-text` 5, and arm64's
  `:unchecked-prefix`.
- **RVS104** (a), the user, 2026-12-07: R2 (the test's own exclusion) is `:na`: `:not-riscv64` 5 and `:not-arm64` 5,
  `:frame-pointer` 1, `:mc-dump` 15.
- **RVS105** (a), the user, 2026-12-07: R3 (a program its producer or reference does not build) is `:na`: 50 torture links, keyed on
  `ref-gcc15.edn`'s `:no-build` or the native link record.
- **RVS106** (a), the user, 2026-12-07: R4 (the producer's program fails natively with the same status, plus the triage's reason)
  and R5 (undefined behaviour, `selfref-out.edn`) are `:na`: 34 + 3 runs.
  R4's "same producer" is the same producer at the nearest native release (D625-1 (a), the user, 2026-12-08): gcc 16.2 is
  not packaged natively for x86-64, and the gcc16 packs' 11 R4 rows (6 `:gcc-version`, 5 `:libc-interposition`, all
  `gcc16-torture-O2/...`) were run natively from gcc 15.2.0's build (the native record's header). Each of those rows records
  its native producer in `torture-run-triage.edn` (a fifth field `{:native-producer "gcc (Alpine 15.2.0) 15.2.0"}`), and
  `crops.score`'s `native-producer-ok?` requires it for a pack whose release the header names for no producer: one of the
  header's producers, of the pack's own producer (gcc), with self-test controls (no producer, clang's, a release the header
  does not name). The rows stay `:na`.
- **RVS107** (a), the user, 2026-12-07: the encode check's print level is built beside, and a decode row in `:fixup`, `:insn` or
  `:reloc-text` passes by its verdict on the same line (C's CR1 (a)).
- **RVS108** (a), the user, 2026-12-07: nested functions' trampolines are built (RVS99 (b): GNU ld's PT_GNU_STACK rule under
  EM_RISCV, an executable stack under PF_X, `riscv_flush_icache`).
- **RVS109** (a), the user, 2026-12-07: the `fp` symbol fault (2 rows reclassed `:pending`, then fixed), `:unanchored-fuzz` by
  FileCheck's order rule, and `:same-bits` paired with the test's disassembly text are built.
- **RVS110** (a), the user, 2026-12-07: the decode cache, then a per-program budget list in the weekly `rv64i-goroot` for the
  programs still over the limit (RVS67 revisited for those alone). `crops.score` keeps `:budget` out of completeness. Built on this
  branch: bin/reap's wording (`test/reap/main.ae`'s docstring and its cell text, "over budget, outside completeness's denominator")
  and doc/CROPS-SCORE.md's definition now say what `crops.score` computes. `bin/reap`: 60 of 60 cells, 0 problems, the matrix
  record unchanged. `bin/crops-score --judge --strict`: 0 problems, riscv64 assembly 98.7 / 99.5 / 100.0 / 100.0 and WebAssembly
  100.0, unchanged. Earlier dated records that quote the old words (this survey's RV9 section, doc/wasm/WASM-SURVEY.md,
  doc/go/GOI-DESIGN-REVIEW.md) stay as written.
- **RVS111** (a), the user, 2026-12-07: the 14 vendor `:assembler` lines are built with the 28 where no vendor relocation is needed,
  else `:vendor` `:na` under RVS4 (a).
- **RVS130** (the user, 2026-12-08, with D625-1/2/3; RVS122 was taken): a64i's goroot `:speed` class (`:budget`) is kept, a
  program over its budget in test/asm/a64i-goroot/budget.edn (RVS110 (a)'s form, RVS121); its `:decided` cites it, so D625-2
  (a)'s check takes it.

**Who builds what:**
- the torture agent: R3-R5, `:frame-pointer`, `:exec-stack` (RVS108) and the `fp` fault, plus its own RVS100 (b) and
  `:undefined-libgcc`;
- the read/print agent: R1, `:mc-dump`, `:same-bits`, `:unanchored-fuzz` and the vendor lines (RVS111), plus its own reader's 12,
  `:assembler` and `:option-state`;
- the exec agent: `:one-process`, `:speed`, `:not-riscv64` and arm64's goroot source (RVS102);
- a new agent: the print level (RVS107).

**Open, not decided:** the other mismatches between the assembly rows found above. None is part of these decisions.
- arm64's encode check reject level is `:role :beside` (848 non-passes), while RISC-V's is counted. amd64 has no reject level in
  its row.
- amd64's object verdict is beside (19 non-passes), while arm64's and RISC-V's are counted.
- The print cells' sources differ. arm64's and amd64's count the encode check's print level (the CHECK text read, then printed
  from its forms). RISC-V's counts the decoder's output of the stated bytes, which amd64 keeps beside (`decode-check rt`, AOT).
  RVS107 adds the forms' print level to RISC-V beside, not counted.

## As built: RV9+, the read and print deferred (2026-12-07; branch rv100-readprint, from mac/asm-rv-1207 daefce80e)

The read cell's and the print cell's deferred classes this branch could turn into passes, by the encoder, decoder and checks, each
judged by the test's own CHECK lines (no LLVM tool at check time; llvm-mc 23.1.7 run by hand only to compare messages).

**Encode check, reject level** (arbace.repr.asm.riscv64.enc, encheck): 3,716 to 3,740 of 3,744 lines (9 new: the suggestion lines of
invalid-instruction-spellcheck are judged now that their text is LLVM's).
- `:spell-suggestion` 1: RISCVMnemonicSpellCheck ported (AsmMatcherEmitter's emitMnemonicSpellChecker: edit distance at most 2 without
  replacements, StringRef::edit_distance's indel form, candidates in the matcher table's order, only mnemonics whose features hold);
  every suggestion list of the corpus equals llvm-mc's. The text-alone rule of encheck takes `did you mean: ...` as it took the
  feature lists.
- `:rvv-constraints` 2: validateInstruction's RVV checks ported; the table holds each instruction's VS1VS2Constraint (`:vconstraint`,
  231) and VMConstraint (`:vm-constraint`, 474), `table gen` again (nothing else moved); the register group is the operand's LMUL or
  a segment load's NF; Zvvfmm's `v0.scale` rule too.
- `:rvy-base` 6: RISCVISAInfo's `y` base (rv32y/rv64y, implying i) and checkDependency's rules (Zcd, Zcmp, Zcmt, Zclsd, Zcf, xwchc,
  the RV32-only list) on the implied set; Zvl's rule not ported (no line needs it).
- `:reader-syntax` 3: `.insn`'s raw form and a pseudo jump's `%` specifier refused with MCAsmParser's "unknown token in expression".
- `:unanchored-fuzz` 3 (RVS109 (a)'s order rule): rv32c-fuzzed-invalid's error lines name no line, and their texts are stale; LLVM's
  own run passes them because FileCheck finds each unanchored line, in order, in the diagnostics with their echoed source lines.
  encheck now builds that stream (`<stdin>:L:1: error: MSG`, the source line, the caret) and searches the run's unanchored lines in
  file order from the previous match, as FileCheck does; Arbace's messages for the three statements are llvm-mc 23.1.7's.
- `:unchecked-prefix` 4: `:na` (RVS103 (a), R1), the reasons kept.
Controls (test/asm/controls-encode-riscv64.txt, five new, a control may now replace the subject's statement): a raw `.insn` given
another's message, a suggestion list, an overlap message, a Y-base message, a fuzz line's statement replaced by a valid one.

**Decode check** (arbace.asm.riscv64.decode-check). dis 8,216 to 8,258 of 8,258: `:assembler` 42 (Disassembler/RISCV's
branch-targets, -xcv, -xqci and riscv-mapping-symbols, the 14 vendor lines of RVS111 (a) among them) are judged by the object
verdict's own assembler and llvm-objdump view (objcheck's `runs`, `assemble-run`, `judge-run`: RV5's object, RV4's decoder and
printer), the k-th assembling run paired with the file's k-th object run; all 42 met. enc 10,237 to 10,286 of 10,520:
`:option-state` 21 (option-arch 11, option-rvc 8, option-exact 2) and option-exact's 4 `:no-text`: an llvm-mc run's encodings are
decoded under the encoder's own state at their line (enc/initial-state from the run's options, enc/directive over the file's
`.option`/`.attribute` statements above the line); `:same-bits` 24 (rvzicbop-valid, RVS109 (a)): bytes another instruction's encoding
too are held to the text the file's own disassembly run states for them (prefetch.i over `ori zero, t0, -2048`). Left: `:no-text` 1
(rv32p-valid:376, pm2add.h, no run states a text), `:na` by RVS103 (a), R1; `:fixup` 111, `:insn` 107, `:reloc-text` 15 are
RVS107's print-from-forms agent's, untouched.
The enc level's format changes (for that agent): (1) a CHECK text that echoes a directive (starts with `.` other than `.insn`, or
matches the end of one of the file's directive lines, `.option arch, +c`) is no instruction's text and is dropped, so the encoding
pairs with the next; (2) an llvm-objdump text that is a raw word alone (`4108`, `00052503`, the bytes column) is not a text; (3) the
features of an llvm-mc run's case are those at its line; (4) a `:same-bits` case retried with the objdump run's text of its block.
Rows and reasons are as before (`enc-fails.txt`'s columns unchanged).
Controls (test/asm/controls-decode-riscv64.txt): `obj` (branch-targets' object held to branch-targets-xqci's lines) and `mut`, a
mutant whose met count must drop: option-rvc with `.option rvc` turned `norvc` at line 37 (the state is read), rvzicbop-valid's
CHECK-OBJ `prefetch.i` turned `prefetch.r` (the pairing is held to the stated text).

**Object verdict**: `:mc-dump` 15 is `:na` by RVS104 (a), R2, keyed on the test's own `REQUIRES: asserts` (objcheck/requires-asserts?:
the class is assigned only to a test that states it); control `mc-dump-without-asserts`: Relocations/mc-dump.s without that line,
its 15 lines must fall into a failing class, and they do.

**The :na rules.** test/crops/crops.edn's `:na-rules :asm-riscv64` names the two rules (`:no-stated-verdict`, its marks
`^unchecked: ` and its assigned class `:no-text`; `:requires-asserts`, `:mc-dump`); a class carries `:rule`; crops.score's
na-class-problems checks a keyed class (the rule exists, its `:match` only the rule's marks or its id among the rule's assigned, no
list of cases, a `:decided` naming the user) and, in a crop with rules, an unkeyed `:na` class names the user's decision. Self-test
controls: a judged run's reason under R1, a class the rule does not assign, an unknown rule, a list of cases, no decision.

**Proposals.**
- RVS122: judge the encode check's unjudged text lines. A prefix that only states errors but whose CHECK line lacks `error:` (rvv/invalid.s,
  335 lines, aliases-invalid, rvv-zvvfmm-invalid, rv32zclsd-invalid, ...) is not judged today. Judging all of them by the chain above
  (493 lines): 293 pass (rvv/invalid.s 206 of 206, its 124 overlap lines among them), about 200 do not, mostly echo and note lines the
  stream does not yet carry. (a) build the notes and the echoed operand lines, then judge them (recommended, about 0.5 day); (b) leave
  them unjudged (they are in no denominator).
- RVS123: `:no-text`'s one case (rv32p-valid:376) is stated by no run; (a) keep it `:na` under R1 (recommended); (b) ask upstream.

**Checks and scores.** encode-check (5,103 of 5,103; reject 3,740 of 3,744, the 4 `:na`) and decode-check (dis 8,258 of 8,258; enc
10,286 of 10,520) re-recorded by their `--record`, every control failing; roundtrip 807 of 807, `table check` equal to a fresh
generation, lld-check 951 of 951, object-verdict 15,739 of 15,739 applicable (117 `:na`), their records holding; `bin/reap --record`,
`bin/crops-score --record` and `--judge --strict` with no problem, crops-score's, reap's and records-check's self-tests passing.
asm-riscv64: completeness 98.71% to 98.91% (meant 99.50% to 99.63%); read 17,908 / 0 / 0 (4 `:na`), print 11,093 / 233 / 0 (1
`:na`; the 233 RVS107's), AOT's design 136 to 121 (`:mc-dump` 15 `:na`); maturity and independence 100%.

## As built: RV9+, the print level (2026-12-07; branch rv100-print, from mac/asm-rv-1207 6e06df77f, mac/asm-rv-1207 bc5f795f3 merged)

RVS107 (a): the print level from the forms, and the print cell's 233 `:fixup`, `:insn` and `:reloc-text` cases judged by it on the
same case (C's CR1 (a), by case). No LLVM tool at check time.

**The level** (`arbace.asm.riscv64.print-check`; `bin/repr-asm --arch riscv64 print-check [--record]`). Its cases are decode-check
enc's: each stated encoding of MC/RISCV, one per run that states it, id `LINE/RUN` within its file (the same pairing, and the same
fallback to an llvm-objdump run's text of the block). For each case:
1. the run's CHECK text (its `-SAME` pieces joined) is read into forms (repr/asm's reader, one instruction or `.insn`);
2. the forms are printed back under the run's options (`-M no-aliases`, `-M numeric`, `-M emit-x8-as-fp`: the printer's new
   `*reg-names*`; `--print-imm-hex`: llvm-objdump's default) and must equal the text, or hold it as FileCheck finds it;
3. the printed line is read again to the same forms and assembled by Arbace's encoder under the run's state at that line
   (`.option` and `.set` directives folded in order), and the encoding must be the stated bytes. A fixup byte (`0x23'A'`, `0bAAAA0101`,
   `A`) is known only in its set bits.
A text that stands for part of a line (`th.lwia`, `.insn cl 0, 2, a0, 13`, `, %qc.access(extern1)`) is judged through the statement
its place pairs it with: the statement's forms are printed, the pieces are found in the line in order, and the line is read again and
assembled. A run that states no text but states the fixup after the encoding (`fixup A - offset: 0, value: %lo(val), kind: ...`,
Relocations/bigendian-fixups) is judged by that value, found in the statement's printed line. A directive's echoed line, or a part
of one, is not taken as an instruction's text.

So a fixup's spelling (`%hi(2)`, `%pcrel_lo(.Lpcrel_hi0)`), a relocation specifier (`%qc.access(extern1)`) and a `.insn` form (`.insn
0x4, 19`, `.insn qc.eai 31, 2, 0, a0, 16711935`) pass only when the forms carry them as the source states them and the printed text
assembles to the stated bytes. The printer prints a raw `.insn LEN, VALUE`'s length as `0xN`, as RISCVInstrInfo.td's AsmString
does.

**The encoder's gaps it found**, filled from LLVM 23.1.5 (enc.ae, obj.ae):
- PseudoQCAccess* (expandPseudoQCAccess): the load or store, and with +relax the R_RISCV_QC_ACCESS_16/32 after R_RISCV_VENDOR
  QUALCOMM and before R_RISCV_RELAX, never resolved;
- Xqci's `.insn` formats (DirectiveInsnQC_EAI, EI, EI_Mem, EB, EJ, ES);
- CVrr's complex operand: its match class, then its sub-operands bound base and offset;
- parseXSfmmVType (`e8, w1`, encodeXSfmmVType) and parseSMTVType (`i4`, `i8`);
- TH_L*D's overlap check, on the table's operand names;
- a compress pattern's tied output read through its input (QC_MVEQI to QC_C_MVEQZ).
The records that hold the encoder still hold after them: encode-check 5,103 of 5,103 and reject 3,740 of 3,744, lld-check's record.
Object-verdict's files that did not assemble before (corev XCVmem, insn_xqci, the THead mempairs, xsfmm, xqci-access-pseudos,
xsmtvdotii) now meet their 218 CHECK lines, re-recorded by its `--record`.

**Results.** Print level: 10,519 of 10,520 cases met. The one left is rv32p-valid:376, `:no-text`, `:na` under R1 (RVS103 (a)): no
run states its text. decode-check enc's record now names each unmet case by class (`:unmet {CLASS ["LINE/RUN" ...]}`). Its 233
cases of the classes marked `:elsewhere` (`:fixup` 111, `:insn` 107, `:reloc-text` 15) all pass at the print level on the same case.

**Counting: both counted, with CR1.**
- The print level is a counted source of `[:asm-riscv64 :print]`, as arm64's and amd64's print cells count theirs (the encode
  check's print level).
- decode-check enc stays counted, as RVS107 (a) keeps the decoder's cases.
- Its `:elsewhere` cases pass by the print level's verdict (`test/reap/main.ae`'s `:own-elsewhere-cases`,
  `own-elsewhere-case-pick`). This follows C's dg record, which is both a counted source and CR1's record.
Why not the decoder beside (option (c), amd64's `rt`): the decision keeps the decoder counted. Why not the print level beside
alone: then no source of the cell would read a text from its forms, unlike the two other assembly rows. The decoder's classes keep
their reasons; a case passes only where the other record states the file's same number of cases and leaves the id unmet in no class
(else a problem). Self-test: crops.score's `elsewhere-1207-tests`, with five controls (the other record fails the case, an unmarked
class, a file stating another count, an entry whose ids do not make its count, a file the other record lacks).

**Controls** (test/asm/controls-print-riscv64.txt, each must fail and does):
- tampers of a printed line: `%hi` to `%lo` (rvi-valid), a fixup's statement (bigendian-fixups), a `.insn`'s register, a
  `%qc.access` line;
- a tampered CHECK text;
- crossed references: a fixup case and a `.insn` case held to another case's bytes, and a `.insn` case given another case's text.

**Scores.** Records were rewritten by their own checks: print-check and decode-check enc `--record`, object-verdict `--record`
(15,739 to 15,957 of 15,957 applicable), `bin/reap --record`, `bin/crops-score --record`. Then `bin/crops-score --judge --strict`
gave 0 problems, and `--self-test` passed with `elsewhere-1207-tests`.
- The print cell went from 11,093 / 233 / 0 (1 `:na`) to 21,845 / 0 / 0 (2 `:na`, the one case in each source): 100%.
- AOT went from 29,275 to 29,493 passes.
- asm-riscv64's completeness went from 98.91% to 99.43% (meant 99.63%); maturity and independence stay 100%.

### Proposed (RVS126-RVS129)

- **RVS126 The print level's role.** The decision's text says "beside"; the brief said to follow the other rows.
  - (a) Keep it counted beside the decoder, with CR1 by case, as built. Recommended: it is how arm64 and amd64 count print.
  - (b) Make it `:role :beside`. The cell's score is the same today, since every one of its cases passes but the `:na` one.
- **RVS127 amd64's and arm64's print levels by case.** Their print levels count lines without case ids. CR1 by case would let
  amd64's `decode-check rt` (beside) carry the same rule if it is ever counted.
  - (a) Leave them (recommended: no non-pass there needs it).
  - (b) Add `:unmet` ids to their records.
- **RVS128 The print level in the gate.** It takes about 4 minutes, light.
  - (a) Add it to the `:full` tier beside decode-check (recommended).
  - (b) Nightly by rotation.
- **RVS129 The encoder's vendor gaps found by the print level** are built here (above). They move object-verdict's numbers in the AOT
  cell: 218 more CHECK lines met.
  - (a) Keep them on this branch (recommended).
  - (b) Split them into their own branch before the merge.

## As built: RVS122, the error tests' text lines (2026-12-07; branch rv100-readprint, from mac/asm-rv-1207 bc5f795f3)

RVS122 (a) and RVS123 (a), the user's decisions of 2026-12-07. Every CHECK line of a prefix only `not llvm-mc` runs check is judged
now, not only those that state `error:`: 718 lines (rvv/invalid.s 335, the aliases tests 126, zvvfmm 49, zvlsseg 46, 34 other
files), the notes, the warnings, the echoed statements, the carets and the fatal `LLVM ERROR:` lines; the encode check's reject level
3,740 to 4,458 of 4,462, the four others `:unchecked-prefix` (`:na`, R1). All 718 pass; none is classed.

**The stream** (arbace.repr.asm.riscv64.encheck's `stream`, `chain`): what llvm-mc writes to FileCheck for the run: first the
-target-abi lines (enc/target-abi-messages: RISCVAsmParser's hard-float checks and RISCVABI::computeTargetABI, llvm-project 23.1.5,
lib/Target/RISCV/MCTargetDesc/RISCVBaseInfo.cpp; with no ABI kept, RISCVFeatures::parseFeatureBits's dependency check, E erasing I
as updateImplication does), a fatal one (`LLVM ERROR: ILP32E cannot be used with the D ISA extension`, `'zcmt' is incompatible with
rv64y base`) ending it; then each diagnostic in source order, error, its notes and the directives' warnings, `<stdin>:L:1: KIND:
MSG`, the statement echoed and a caret. The run's lines are read in file order as FileCheck reads them: a plain line found after
the previous match, `-NEXT` on the next line, `-SAME` on its line, `-EMPTY` an empty next line, `{{^}}` and `{{$}}` a line's ends
(multiline), a line naming its line (`[[@LINE+N]]`, `<stdin>:L:`) searched with its number and its column taken as any (the encoder
gives no columns), found or not setting the position at its diagnostic. An error line found passes as before; a text line passes
only when found.

**What the lines found in the encoder:** `.option` with an unknown name warns (parseDirectiveOption's last case: `enc/*warnings*`,
collected by the check, no change for other callers); `v0.t` where Zvvfmm wants `v0.scale` is "expected '.scale' suffix"
(parseVScaleReg); the near misses' notes in the matcher table's order, the operand classes ordered by their records' names
(ClassInfo::operator<'s ValueName, `anonymous_NNN`) and not their Name: `li`'s ADDI alias (SImm12LO) before PseudoLI (ImmXLenLI),
as LLVM's table has them; the matcher order moved for `li` alone (3,209 mnemonics compared before and after), the encodings,
decodings, relaxation, links and runs unchanged.

**Controls** (test/asm/controls-encode-riscv64.txt; a control may now give a text line another's text): `text-note-order`
(rv32i-aliases-invalid's second note given the first's, which its match already passed), `text-echo-order` (zvvfmm-invalid's echo
given an earlier statement's), `text-fatal` (target-abi-invalid's `LLVM ERROR:` line given rvy-invalid-attributes'); all fail as
they must, with the 13 before.

RVS123 (a): rv32p-valid:376, `:no-text`'s one case, `:na` under R1, its class's `:decided` naming the decision.

**Checks and scores.** encode-check re-recorded (`--record`), its controls failing; decode-check (dis 8,258 of 8,258, enc 10,286 of
10,520), relax-check, lld-check 951 of 951 and rv64i check unchanged, object-verdict holding its record; `bin/reap --record`,
`bin/crops-score --record`, `--judge --strict` with no problem. asm-riscv64: read 18,626 / 0 / 0 (4 `:na`); completeness 98.91%
(meant 99.63%), maturity and independence 100%: the read cell had no deferred left, so the new passes move the count, not the score.

### Decided (the user, 2026-12-07)

- **RVS126 (a)**: the print level stays counted beside the decoder, with CR1 by case, as built.
- **RVS127**: amd64's and arm64's print records name their cases (built below).
- **RVS128**: print-check is a step of the gate's `:full` tier (built below).
- **RVS129 (a)**: the encoder's vendor fills stay on the RISC-V line, as built.

### As built: RVS127 and RVS128 (2026-12-07; branch rv100-print, from mac/asm-rv-1207 e7c185e51)

**RVS127, amd64.** `bin/repr-asm encode-check`'s two print levels, `:text` (the CHECK texts printed back) and `:cross` (each AT&T
instruction printed in Intel and read back), now name their unmet cases by class, `:unmet {CLASS [LINE ...]}`, as riscv64's print
record does (`arbace.asm.amd64.check`'s `unmet-lines`). LINE is the CHECK line's number for `:text` and the statement's line for
`:cross`; a line of two instructions is named twice, so a class's ids are as many as its cases. A level that meets every case has
no `:unmet`. The judge (`test/asm/encode_judge.ae`, `newly-unmet`) now holds a run to the record by case: a line the run leaves
unmet that the record met is a problem even when the counts still hold. A recorded level without `:unmet` and with non-passes (a
record made before) is held by its counts alone. Re-recorded by its own `--record`. Only the 29 files with a cross-syntax non-pass changed, each gaining `:unmet`: 723 ids, as
many as the classes count (ambiguous 537, pcrel-imm 118, mask-operand 33, other-instruction 21, disassemble-only 12, dollar-name 2).
The print level meets 108,601 of 108,601, so it names none. Every count is as before. The judge was checked by hand against the
new record with one id taken out of an `:unmet` list (AVX512F_512-32's line 14873). It failed as it must: "cross-syntax line 14873
met in the record, now ambiguous".

**The cells did not move.** `bin/reap` reports 60 of 60 cells and 0 problems, and `bin/reap --record` leaves `test/reap/matrix.edn`
byte for byte the same. `bin/crops-score --judge --strict` reports 0 problems, and `test/crops/scores.edn` is unchanged.

**RVS127, arm64.** Its record already names every case that does not pass, at every level, by id: `:non-pass [[FILE:LINE LEVEL
REASON] ...]`, and the `:asm-arm64` reader already judges those entries one id at a time. So CR1's plain `:own-elsewhere` rule
applies to it as it stands. The proposal's premise ("without case ids") was wrong for arm64; nothing in its format needed to
change. Its print level is 12,227 of 12,227, with no `:print` row in `:non-pass`. `bin/repr-asm --arch arm64 encode-check
--record` rewrote the record byte for byte the same.

**RVS128.** `asm-riscv64-print` (`bin/repr-asm corpus ensure && bin/repr-asm --arch riscv64 print-check`) is a step of the `:full`
tier. It is in the chain `asm-riscv64-full` beside decode-check, on stage 0 alone, with `:mem-gib 3` (measured 2026-12-07 by hand on stage 0, beside amd64's encode-check record run: 4 min 57 s, 1.8 GiB peak RSS; 3 as for the table step, whose peak is the same). Its inputs are
the asm group, its pin is the corpora's, and it never loads `arbace.j2g`. Its controls are `test/asm/controls-print-riscv64.txt`.
It is written in `test/gate/crops/asm.edn`'s riscv64 part and in `test/gate/steps.edn` at the same place, as the other riscv64
steps were spliced at RV9 (`gate.crops splice` appends a fragment's sections and does not take a step into an already-spliced
crop). Checks run: `gate.crops check` gives 0 problems; `test/gate/crops-test.bash` is ok; `bin/gate --full --plan` (the plan
alone, no step run) plans it as `run asm-riscv64-print ... never passed`. `bin/gate` itself was not run.

## As built: RV9+, the torture's flags and libgcc (2026-12-07; branch `rv100-torture`, from `mac/asm-rv-1207` `daefce80e`)

Toward the user's goal of 100% completeness for asm-riscv64 (2026-12-07), with the user's decisions RVS100 (a), RVS104-RVS106 (a),
RVS108 (b) and RVS109 on "Plan to 100% completeness".

**Each test's own flags (RVS100 (a)).** `bin/rv64i-torture make` applies each program's flags as gcc's torture driver does
(`bin/lib/rv64i-torture/test-flags`): the `.x` file's top-level `set`/`lappend additional_flags` lines, the last applicable
`dg-options` and every applicable `dg-additional-options` (a `{ target SEL }` holds only for `fpic`). gcc 16 takes the builtins
harness's `-fno-tree-loop-distribute-patterns -fno-tracer`. clang 23 refuses five GCC pass knobs (`-fno-ira-share-spill-slots`,
`-ftree-loop-distribution`, `-fno-tree-coalesce-vars`, `-fno-early-inlining`, `-fno-tree-bit-ccp`); they are dropped and named in
the manifest. Every manifest records `:test-flags-rule`, `:test-flags [{:id :flags :dropped}]` and the test's own `:dg-skip-if`
lines. A shared `builtins/lib/main.c` compiled with a program's own flags becomes `main.ID.s`. The packs are re-made and
re-pinned (3.4 MiB in all); the musl and rtlib packs and every manifest's `:failed` list are unchanged.

**libgcc (`undefined-libgcc` 2).** compiler-rt 23's builtins hold no `__clrsbdi2`. Arbace's own routines are in
`test/asm/rv64i/lib/libgcc-own.s` (`__clrsbdi2`, `__clrsbsi2`), written clean-room from GCC's manual's contract (redundant sign
bits), so they need no LICENSE.md entry. `check` and `eval` link them after compiler-rt. The regression program is
`test/asm/rv64i/libgcc-own.s`: 13 cases checked against the host gcc's `__builtin_clrsb`/`clrsbl`.

**The `fp` symbol (RVS109).** repr/asm's riscv64 matcher read a register name used as a call, jump or address operand (`call fp`,
`%hi(fp)`, `.quad fp`) as the register (s0). It now keeps the symbol written, as llvm-mc's parseCallSymbol, parseBareSymbol and
parseJALOffset do; probes match llvm-mc 23.1.7 byte for byte. 930702-1 at -O0, from both producers, now links and passes (it never
became `:pending`: it was fixed in the same change). The regression program is `test/asm/rv64i/reg-named-symbol.s`.
object-verdict (15,739 of 15,754), lld-check (951 of 951) and encode-check are unchanged.

**The executable stack (RVS108 (b)).** `arbace.asm.link` gives a riscv64 output a RWX PT_GNU_STACK when an input's
`.note.GNU-stack` carries SHF_EXECINSTR, which is GNU ld's rule. emu reads PT_GNU_STACK and maps such a stack executable. rv64i's
eval route decodes code from its bytes on a writable page (the trampoline written at run time has no forms). The 8 `:exec-stack`
runs pass. The regression program is `test/asm/rv64i/exec-stack.s`.

**Results.**
- AOT: 6,315 of 6,332 programs linked (6,278 before). Every `undefined-support` and `undefined-libgcc` row went: the support rows
  were `-fgnu89-inline` and `.x` tests.
- Run: 6,277 of 6,315 exit 0 (6,209 of 6,278 before). The 15 `:dg-options`, 4 `:x-flags` and 8 `:exec-stack` rows now pass; their
  triage rows and classes are removed.
- What is left: AOT 14 `:undefined-builtin` and 3 `:undefined-link-error` (all clang's); run 22 `:gcc-only`, 6 `:gcc-version`,
  5 `:libc-interposition`, 2 `:producer-ub`, 2 `:ref-fails` (20031003-1) and 1 `:frame-pointer`.
- asm-riscv64 completeness is 98.71% → 98.81% (meant 99.50% → 99.51%). The AOT cell's only non-passes are object-verdict's 15
  by design.

**Not applicable, by a key (RVS104-RVS106 (a)).** `crops.edn`'s `:na-rules :asm-riscv64` (`:rule :record-key`). A class with
`:status :na` names an `:na-key`, and `crops.score`'s `na-keyed-problems` holds every row of its `:record` to the key:
- `:native-no-link` (R3; undefined-support, -link-error and -builtin): the same producer's x86-64 build
  (`torture-native-results.edn`, now with `[ID :no-link "SYMS"]` rows for the AOT failures) does not link either, and leaves every
  symbol the row names undefined. I keyed this on the native link record rather than on ref-gcc15's `:no-build`, which is
  unreliable for the builtins: its reference did not link main.c.
- `:native-same-status` (R4; gcc-only, gcc-version, libc-interposition, and producer-ub's 950704-1): the native run exits with
  rv64i's status, and the triage row names the class with a reason.
- `:ub` (R5): an `{:kind :undefined}` entry, either C's `test/c/selfref-out.edn` (20031003-1) or the crop's own
  `test/asm/rv64i/torture-ub.edn` (pr79286: `e` read before it is assigned, 6.3.2.1p2; its native run exits 0, so R4 cannot
  hold).
- `:dg-skip` (R2; frame-pointer): the test's own dg-skip-if names `-fomit-frame-pointer` and the row is an -O2 pack.

Each class carries `:controls`, rows with their own key data that the key must refuse: 930702-1 under R3, nestfunc-3 (an
exec-stack run) under R4, eeprof-1 under R5 and 20000112-1 under R2. A control that the key takes is a problem, and both kinds
were seen to fail when a control was altered. The `:na` and `:budget` classes stay outside completeness's denominator, as before.

**Proposals (the user's decision):**
- **RVS114.** Count `undefined-link-error` at -O2 by design rather than n/a? The 3 rows are clang's: clang keeps a call that gcc's
  optimizer removes, as the test intends. (a) R3's n/a, as built; (b) by design.
- **RVS115.** The 5 `libc-interposition` runs: lib/chk.c replaces vsnprintf with one over vsprintf, and musl's vsprintf calls
  vsnprintf, so the run recurses. (a) R4's n/a, as built; (b) a pack-time `-fno-builtin` shim that renames chk.c's functions.
- **RVS116.** clang's five dropped flags and the `{ target fpic }` selector. (a) As built: dropped and recorded; (b) treat any
  dropped flag as a class of its own.
- **RVS117.** R3's key is the native link record, not ref-gcc15's `:no-build`. (a) As built; (b) both must hold.

**Decided (the user, 2026-12-07):** RVS114 (a), RVS115 (a), RVS116 (a) and RVS117 (a), all as built.
## As built: RV9+, processes and speed (2026-12-07; branch rv100-exec, from mac/asm-rv-1207 daefce80e)

The eval side's two gaps: the 19 `$GOROOT/test` programs that run the go command (`:one-process`, ENOSYS at os/exec) and the 11
over rv64i's 120 s budget (`:speed`). Both machines share the frame (go/arbace/emu, go/arbace/crt), so the processes are built
for rv64i and a64i at once.

**Child processes.** Linux userland creates a process as Go's os/exec (and musl's posix_spawn) does: `clone(CLONE_VM|CLONE_VFORK)`,
then `execve` in the child, the parent waiting. The machines build exactly that:
- `clone` without `CLONE_THREAD` and with `CLONE_VM` makes a vfork child: a copy of the CPU with its own process state (its signal
  actions copied, pid 800000 + the parent's), run on the parent's goroutine between crt's `ForkBegin` and `ForkEnd` until it calls
  `execve` or ends (rv64i/proc.go, a64i/proc.go: `spawnChild`). A plain fork (no `CLONE_VM`) stays ENOSYS (RVS119).
- `execve` in a child starts a host process of the same driver, `DRIVER run [--tmpdir D] --sigign MASK --exec PATH ARGV...`
  (emu/proc.go's `Procs.Exec`, os.StartProcess with `Pdeathsig` SIGKILL, `Setsid`/`Setpgid` from the child's calls): the new
  program runs on a machine of its own, a real host process, so pipes, descriptor inheritance (crt's `ExecFiles`: the descriptors
  with a host file, close-on-exec honoured), the environment, the working directory and the ignored signals (`--sigign`) pass as
  Linux passes them. `execve` in a process (no vfork) runs the program the same way, waits and ends with its status (`ExecWait`).
- `wait4` and `waitid` (with `WNOHANG`, `WNOWAIT`, the rusage and the siginfo) wait on the host child, interruptible by the
  guest's signals; `kill` reaches it; a child's driver relays the host's signals to its machine (`WatchSignals`) and dies by the
  guest's fatal signal (`DieBy`), so the parent sees `WIFSIGNALED` as on Linux. `setpgid`, `setsid`, `getpgid`, `getsid` are the
  host's (emu/kernel.go); a64i's table gains `waitid`, `setpgid`, `getpgid`, `getsid`, `setsid` and `flock` (`bin/rv64i
  linux-check`: every number its sources').
- `flock` (crt): the host's, a blocking lock polled with `LOCK_NB`, interruptible (the go command's cache lock).
- `/proc/self/exe` is the guest's executable (`readlinkat`, the path calls): `os.Executable` and the go command's re-execs.
- RV64I_TMPDIR's confinement of `/tmp` passes to the children (`--tmpdir`).

**The safety rule.** A guest never runs a host binary. `execve` of a path that is not an ELF64 little-endian executable (`ET_EXEC`
or `ET_DYN`) of the machine itself (`EM_RISCV` 243 on rv64i, `EM_AARCH64` 183 on a64i) is ENOEXEC, never executed on the host
(emu/proc.go's `Runnable`); the host process started is always the driver, which runs the guest's program on its machine. Checked
by go-check (`bin/rv64i go-check`, `bin/a64i go-check`): the probe `procs` in its guard mode executes the host's `/bin/true`, a
`#!` script whose marker file must stay absent and a file of no format, each `exec format error`; its control, `procs` itself
(the machine's own executable), must run (its child's exit 7).

**The guest's GOROOT.** A program of the corpus that runs `go run` or `go build` needs a go command the machine can run: the
check names a guest GOROOT (bin/lib/rv64i/guest-goroot.bash: Go's tree linked, its go and gofmt and the tools `pkg/tool` holds built
for linux/ARCH by TamaGo's go, kept by VERSION and the script's digest), PATH its bin/ alone (RVS120: no host executable is named,
so the go command's `-buildvcs=auto` omits the VCS stamp as on a machine without git), Go's telemetry off in a configuration
directory of the check's own (`XDG_CONFIG_HOME`; no counter file reaches the host's `~/.config`), `timeout` named by its path.

**The probes.** test/asm/rv64i-go/procs (a64i-go/procs the same): a pipe between parent and child (the child upper-cases its stdin),
exit statuses (7), a signal to a child (SIGTERM, `WIFSIGNALED`), the environment and the directory, an ignored signal inherited
across exec, a child's panic (status 2), the guard mode. Controls: `go-10` (rv64i, `RV64I_LINUX_INJECT=noproc`: a process's clone
ENOSYS again) and `rv9-go-1` (a64i, `A64I_INJECT=sys:p`), each judged by the probe's own want, failing as they must.

**The 19.** On rv64i all 19 pass: 16 within the default budget, fixedbugs/issue19658.go, issue16037_run.go and nosplit.go (go builds
on rv64i, 464 s, 774 s and 1,276 s of CPU with their children) within their measured budgets. On a64i, here (an amd64 host: no
arm64 CPU, each run judged by the test's own standard), 17 end with status 0 and no output; issue16037_run.go and nosplit.go do not
end in 900 s of wall time and are `:speed` in a64i's known.edn. arm64's record needs the M2 (its CPU is the reference): RVS121.

**A fault found: the restart check after rt_sigreturn.** divmod.go crashed in about one run in ten (at a jump to data,
`0x1000000000000`) on rv64i before RV9+ too (10 of 24 runs on daefce80e's driver, under load). cpu.go's `restartable` asked
whether the call was rt_sigreturn by reading a7 after the call, which rt_sigreturn has restored from the frame: a thread
async-preempted (SIGURG) with -ERESTARTSYS's value, -512, in a0 had its pc taken back 4 bytes before `asyncPreempt` and a0
clobbered, and ran on with its stack 8 bytes off. Fixed: the call's number as a7 held it before the call (a64i already kept it,
`LastSys`). The probe `preemptrestart` keeps -512 in a0 through a spinning loop sysmon preempts: 20 rounds, each sum equal (the
driver before the fix hangs, 3 of 3); its control `go-11`, `RV64I_LINUX_INJECT=a7restart` (the old check), fails as it must.
After the fix, 32 of 32 runs of divmod.go's first 15 s pass.

**Speed (RVS110 (a)'s first half).** rv64i already had a decode cache by page (each fetch checks the word). Profiled (pprof,
`RV64I_CPUPROFILE`, `RV64I_CPUPROFILE_SECONDS`): the time is the dispatch (`Step`, `Fetch`) and the loads and stores, nothing
else. Built:
- `burst` (cpu.go): the run loop executes instructions up to the quantum's end with the last fetched page's bytes, entries and the
  address space's generation in locals, an instruction whose cached entry still holds its word run inline, anything else one `Step`;
  `Done` and `Pending` tested once an instruction. The forms (eval), the coverage, the call trace, an injected fault and
  `RV64I_NOBURST` take `Step` every instruction.
- emu's `Read` and `Write`: one little-endian access (encoding/binary) where the bytes were composed one by one (x86i and a64i
  gain it too).
Superblocks and threaded dispatch were considered: the profile after the burst has no single hot spot left (exec's switch, the
TLB entry, the stores), so a translated block's gain would be the dispatch alone, at the cost of a second execution path; left.

| measure | before (daefce80e's driver) | after |
|---|---|---|
| a CPU-bound Go program (fib, a map, divisions; 40 M instructions), same load | 18.7-21.8 M/s | 31.7-39.0 M/s |
| `go list -deps fmt` (the go command on rv64i, 110 M instructions) | 18.7 M/s | 22.8 M/s |
| abi/fibish.go, CPU s | 130.2 | 82.0 |
| abi/fibish_closure.go | 141.6 | 88.2 |
| abi/uglyfib.go | 395.5 | 253.9 |
| divmod.go | (a crash, above) | 62.8 |
| finprofiled.go | 323.7 | 213.5 |
| fixedbugs/issue13169.go | over 828 (killed at 900 s of wall) | 683.8 |
| fixedbugs/issue39541.go | 91.8 | 58.6 |
| fixedbugs/issue78081.go | over 827 (killed at 900 s of wall) | 692.9 |
| fixedbugs/issue79186.go | over 838 (killed at 900 s of wall) | 1,866.2 |
| fixedbugs/issue80188.go | 88.7 | 55.7 |
| heapsampling.go | 121.4 | 91.3 |
| `bin/rv64i check` (wall; mostly assembling) | 54.6 s | 52.2 s |
| `bin/rv64i synth --run` (wall, 120 runs; mostly the builds, at different loads) | 11 min 14 s | 12 min 18 s |

The "before" column is HEAD before the speed commit with child processes (the same driver as daefce80e's in the loop), run on the
same host at the same time; the record's first whole runs (RV8) give 84-120 s for the six then within a third of the budget.
Verdicts equal: `bin/rv64i check` ok both, synth 120 runs 0 failing, go-check 17 of 17.

**The budget list (RVS110 (a)'s second half).** test/asm/rv64i-goroot/budget.edn, C's CS216 form: `"PROGRAM" SECONDS`, read by
one.bash (RV64I_GOROOT_TMO, when set, overrides it: the rule's runs and the controls). Each program's CPU time alone, doubled and
rounded up to a minute; a program whose doubled time is 120 s or less is not listed (RVS118). 12 programs: the nine of the 11 over
120 s alone plus issue78081.go and issue79186.go, and the three go-command programs. known.edn's `:speed` and `:one-process` rows
are gone (none left). a64i's one.bash reads the same form (test/asm/a64i-goroot/budget.edn, none yet: RVS121).

**R2 for the goroot rows (RVS104 (a)).** `:not-riscv64` 5 and `:not-arm64` 5 are `:na` under the rule `:go-build-excludes` of
test/crops/crops.edn's `:na-rules` (asm-riscv64's and a new asm-arm64 entry), keyed on the program's own `//go:build` line: the
judges (rv64i-goroot/judge.ae, a64i-goroot/judge.ae: `key-problem`) hold every such row's detail to a line its source holds before
its package clause and evaluate it under the check's tags (the driver's shouldTest), so a program the driver runs cannot be
classed so. Controls: `goroot-5` (rv64i) and `goroot-4` (a64i), kind `key`: helloworld.go classed with issue15277.go's line must be
refused, and is; crops.score's self-test control "a goroot class R2 does not assign" (`:one-process` under the rule).

**arm64's goroot source (RVS102 (a)).** Not added: the record must be re-recorded on the M2 with the one-process programs (the
CPU's run is the reference) before it can join arm64's eval cell at 100%. Everything it needs is on this branch: a64i's processes,
the guest GOROOT for arm64 (a64i-goroot/check.bash, one.bash), R2's rule and key, the budget form. arm64's score is unchanged.

**gate_key.** crt is not a crop path: its changes (`Sys.Wake` and `nap`, `flock`, `ExecFiles`, `Dir`; syscall.go, sched.go,
spawn.go) move gate_key, as the 612 fixes did. ci, cinterp and the C runtime gain `flock` and an interruptible nap with them.

**Checks.** `bin/rv64i goroot-check --jobs 8 --record` (whole, 2,363 s): 1,174 of 1,179 pass, the 5 others `:not-riscv64` (`:na`,
R2's key held), controls goroot-1 to goroot-5 and the CPU-time rule failing as they must; the record rewritten by it. `bin/rv64i check`
ok, `synth .tmp/synth --run` 120 runs 0 failing, `go-check` 17 of 17 (rows recorded by `--record-results`: procs, preemptrestart),
`go-check --tools` ok, every control failing; `bin/rv64i linux-check` ok. a64i: `bin/a64i check --essential` ok, `go-check` 16 of 16
with the safety runs; x86i on the changed frame: `bin/repr-asm x86i-check` 46 of 46. `bin/reap --record` 60 of 60 cells, 0 problems;
`bin/crops-score --record`, `--judge --strict` 0 problems, the self-test passing. asm-riscv64: completeness 98.91% to 99.38% (meant
99.63% to 100.0%): eval 1,261 / 5 / 19 to 1,293 / 0 / 0 (5 `:na`); maturity and independence 100%. arm64: 100.0% before and after.

**Proposals (RVS118-RVS121).**
- RVS118: the budget rule. (a) Each program's measured CPU time alone, doubled and rounded up to a minute, listed when over 120 s;
  re-measured when rv64i's speed changes (recommended); (b) one higher cap for every program (900 s: hours of CPU for the whole
  corpus); (c) keep 120 s and the programs `:speed`.
- RVS119: plain fork. (a) Keep `clone` without `CLONE_VM` ENOSYS: Go, musl's posix_spawn and the corpus need only vfork and exec
  (recommended); (b) build fork by copying the address space (copy-on-write in emu), for C programs that fork without exec.
- RVS120: the guest's PATH. (a) The guest GOROOT's bin/ alone (recommended: no host tool is named, and none could run); (b) guest
  builds of git and the shell, for programs that call them.
- RVS121: arm64's goroot record (RVS102 (a)). (a) A Mac queue task: `bin/a64i goroot-check --record` on the M2 with this branch,
  issue16037_run.go and nosplit.go measured there into test/asm/a64i-goroot/budget.edn, then the record joins arm64's eval cell
  (recommended); (b) record arm64's reference under qemu-aarch64 here (not the CPU).

### Decided 2026-12-07: RVS118-RVS121

The user's decisions of 2026-12-07 (doc/JOURNAL.md, "RVS118-RVS121 decided"):
- **RVS118** (a), the user, 2026-12-07: the budget rule as built (each program's measured CPU time alone, doubled and rounded up to
  a minute, listed when over 120 s; measured again when rv64i's speed changes).
- **RVS119** (a), the user, 2026-12-07: a plain fork (`clone` without `CLONE_VM`) stays ENOSYS, as built.
- **RVS120** (a), the user, 2026-12-07: the guest's PATH is the guest GOROOT's bin/ alone, as built.
- **RVS121** (a), the user, 2026-12-07: arm64's goroot record is re-recorded on the M2 as a Mac queue task naming this branch at
  `89f454309` (`bin/a64i goroot-check --record`, issue16037_run.go and nosplit.go measured there into
  test/asm/a64i-goroot/budget.edn); the record then joins arm64's eval cell (RVS102 (a)).

### As built: the line's head merged, R2 on $GOROOT/test keyed (2026-12-07; branch rv100-exec, mac/asm-rv-1207 079b5a4c4 merged)

The line's head (plan, readprint, print and torture) merged into rv100-exec. R2's goroot rule, `:go-build-excludes`, now takes the
line's shape for keyed rules. In test/crops/crops.edn's `:na-rules`, it is one rule of asm-riscv64's `:rules` map, marked
`:keyed true`, and asm-arm64's entry has the same shape. The classes `:not-riscv64` (test/asm/divergences-rv64i-goroot.edn) and
`:not-arm64` (divergences-a64i-goroot.edn) now carry `:na-key :go-build-excludes` in place of a `:rule`, with these fields:
- their `:record`, the goroot results file;
- the target's `:tags`: the check's TAGS, with go list's release tags go1.1-go1.27, its tool tag, linux, the architecture, gc and
  test_run;
- a `:control`: a made-up row whose line holds on the target (`//go:build linux || amd64`).

crops.score now holds such a class in three ways:
- **The dispatch.** `na-keyed-problems` takes it. The key `:go-build-excludes` is implemented in `na-key-holds?`: the row's detail
  must be a `//go:build` line that is false under the class's tags, evaluated by `go-build-value` with `&&`, `||`, `!` and
  parentheses. A goroot record's three-field rows `[ID CLASS DETAIL]` are read as `[ID :fail CLASS DETAIL]`.
- **No unkeyed path.** `na-class-problems` now refuses a `:rule` class that names a keyed rule.
- **The source still checked.** At check time, the judge holds each detail to the line the program's own source holds (judge.ae's
  key-problem, controls goroot-5 and goroot-4).

`--self-test` now has fabricated cases for every keyed rule: `:dg-skip`, `:native-no-link`, `:native-same-status`, `:ub` and
`:go-build-excludes`. Each has a made-up row that must be refused, beside the same rule with data that makes a row hold, so a
refusal is never vacuous. Two mutations of the evaluator are caught by the go-build case: `||` read as `&&`, and `!` dropped.
