# The kernel's link without foreign tools (klink-1226)

2026-12-25, for the kernel demo (github.com/arbace/kernel-demo): what happens between the kernel's objects and `bzImage`, what of it Arbace has, what
is missing, in which order to build it. Read off the reference build of Linux 7.3.11 in its minimal configuration (the build's own command records, its
scripts and outputs; gcc 15.2.0, binutils 2.45.1, xz 5.8.5) and the configuration of Alpine's `linux-virt`. No text of the kernel stands here. The decisions
KL-D1 to KL-D7 are recommendations; **none is ruled**.

## 1. The steps, as the reference build runs them

Minimal configuration: no modules, no kallsyms, not relocatable, no BTF, no ORC, no IBT; compressed by xz. In order:

| # | step | program | what it does here | Arbace today |
|---|---|---|---|---|
| 1 | each object checked and changed | the kernel's objtool, 568 objects | with these options: a table of the static calls' sites in 21 objects; the rest is validation | nothing |
| 2 | two objects' symbols prefixed | `objcopy --prefix-symbols` | names only | reader and writer (`arbace.asm.elf`); the writer lays out as LLVM's MC, not as objcopy |
| 3 | the vDSO | `ld -shared` by a script, `objcopy -S`, the kernel's vdso2c | 5 objects to a shared object with `.dynsym`, `.hash`, `.gnu.hash`, `.eh_frame_hdr`, versions; then into a C array | nothing: no shared objects |
| 4 | the real-mode blob | `ld -m elf_i386 --emit-relocs` by a script, the kernel's relocs tool, `objcopy -O binary` | 4 objects of 16-, 32- and 64-bit code; its table of relocations; included into an object | ELF32 read and written; no i386 link, no relocations kept |
| 5 | archives | `ar` (thin), one reordering by a list of heads | 568 members in one thin archive | `arbace.asm.ar`: fat archives read and written, no thin one |
| 6 | `vmlinux.o` | `ld -r --whole-archive` | read by modpost only; **not** an input of the final link here | nothing |
| 7 | modpost | the kernel's own | with no modules: one generated file with 8 strings | nothing |
| 8 | `vmlinux.lds` | the C preprocessor | 162 long lines | `arbace.repr.c.pp` (kpp-1226) |
| 9 | **the link** | `ld` by `vmlinux.lds` | 570 objects, 70,861 relocations of 5 kinds, 31 output sections, 17,450 symbols, a build ID | `arbace.asm.link`: lld's layout with no script; a small subset of the script language for RISC-V's tests |
| 10 | `System.map` | `nm -n`, a filter | not in the image | the reader |
| 11 | the exception table sorted | the kernel's sorttable | in place, in the linked file | nothing; small |
| 12 | `vmlinux`, then `vmlinux.bin` | `objcopy` twice | a section and symbols removed; then all symbols: still an ELF file | nothing |
| 13 | compression | `xz`, x86 filter, CRC32, 128 MiB dictionary | 7.7 MB to 0.88 MB | liblzma 5.2.5 built by Arbace's own C (`arbace/clib/xz`, from Python's `_lzma`): another version than the host's |
| 14 | the wrapper's link | `ld -pie --no-dynamic-linker` by a script | 12 objects, one library member, the compressed kernel inside one of them | no PIE, no script |
| 15 | the setup part | `ld -m elf_i386` by a script, `objcopy -O binary` | 24 objects of 16-bit code, headers with addresses from steps 9 and 14 (`nm` and a filter) | no i386 link |
| 16 | `bzImage` | `dd` and `cat` | setup padded to 4 KiB, then the wrapper's binary | trivial |

Two facts decide the order. **`ld -r` isn't on the way** to this image: step 6 feeds only modpost, whose output is 8 strings. And the image doesn't hold the symbol
table: step 12 removes it. Only the loaded sections and the headers reach `bzImage`, with one exception, the build ID, which is a digest over the whole linked file
and stands in a loaded note.

**What Alpine's configuration adds:** modules (`ld -r` for each, modpost whole with versions of symbols), IBT (then `vmlinux.o` *is* the final link's input), kallsyms (two or
three links, a table made between them until the addresses rest), BTF (made from DWARF by pahole), ORC tables and the return and retpoline sites (objtool's
large part), a relocatable kernel (relocations kept and turned into a table), an EFI stub, gzip in xz's place. Objtool alone is 14,200 lines of C,
modpost 4,700, the other small tools about 3,400 together.

## 2. The slices

Sizes are an author's sessions of about four hours each, from the size of what they replace and of `arbace.asm.link`'s comparable parts.

| slice | what | steps | size | proof |
|---|---|---|---|---|
| **KL1** | the linker scripts' language read whole into data, and the static link by a script for x86-64 | 9 | 1 | the pinned ld's file for the same objects: headers, section bytes, symbols |
| KL2 | from the linked file to `vmlinux.bin`: the exception table sorted, sections and symbols removed | 10-12 | 1/2 | sorttable's and objcopy's files |
| KL3 | the wrapper: static PIE by a script, library members on demand, the default segments, xz through Arbace's own liblzma, the piece that carries it, `bzImage` put together | 13, 14, 16 | 1 | `bzImage` byte for byte, or by KL-D5; a boot |
| KL4 | i386: the setup part and the real-mode blob, relocations kept, `SHT_REL` | 4, 15 | 1 | the pinned ld's files |
| KL5 | the vDSO: `ld -shared` by a script, hash tables, versions, `.eh_frame_hdr`; vdso2c | 3 | 1 to 2 | the pinned ld's file; the C array equal |
| KL6 | objtool's part this configuration uses (static calls' sites), prefixed symbols | 1, 2 | 1 | the 21 objects' tables |
| KL7 | `ld -r` with COMDAT groups; modpost without modules | 6, 7 | 1 | the pinned ld's file |
| KL8 | Alpine's: kallsyms, relocations as a table, modpost with modules and versions | | 3 | the reference's files |
| KL9 | Alpine's: objtool whole (ORC, returns, retpolines, IBT), BTF | 1 | 5 or more | the reference's files; its own survey first |

After KL1 to KL4 the image is linked and packed from the reference's objects by Arbace's tools alone, except for the vDSO and the static calls' tables, which stand in
objects by then: that is the first boot worth taking. With kasm-1226 (the 27 assembler units) and a C back end for whole units, KL5 and KL6 close the minimal kernel.

## 3. Decisions, with recommendations (none ruled)

- **KL-D1, what comes first.** (a) the script's reader with the link that needs it; (b) `ld -r`. Recommended **(a)**: (b) isn't on the way to the image (§1).
- **KL-D2, where it lives.** (a) new namespaces beside `arbace.asm.link`; (b) more branches in it. Recommended **(a)**: `arbace.asm.link` writes lld's layout and is judged against lld;
  the kernel's build is ld's, whose rules differ in placement, padding, string merging and headers. `arbace.asm.ldscript` reads the language, `arbace.asm.gld` links. The object reader is shared.
- **KL-D3, prior art's license.** binutils is GPL 3. Nothing is taken from its source: the sources of the rules are ld's manual, the ELF gABI and the x86-64 psABI, and what the
  pinned ld writes for objects of our own and for this kernel. Recommended: **keep it so**, and say it in the namespaces' heads.
- **KL-D4, the order of the global symbols.** ld writes them in the order of its internal hash table. (a) our own order (first seen), and the judge compares the globals as a set, the locals in order; (b) ld's order.
  Recommended **(a)**: the order means nothing and doesn't reach the image, and (b) would need ld's inside, against KL-D3. **Closed on 2026-12-26: (b), by experiment alone** (§7); no choice is left.
- **KL-D5, the build ID.** ld's digest covers the symbol table, so by KL-D4 (a) ours differs, and 20 bytes of a loaded note with it. (a) `--build-id=sha1` writes our own digest, and a proof against the reference
  gives both linkers the same `--build-id=0x...`; (b) mask the 20 bytes in the judge. Recommended **(a)**: then nothing is masked, and later the compressed image can be equal too.
  **Closed on 2026-12-26**: `--build-id=sha1` writes ld's own digest (§7).
- **KL-D6, what isn't built is refused by name:** a script command, an option, a relocation, a kind of section or symbol the linker doesn't know ends the link with no output. Orphan sections (named by no
  statement) are refused too until their placement is built, though the kernel's build only warns. Recommended **yes**.
- **KL-D7, xz.** The image's bytes depend on the compressor's version. (a) Arbace's liblzma 5.2.5 as it is, the kernel's bytes equal after decompression; (b) liblzma at the host's version by a new pin. Recommended
  **(a)** first: the boot decompresses it. (b) only if `bzImage` must be equal byte for byte.

## 4. As built: KL1 (2026-12-25)

- **What stands.** `arbace.asm.ldscript` reads the language (all five scripts of this build: the image's, the compressed image's, the vDSO's, the real-mode blob's, the setup part's) and evaluates its
  expressions; `arbace.asm.gld` links by one (`bin/repr-asm gld`, ld's own command line); `arbace.asm.ar` reads thin archives.
- **The proof.** The reference's 570 objects linked by the reference's script with step 9's command line, both linkers given one `--build-id=0x...` (KL-D5): the same length, the same header, program headers, sections
  and bytes of every section but `.symtab` and `.strtab`; the local symbols equal in order, the global ones as a set (KL-D4). 4 seconds on stage 0. Not repeated by a check: the kernel's objects aren't in the repository.
- **The check.** `bin/repr-asm gld-check` (seconds, no linker of the host): twelve links of our own (`test/asm/gld/`) against what ld 2.45.1 made of them (`ld.txt`, recorded with `--record`), eleven ends by name
  (`test/asm/gld-refused/`), a thin archive, and mutants of the rules (seven of the linker, one of the copies), each caught (the numbers of that day; there are more of each now). It is part of the gate's essential step for the amd64 assembly.
- **Where ld differs from its manual or says nothing there**, found by experiment and held by the fixtures: a symbol the script set outside the sections is a plain number wherever it is read; division is signed,
  comparison isn't, a shift takes six bits of its count; an address taken from the counter outside the sections belongs to the section before, or to the next one once the counter was assigned to; a
  symbol of a section left out goes to a neighbour by what the two hold; a section out of memory moves the counter but not the next section's address, unless a statement stands between; a weak symbol
  nobody defines isn't written; strings aligned to more than a character keep the alignment of the place they stood at. These rules fit every case tried; they are inferred, not read, so a script
  far from the fixtures can still find one that is wrong.
- **Refused by name** (then; some have rules since, "Rules Alpine's build asked for" in §8): orphan sections, a script without PHDRS, MEMORY, VERSION and other commands, COMDAT groups, common symbols, thread-local storage, `ld -r`, shared and position-independent output, relocations beyond x86-64's
  plain ones, `x=1` without blanks inside SECTIONS (a syntax error or a file's name to ld).

## 5. As built: KL2 (2026-12-25)

- **What stands.** `arbace.asm.linux` sorts the exception table in place (step 11); `arbace.asm.objcopy` (`bin/repr-asm objcopy`) removes the symbols and chosen sections, and writes the loaded bytes alone (`-O binary`).
- **The proof.** The table sorted in the pinned ld's file: the reference's `vmlinux.unstripped`, byte for byte. That file stripped: the reference's `vmlinux.bin`, byte for byte. The wrapper's `-O binary`, from the
  reference's wrapper: byte for byte. And the whole way, the 570 objects linked, sorted and stripped by Arbace alone, both links with one build ID: `vmlinux.bin` byte for byte (7,661,984 bytes); the
  symbol table, the one place where our link differs, is gone by then. Step 12's file between (`vmlinux`, some symbols kept) isn't made: the image doesn't need it, and a copy that keeps symbols is refused.
- **The check.** `gld-check` holds five fixtures' stripped and binary copies to SHA-256 sums of the pinned objcopy's (`objcopy.txt`), and a small exception table to its own entries, sorted.
- **Next: KL3.** Of its parts the wrapper's script needs the default program headers, a static position-independent output, and members of a library on demand.

## 6. As built: KL3 and KL4 (2026-12-25)

- **What stands.** `arbace.asm.gld` also makes: the program headers ld makes when a script gives none (loads, notes, the stack); a position-independent output with nothing dynamic in it (`-pie --no-dynamic-linker`);
  i386, its addends in their places (`-m elf_i386`), with the relocations kept (`--emit-relocs`); a library's members on demand; sections out of memory the script doesn't name, behind the others; `-S`.
  `arbace.asm.linux` made the small files the parts tell each other by: the wrapper's addresses for the setup part (`zoffset`), the real-mode blob's symbols (`pasyms`) and its table of
  places to correct (`realmode-relocs`), the assembly that carries the payload (`payload`, `piggy`), and `bzImage` (`image`). `zoffset`, `pasyms` and `piggy` were taken out since, for they held words of the kernel's
  (KERNEL-HOST-SURVEY.md §2): `symbols-by` reads the first two from the build's own command, and ci runs the kernel's program for the third.
- **The proof, from the reference's objects, each file against the reference's.** The wrapper, the real-mode blob and the setup part, linked: equal as KL1's (all but the order of the global symbols; the setup part with
  `-S` for both linkers, for its debugging sections are compressed, which is refused). `realmode.bin`, `realmode.relocs`, `pasyms.h`, `zoffset.h`, `piggy.S`, `setup.bin`, the wrapper's `vmlinux.bin` and `bzImage`:
  byte for byte.
- **The payload.** `bin/lib/kernel-xz` builds the compressor (`tools/kernel-link/xz.c` on liblzma 5.2.5) with Arbace's C and its own native road, no host toolchain: 11 minutes, 2.7 GB. It packs `vmlinux.bin` in 7 seconds and
  0.2 GB to the very bytes of the host's xz 5.8.5, so KL-D7's (a) costs nothing here: (b) isn't needed.
- **The whole way.** `bin/lib/kernel-link BUILD OUT --xz EXE` goes from the build's objects to `bzImage` with no linker, objcopy, compressor or assembler of the host (33 seconds). With the reference's build ID given (KL-D5) every file
  is the reference's, `bzImage` too (918,528 bytes), and it boots in the reference's virtual machine monitor: the K0 judge passes, 122 of 129 lines byte for byte and 7 in its classes. **From the reference still:** the compiled
  objects, the assembler units but the payload's piece, the vDSO inside one of them, objtool's tables, the preprocessed scripts.
- With a build ID other than the reference's the payload has another length, the wrapper's addresses move, and `header.S` must be assembled again for them (§7).
- **The check.** `gld-check` has three more links (`segments`, `pie` with a library, `i386`), each with objcopy's copies, ten more ends by name, and the parts of the image over a small blob of our own.
- **Found by experiment**: a segment ends where a page would be left out; and, unless the next section begins on the page the last one ends on, where contents follow a section without any, where code comes to a segment
  without code or the other way about, and where a writable section follows a segment without one. In a position-independent output a hidden symbol that a call names through the linkage table becomes a local one.
- **Refused by name**: headers loaded with the first section, SIZEOF_HEADERS without PHDRS, sections loaded out of order without PHDRS, a segment without contents, an address in a position-independent output that a loader
  would have to correct, compressed sections that are kept, several `.note.gnu.property` kept, `--emit-relocs` for x86-64.
- **Read by another** (kernel-link-read-1226, against what a configuration other than K0's would bring; built as recommended, not ruled by the user). Silent before, now ended as ld does: two sections of different segments
  that share an address, or a load address. Silent before, now refused by name until the pinned ld has answered: a local function chosen at the start (STT_GNU_IFUNC); a section `.gnu.linkonce.*` of two objects; a note
  `.note.gnu.property` that one of several objects has; a loaded section aligned to more than the largest page; two PROVIDEs of a name asked for; a file pattern that is no input's name, `ARCHIVE:FILE`, or names a
  member only by its own name; `ASCII`. After the link: the tracer's table (`__mcount_loc`) is sorted (`CONFIG_BUILDTIME_MCOUNT_SORT`), its
  entries in no function 0 and so first (a call of the tracer in what a replaced weak function leaves, which the tracer would take for the function before; the kernel's `sorttable -s` with `nm -S`'s list, run and its
  source not read: a function is a line with a size and nm's T, t or W, and the one that begins nearest before the entry decides; `test/asm/gld-mcount-functions/`, control "only sorts"; ours refuses an entry
  that two functions differ about, where the tool's answer turns on its list's order; orc-cures-1228), the exception table's flag must have bytes in the file. `kernel-link` refuses by its
  option's name a build with kallsyms, relocations, IBT, BTF or LTO, or not compressed by xz: KL8 isn't built, there is no writer of kallsyms. An ELF file of 65,280 sections or more is refused.

## 7. As built: the assembler sources, ld's order and ld's digest (2026-12-25 and 26)

- **The assembler sources.** `arbace.asm.gccas` takes the recorded commands of a build's `.S` files and makes the objects by our preprocessor (assembler mode: lines kept, a blank kept where an expansion or an argument ends,
  `$` in no name, doc/c/SPEC.md §9.1) and our assembler. The 42 of the reference's build are the pinned assembler's from `gcc -E`'s text, byte for byte, debug sections aside (`-g`'s, which we don't make).
  `kernel-link --asm` links them in the place of the build's; `header.S` is made again whenever the wrapper's addresses differ from the build's.
- **The order of the global symbols (KL-D4).** The order in which a hash table is walked: 4051 places, the next size of a row of primes when more than three quarters are taken, the newest name first in its place. The hash and the way of growing
  were guessed from what is generally known of the program and then held to the pinned ld's output: random names, up to 20000, and the kernel's 7830. binutils' source was not opened for it (KL-D3).
- **The digest (KL-D5).** SHA-1 over the file's header and program headers and each section's header and contents, the places in the file and the note itself counted as zeros, the symbol table's and the names' contents left out. Found the same way.
- **The proof.** The kernel linked with `--build-id=sha1` is the pinned ld's file byte for byte, symbol table and digest with it. `gld-check` now compares whole files by their SHA-256, and says what differs by the listing.

## 8. As built: KL5, the vDSO (2026-12-26)

- **What stands.** `gld` links a shared object by a script (`-shared -soname --hash-style=both --eh-frame-hdr -Bsymbolic`, one version whose rest is local, or none): `arbace.asm.dyn` has the two hash tables, the dynamic symbols' order,
  the versions, and the joined `.eh_frame` with its table; `objcopy -S` keeps what the loader's sections say of each other; the kernel's own `vdso2c`, run by ci, writes the C file (doc/core/KERNEL-HOST-SURVEY.md).
- **The proof.** From the reference's five objects: `vdso64.so.dbg`, `vdso64.so` and `vdso64-image.c` byte for byte. `kernel-link` makes them first and stops when the C file isn't the build's, whose compiled object is linked: compiling it
  is the C back end's.
- **Found by experiment**: ld has sections of its own in a shared object (`.got`, `.plt`, `.rela.plt`, ...) which stay empty here; a statement that takes one gives its output section their alignment and flags and no padding. A `PROVIDE` counts
  when an object asks for the name or a used expression does. Of the notes on x86 features the output has one, the bits of all joined (inputs that speak of different things are refused). Only the last frame of the output loses a word of its padding.
- **Found on the way**: where a section stands otherwise in its segment in the file than in memory (an empty one behind a gap, two load addresses in one segment) objcopy lays the segment out again; our copy was silently another file. It is
  refused by name now (`moved`; the links `empty` and `expr`).
- **The check.** `gld-check`: `shared` and `shared-plain`, three more ends by name, three more controls.
- **Refused by name**: more than 4100 dynamic symbols (the tables' sizes were measured to there), another `--hash-style`, several versions or one with a parent, relocations a loader would have to do, a reference another object may take over (no
  `-Bsymbolic`), frames whose common entry isn't of 32-bit distances. (An i386 shared object and several versions: since the next part.)

### Rules Alpine's build asked for (korc-1226, 2026-12-27)

Three files of Alpine 7.3.11's build were refused: `vdso32.so`, `vdso64.so.dbg`, `realmode.elf`. The rules are from ld's manual and from what the pinned ld 2.45.1 wrote for small inputs of ours; each has a fixture in `test/asm/gld` and a mutant.

- **An orphan** (a loaded section no statement names) goes to the end of the output section of its name, if the script has one. Else it is a section of its own behind the usual one of its kind: code behind `.text`, read-only data and notes behind `.rodata`, written data behind `.data`, what has no bytes behind `.bss`. It stands
  after the assignments that follow that section, before the next `. =` or section; several stand in the inputs' order. `--orphan-handling=error` ends the link, `=warn` tells. Where the script has none of those sections ld looks for another of like flags: that is still refused by name (`orphans`, `orphans-end`; refused: `orphan-placed`).
- **A section loaded at another distance** from where it runs than the one before it begins a segment of its own, when the script has no PHDRS. Ours had put both in one, without a word (`moved-apart`).
- **Compressed sections** (`SHF_COMPRESSED`, zlib) are unpacked before the link (`debug-gone`, `debug-kept32`).
- **A shared object of i386** (`shared-i386`, `shared-i386-plain`): the tables' 32-bit forms, `.got.plt` with the address of `.dynamic` first when `_GLOBAL_OFFSET_TABLE_` is used, several versions, frames of signal handlers (`zRS`).
- **COMDAT groups**: the first of a signature stays; the frames of the others go, and what debugging sections say of them is nought.
- **The assembler**: a reference to `_GLOBAL_OFFSET_TABLE_` has a relocation of its own kind (`R_386_GOTPC`, `R_X86_64_GOTPC32`, `GOTPC64`). Ours had written a plain one, without a word (`test/asm/gas/offsets.s`, `offsets32.s`).
- **Known and open**: in gas's syntax our assembler takes a reference to the name of a section that is in a group as undefined, where GNU's means the section. The link then ends with an error.

## 9. As built: objtool's passes in the link (2026-12-26)

`kernel-link --objects=DIR` links the objects of DIR, by the build's paths and as a compiler leaves them, in the place of the build's; those and `--asm`'s go through `arbace.asm.objtool`'s passes (kobjtool-1226) by each recorded command first.
From the 568 objects gcc and the pinned assembler make without objtool, the 42 assembler units then made by ours, `bzImage` is the reference's byte for byte with `--build-id=sha1`. That is where a C back end's objects come in: what is left of
other tools in the image is the compiler's code, the preprocessed scripts and the build's compiled piece that carries the vDSO.

## 10. As built: objcopy read again (kernel-obj-read-1226)

`objcopy -S` left the debugging information in its copy; the reference's build has none, so nothing told. It takes `.debug*`, `.zdebug*`, `.stab*` and `.line` now, and refuses by name (`debugging`) the names of which it isn't known
(`.gdb_index`, `.gnu.debug*`, `.gnu.linkonce.wi.*`). `-O binary` refuses two sections loaded at one place (`overlap`). `ldr-check`: `copies`.

## 11. As built: read against GNU ld (2026-12-28)

A reader compared `gld`, `gldr` and `ar` with GNU ld 2.45.1 on arm64 and found 24 places where ours ended well and had written another file. Each was asked of ld 2.45.1 for x86-64 with
small inputs of our own; the rules are from its manual, the ELF documents and those files, its sources weren't read. The questions are in `test/asm/gld` (`hollow`, `hollow-load`, `hollow-end`, `aligned`, `headers-of-nothing`, `bounds`,
`twins`, `told`, `files-order`, `informed`, `seen`, `undressed-names`, `unasked`, `kept`, `kept-own`), `test/asm/ldr` (`told`, `twins`, `naught`, `apart`) and `test/asm/gld-refused`. Beside them ld's answers to some 1,500 scripts written by chance, and to 1,000 of them with `KEEP` here and there, were compared with ours, by hand: none that both link differ any more.

- **A section with nothing in it** has an address, a load address and an alignment, and what it asserts is asked; it moves nothing. One with an input in memory, though empty, counts for the load addresses behind it, belongs to its
  segment and is said to stand in the file where its address says; one without any stands behind what has contents. The kernel's `.data..percpu` is of the second kind in memory, too: its counter once moved.
- **Load addresses.** A section without `AT` is loaded as far from its address as the one before, though the script gives it an address of its own, and at its address when it lies before that one. Ours had taken an address of its own for the load
  address. An `INFO` section counts for none of it.
- **`ALIGN(PLACE, N)` in an output section** aligns the place's offset in its own section, whatever that section's address is; `ALIGN(N)` there, and both outside the sections, an address (asm-cures-1230,
  `aligned-places`: ours had always aligned the address, another value wherever a section doesn't begin at a multiple of N).
- **A fill** in hexadecimal is its digits also when `/DISCARD/` stands behind it (`fill-before`: ours read a division and filled with the number's four bytes), and one that names a symbol or a place ends the link.
- **`--start-group` and `--end-group`**: the libraries between them are searched in turn until none gives a member any more (`group`; ours had passed the two options over).
- **The headers' order** is the order in which the script first names the sections, by a statement or in ADDR or LOADADDR, not in SIZEOF or ALIGNOF (`named-early`). What only an unused `PROVIDE` reads isn't
  asked for (`provided-for-none`).
- **An address read from the counter** (`.x ALIGN(16) :`) behind a section with nothing in it and an address of its own is read from that address, where a name's value (`e = .;`) is not: refused by name
  (`gld-refused/hollow-read.lds`; ours had gone on from the section before, without a word).
- **`ALIGN` of an output section** aligns an address of its own; the inputs' alignment doesn't.
- **`INFO` sections** whose inputs are loaded move the counter. The flags of a section are those of its first statement that isn't an input description of nothing.
- **`__start_NAME`, `__stop_NAME`** are ld's when nobody defines them. Refused (`start-stop`): in a shared object, for AArch64, with `PROVIDE` or `DEFINED`; `.startof.`, `.sizeof.`, `__ehdr_start`.
- **A name's type and size** are put together from what all objects say of it. `st_other` beyond the visibility is the definition's; refused for x86 (`symbol-other`).
- **Debugging information that speaks of a dropped group's section** speaks of the kept group's section of the same size and symbols, else of nothing.
- **The objects' own names** stand in the order in which the objects' sections stand in the file. `gld/differences`, the comparison itself, hadn't told lines that stand in another order.
- **Refused by name**, since no link of ours needs it: a weak name nobody defines in a shared object (`preemptible`), a script's number over an object's name there (`assigned`), a 32-bit absolute address in one, several of ld's own sections
  by one pattern (`own-sections`), a loaded section in no segment (`no-segment`), one that is no note in a segment of notes (`mixed-notes`), an unknown section flag (`section-flags`), `.gnu.linkonce` beside a group of its signature
  (`comdat`), `OUTPUT_ARCH` of another machine, two `-T`, and what follows no rule we found: addresses behind a statement behind an address of a section with nothing in it (`hollow-address`), load addresses behind one
  (`hollow-load`), room without contents in the middle of a segment whose sections are loaded each another way off (`nobits-load`).
- **`ar`**: under `--whole-archive` a member that is no object ends the link, and so does an archive asked for a name that holds no object at all.
- **More, found while the checks were mended**, by asking ld before a rule was held by a mutant:
  - `KEEP` of an input with nothing in it: the output section stands, moves the counter as it is aligned, and has its place in the file as one with contents. Ours had left it out (`kept`). In a shared object without frames that holds for ld's own
    `.eh_frame` (`kept-own`); of its others but `.got` it is refused (`own-sections`), and so is a shared object that gives no name (`dynamic`).
  - ld's table of names takes `_GLOBAL_OFFSET_TABLE_` behind all others in a link for x86 that isn't `-r`, whether a file says it or not, and writes it nowhere: a link of just 3038, 3069 or 6143 other global names (as many as fill the
    table up to its growing) has them in another order in `.symtab`. No address hangs on it. That the table grows one name earlier, as links of one object alone suggest, the kernel's own link refutes.
  - `-S` takes each section whose name begins with `.line`, ours took `.line` alone; `.gdb_index` it takes by its whole name (`undressed-names`).
  - A file of 65,280 section headers or more says 0 in its header and the number elsewhere (the gABI); `ld -r` is refused from there on, it had written 65,280 as it was.
- **ld's own sections, headers without sections, and names** (asked again of ld 2.45.1 for x86-64, some for i386, when AArch64's part was read; `own-empties`, `own-empties32`, `kept-behind`, `headers-of-nothing`):
  - One pattern may take several of the link's own sections (`*(.gnu.version*)`) when nothing is in any of them, on x86 as on AArch64; with something in one it is refused as before (`own-sections`).
  - `.dynbss` has no contents, so `.bss : { *(.dynbss) *(.bss) }` has none.
  - A program header without sections is aligned to a word (8 bytes, i386 4), a loaded one to a page; that one begins, for ld, where the segment before it with the headers in it ends, else behind the headers. Ours had always said behind the headers.
  - `KEEP` holds an empty input that a statement before it took, or that is thrown away: the output section it went to stands.
  - Refused by name: an output section whose type ld says by its name (`.init_array`, `.rela.*`, `.gnu.version`, ...) or by the own section it begins with, and one of the script's bytes alone whose flags it says so (`.tdata`, `.got`, ...)
    (`named-section`); `PT_GNU_RELRO`, which ld writes as `PT_NULL` (`phdr-type`); a gap between the sections of a header that is neither loaded nor of notes, which ld leaves out of the length in memory (`header-gap`); a section in two loaded
    segments, also when the second has no other (`two-loads`). Ours had written each without a word, and otherwise than ld.
- **Do our kernels meet them?** The links of K0 (7.3.8 and 7.3.11), of the kernel with a table of names and of Alpine's parts were ld's files before and are after: `vmlinux`, `vmlinux.o`, the wrapper, the vDSO, `realmode.elf`, `setup.elf`. So none of the
  cures changes a byte of theirs, and none of the refusals ends one. Two did at first, and were too wide: the kernel's `.got` and `.modinfo` stand behind sections with addresses of their own and nothing in them.
- **Open.** An oddity of ld's (the reader's 17), which we don't follow and don't meet. The reader's 22: ours ends with an error where ld links; loud, for later. So are two of i386's: a byte with an address below -128, and a distance of 16 bits that fits only when it is read without a sign, which ld takes and ours ends at. A counter that moves in the first pass alone (`.data..percpu`) has no small text, only the kernel's link.
  AArch64: the rules are common, their questions were asked of x86-64's ld alone (whether its table has the name nobody gave, too).

## 12. As built: a program's own needs (2026-12-31)

A kernel has no thread-local storage of the C kind and no lists of constructors with numbers, and its wrapper leaves the loader's tables out. A program of the userland (KERNEL-NATIVE-SURVEY.md §17) has all
three. Built for x86-64, each held to ld 2.45.1 byte for byte.

- **Thread-local storage**: `.tdata` and `.tbss`, `PT_TLS`, the distances (`R_X86_64_TPOFF32`, `DTPOFF`), and `R_X86_64_GOTTPOFF`, whose read of a word becomes the number itself. The segment's zeros take no
  room among the sections behind them. Fixtures `thread`, `thread-small`, `thread-zeros`.
- **`SORT_BY_INIT_PRIORITY`**, and the section types of `.init_array` and `.fini_array`. Fixture `arrays`.
- **A program that moves itself** (`-pie --no-dynamic-linker` with a script that keeps the loader's tables): each `R_X86_64_64` of a place in the program is a row of `.rela.dyn`, in the order of the places;
  `.dynamic` says where they are; `.gnu.hash`, `.dynsym` and `.dynstr` hold no name. A number stays as it is, and so does the 0 of a weak name nobody defines. Fixture `moved`.
  A script that discards the tables gives what it gave before, and an address the loader would have to correct is refused there as before.
- **An address asked of the linker's table** (`R_X86_64_REX_GOTPCRELX` in a `movq`): no table is made; the instruction becomes `leaq` of the place, or `movq` of the number where the program stands still, or
  where the name is a number or stands nowhere. Fixtures `reach`, `reach-still`.
- **Refused by name**: LIMITS.md has the rows.

## 13. As built: outputs for a loader (2026-12-31)

A shared library, and a program that a loader puts together with its libraries: `arbace.asm.gld-loaded`, asked for by `-z now` with `-shared` or with `-dynamic-linker` (without `-z now`, `-shared` is the closed
shared object of the vDSO, as before). x86-64 alone. Held to ld 2.45.1 byte for byte by the fixtures `open-library`, `open-listed`, `open-functions` (libraries), `open-program` (at a fixed address) and
`open-moved` (`-pie`), and once, by hand, by musl 1.2.6's `libc.so` of gcc's 1,351 objects under our script: 804,136 equal bytes. With their tables closed (below): `open-closed` and `open-closed-program`; `open-versions`.

- **What a name is bound to.** In a library a name of its own may be another file's when the program runs, unless it is hidden or protected, or `-Bsymbolic`, `-Bsymbolic-functions` or `--dynamic-list` (which binds all it
  doesn't list) says otherwise. In a program its own names are its own. A name nobody defines ends a program's link, and a library's only under `--no-undefined`.
- **A thread-local goes by its name** unless it is hidden or internal, or a version script keeps it: `protected`, `-Bsymbolic`, `-Bsymbolic-functions` and `--dynamic-list` bind it to nothing, as in ld's libraries, so a
  program's own of that name is read by the library. Fixtures `open-threads`, `-symbolic`, `-functions`, `-listed`; `native-link-check` runs the four beside a hidden one.
- **A weak name nobody defines in a program** is 0 for good, and the loader isn't asked, where only words in data have it, or, at a fixed address, wherever the code takes its address (its word of the table is 0 then,
  a call goes to 0). Otherwise its word of the table or its call asks the loader; at a fixed address a word in data stays 0 all the same, and an empty row (`R_X86_64_NONE`) stands for it, as ld leaves it. Fixtures
  `open-weak`, `open-moved`.
- **The words the loader writes**: `.got` with `GLOB_DAT`, `DTPMOD64`, `DTPOFF64`, `TPOFF64` or `RELATIVE` rows, `.got.plt` with `JUMP_SLOT`; `R_X86_64_64` in data as `RELATIVE` or by name. The rows stand as ld sorts
  them, the `RELATIVE` ones first and counted. A load of a word (`REX_GOTPCRELX`) becomes `leaq` where the name is bound here, a call through one a call.
- **Calls** go through `.plt`; those of a name that has a word of the table anyway through `.plt.got`.
- **Thread-locals** by `__tls_get_addr`: a pair of words a name (`TLSGD`), one pair for the library's own (`TLSLD`), or a word with the distance (`GOTTPOFF`, and the flag `STATIC_TLS`).
- **A program's look at a library.** An object it reads by its distance is copied into its `.dynbss` (`COPY`), under every name the library has for that place, so that the library finds the copy too; a function whose address it
  takes stands for its entry in `.plt`.
- **The tables**: `.dynsym` in ld's order, `.hash` and `.gnu.hash` (names only looked up stand before the hashed ones), `.dynstr`, `.dynamic`.
- **What only the loader writes is closed after it** (`-z relro`, `PT_GNU_RELRO`, as Alpine's own files have it). ld writes that header by a script without `PHDRS` alone, so `shared-amd64.lds` and
  `dynamic-amd64.lds` have none and the linker makes the program headers: the table's own and the loader's name, the loaded segments, `.dynamic`, the notes, the threads' template, the unwinder's table, the stack, the
  closed part. What stands between `DATA_SEGMENT_ALIGN` and `DATA_SEGMENT_RELRO_END` ends with a page: from the page's end each section is put back by its size to its alignment, the threads' zeros of no length but
  aligned all the same; an empty section before them that stands where they would begin (`.eh_frame` without a row) is put back with them by its alignment, though it stays. Asked of ld with 700 sets of sections of any
  size and alignment, and 206 more; no other shape of those three words is taken.
- **The unwinder's rows of `.plt` and `.plt.got`** are made as ld makes them, where an object has rows at all and `--no-ld-generated-unwind-info` doesn't say otherwise; `--eh-frame-hdr` gives such an output its table.
- **Versions of names.** A library's come from `--version-script=FILE` (`native-link --shared --version-script FILE`): a name spelled out goes before a pattern, a pattern before `*`, two versions that name one at the
  same strength are refused, a `local:` name stays in the file, one that nobody names has no version. Each version is itself a name of the table. Of another library a file wants the version its name has there by
  default; the numbers follow the file's own, in the table's order, and the newest stands first in `.gnu.version_r`, of the files as of each file's versions (asked of ld; `open-versions`).
- **At the size of a large library** (OpenSSL's, 5,811 names; each asked of ld): the hash tables' sizes go on by 8209, 16411 and 32771, up to 40,000 names; a word of the table is reached by any instruction, one with an
  immediate behind it too; one common symbol stands behind all of `.bss`; an object without `.note.gnu.property` takes that note from the output; where no object has rows for an unwinder ld still writes its own empty
  `.eh_frame`'s header (`open-closed`, `open-library`, `open-versions`).
- **A choice, confirmed by the user on 2026-12-31.** No lazy binding: without `-z now` the link is refused (Alpine's gcc passes it anyway); and `native-link` always asks for `-z relro`.
- **Refused by name**: LIMITS.md has the rows.

**musl's own library, by hand once (2026-12-31).** musl 1.2.6's `libc.so`, which is the loader too: its 1,321 C files by `native-obj --hosted`, its 30 assembler files by Arbace's assembler, linked by
`native-link --shared --entry _dlstart --dynamic-list dynamic.list --no-undefined`. It exports the 1,650 names of gcc's build of the same sources, with their types, bindings and objects' sizes, and leaves itself the same
22 rows by name; Alpine's package has one name more (`pthread_mutexattr_setprioceiling`, which these sources don't define; its package's patches weren't at hand). In the loader's place in a folder of its own, for an ordinary user, it runs this host's busybox, bash, git, perl, xz and Python (58
modules that are shared objects, threads, `dlopen`, a library with thread-locals opened while threads run) with the output and the status they have by Alpine's. The code is 3.5 times gcc's (1,279,515 bytes, 360,978).
One difference from musl's own build: what a link by section sorting and `--gc-sections` saves in size is not saved.

**Four more of Alpine's shared libraries, by hand once (2026-12-31).** zlib's `libz.so.1` (15 C files), apk's `libapk.so.3.0.0` (40), and OpenSSL 3.5.10's `libcrypto.so.3` (966 C files, and 38 that its perl scripts
write in assembly, by Arbace's assembler) and `libssl.so.3` (109), configured as Alpine does. Each exports the names of Alpine's own with their versions, types and sizes (libapk without `_init` and `_fini`). The two of OpenSSL are byte
for byte what ld 2.45.1 makes of the same objects. In the original's place, on this musl, this host's python, curl, git, apk and openssl print what they print on Alpine's (hashes, 47 ciphers, ten kinds of keys,
certificates, TLS 1.2 and 1.3 handshakes in memory; no network).
