# The programs a kernel's build runs on its host (khost-1226)

A kernel's build compiles some of its own tools for the host and runs them, and it uses many more that the host brings. This is what the minimal configuration's build (7.3.11, x86-64, K0) does with both, by its recorded
commands (`.NAME.cmd`), its log and its makefiles; and what of it Arbace does already.

## 1. The programs compiled for the host, run by ci

`bin/lib/kernel-hostprog BUILD PROGRAM OUT.nodes` makes a program for ci (C's interpreter, over musl) from the sources and options its recorded commands name; `<linux/...>` and `<asm/...>`, which a compiler takes from the
host's `/usr/include`, are the tree's own user headers. Each was run on the input the build gave it, beside the same program as gcc built it.

| program | what it was run on | output against gcc's | gcc's run | ci's run | ci's build |
|---|---|---|---|---|---|
| `scripts/basic/fixdep` | the dependencies of `kernel/panic.o` (52 KB); the build runs it once a unit | equal | 0.05 s | 1.74 s, 22 MB | 72 s |
| `scripts/kconfig/conf` | `--syncconfig` on the build's `.config`; it starts the compiler, `ld` and scripts by `popen` | the 560 files equal | 9.7 s | 66.8 s, 154 MB | 242 s |
| `scripts/mod/mk_elfconfig` | `scripts/mod/empty.o` | equal | 0.15 s | 0.18 s, 18 MB | 43 s |
| `scripts/mod/modpost` | `vmlinux.o`, 6 MB | equal, and empty: this kernel exports nothing; six runs on units of our own (below) equal | 0.5 s | 22.3 s, 84 MB | 236 s |
| `scripts/sorttable` | the linked kernel before its tables are sorted, 8 MB | equal; it is the build's `vmlinux.unstripped` | 0.12 s | 0.97 s, 31 MB | 90 s |
| `arch/x86/tools/relocs` | `--realmode` on the real-mode blob | equal | 0.36 s | 3.9 s, 44 MB | 127 s |
| `arch/x86/tools/vdso2c` | the vDSO and its stripped copy | equal | 0.01 s | 0.87 s, 35 MB | 178 s |
| `arch/x86/boot/mkcpustr` | nothing | equal | 0.2 s | 0.34 s, 25 MB | 41 s |
| `arch/x86/boot/compressed/mkpiggy` | the compressed kernel | equal | 0 s | 0.13 s, 20 MB | 48 s |
| `drivers/tty/vt/conmakehash` | the font's map | equal | 0.04 s | 0.58 s, 29 MB | 50 s |
| `tools/objtool/fixdep` (`tools/build/fixdep.c`) | the same dependencies | equal | 0 s | 0.16 s, 27 MB | 26 s at an earlier read, not timed again |
| `tools/objtool/objtool` | - | not built: it needs libelf, a library of the host's whose sources aren't here | | | |

- The times are of a host with about 40 runnable processes; a build's peak is 1.3 to 1.9 GB, most of it the front end's.
- **No fault of the C crop's was found in the eleven programs.** `objtool`'s 24 units, read and checked alone with libelf's headers, give one message, on a unit checked without the `-D_GNU_SOURCE` its own command has. Its passes are
  `arbace.asm.objtool`'s in our link.
- `modpost` has nothing to write for this kernel, so `bin/lib/kernel-modpost-check` gives it two units of our own that export five names (one in a namespace, one from
  `.init`-calling code) and a module that uses them, with a parameter, a device table, an alias, a name nobody exports and one it exports (`test/core/kernel-host/`): six runs, with and without
  versions, lists of files, namespaces, an earlier `Module.symvers`, a file that isn't there. `Module.symvers`, `user.mod.c`, the missing namespaces, every message and the status are gcc's program's: 0 to 54
  lines written, 2 to 10 said a run.
- ci needs its libc read at this checkout's `repr/c` first (1329 units, hours, once for every worktree at the key): `bin/ci musl have` takes the shared copy or says what is missing and what to run, and
  `kernel-hostprog` and `kernel-link` stop with that instead of starting the read. The rows above were run on 2026-12-26 on a read made whole at this
  checkout's key (`04169323...`, ended 05:28 UTC), each program built and run once. An earlier table stood on a read of another key, marked by hand as this one's; no equality of it changed.
- A program that asks its environment runs as `cirun --env`; without it `conf` finds no `srctree`.
- `bin/lib/kernel-link` runs `vdso2c` and `mkpiggy` so. No text either writes is held in Arbace any more.

## 2. Texts of generators that stood in Arbace

Looked for in the linker's, objcopy's, `arbace.asm.linux`'s and `arbace.asm.objtool`'s files:

- `linux/vdso-image`, the fixed lines of the C file `vdso2c` writes, and `linux/piggy`, the assembly `mkpiggy` writes: taken out; ci runs the programs.
- `linux/zoffset`, a pattern of symbol names that was a makefile's `sed` pattern, and `linux/pasyms`, a line's form from another: taken out. `linux symbols-by` reads both from the build's recorded command, `nm ... | sed -n 's/A/B/p'`, and does
  what it says with symbols of our own reading.
  The whole command is read (`symbol-command`): `nm [-n] FILE...`, one substitution of `sed -n`, then `sort`, `sort -u`, `uniq` or `sort | uniq`; any other part or option is refused by name. The letters are GNU nm's, asked of it for names of every
  kind (`bin/repr-asm nm-check`, 68 symbols, 9 commands, 14 refusals, 17 controls; `limits` runs it). Two symbols of one name stand as in the symbol table: nm leaves their order to the C library's sort.
- `linux/realmode-relocs` and `linux/sort-exceptions` stay: they compute a table of numbers, by code of our own. They name three symbols of the kernel's, which are its interface.
- `arbace.asm.objtool`: names of sections and symbols alone; no text a generator writes.

## 3. The linker scripts

The four scripts made from `.lds.S` (the kernel's, the wrapper's, the real-mode blob's, the vDSO's) come from our preprocessor by their recorded commands (`arbace.asm.gccas`, `gcc -E -P`): equal to gcc's in tokens and in where a blank
stands between them; the length of a blank and the comments `-C` keeps differ. `kernel-link --asm` links by them. On the way: where a `##` made its result or failed, gcc parts what follows as it does at an expansion's end; the preprocessor
didn't (`test/repr/c/pp-asm/p.S`, `l.lds.S`).

## 4. What still is a foreign tool in a build from the sources

The build here is the one that makes `bzImage`. "ours" is a way that stands and is held to the tool's output for this build.

| tool | what it does in this build | how often | ours |
|---|---|---|---|
| `make` (GNU 4.4) | the whole order of the work: kbuild is a program in its language (`$(call)`, `$(eval)`, `$(shell)`) | one make and its children | the order, after a first recorded build (§6) |
| `sh` | every recipe; and the scripts `syscallhdr.sh`, `syscalltbl.sh`, `mkcapflags.sh`, `link-vmlinux.sh`, `xz_wrap.sh`, `checksyscalls.sh`, `mkcompile_h`, `setlocalversion`, `remove-stale-files`, the version scripts Kconfig asks | each unit | no |
| gcc | 603 C units; `asm-offsets.s`, `bounds.s`, `rq-offsets.s`, `devicetable-offsets.s` as text whose marked lines become headers; the versions and options Kconfig asks for | each unit | a C back end's work; the preprocessor's part of `.S` and `.lds.S` is ours |
| `as` | the 42 `.S` units (through gcc) and the C units' | each unit | all (§6) |
| `ld` | the links of the kernel, the wrapper, the real-mode blob, the setup part, the vDSO; `ld -r` of `vmlinux.o` and of objtool's parts | 12 | all: the five links, `-r` (`arbace.asm.gldr`) |
| `ar` | 429 thin archives, one ordinary | each directory | read and written, all 429 byte for byte (`arbace.asm.ar`) |
| `nm` | the symbols for `System.map`, `sorttable`, `zoffset.h`, `voffset.h`, `pasyms.h` | 5 | for the three headers |
| `objcopy` | `-S`, `-O binary`, `-R`; `--prefix-symbols` on two units, `--strip-unneeded-symbol`, `--dump-section` | 9 | all of it |
| `sed` | offsets to headers, `System.map`, `zoffset.h`, `voffset.h`, `modules.builtin`, recorded commands; in most scripts | often | one form of command |
| `awk` | the decoder's tables (`inat-tables.c`, twice), `cpufeaturemasks.h`, objtool's names of features | 4 | no |
| `bc` | `include/generated/timeconst.h` | 1 | no |
| `flex`, `bison` | the lexer and the parser of `conf` | 1 each | no |
| `xz` | the payload | 1 | yes |
| `sha1sum` | whether the three generated atomic headers are unchanged | 3 | no (a check alone) |
| the small ones: `cat`, `cmp`, `cp`, `cut`, `date`, `dd`, `expr`, `find`, `grep`, `head`, `mkdir`, `mv`, `printf`, `rm`, `sort`, `touch`, `tr`, `uname`, `uniq`, `wc`, `xargs` | in the recipes and scripts | often | `dd` and `cat` of `bzImage` |
| `pkg-config`, libelf, the host's libc and its headers | objtool; the host's programs | 1 | not needed: our objtool's passes, ci's musl |
| `perl`, `python3` | nothing here: perl orders initcalls under link-time optimization and checks headers; python regenerates three tables that come made (`COPY`) | 0 | not needed |
| `git` | `setlocalversion` asks for it; this tree is no repository | 0 | not needed |

(The table is of the first day. Since then the files that awk, bc and the shell's scripts wrote are made by `arbace.asm.gentext` and `arbace.asm.genmake`, and the makefiles are read without a make: §6.)

On this host `awk`, `bc` and `sh` are busybox 1.38.0 (Alpine's 1.38.0-r13), `sed` is GNU sed 4.10, and the small ones are coreutils 9.11, findutils 4.11.0 and diffutils 3.12; all in C. None of their sources is here, nor another awk's, sed's
or bc's (looked for in the C corpora's store, the pinned archives and the whole disk by name). To run the three by ci the user would have to allow a download, kept outside git and pinned by its SHA-256:
`busybox-1.38.0.tar.bz2` from busybox.net/downloads (GPL-2.0-only) has an awk and a bc, the ones the build used, and a sed; `sed-4.10.tar.xz` from ftp.gnu.org/gnu/sed (GPL-3.0-or-later) is the sed it used. Nothing was fetched.

### `ld -r`, `ar`, `objcopy` as built (khost-1226, second part)

- `bin/repr-asm gld -r ...` (`arbace.asm.gldr`) writes the build's `vmlinux.o` (6 MB, 568 objects) and objtool's five joined objects byte for byte; `bin/repr-asm ar` its 429 thin archives (`ar build BUILD-DIR`);
  `bin/repr-asm objcopy` the two objects with prefixed names, `vmlinux` from `vmlinux.unstripped`, and `modules.builtin.modinfo`. `kernel-link` does these steps too.
- Rules found by experiment, each held by a fixture (`bin/repr-asm ldr-check`; `test/asm/ldr/`, `test/asm/ar/`, `test/asm/gld/*/less.txt`): strings aren't merged by `-r`; no section stands at more than 8 bytes' alignment in the
  file; relocations are sorted by place; an entry size stays only with the merge flag or in a table of functions; a `.eh_frame` before another grows its last frame over the gap, the last one loses its padding;
  sections of a group stand alone, debugging information behind everything; the local symbols follow the files as their sections first come into the output; compressed debugging sections are written plain. A thin archive's
  header keeps a `/` behind a path of 15 bytes, and it travels into other archives. objcopy 2.45.1 takes no symbol away for `--strip-unneeded-symbol` alone, only beside a section removed: alone it is refused.
- The place of an orphan section behind its kind is general knowledge of ld confirmed by the fixtures, not read in its source (KL-D3).
- Refused by name: common symbols, thread-local and compressed-by-zstd sections, sections of one name partly loaded or partly without contents, i386, names ld's script for `-r` treats in its own way; an archive that is there
  already, an ordinary archive's members in a thin one, real dates (`U`), `d`, `q`, `x`; `-j` without `-O binary`, `-R` of a loaded section.
- Not ruled: KH-D1, `ar` without `D` is taken as with it, as the pinned one is built; KH-D2, `/dev/null` as objcopy's output is not opened at all.

## 5. Whose tool made each byte (khost-1226, third part)

`bin/lib/kernel-link` ends the link of `vmlinux` with an account (`arbace.asm.account`, `OUT/account.txt`, by section `account.tsv`): the linker says what each run of its output came from
(`gld --places=FILE`), the recorded commands and the list of our own objects say who made that. The last line is the number to watch. K0 (Linux 7.3.11, 3,181,885 bytes loaded from the file):

| | bytes | of the image |
|---|---|---|
| assembled by our assembler, 33 objects | 363,807 | 11.43 % |
| made by our link: filler, the script's data, notes | 78,674 | 2.47 % |
| compiled by gcc, 533 objects | 2,714,814 | 85.32 % |
| compiled by gcc from a table the build writes, 4 objects (`capflags.c`, `vdso64-image.c`, two of the console's) | 24,590 | 0.77 % |

So 13.90 % is ours without a unit of our back end. With six (`lib/{ctype,sort,hexdump,cmdline,kstrtox}.c` and `vdso64-image.c`, 30,826 bytes) it is **14.77 %** (473,390 of 3,204,349), and that image, made by the
driver of §6, boots to K0's end and passes its judge against a build record of its own (122 of 129 lines byte for byte, 7 in classes). K0 has no program that would call the vDSO: the boot shows that it is set up, not that it is used.
Our back end's code is five to six times gcc's in size, so the share grows faster than the work: 531 of 537 C objects in `vmlinux` are still gcc's.
Of the bytes that aren't zero it is only 2.41 %, with the six units 3.86 %: 295,890 of the assembler's bytes are the first page tables and their like in `head_64.S`, nearly all zeros. Both numbers are printed, and the second is the harder one.

- Counted is what a link loads from the file: no `.bss`, no symbols, no names. A field the link fills in counts with its section. A string several objects share is the first one's.
- The real-mode code and the vDSO inside `vmlinux` count by their own objects; each of their runs is compared with what their own link wrote.
- Where gcc's bytes lie: `kernel/printk/printk.o` alone has 478,392 (its buffers), then come 532 objects of which 100 hold nearly three quarters of all.
- `--objects=DIR` takes C units our back end compiled (`bin/lib/kernel-objects BUILD DIR OBJECT...`: our preprocessor by the recorded options, then `bin/core-kernel native-obj`; before objtool's passes, which
  `kernel-link` runs itself). `DIR/OBJECT.by` says `native` (Arbace's commit), `unit`, `text` (SHA-256 of the preprocessed text), `object` (SHA-256 of the object). An object that isn't its record's stops the link;
  one without a record, or with `planted`, is linked and stays foreign in the account. The format is agreed with knative-1226.
- `vdso64-image.c`, a C file the build writes, goes through our preprocessor and our back end: sections and symbols as gcc's but `.comment` and the property note.
- The debug sections of six `.S` units (`arch/x86/boot/{bioscall,copy,header,pmjump}.S`, `realmode/rm/{reboot,trampoline_64}.S`) aren't written by our assembler, and nothing misses them: linked without them,
  `setup.bin`, `realmode.bin` and the whole `bzImage` are the build's byte for byte. The setup part's link drops them, the blobs hold loaded bytes alone.
- The check: `bin/repr-asm gld-check`, a small image with an image inside (`test/asm/account/`), three mutants.

## 6. The build without make

`bin/lib/kernel-build SRC CONFIG OUT --record=BUILD` makes `bzImage` in a new directory from the commands a first build by make recorded (`arbace.asm.recorded`: the graph and its running; `arbace.asm.kbuild`: which of
them are ours). A command waits for the files its record lists and for every file of the build its words name. For K0's `bzImage` that is
1,121 files made:

| who | files |
|---|---|
| gcc for the C, then our objtool's passes | 542 |
| ours alone: 430 archives, the links, objcopy, the `.S` units and linker scripts, the image, 26 headers make writes itself | 521 |
| gcc for the C, no pass (the setup part, the wrapper, the real-mode code) | 40 |
| gcc for a program the build runs | 6 |
| a script of the kernel's | 5 |
| a program of the build's | 5 |
| the shell alone | 1 |
| made in another's doing (`.vmlinux.export.c`, by modpost) | 1 |

and 14 files make wrote itself, taken from the recorded build (below). Run on 2026-12-26 in 13 minutes with two jobs on a loaded host, with the reference's build id: `vmlinux.unstripped`, `vmlinux`, `setup.bin`,
the wrapper and `bzImage` are the build's byte for byte. (That run still took 40 files from the record; with the 26 made, a run that copied gcc's 582 objects and did all else again gave the same five files.)

- Two needs no record shows, found by the first runs: every compile reads `autoconf.h`, which kbuild takes out of its lists on purpose; what an assembler source takes in by `.incbin` stands in a Makefile
  alone, so the driver reads the source for it.
- `--given`: what isn't ours is copied from the record and named so, but only when all it is made of is as it was there; so the image is made again with no gcc and no shell: K0's five files equal in 198 s, 6 processes started.
  `--changed=FILE,...`: OUT is whole but for these files; one object of K0's anew is 22 files made again, about 90 s on a loaded host.
- What a file is made of is SRC's too (kgiven-1228): `recorded/touched` asks each source the command or the compiler's list names whether it was written after the file, as make does; 14 s for K0's 1,153 files, none of them older than a source of its own.
  `--given` copies no such file, an object of `--objects` is not taken, `--resume` and `--changed` make it again. An object of `--objects` compiled by another command isn't taken either, nor one refused since. Not seen: a source put there with an older
  time; what our own compiler read beside the unit (it keeps no list); the compiler's own headers. The types given (`.tmp_vmlinux1.btf.o`) are taken of a build with the same `.config` only; that a structure changed in SRC since isn't asked.
- `--resume` goes on after what `.kernel-build.done` names; a `--changed` run takes out of it what is made of its files before it makes any, and until then their names stand in `.kernel-build.changed`. A given file is copied under another name first; one that
  isn't the record's is copied again.
- An object's command is two: the compiler's and objtool's. objtool itself isn't built: its passes are ours, its checks change nothing.
- `scripts/link-vmlinux.sh` is done by our link and the sorting of the exception table; without KALLSYMS and BTF it does no more to the image. With BTF and no KALLSYMS the first link is made all the same, for the variables' places; the names without a type are printed.
- Another configuration than the record's is refused by name; so is a file no command makes. A command that fails ends the build by the file's name.
- A bad end is told before the thread it stood on takes up another file; told by the loop that hands them out, it let each thread begin one more (recorded-1228). A command is started without a shell only when its program is an ELF file: a script
  without a first line is no program to the kernel, the shell reads it itself. It is told the name it was called by (`./t`, not the whole path) and, in PWD, the directory it stands in, and `2> x` is the shell's: the `2` was taken for a word and `x` for the output.
- The check: `bin/repr-asm recorded-check`, fourteen small builds of our own and eight gone on with, eight paths, eleven programs, thirty-one mutants, each counted only where the build is right without it. What make 4.4.1, gcc 15.2.0's `-MD`, `realpath` and the shell
  do with the same was asked by hand and stands beside each case; the shell is asked again at every run. No host tool but the shell, `cat`, `head` and `xargs`.

### K0 with nothing of binutils, and what is still foreign

`bin/lib/kernel-build SRC CONFIG OUT --record=BUILD --own-as --programs=DIR --xz=EXE`, run with a PATH in which there is no `as`, `ld`, `ar`, `objcopy`, `nm`, `strip`, no make, no python and no perl; every `execve` recorded (`strace -f`).
gcc writes text (`-S`), our assembler makes every object. Run on 2026-12-26 in 20 minutes with two jobs, in three pieces, each going on where the last was stopped: `vmlinux.unstripped`, `vmlinux`, `setup.bin`, the wrapper's
`vmlinux.bin` and `bzImage` are the usual build's byte for byte, and no build id was told. Of its 619 objects 570 are byte for byte too; 28 of 32 bits have the same sections, relocations and symbols but for debugging information, which GNU as compresses and whose rows of lines it writes another way, 21 after objtool's passes another order of
symbols. The counts are of all three pieces.

| program of a usual build | who stands in | started here |
|---|---|---|
| `make` | our driver, after a first recorded build; 15 files, the configuration among them, were taken from that build; since then `.config` alone (below) | 0 |
| `as` | `arbace.asm`, `--gas` | 0 |
| `ld`, `ar`, `objcopy`, `nm` | `arbace.asm.gld`, `gldr`, `ar`, `objcopy`, `vmlinux` | 0 |
| `strip`, `ranlib`, `objdump` | nothing asks for them | 0 |
| objtool, libelf | our passes (`arbace.asm.objtool`); its checks change nothing | 0 |
| the build's own programs in C (`mkcpustr`, `vdso2c`, `modpost`, `mkpiggy`) | ci runs the kernel's sources of them; no host compiler | 4 |
| `xz` | our compressor | 1 |
| gcc's preprocessor for `.S` and `.lds.S` | `arbace.repr.c.pp` | 0 |
| **gcc's compiler proper, `cc1`** | **foreign**: 574 C units, and 3 texts whose marked lines become headers | 580, three of them again after a stop |
| `gcc`, the driver that starts `cc1` | foreign; its work is to start one program, by a wrapper of the pin's | 2 for each `cc1` |
| **`sh`** | foreign: one for each `cc1` | 590, five of them the scripts of the next row |
| five scripts of the kernel's (four for the system calls' tables, one for the names of the processor's features), with `sed`, `tr`, `wc`, `awk`, `grep`, `sort`, `cut` inside | since then `arbace.asm.gentext` (below); in that run they were the kernel's | about 1,900; now 0 |
| `mkdir`, `cat`, `sha256sum`, `find`, `git`, a few `awk`, `sed`, `cut` and others of the kind | foreign: our own start script | about 200 |

The scripts' texts are made by `arbace.asm.gentext`, whose rules were written from what each script is for and from what it wrote of inputs of ours: the lists of the system calls and their tables (`syscallhdr.sh`,
`syscalltbl.sh`), the processor's names (`mkcapflags.sh`), Xen's calls (`xen-hypercalls.sh`, whose headers our own preprocessor reads), the first root's archive (`gen_initramfs.sh`, directories and devices only). What the
recorded builds have of them is made byte for byte: K0's 8 files, Alpine's 10. An option, a line or an order that wasn't asked is refused by name. The check: `bin/repr-asm gentext-check` (10 texts, 13 refusals, 6 scripts of another shape, 8 mutants, asked only when all the rest is right).
K0 wasn't built whole again for it: `kernel-build --dry` names no script any more, and three of its directories, whose units read these files, were built with every `execve` recorded (2026-12-26): no script started, the
files and the two objects compared equal. `test_fortify.sh`, which K0 doesn't have, starts the compiler for each of its tests and stays the shell's.

So of what writes bytes of the kernel one thing is foreign: gcc's `cc1`. Beneath all of it stand the host's kernel, and Go's toolchain, which made Arbace's executable. The 15 files taken from the recorded build
in that run were made there by `conf`, awk, bc and make, and are ours since (below); `--conf` has `conf` run by ci. gcc's text is the same `cc1` writes for a usual build: only what comes after it is ours.

What this run found that no smaller check had: the place of local common symbols, a jump over an alignment, the order of names met first in one instruction, the size of what `.code16gcc` leaves alone (all in `test/asm/gas/`). All four were silent.

### What make itself decides

1. **Which units.** `obj-y`, `lib-y` and composite objects of each directory's Makefile under the configuration. `arbace.asm.kunits` reads the kernel's own `scripts/Makefile.build` for each directory and says the
   members of `vmlinux.a` in their order, no make and no compiler asked: K0's 568 and the 2,284 of Alpine's configuration are the built archives' name for name, in 55 s and 90 s. (A script in Python had found
   K0's set before.) What only the wrapper's link takes, `startup/la57toggle.S`, and the setup part aren't in that list.
2. **With which options.** The flags of the architecture's Makefile and the top one, asked of the compiler where they are optional (`cc-option`), and those a Makefile sets for one object or one directory
   (`CFLAGS_x.o`, `ccflags-y`, `CFLAGS_REMOVE_x.o`). The recorded commands hold the outcome; without a record `arbace.asm.kmake` says it ("The makefiles read", below).
3. **In which order archives take their members.** The order of the lists: that of initcalls of one level.
4. **What it writes itself.** The files with no recorded command: 40 of them are in the graph of K0's `bzImage`. 26 are made by us (`arbace.asm.kbuild/makefiles`): 22 one-line headers that lead to `asm-generic`, and `asm-offsets.h`,
   `bounds.h`, `rq-offsets.h`, `devicetable-offsets.h`, from text gcc writes. Which headers and what stands in them is read from the kernel's own makefiles: `arbace.asm.makefile` expands their variables after GNU make's manual,
   `arbace.asm.made` does a recipe's `echo` and `sed`; neither runs anything, and what they don't know they refuse by name where its value is asked for. All 27 wrappers of K0 and the four others are the build's byte for byte.
   14 more, by `conf`, awk, bc, the shell and a program of the build's, are made by us since (`arbace.asm.genmake`, below): what stays is `.config`, which is given to make too.
5. **What is out of date.** Not needed here: the driver begins from nothing each time.

### The files of conf, awk, bc and the versions (korc-1226)

`arbace.asm.genmake` makes the rest of the files make wrote, from the build's `.config`, the sources' data and what the builder says of itself; `arbace.asm.kbuild/written` puts them into the build. Its rules were written like the five scripts' texts': from what each is for, the kernel's
documentation and headers, the makefiles' lines, and what the scripts and `conf` answered to some 4,100 inputs of ours. (For the words, below, the scripts were read since, nkt-1228.) All 17 are the build's byte for byte, for K0's configuration and for Alpine's:

| file | made of | there by |
|---|---|---|
| `include/config/auto.conf`, `include/generated/autoconf.h`, `include/generated/rustc_cfg` | `.config`, and the names in all Kconfig files, for the order | `conf` |
| `arch/x86/include/generated/asm/cpufeaturemasks.h` | `.config`, `cpufeatures.h` | awk |
| `arch/x86/lib/inat-tables.c` | the map of the opcodes | awk |
| `include/generated/timeconst.h` | `CONFIG_HZ` | bc |
| `kernel.release`, `utsrelease.h`, `version.h` | the top makefile's version, `CONFIG_LOCALVERSION`, the localversion files (Alpine's build has one; it is given, like `.config`) | make, `expr` |
| `drivers/tty/vt/consolemap_deftbl.c` | the font's map, `cp437.uni` | a program of the build's |
| `defkeymap.c`, three `ucs_*_table.h` | the sources' own `_shipped` files | copied |
| `utsversion-tmp.h`, `utsversion.h`, `compile.h` | `KBUILD_BUILD_VERSION`, `_TIMESTAMP`, `_USER`, `_HOST` as for make; the compiler's name and the linker's version from `.config` | make, `cut`, `ld --version` |

- **The order of `auto.conf`** is neither the files' nor the alphabet's: `conf` keeps its options in a table by the low 14 bits of a 32-bit FNV-1a of the name, and of two in one place the one first named last comes first. So the order needs every name of the 1,715 Kconfig files (19,627): Alpine's 2,746 options, none
  misplaced. Only what a macro's call would answer isn't looked at.
- **K0's driver takes one file from make now, `.config`** (`--dry`: of the 1,141 files 542 ours alone, none given but that), when the builder's four words are said. The image wasn't built again for it: the files are the ones it was built with, byte for byte, by the driver itself for three of them and by `genmake` for all.
  Alpine's files were made one at a time.
- A build in which the four words of the builder aren't given takes those three headers from the record, and names them.
- **A fault of the host's awk, found by our texts:** where a feature of the 32nd bit of a word is required beside others, busybox's awk writes `0x80000000` and loses the others; ours writes the word. Neither configuration has such a feature.
- What wasn't asked of the scripts is refused by name: two features of one place, a third immediate, a prefix nobody knows, an option no Kconfig file names, a string with a quote in it, a release git is to name, another linker than binutils'.
- The check: `bin/repr-asm genmake-check` (18 texts, 42 refusals, 15 scripts of another shape, 57 mutants, asked only when all the rest is right; `--record SRC BUILD` by hand).
  A feature at bit 31 is held to the sum of the bits, not to the script's answer: busybox 1.38.0's awk, which the record is made with, says 0x7fffffff there on arm64 (bit 31 lost, all others set) and 0x80000000 on x86-64 (the low bits lost).

### Where the words of these texts come from (nkt-1228)

The kernel's text may be studied, not copied (the user's ruling of 2026-12-26), so no fixed line of these files stands in our source, our tests or their records:

- **Read when a file is made.** `arbace.asm.said` reads the script in the tree a build is of and gives what it says, sentence by sentence: `echo`, `print`, `printf` and here-documents of the shell, awk, bc, C and make's recipes, each as its fixed
  words and the holes a value goes into. `gentext` and `genmake` reckon the values by rules of their own, know a sentence by its place and by what its holes name, and put the values in. A script with other sentences than those known is
  refused by name (`:script`), so a new kernel's change is seen, not guessed at. A change of a script's reckoning that leaves its sentences as they are is not seen so; `--tree SRC` sees it.
- **Tests in words of our own.** `test/asm/gentext/said/` and `test/asm/genmake/said/` hold no script: sentences of ours in the same shape. `want/` is measured: the kernel's script with our sentences in the place of its own, run by hand outside
  git (`record.sh`, `test/asm/said_tree.ae`; `conf`'s heading and make's three recipes are ours alone). Of what the scripts write in their own words git holds a digest and the count of lines (`sums.txt`), which
  `gentext-check --tree SRC` and `genmake-check --tree SRC` hold our answers to.
- **Commands known by what they do.** `arbace.asm.shell` reads a command of the shell's into its parts; `kbuild` and `symver` ask which programs run on which files with which options, no longer whether it is written like a line they
  know. The checks' commands are those of a small project of ours, `test/asm/commands/Makefile`; `recorded-check --build BUILD` says which of a real build's are known so.
- **Compared:** every text and who makes what, by the tool before and by this one, over the recorded builds of K0 (1,155 commands), Alpine's configuration (2,575) and an arm64 kernel (116): the same byte for byte; and the 5,301 commands
  for symbols' versions of Alpine's configuration, read the same.
- What stays of the kernel's are facts: names of files, options, macros and of the decoder's flags one by one, and in the stand-ins the names in the holes.

### The makefiles read: no make before (korc-1226)

`arbace.asm.kmake` says what a make of the kernel would do, without make: it walks from a goal through the makefiles as make does, one make beginning the next, and gives every file's command, what it needs and what stands before it.
`kernel-build SRC CONFIG OUT CC=... [AWK=...]` then takes no record at all: a source tree, a `.config`, the variables make would be given. GNU make's documentation and Kbuild's (`Documentation/kbuild/`) say how; the makefiles were read, no line of them stands here.

**What of make's language the kernel uses** on the way to `bzImage` and the modules, Alpine's configuration: 620 directories, 637 makefiles, some 14,200 lines that aren't comments.

| of the language | how often (lines) | read |
|---|---|---|
| assignments, `=` `:=` `+=` `?=`, `override`, `export` | 11,700; of these `obj-`, `lib-` and composite lists 1,700, one object's flags 216, `ccflags-y` and `subdir-ccflags-y` 97 | all |
| conditions | 456 | all |
| rules: explicit, pattern, static pattern, order-only needs, a target's own variables (43), `private` | 489 | all |
| functions | 32 names; `if`, `filter`, `addprefix`, `patsubst`, `foreach`, `subst`, `strip` before all, `eval` 12 | all but `guile`, `let`, and `file` when it writes |
| `define`, `include` | 18, 25 | all |
| a make begun by a recipe, `$(MAKE) $(build)=DIR` | 69 | the words of the line; one among other commands is refused |
| Kbuild's `if_changed`, `if_changed_dep`, `if_changed_rule`, `cmd`, `filechk` | 184 | done by their documented names, not by their text |
| questions to a program: `cc-option` 56, `ld-option` 8 | 64 | from `asm/kbuild/answers.edn` |
| `$(shell ...)` | 36 | some ten forms, each by its meaning (a directory made, `uname`, files found or counted, the compiler's version, which `.config` has); another is refused. The machine is x86-64 unless the answers say another; what `find` names comes by name, for find has no order |

- **One reader for all.** There is no table of flags: `CFLAGS_x.o`, `CFLAGS_REMOVE_x.o`, `ccflags-y`, the order of includes and of lists come out of the makefiles' own text. A new kernel's new flag needs nothing here; a new function of make's or a new question is refused by its name.
- **The compiler's answers** are asked once: `bin/repr-asm kernel-answers SRC CONFIG CC=... GOAL...` walks and asks the real programs what the makefiles ask, into a table by the compiler's version and the linker's. 50 answers serve K0 and all of Alpine's modules. A question with two answers, or with none, is refused.
- **Refused by name**: `vpath` lines, `guile`, `let`, a file written by make, the text of a file the walk can't know, a make among other commands, a shell line of no known form, a goal without a rule, several `::` rules of one target, targets made together (`&:`), an assignment to more words than one, a configuration with plugins for the compiler (the makefiles ask it for a directory).
- **What a recipe's line does.** A line that leaves no file (`echo`, `test`, `mkdir -p` and their like, writing nowhere) isn't said. Every other stands in the order, by what it does and not by the word it begins with; one behind a file's command stands
  behind it (`:then`), which `kernel-build` refuses by name where it doesn't know it; one of a goal that is no file is among the `:undone`. (Confirmed as built with the rest, the user, 2026-12-28 20:31 UTC.)
- **Not walked**: `tools/objtool` and `tools/bpf/resolve_btfids`, another build system's makefiles (objtool is ours, and so is what `resolve_btfids` does: `bin/repr-asm btf fill`, doc/core/BTF.md); `scripts/kconfig`, for the configuration is there before.

**Against make's own records** (`bin/repr-asm kernel-commands --against=BUILD SRC ...`): every option of every command in its order, every archive's and composite's members in theirs.

| build | commands make recorded | the same, byte for byte |
|---|---|---|
| K0, `bzImage` | 1,112 | 1,111; the other holds the size of a file made in the build, filled in when it is there |
| Alpine's, `bzImage`, then three modules | 3,158 | 3,158 |

The two directories of programs above aren't counted; else no file is in one list and not in the other. A walk takes one minute for K0, three for Alpine's. Alpine's goal `all`, 889 modules, is judged by its units only (a build of ours of
2026-12-23 left their list, no commands): all 6,180 units of the kernel's in that list are ours, each from the same source, its 22 others are host programs'. Ours has 12 more: that build had no types (BTF) and no signatures; make's own record of the later one has eight of them, the other four are modules' (`net/netfilter/*_bpf.o`), unjudged.

**K0 so built** (2026-12-26): `kernel-build SRC CONFIG OUT CC=...` with the four words of the builder and the linker's number. Its list is the recorded one's 1,141 files and nine more: headers the makefiles make before all, which nothing here reads. With `--given=BUILD`, which copies what gcc and the kernel's
programs make where the command and all that was read are the same (598 files; ours 551; five minutes), `vmlinux.unstripped`, `vmlinux`, `setup.bin`, `vmlinux.bin` and `bzImage` are make's byte for byte. Alpine's units have a second step, `CONFIG_MODVERSIONS`': "The versions of exported symbols", below.

Where make's rule is another than one would guess, make was asked (`test/asm/makefile/part/odd.mk`): of two recipes for one target the last holds, and its needs come first; of two like pattern rules the later; `%` never stands for nothing, but in a static pattern; a target's `?=` counts when nobody had set the name
before that line; what an `override` set, no other line changes; a condition compares blanks a value holds; `$(call F,...)` of a function of make's takes the arguments as they are.

What the record didn't show and the walk had to know: an exported name nobody set goes to the next make as an empty one; `+=` on an empty value adds no blank; `./` before a target is no part of its name; the command line's variables go on in `MAKEFLAGS`, and one of the kernel's makefiles looks for a letter there; a variable
of one target holds for all that is made for it, unless it is `private`. The check, `bin/repr-asm kmake-check`: a tree of our own, 55 commands as GNU make 4.4.1 does them there, the lines of a second one that write a file, what its shell and programs answer, 13 refusals, 44 mutants; its records are made by hand (`--record`).

Not ruled: KH-D12, Kbuild's documented functions done by name; KH-D13, the compiler's answers a table in the repository, keyed by the versions `.config` names.

### The versions of exported symbols (korc-1226)

With `CONFIG_MODVERSIONS` every exported symbol has a number that says whether a module was built against the same declaration. Alpine 7.3.11 has `CONFIG_GENKSYMS=y`, not `GENDWARFKSYMS`: behind each unit whose object exports something, kbuild preprocesses the source again with `-D__GENKSYMS__`
and gives the text to the kernel's `genksyms`, whose lines `#SYMVER name number` go behind the unit's record (`.X.o.cmd`), where modpost reads them. For a unit in the assembler's language the text is made up: the header with its functions' declarations, and the exports in `nm`'s order.

**`arbace.asm.symver` takes the tool's place.** The number is the CRC-32 of the declaration's words, a blank behind each, with every type in it written out where it is first met. It is of words as they are written: a typedef's name, an attribute's place, `[ 16 - 1 ]` and not 15. Our C front end has the types,
not those words, so this is a reader of declarations of its own over a preprocessed text. How the tool reads was learnt from its dumps of small texts of ours; its source wasn't opened. What isn't obvious:

- `extern`, `static`, `inline`, `register`, `restrict`, parameters' names, initializers and bodies are left out; attributes stay where they stand.
- An enumerator is written out like a type: its value's words the first time in a symbol, its name after that, wherever it stands, the tag of a struct's body among them (`struct maple_copy`, an enumerator's name too, is `struct 4 {`).
- A struct, union or enum the unit's own file describes, not a header, is `{ UNKNOWN }`; so is one nobody has described when it is first written out, and it stays so for the rest of the unit. An export sees only what stands above it.
- `typeof` of a type is read as one; of an expression that begins with anything but a name the tool loses the opening bracket.
- `1ULL`, `++`, `!=` and `<<=` are two words each.
- **Refused by name**: a member the tool doesn't understand, a name behind a function's in one declaration (there the tool takes memory without end), an export nobody declares.

**Judged by value against Alpine's reference build** (`bin/repr-asm kernel-versions --against=BUILD SRC ...`, 2026-12-27): of the 10,352 numbers in the records of 1,159 units, 16 of them the assembler's, **all 10,352 are ours**, none refused. The units' text there was the compiler's
(`gcc -E`; three seconds a unit with our reading). By our own preprocessor (`--own`, half a minute a unit) five C units and two of the assembler's were judged, 69 numbers, all 69 equal; the whole would take ten hours and wasn't done.

The check: `bin/repr-asm symver-check`, 20 texts of ours, 99 numbers as the tool's, 10 answers from a command and an object to the numbers, 5 refusals, 26 mutants (asked only when all the rest is right); `--record GENKSYMS` by hand, under a limit of memory and time.

In a build without a record the driver reckons the versions behind each unit and puts them where make does; modpost is then always run, never copied from `--given`, so that what it writes rests on our numbers. Alpine's `bzImage` and three modules (`--goal=arch/x86/boot/bzImage,fs/mbcache.ko,...`) are so built with `.config` alone given: §7, "The whole build".

Not ruled: KH-D14, the numbers as `genksyms` reckons them, its slips with them, and not a number of our own: Alpine's modules must load; KH-D15, the unit's text by the compiler in a build that has gcc, by our preprocessor in one with `--own-cc`.

### The configuration itself: what a `conf` of our own would take (korc-1226)

`.config` is an input here, as it is to make; what makes a whole one of a few lines or of an older one is `conf --olddefconfig`. A survey, no code:

- **What of Kconfig's language the x86 tree uses**: 1,715 files, 18,617 `config` and 316 `menuconfig`, 78 choices, 705 `if` blocks, 354 menus, 198 comments. Types: bool and tristate, 281 int, 68 string, 23 hex, 516 `def_bool`, 50 `def_tristate`. 18,428 `depends on`, 16,021 `select` (1,289 with `if`), 475 `imply`,
  4,635 `default`, 124 `range`, 19 `visible if`, 2 `transitional`, 3 `depends on X if Y`. Operators `= != < <= > >= && || !`. K0 and Alpine read the same files: they differ in values alone. All of it is in the kernel's documentation (`kconfig-language.rst`, 827 lines; `kconfig-macro-language.rst`, 247).
- **The macros** are the smaller part: 31 assignments, and about 110 calls that ask the compiler, the assembler, the linker or a shell (`cc-option` 55, `success` 29, `shell` 16, `ld-option` 6, `as-instr` 5, `error-if` 5). Which compiler can what is the one thing no file says: the answers would be recorded once, by name, as the commands are,
  and a question without an answer refused.
- **The work**: a reader of the language (what gives the order of names above reads its lines already), the values (visibility from prompt, menus and `if`s; the user's value within it; `select` as a floor and `imply` as a wish; defaults in order; ranges; a choice's one member; a tristate under modules), and the text of `.config` with its
  menus' comments. The judge is at hand and exact: `conf`, run by ci, over any number of random configurations, byte for byte.
- **Judgment**: it is a day's work, the values the most of it and the choices the likeliest place of a silent fault. It would take no foreign program out of a build, as `conf` runs by ci already; it would take that program of the kernel's own out of the bootstrap. Since the makefiles
  are read ("The makefiles read", above) it is the last thing a build takes from outside the sources, the compiler and the shell's programs apart. Not ruled: KH-D11, whether to build it.

`--conf=NODES` has `conf` itself, run by ci, write the configuration's files; they must equal the record's. Run once on K0's: `.config`, `auto.conf` and `autoconf.h` equal, and a unit built on them equal. `auto.conf.cmd`, which only make reads, differs: other paths, and a Rust compiler the record hadn't. The check of what reads makefiles: `bin/repr-asm make-check` (a makefile of our own, what GNU make 4.4.1 and its shell said of it, 23 refusals, a small tree's units, 44 mutants, 32 of them rules of the reader changed to one easily taken for it).

Not ruled: KH-D3, what a carried image counts as (its own objects); KH-D4, the zeros counted, with the number without them beside; KH-D5, the files make wrote and we don't make are taken from the recorded build and named, not made: since genmake those three alone whose builder isn't named. KH-D9, the fixed lines of the scripts' outputs, is closed: none stands in our source any more ("Where the words of these texts come from").

## 7. Alpine's configuration: what our tools lack

The reference is a build of the kernel by gcc (boot2-1226: Alpine's configuration, `latent_entropy` off, three modules; it boots). `kernel-build --dry --each` says of its `bzImage`, by the recorded commands:

| who | files |
|---|---|
| gcc for the C | 2,304 |
| ours alone | 772 |
| gcc for the C, then ours (objtool, objcopy) | 5 |
| gcc for a program the build runs | 12 |
| a script of the kernel's | 9 |
| a program of the build's | 6 |
| the shell alone | 4 |
| made in another's doing | 1 |
| given: make wrote them, or pahole | 34 |

It was 746 before the commands of this section had rules. The flattering number is 772 of 3,113; the other one: **the C, 2,304 files, is gcc's**, as in K0.

The link's steps, one by one, and where each stood before the whole build below. "Equal" names what was compared.

| step | size here | state |
|---|---|---|
| `vmlinux.a` | 2,284 members | ours, as in K0; its 55 members from assembler sources assembled by us are the recorded ones by sections, relocations and symbols, `-g`'s sections left out of the comparison |
| `vmlinux.o`, `ld -r` | 861 MB, 183,000 symbols, 17 million relocations (1.4 million outside the debugging sections) | **equal** with `-S`, from the whole archive: 49,876,064 bytes, the pinned ld's byte for byte (2026-12-26, 98 s, 5.4 GiB; `arbace.asm.gldr`). It is not the recorded `vmlinux.o`, which has the debugging sections |
| the modules, `ld -r` by the kernel's script | 25 of the tree's | **equal**, 25 of 25, from `crc16` (179,560 bytes) to `ext4` (22,558,104), 112 s in all: the pinned ld run anew on the same inputs. The tree's own `.ko` files have a section `.BTF` more, which a later step adds |
| objtool over it (IBT's seals, ORC, retpolines, static calls) | 396,000 ORC rows | korc-1226's, equal on the units one by one, and on the whole `vmlinux.o` without debugging sections (that slice's report: 412 s, 4.55 GB) |
| the exports' object, modpost | 10,343 names | the build's program; under ci only K0's |
| the names' table: link, names, `kallsyms`, link again | 163,871 names, 7.4 MB | **equal**: both lists of names, the table's source (39,651,714 bytes), `System.map`; the table's object by its sections and relocations. The table's 492,781 lines are assembled in 21 s, not 14 minutes, since its rows are taken whole (doc/asm/AMD64.md); before that the chain of three links took 37 minutes (`arbace.asm.vmlinux`, given the recorded `vmlinux.o` and BTF); `kallsyms` run by ci writes the same bytes (535 s, gcc's 2.5 s) |
| BTF from DWARF (pahole), `resolve_btfids` | 4.7 MB, 8,876 bytes | kbtf-1226 makes the types from the C, unit by unit, merges them and fills the identifiers (doc/core/BTF.md). In `kernel-build` the table is the given build's; the per-CPU places and the identifiers are ours ("The types", below) |
| ORC, the tracer's table and the exception table sorted | | equal, on the older build's file, before korc-1226's sorting took the place of ours |
| the last link, `vmlinux`, `vmlinux.bin` and KASLR's places | 50.3 MB; 85,000 places of 64 bits, 76,000 of 32 | **equal**: `vmlinux.bin` and `vmlinux.relocs` byte for byte, the 201,147 symbols by address, size, type, binding, visibility and name (2026-12-26, 3 minutes at 4 GiB). From the recorded `vmlinux.o`, which GNU ld and the kernel's objtool made, its debugging sections taken out by GNU objcopy; the recorded BTF; the names' table ours |
| the payload by gzip | 13.0 MB | ours makes a valid stream; not the recorded one's bytes, which busybox's gzip chose |
| the EFI stub's objects | 21 | equal |
| the wrapper, `setup.bin`, the image | 13.2 MB | **equal byte for byte**, `bzImage` too, made from the recorded `vmlinux`, `vmlinux.bin`, KASLR's places and gzip's stream: 64 files ours, 57 of gcc's C objects copied, five host programs gcc's |
| certificates, a signing key, the modules' signatures | | left out by name: the certificate is the build's |

- `--no-debug` leaves the debugging sections out of the kernel's own links: they are eight ninths of `vmlinux.o` and nothing of the image comes from them but BTF, which is given.
- A list (`listed`), a command and its check (a vDSO that `readelf` looks at, a stub that `objdump` looks at) are taken whole: the check is made by us on the relocations, or the command is the shell's.
- Alpine's first link found two rules of ld's that K0 has no case for (`test/asm/gld/strings-pads`, `ends`, `ends2`, each asked of the pinned ld): the zeros between strings at an
  alignment of their own are strings too, and one of them stays where no other string ends as well aligned; and where the script assigns `end`, `_end` or `__end`, the symbols assigned
  there and behind belong to the section before. The names' list had differed in 12 of 163,871 lines: ten addresses 16 bytes off, two letters. Our linker had printed both without a word.
- The last link itself found three more, all silent (`test/asm/gld/assigned`): an entry size of a section that isn't to be merged is left out; a symbol the script assigns takes the
  type **and the visibility** of the one name its expression reads, conditions apart, in any expression (ours: the type, of a name that stood alone); a place is nought in a condition
  where its section begins, and `&&`, `||`, `!` reckon with places as the other operators do. Asking for them showed more: `ah`, `fh` or `beefx` in a script is a number written with
  its base behind it, whatever symbol has that name; a place reckoned with a number that has no section (a size, DEFINED, a constant, a comparison) keeps its section, with a
  written one it doesn't, and is compared with the first by its offset; and the names an assignment reads go into ld's table before the files', as far as it can be evaluated then.
  An assignment whose condition hangs on an address, so that an earlier pass of ld may have taken a type from the other branch, is refused.
- The wrapper needed two things K0's doesn't: `-u`, a name asked of a library (`test/asm/gld/asked`), and a directory that a command only steps through (`recorded-check`, "stepped").
- gzip's own bytes would need the choices of busybox's compressor; the kernel unpacks either.

### The whole build (korc-1226, 2026-12-27, 06:26 UTC)

`kernel-build` of `bzImage` and three modules (`virtio_blk`, `mbcache`, `ext2`), `.config` alone given, no record, `--no-debug`; gcc's objects copied from the reference where the command and all that was read are the same. Status 0: 2,368 files the reference's, copied; 803 ours; 9 with another; 4 by the build's own programs;
3 the configuration's; **3 copied because ours refused them** (cured since, below).

- **Equal byte for byte**: `System.map`, `compressed/vmlinux.bin`, `compressed/vmlinux.relocs`, `Module.symvers`, `vmlinux.symvers`, `.vmlinux.export.c`, the three `.mod.c`.
- **Not equal**: `vmlinux` and `vmlinux.unstripped` (ours have no debugging sections); `setup.bin`, `boot/vmlinux.bin` and `bzImage`, by the packed payload's length and bytes (ours 13,018,235, the reference's 13,035,278). Both payloads unpack to the same image.
- **The packing**: the reference's is `gzip -n -f -9`, busybox's there, which closes a deflate block at 32,767 symbols; ours, the same level and window, at 16,383. So the split differs, not the level, and the bytes with it.
- The three modules were equal but for `.BTF`, which they hadn't, and `ext2`'s `.BTF_ids`, left unfilled.

**The three files refused**, and the rules of ld 2.45.1 that were missing (doc/core/KERNEL-LINK-SURVEY.md, "Rules Alpine's build asked for"): `vdso32.so` (a shared object of i386), `vdso64.so.dbg` (compressed debugging sections in an input), `realmode.elf` (a section no statement names). Made on the reference's inputs, one by one, each is now the reference's
byte for byte, and so are `vdso32.so.dbg`, `setup.elf` and `setup.bin`.

**A vDSO's build ID** is a digest of its debugging sections too, and those hold the directory of the build, so a vDSO linked anew has another one, and with it another C text of its image, which gcc would have to compile. In a build with `--given`, a shared object of ours that a loader can't tell from the given one's but by the ID
gets that ID, and the build says so; where any loaded byte differs it keeps its own (`kbuild/named-alike!`). The first build with the files above ours stopped there (07:29 UTC): `vdso32.so` differed in those 20 bytes alone.

**Built again whole with those rules** (10:43 UTC): status 0, **nothing refused**; 2,365 files the reference's, copied; 807 ours; 9 with another; 6 by the build's own programs; 2 the configuration's. The files equal before are equal again, and the payload unpacks to the same image. What differs is what is said above to differ: the debugging sections and the packing. The modules had no types yet there, for the driver took their parts for changed;
with that cured, a third whole build (13:15 UTC) has **the three modules byte for byte too**, `.BTF` and `ext2`'s `.BTF_ids` with them, and the rest as before.

**The types (BTF).**

- **The kernel's table is still given** (KH-D6): from the C text it takes about two minutes a unit with the interpreted reader, days for Alpine's 2,278 units.
- **Ours, over that table**: the per-CPU variables' places, made those of this link (`btf/placed-as-linked`), and the numbers in `.BTF_ids` (`btf/fill-ids`), which were given before. On the build above both come out as the reference's, 8,876 bytes of `.BTF_ids` equal.
- **A module's** `.BTF` is the given build's when all the module is made of is as it was there (a part of other bytes counts when it is made by the same command of parts that are as they were; the kernel, a part for its table alone, doesn't); it is added behind the link (`objcopy --add-section`, by the rules of GNU's) and `.BTF_ids` filled over the kernel's table. A table naming a function the module hasn't is refused. `ext2.ko`, so completed, has all 77 sections of the reference's.
- **What is missing** is said at the end of a build, `without types: MODULE: why`: a module whose parts changed gets none. Making its table from the C (`core-kernel btf-unit`, `btf merge --base`) is not joined.

Not ruled: KH-D16, the given build's ID for a vDSO of the same loaded bytes, as KL-D5 has it for the kernel; KH-D6, the kernel's table and an unchanged module's as given until the reader of C is compiled; KH-D7, the payload's stream by our own compressor, compared after unpacking; KH-D8, no debugging sections in Alpine's links.

## 8. K0 by our own C back end (khost-1226, eighth part)

How far does K0 go with `arbace.kernel.native.obj` (doc/core/KERNEL-NATIVE-SURVEY.md) in gcc's place? K0's image has 572 C units: 552 of 64 bits
(the kernel's 541 less the four that are nobody's text, the wrapper's eight, the vDSO's three), which this section is about, and 20 of 16 bits, the
setup part's, which need a back end of their own and stayed gcc's until `native-7`.

### The cost

Most of a kernel unit is its headers: 1.5 to 6 MB of text for a few functions. A unit's text is cut to what its object can hold before it is read
(`arbace.kernel.c2r.reach`, SPEC §15.40), which took five units of different size from 143 to 307 s down to 4 to 44 s. Of the thirteen units measured, twelve
give the same object from the whole text and from the cut one, and the thirteenth (`lib/kstrtox`) differs in the numbers of local names alone.
`native-obj --whole-text` still reads all of it.

### The census

| | whole | refused | code of ours |
|---|---|---|---|
| first, `--regs off`, 26 December | 494 | 58 (the table below) | |
| 27 December, `--regs off` where it stood, `--regs body` for the rest | 552 | 0 | 8,169,489 bytes in 41,019 functions |

No name is left undefined. A unit takes from half a second to nine minutes (`kernel/events/core`) on the interpreting stage 0: of `fs/file`'s 68 s, reading the text is
44, the passes 7.5, the functions 5.5, the unit 2, the collector the rest, with no hot spot in any. A compiled tool is what would shorten it.

### What kept units out, and what stood wrong in the image

Each has a fixture in `test/core/native-obj` that failed before, and a planted fault the judge must find:

| found in | what | fixture |
|---|---|---|
| `mm/slub` | an `__int128` by value in a call: two words in registers, or both on the stack from an even word on; the result in RAX and RDX | `words` |
| `kernel/sched/build_utility` | an arm behind `__builtin_constant_p` whose statement asks a constant: it never runs here, so it is not made | `never` |
| modpost | a static function that one section's functions alone call stands in that section, as gcc has its body there | `callers` |
| modpost, `events/amd/ibs` | but not one whose address a static object of such a function holds | `callers` |
| the link | names in arms that never run (a static function that gives an integer, a part of a condition that is 0, two literals compared, a call of an empty function): gcc's object doesn't have them, and no object of the kernel defines them | `folded` |
| the link | the same where only gcc's passes over the whole function find it: `--absent NAME,...` puts a trap in the call's place. The names are read off the link, never guessed | `absent` |
| `mm/page_vma_mapped` | an assertion behind the part of a condition that is 0: C evaluates only the parts before it, each where the one before holds | `folded` |
| `mm/mmu_gather` | an assertion on how many bits an argument has: a local's bits are those of all its writes, where each is an assignment | `known`, `refused-bits` |
| a review's fuzz, under `-fPIC` | a constant table of addresses belongs in `.data.rel.ro` | `pic` |
| a kernel's early page fault | `typeof` of a member through a null pointer, as a parameter's type, was evaluated on entry: only a variably modified type's is | `typeof` |
| the link | code no run gets to (behind a condition decided here, behind a return) is not made, nor a static function it alone calls; one with a label in it stays, for a jump may name it | `folded` |
| the link | a call of a function that does nothing is left out, and with it the names of its arguments | `folded` |
| four units with a hash table | an assertion on a parameter handed on to a function that asks `__builtin_constant_p` of it | `known` |
| `mm/ioremap` | a static function that gives an integer is worked out through its declarations and `do ... while (0)` | `folded` |
| `mm/rmap`, `mm/mremap` | an assertion in an arm of a switch on a parameter: the function stands where it is called from | `flow` |
| `mm/truncate`, `kernel/dma/direct` | a local's value is known at the place it is asked, though other writes of it stand elsewhere; after a loop, a branch or a label that may have written it, it isn't | `flow` |
| `arch/x86/kernel/kvm` | a local that its own initializer names (`int x = x`) has no known value | `flow` |
| `fs/exec` | an assertion on a sign, behind a guard: inside `while (len > 0)` the local is at least 1 until it is written | `guards` |
| `alternative` | a function that only gives its argument back, or reads a member of it, does nothing by itself | `folded` |
| `mm/memory`, `kernel/sched/fair` | a static function that gives an integer whatever it is given decides a condition; its arguments are still evaluated | `folded` |
| six units of B4's kernel | an assertion on what a function reckons in its variables: a sum of sizes longer than the passes' rounds, a const object's field, the least of two; on the address of the caller's object | `reckoned`, `somewhere`, `refused-reckoned`, `refused-reckoned-field` |
| an arm64 kernel (knative-1226) | what stands behind an assertion that asks `__builtin_constant_p` was not built, silently | `asserted` |
| our preprocessor's text | `#pragma GCC visibility` was judged by the text's lines; now by its declarations | `hide` |

`kernel-build --own-cc` compiles a C unit of 64 bits by the same back end from its source where no object is given, or where the unit reads something
that isn't as the record has it (the vDSO's image, the wrapper's `misc.c`, which reads the kernel's addresses). An object given is not used then.

### The 58 units the first census left to gcc

What kept each at the first census, the smallest cure and how many units it frees; all are whole now.

| units | why, and which | cure |
|---|---|---|
| 20 | names nobody defines: `gdt_idt`, `map_kernel`, `kernel/sys`, `dma/direct`, `dma/mapping`, `irq/chip`, `build_policy`, `sched/fair`, `timekeeping`, `folio`, `truncate`, `vmalloc`, `remap_range`, `signal`, `alternative`, `kvm`, `nmi`, `mshyperv`, `fpu/signal`, `vdso/vma` | code no run gets to isn't made (above); `--absent` for two |
| 7 | an assertion behind what is 0 in this configuration: `memory`, `mprotect`, `mremap`, `page_alloc`, `page_vma_mapped`, `rmap`, `vmscan` | conditions decided by parts, by static functions' values, by a switch on a parameter |
| 6 | an assertion on two operands' signs (min, max, clamp): `serial_core`, `vt`, `exec`, `fork`, `workqueue`, `mmap` | `__builtin_constant_p (x >= 0)` answered from the type and the value |
| 5 | `typeof` of a member through a null pointer: `ptrace`, `namespace`, `serio`, `atkbd`, `input` | evaluated only where variably modified |
| 4 | an assertion on a frequency or a size handed on: `hw_breakpoint`, `pidfs`, `xattr`, `rhashtable` | the callee that asks `__builtin_constant_p` is copied for its call |
| 4 | a return or a frame address: `softirq`, `sched/core`, `kernel/process`, `events/core` of x86 | the function's own, or its caller's where it stands inline |
| 3 | a section modpost refuses: `setup`, `hw_nmi`, `events/amd/ibs` | a static function stands with its only callers |
| 3 | not reached before the lot's end: `maple_tree`, `percpu-refcount`, `alps` | time |
| 2 | an assertion on a power of two: `slab_common`, `sparse` | the static function is worked out |
| 1 each | `fix_to_virt` in `ioremap`; how many bits a value has in `mmu_gather`; an immediate that is a parameter in `build_utility`; an `__int128` by value in `slub` | see above |

### The kernels

| record (kernel-demo, `results/k3`) | units of ours | `_text` to `_etext` |
|---|---|---|
| `native-3` | 13 | 1,548,352 |
| `native-4` | 482 of the image's 541 | 6,417,248 |
| `native-5` | 541 of 541 | 7,888,208 |
| `native-6` | 541 of 541, the register allocator throughout | 7,493,536 |
Each is judged as every kernel of K3 is: two command lines, each kernel booted twice, every line of the console and of the program's answers against the reference
kernel's; `native-5` has 127 of 134 and 131 of 138 lines byte for byte, seven in the classes known, no problem. The judge doesn't see what a boot doesn't run.
The time against gcc's kernel is not measured: the host was never quiet.

### What no boot log shows: the tables read off the code

objtool and the linker make tables from the shapes of the code, so a kernel can boot and answer right with one of them empty. ksim-1226 found one so, by running both
kernels call by call: our code loaded a static call's trampoline and called through a register, objtool saw no site, and each static call went through its trampoline
for ever. A callee that is the address of one function, however it is written, is called directly now (fixture `callee`). Every table of `vmlinux.o`, entries in gcc's kernel and in ours:

| table | gcc's | `native-5` | `native-6` | why they differ |
|---|---|---|---|---|
| `.static_call_sites` | 208 | 0 | 91 | the fault above. The 91 sites have the same 50 keys as gcc's 208, none is missing; the rest are gcc's copies of functions it puts in place (`apic_call_read` 61 for 6) |
| `.altinstructions` | 1,039 | 534 | 534 | as above: a function that asks for a CPU feature stands once in ours. All 81 features gcc's kernel alternates on are in ours too |
| `__ex_table` | 367 | 347 | 347 | the same |
| `.static_call_tramp_key` | 2 | 2 | 2 | |
| `.initcall*`, `.init.setup`, `__param`, `.modinfo` | 22 (level 4), 162, 75, 8,239 bytes | the same | the same | |
| `.discard.addressable` | 3,397 | 3,397 | 3,397 | |
| `runtime_ptr_*`, `runtime_shift_*` (seven tables of places patched at the boot) | 2 to 46 places | 1 to 39 | the same | copies in place again; none is empty |
| `__jump_table`, `.retpoline_sites`, `.return_sites`, `.call_sites`, `.ibt_endbr_seal`, `__mcount_loc`, `.orc_unwind`, `__bug_table` | 0 | 0 | 0 | K0 is configured without them: nothing here is tested by this kernel |

Three sections of data are larger for reasons of their own, no table among them: `.init.rodata` (109,228 bytes for 21,452: we keep an initializer's constants in memory where gcc
writes them by instructions), `.data..ro_after_init` (the vDSO's image takes four pages, for our code in it is longer than gcc's two) and `.data..page_aligned` (8 KiB of padding: an
object each of whose declarations asks for less than its type's alignment has the lower one in gcc's, its type's in ours; harmless, not cured).

The last line of the table is the limit of this list: a kernel with jump labels, retpolines or ORC asks them of our code for the first time.

### No foreign program: where K0 stands

**`native-7`, the same evening: no C unit of K0 is gcc's.** 552 units of 64 bits with `--regs body --place` and the setup part's 20 of 16 bits; the assembly is assembled by our
assembler, all links are our linker's, and of the build's 1,126 files none is copied from gcc's. `_text` to `_etext` is 5,810,640 bytes (`native-6` 7,493,536, gcc 1,490,688). Both
command lines pass the judge. The machine they boot on enters the kernel behind the setup part, so that part was booted through QEMU's BIOS: the transcript is that of gcc's K0 there but
for clocks and the kernel's sizes. The record: kernel-demo, `plan/KN.md`.

The first link of that evening had passed the judge too, with gcc's 20 setup units in it: `--given` has them as they were, and `kernel-build` copied them where `--own-cc` was asked, with
the words it has for any copy. Now each line and the end of the run say that a unit is gcc's. An object with a planted fault in `--objects` was passed over the same way, so that a
control booted gcc's unit and was green; it is refused now.

`kernel/events/core.c` is the slowest unit: 893 seconds with one thread, 514 of them in the reading of the bytes behind pointers (`arbace.kernel.c2r.sites`). In the tree of that
morning this reading had not ended after 930; the tree with this cure in it ends.

Before it, in a build of K0 from its sources with `kernel-build --own-cc` by day, of what gcc made there was left:

- 20 units of 16 bits, 12,121 bytes of code (section 9).
- Nothing else. The three texts of constants (`kernel/bounds.s`, `asm-offsets.s`, `rq-offsets.s`: 81 lines) come out of our compiler the same, and the table of
  exports (`.vmlinux.export.c`) has the same 295 bytes of strings in another order.

Of `native-5`'s code 8,467,778 bytes are our compiler's, 24,206 our assembler's (26 files of assembly), none gcc's. The assembler, the linker, the packers and the build's
own programs are ours (sections 1 to 6).

Not ruled: a const object read as a constant (a weak one excepted), a `static const` of a function as one of the file (since 28 December); a static function placed with its only callers; a trap for a call of a name no
object of the link defines (`--absent`).

## 9. The setup part: 20 units of 16 bits (a survey; no code)

*Written before the code. Section 13 describes the back end as built, which has a code generator of its own and not the way recommended here; the C target table has its row `:i386` since.*

What an x86 kernel runs before protected mode is C too: 20 units of `arch/x86/boot`, compiled `-m16 -march=i386 -mregparm=3 -Os
-mpreferred-stack-boundary=2`: i386 code whose instructions carry the prefixes for 32-bit operands and addresses. gcc's objects hold 12,121 bytes of
code in 68 functions. They are the last C of K0 that gcc compiles.

### The limit that decides

The setup part must end below 0x8000 (`setup.ld` asserts it: the loader leaves it one segment, and the stack and the heap stand above). gcc's ends at
0x4cc0. All that isn't these units' code is there in any case, so ours may be at most 12,121 + 13,120 = 25,241 bytes, **2.08 times gcc's**. Our
64-bit code is 5.1 times gcc's today. The prefixes don't change that ratio, both have them. So the setup part waits for the size of the code, whatever is
built for it before.

### What it needs beyond the 64-bit back end

| what | which units | what is there |
|---|---|---|
| a data model of 32 bits: `long`, `size_t` and pointers of 4 bytes, `long long` aligned to 4 in a record | all 20 | the C target table (`arbace.c.target`) has two rows, both with 8; `arbace.c.check/size-of` and 41 places of `arbace.c.build` write 8 or `i64` for a pointer |
| eight registers, no REX: a byte is only in AL to DH, so a value in ESI, EDI or EBP can't be stored as one | all with code (18) | the allocator (`regs.ae`) takes a table of registers; "may hold a byte" is new in it |
| no instruction past the i386: no `cmov`, `bswap`, `movnti` | all with code | a list the templates are held to |
| `regparm (3)`: EAX, EDX, ECX, then the stack, 4 bytes each; a variadic function takes all from the stack, its `va_list` is one pointer | all; variadic: `printf` | a third calling convention beside the two |
| 64-bit integers in two registers: add, shift, compare, multiply by a small number, a result in EDX:EAX | `string` (reading numbers, a division written as asm over two halves); `pm` has constants and `memory` copies of records only | none: a value of 8 bytes is one register everywhere. Could be refused by name everywhere but in `string` |
| asm operands: `q` (a byte register), `Nd`, `a`, `d`, `S`, `D`, `cc`; `%fs:` and `%gs:` written in the asm's own text; `ljmp`, `lgdt`, `lidt`, `cpuid`, port instructions | the 22 statements of `boot.h` and of its port helpers, in nearly all; own ones in `cpuflags`, `cpucheck`, `pm`, `string`, `video`, `video-mode` | the plan of an asm statement is there; what is new is the table of registers and the `q` |
| segments | none in C: a segment is only in asm text and in the assembly the units call (`bioscall.S`, `copy.S`) | nothing to do |
| `.code16gcc`, 32-bit ELF, `R_386_*` | all | the assembler reads `.code16gcc` and writes `elf32-i386`, the linker links it (sections 1 to 4): done |
| data alone | `edd` and `version` (no code in this configuration) | the smallest first step: the data model and a 32-bit object |

Division by a variable is in `early_serial_console`, `printf` and `string`, each of 32 bits by 32. No unit has floating point, a structure by value,
`alloca`, `asm goto` or an atomic.

### A mode or a target of its own

A row of the present one (recommended, not ruled): the reader, the checker, the builder, the passes and the frame are the same, as they are for ARM64, which came in as
a table of the machine and a file of templates. Its price is that the builder learns pointers of 4 bytes, which no machine has asked of it yet; that is one
rule in 41 places, and every 32-bit machine after it has it for nothing. A back end apart for 12 KB of code would write the C semantics a second time, the
part where all of this survey's faults were.

The order: (1) the size of the 64-bit code, for the limit above; (2) the row and the data model, with `edd` and `version`; (3) the templates and `regparm`, the
16 units without variadic or 64-bit arithmetic; (4) `printf`, then `string`. The judge is there: the same boot, whose first lines the setup part writes.

## 10. Where the bytes go

Our code of K0's 551 units with `--regs body` against gcc's of the same units, read from the objects' disassembly (`kernel/events/core`, the 552nd,
comes with `native-6`): **7,882,443 bytes against 1,568,735, 5.02 times**; 39,368 functions against 11,954; 88,113 calls against 29,558. (Trap texts and
replacements of `alternative` are left out on both sides; by the image's sections it is 5.1 times.)

### By cause

| what costs | ours | gcc's | more | of the excess |
|---|---|---|---|---|
| values kept in the frame: 302,578 loads, 239,865 stores | 2,312,060 | 15,663 | 2,296,397 | 36 % |
| a function's own cost: entry, exit, registers saved, the call, the padding | 1,633,807 | 322,033 | 1,311,774 | 21 % |
| constants: into a register, or stored | 1,034,540 | 211,501 | 823,039 | 13 % |
| moves between registers | 756,743 | 135,093 | 621,650 | 10 % |
| arithmetic | 483,295 | 165,835 | 317,460 | 5 % |
| compares and jumps | 784,067 | 341,937 | 442,130 | 7 % |
| widening of narrow values | 261,228 | 9,551 | 251,677 | 4 % |
| addresses made by an instruction of their own | 260,497 | 59,223 | 201,274 | 3 % |
| loads and stores of memory, and traps | 356,196 | 222,944 | 133,252 | 2 % |
| gcc's objects in the frame and operands there (ours are counted under addresses) | 10 | 84,955 | -84,945 | -1 % |

Of the values in the frame:

- 39,740 slots are read in another block than they are written in: 319,428 accesses. The four most used of each function make 85 % of them. But 62 % of
  the accesses are in the 4,780 functions that have all four registers in use already (`rbx`, `r12`, `r13`, `r15`): one register holds one slot for the whole
  function. gcc has six such registers, nine more between calls, and gives a register to another value when the first is dead.
- 63,639 slots are written and read in one block, mostly a value waiting for a call to return: 223,854 accesses, about 0.96 MB.

Of the functions: 27,359 of ours (3,671,984 bytes) have no counterpart in gcc's object, because gcc puts them where they are called. 19,370 static ones
(3.1 MB) have one reference: putting those in place costs no copy, and saves the entry, the exit, the call and the padding, about 40 bytes each (0.8 MB), before
what it makes known inside. 5,374 of at most 64 bytes have 25,129 references. The functions that both have are 2.68 times gcc's (4,210,459 against 1,568,575), though
gcc's hold the others inside. Nobody refers to 77 functions (11,074 bytes): nothing to gain there.

### The most frequent shapes

The bytes are the most a cure can save; they overlap a little, 1.2 MB together (15 % of our code). gcc's code has next to none of them, but for the zeros.

| shape | times | bytes | cure |
|---|---|---|---|
| a slot's zero stored at the entry, though its declaration writes it (`-ftrivial-auto-var-init=zero`) | 23,316 | 188,175 | the allocator's load of a slot written first, dropped |
| a truth value made (`set`, widen, compare with 0), then tested | 14,299 | 167,089 | the first compare's flags are the condition |
| a constant into a register, then one operand | 71,957 | 162,004 | the immediate form |
| 0 as `mov`, not `xor` | 43,859 | 142,926 | `xor`, where the flags aren't held |
| a slot loaded while a register still holds its value | 98,834 | 130,265 | remember it to the block's end |
| an exit after the first | 15,117 | 120,295 | a jump to one exit |
| an address made apart, then one access | 20,845 | 66,786 | the address in the access |
| `mov %eax,%eax` | 23,793 | 65,363 | none where the value was made with 32 bits |
| a call's narrow result widened | 10,573 | 42,287 | needed (the psABI promises nothing), but for a static function of ours |
| a jump to the next instruction | 15,859 | 32,069 | none |
| compare with 0 as `cmp`, not `test` | 29,174 | 29,174 | `test` |

### The largest functions

| bytes | gcc's | function |
|---|---|---|
| 32,832 | in place | `hidinput_configure_usage` |
| 21,120 | 17,970 | `intel_pmu_init` |
| 13,776 | 1,872 | `x64_sys_call` |
| 9,472 | in place | `cpu_set_bug_bits` |
| 8,208 | 4,400 | `copy_process` |
| 7,488 | in place | `__do_sys_prctl` |
| 6,928 | 4,176 | `blake2s_compress_generic` |
| 6,880 | in place | `__unsafe_setup_sigcontext` |
| 6,848 | 1,488 | `vsscanf` |
| 6,736 | 2,832 | `vt_ioctl` |

The ten make 1.5 % of the code: the excess is spread evenly, no function is worth a rule. `size_mul` is the one name that stands out: 112 copies, 91,392 bytes, 816 a copy,
for a multiplication with a test for overflow that gcc makes in two instructions.

### The order that the numbers give (not ruled)

1. The shapes of the table: local, each with its own check, up to 1.2 MB (5.0 to about 4.3 times).
2. Slots of one block in registers, a register given to another value after its last read: up to 1 MB, part of it the fifth shape's.
3. Static functions with one reference in place, then the small ones: about 1 MB, and it lets 1 and 2 work across them.

All three together, at their most, bring 5.0 to about 3.1 times. The setup part's limit is 2.08 (section 9): that needs a live-range allocator with all
registers besides. The code there is compiled for size and has few static functions, so its own ratio may differ; it isn't measured.

### What the first cures earned

Over 26 units of K0 taken evenly (`native-6` 273,308 bytes of code): the overflow builtins in the width they need, and no zero at a function's entry for a slot written before it is
read nor for a frame object its declaration writes: 254,545 bytes, 6.9 % less, no unit larger. K0 whole with them was not booted when this was written (27 December); whether
`native-7` (§8), which did boot, was made with them is not recorded here.

## 11. Static functions with one reference put in place (a survey before the code)

`native-6`'s objects have 21,593 static functions with one reference in their unit. 2,192 of these are no call (an address in a table, a name in an asm statement's text) and
stay. 19,401 are one direct call: 19,369 stand in their caller's section, 32 in another. 153 have a frame past 256 bytes; for 8 the two frames together pass 1,024.

What can go wrong in a kernel, and the rule for each:

| what | rule |
|---|---|
| sections: `noinstr` code in `.text`, `__init` code kept after the boot | only into a caller of the same section. The 32 others stay functions: modpost and objtool judge by sections, and gcc keeps `noinline` ones apart too |
| the address is taken (a table, `NOKPROBE_SYMBOL`, `__ADDRESSABLE`, a name in asm text) | that is a second reference: it stays |
| recursion | a function that reaches itself stays; the call graph's order (callees first) shows it |
| what C says: `noinline`, `__noclone`, `cold`, `__used`, `weak`, an alias, a section of its own | it stays |
| `__builtin_return_address`, `__builtin_frame_address`, and asm that reads the stack pointer | it goes in and gives the caller's, as gcc's does |
| `alloca` and arrays of variable size | it stays: in a loop the stack would grow at each turn. None of the 19,401 has one |
| stack depth | the caller's frame has the callee's on every path, also those that don't call it. A bound for the sum of what stands in memory (gcc has one too): 1,024 bytes |
| asm with labels, `asm goto` | one reference means one copy, so no label is written twice; its jumps must find the label's new name |
| labels, slots, `static` objects of the function | renamed into the caller's; a static object is still one |
| the initial zeros | written at each declaration, so a body in a loop has them each turn, as C asks |
| arguments and results | evaluated in the order of the call, converted to the parameters' types; the result converted as the callee's `return` does. A structure's copy stays a copy |
| `volatile`, `READ_ONCE`, a critical section's borders | nothing moves: the body stands where the call stood |

What changes for those who read the kernel: 19,000 names leave the symbol table and stack traces, as in gcc's kernel. objtool's 40 warnings on `stac` and `clac` in
functions of their own should go, for these two are `always_inline`. The tables of section 8 grow towards gcc's only when functions with more than one call are put in place too.

Where: `arbace.kernel.passes` has the pass `inline` over a unit, for leaves without memory in the frame, labels or wide values. Widening it
serves both machines and the executables. Its calls carry the unit's own numbers, so
the functions of a unit can be handed to it together. The alternative, in the C builder, would do it for C alone. Recommended: the pass (not ruled).

### As built: `native-obj --place` (off without the option)

- A function that one call names goes in whatever its size; one that more calls name when it is small: under 12 operations, under 7 when it holds a call or an asm statement
  (a larger one costs more in two places than its call: with 12 for all, `rwsem` had 16,700 bytes for 15,324).
- A return in the middle becomes a jump to a label after the body, the value kept in a slot. The frame's memory and the labels' numbers go up by the caller's.
- A slot of the body begins as zero only where the body may read it before it writes it.
- The initializers of the function's static objects are run with the caller's.
- A function that grows too large with others in it is made without them.
- Fixture `place`, five planted faults (the section, `noinline`, the static objects, the frame's memory, the zeros), on both machines.

Eight units of K0 (`rwsem`, `dmapool`, `devpts/inode`, `readahead`, `base/cpu`, `x86/mm/tlb`, `8250_port`, `selection`) with the cures of section 10: 152,721 bytes of code,
with the option 123,853, 19 % less; between 8 % (`selection`) and 34 % (`readahead`). They were not taken evenly, so this is no figure for the kernel.
K0 whole with it was not booted when this was written; `native-7`, made with it, has booted twice since (§8, §14). The option stays off all the same, by the user's ruling of
28 December 2026 (doc/core/SPEC.md §34): of functions put in the place of their calls only those that C declares always_inline may stay on, for kernel objects.

A switch names its ways by the codes of their labels. Until 2026-12-27 they were left as they were when a body with a switch was copied, so that a second such body in one caller
jumped into the first. knative-1226's fixture `ways` showed it when it was compiled with `--place`; `place` has a caller with labels now, and the planted fault `once-cases`.

The return address asked in an `always_inline` function is found as many frames up as the function is laid in. Until 14:00 UTC of the same day such a function, or one of those counted,
could go into its caller, and the address was then the one above. It keeps its frame now (fixture `counted`, planted fault `place-counted`). The fixture `above` showed it when all
fixtures were compiled with `--place --small-frames`; the others gave the right programs, and two that are to be refused stopped with an exception in the place of their reason (cured too). In a kernel it changes what a trace says of its caller.
A function made anew for a constant its asm statement asks (`NAME.constprop.N`) was still put in its caller until 14:35 UTC: its declaration's attributes were asked under the new name
(planted fault `place-variant`; `NATIVE_OBJ_COUNTED=1` names each). None of 540 of K0's 552 units has the shape: by their texts two could, and compiled they have none; twelve had no text at hand.

## 12. The Lisp machine's own kernel by our tools: a census by reading (2026-12-27)

B4 is the kernel the Lisp machine boots, as gcc built it: K0's sources with another configuration (211 lines of it differ): files on disk, `/proc`, `/sys`, pipes and queues, virtio, the
decompressors, Landlock. Nothing of it was compiled by us before; this section says what K0 doesn't answer for it.

| | K0 | B4 |
|---|---|---|
| units of 64-bit C | 552 | 785: 236 new, 549 K0 has too |
| of those, whose text after the preprocessor is K0's | | 12, so nothing of K0's census can be taken over |
| gcc's code and constants in them | 2.03 MB (`-Os`) | 5.22 MB (`-O2`): 1.50 the new ones, 3.72 the others |
| units of 16 bits, in assembly | 20 and 8 | the same |
| units of 64-bit assembly | 34 | 36: the vsyscall page and the first file system |

### What the new texts ask

Every unit's text was read for what it asks of a compiler: builtins, attributes, keywords, what asm statements take and give, their instructions and sections. What no unit of K0
has:

- `__attribute__((target("lzcnt,bmi,bmi2")))` in zstd: **refused** in `zstd_decompress_block`. Cured: such a target lets a compiler write instructions that ours never writes; one that
  changes how values are handed over (`avx`) stays refused. Fixtures `isa` and `refused-target`.
- `__bug_table` with `.org` and `.word` in nearly every unit; the runtime constants of `kernel/futex/core`; `lock`, `and`, `.p2align` in templates; `edx` among an asm's clobbers;
  `__builtin_ctz`, `__builtin_memmove`; `no_sanitize("pointer-overflow")`, `optimize("no-tree-vectorize")`, `deprecated`. Accepted.

The twelve units that ask most of this were compiled (light runs, `--regs body --place`, B4's own configuration): `virtio_ring`, `futex/core`, `lsm_init`, `espfix_64`, the vsyscall
page, the vDSO's `vfutex`, `lz4_decompress`, `decompress_unzstd` and four of zstd's. One was refused, the target above; **with its cure all twelve have objects**, 310,215 bytes
where gcc's have 206,331 (1.5 times; between 1.04 in zstd's decoding and 3.4 in `futex/core`; gcc's are made for speed here). They weren't linked and nothing of them has run. In the
unwinder's tables 11 are the tool's row for row; in `futex/core` the tool stops following a function where it finds fault with its access to user memory, and ours goes on.
**The other 773 units were not compiled when this was written**; the census by compiling is below ("The build").

A reading finds what a unit asks, not whether the answer is right, and a refusal that hangs on types or on what is constant shows only in a compile.

### What the configuration asks for the first time

| asked | state |
|---|---|
| the stack unwinder's tables (ORC) from our code | native-6's 552 objects given to our `--orc`: 550 have rows everywhere control comes; the two refused are the vDSO's, which the build doesn't give it. 110 of them beside the kernel's own objtool: 106 the same rows; in 4 it gives up at a `stac` that is a function of its own, and ours has one row more |
| the table of names, linked twice | done for Alpine's configuration (section 7); 6 programs of the kernel's are run by `ci` as they are there |
| the payload by gzip | ours (section 7) |
| every other command of the build | asked without running any: 790 files by our compiler, 560 by our tools, 6 programs of the kernel's compiled for `ci`, 4 files those write, 20 units by gcc (16 bits), one line of shell (`orc_hash.h`); `crc32table.h` is taken from the record, for its program isn't among those `ci` runs yet |

### What may go wrong at run time

- **The stack.** Our functions' frames are 2.6 times gcc's: 881,280 bytes for 337,744 over the 11,034 functions of K0 that both kernels have by one name. The deepest path of direct
  calls from a system call is 21.7 KB where gcc's is 9.6, and a stack is 16 KB. It is the worst of all paths, without the calls through pointers; how near a run came isn't known, for K0 would
  not say so. B4's are deeper than K0's (a file system over a block device over virtio), and B4 has a page behind each stack that stops the kernel when it is touched; K0 has none and would
  write on in silence. What makes frames smaller: slots of one block in registers, `--place`. To be measured again before B4 boots.
- `stac` and `clac` stand as functions of their own in 23 of K0's units: C says always inline. The code is right; objtool says that such a function returns with user memory open.
- Code stays behind a call that doesn't return (18 places in 110 units): a jump of two bytes that no path comes to.

### The build

By the texts' size the census takes 1.5 times K0's: about 15 hours of one thread, 3 of the machine's in tickets of 8 GiB. The parts before and after it are K0's.

**Two units the back end refused** (the census of 27 December by compiling, 143 of 785 units answered when this was written). Step 1 of the first and the second are cured the same night:

- `block/partitions/efi`: the calling convention `ms_abi`. The unit calls nothing by it and defines nothing: it reads UEFI's header, whose table of services has members of such types, and the
  builder refuses the attribute wherever it stands (`foreign-convention`, arbace/c/build.ae). What it needs, in two steps:
  1. The refusal at a call and at a definition of such a function, not at a type. A pointer of the type is stored and handed on like any other; the checker has the convention in the type
     already (`:cconv`) and calls two conventions two types. This is enough here. Built, for objects: fixtures `foreign`, `refused-ms-call`, `refused-ms-cast`, `refused-ms-static`; `ci`
     itself refuses the type as before.
  2. The convention itself, for the EFI stub, UEFI's run-time services and ACPI's PRM, none of which this kernel's unit asks for. x86-64 alone: AArch64's EFI has the C target's own convention.
     A call: arguments one to four in `%rcx %rdx %r8 %r9`, or `%xmm0` to `%xmm3` at the same place in the row; the rest on the stack above 32 bytes that the caller leaves for the function; an
     aggregate of 1, 2, 4 or 8 bytes as a number, any other by the address of a copy; an aggregate returned otherwise than in `%rax` through an address in `%rcx`. `%rdi` and `%rsi` (and
     `%xmm6` to `%xmm15`) outlive the call. A definition: the same read from the other side, those registers saved when used, a `va_list` that is one pointer. So the register allocator must take
     the set of registers a call destroys from the call, where it has one set for the machine today.
- `fs/proc/task_mmu`: an assertion is said to be reached that holds always: a constant compared with a choice of two constants whose condition (a processor feature, asked by an asm goto)
  isn't known, false for either. The fold pass puts the question to each arm now (`possible`, at most 16 values at once) and takes the branch when all agree; what the condition does stays, as
  statements before. Fixture `choice` on both machines, planted faults `choice-arm` (one arm asked) and `choice-effect` (the condition's doings dropped); `refused-choice`: an assertion that
  one arm breaks stays an error. The pass is every core's, so a branch of this shape is gone from other languages' code too.

## 13. Objects for i386: the setup part by our own back end (k16-1227)

`bin/core-kernel native-obj` takes a unit with `-m16` or `-m32` beside `-march=i386` and makes a 32-bit ELF object (REL relocations). All 20 units of `arch/x86/boot`
compile. Linked in the place of gcc's, with the other objects as they were, they run from the setup's entry to its jump into the kernel (below).

**The data model** is a row of `arbace.c.target` (`:i386`; doc/c/SPEC.md §11.3), its description `c/target-i386/`. `test/c/target-i386.bash` holds the checker to
`test/c/target-i386.c`, whose assertions the pinned gcc accepts too; ten planted faults. The objects of the two 64-bit machines did not change by a byte (97 fixtures).

**The code generator is its own**, `arbace.kernel.native.obj-i386`. The templates of the 64-bit machines give each value a slot of eight bytes; with six registers and four-byte
words nothing of that would have stayed. It makes instructions over virtual registers from the unit's operations, folds addresses, constants, conditions and memory operands,
colors the registers with coalescing, and keeps the rest in the frame, addressed from `%esp`. The text is 32-bit code; under `.code16gcc` the assembler adds the prefixes, as for
gcc's `-m16`.

| taken | refused by name |
|---|---|
| integers of 8 to 64 bits, 64-bit multiplication and shifts by a constant | 64-bit division (the kernel has its own), 64-bit shifts by a count that is no constant |
| `-mregparm=0` to `3`; a function with further arguments, whose words all stand on the stack; `va_list` as a pointer | `regparm`, `stdcall`, `fastcall` as attributes; a call through a pointer to a function with further arguments |
| structures in memory, their copies | a structure or a union as an argument or a result; a local object with an alignment asked of more than 4 |
| asm statements with i386's constraints, `asm goto` | floating point, atomics, a volatile access of 64 bits, arrays of variable size, `__builtin_bswap32`, computed `goto`, thread-local objects, position-independent code, another `-march` |

**The judge**: `bin/core-kernel native-obj-judge --arch i386`. The same text is made twice, for `-m16` and for `-m32`. The `-m32` object runs in a static 32-bit program on the host
beside gcc's with the same other side; the `-m16` object must be what `as -march=i386` makes of its text, so no later instruction is in it. Fixtures in
`test/core/native-obj/i386/`, each with its planted faults.

**An instruction is also what its flags say** (native-carry-1230). A sum of 64 bits is an `add` of the low words and an `adc` of the high ones. Where only the high word was asked, the pass that
drops values nothing reads took the `add` away, and the `adc` added whatever carry stood there: `(a + b) >> 32` was 0 for 0xffffffff and 1. It looked at registers alone. An instruction whose flags
a later one reads stays now; the fixture `half` holds sums, differences, negations, products and shifts of which one word is used, the planted fault `i386-flags` is the old pass. The 46 units of
K0's and Alpine's setup and wakeup code have no such sum: their objects are the same bytes before and after. The other passes that drop, move or join instructions, and those of the two 64-bit
machines, were read for the same fault: theirs count the flags as a register.

**In a build**: `arbace.kernel.native.unit` takes a command with `-m16` for i386 and reads the source with that machine's macros, so `bin/lib/kernel-build --own-cc` gives the setup
part's units to it (until now they were gcc's). A unit of `-m32`, the 32-bit vDSO's, stays gcc's: it is position-independent code. The 20 units made so from the kernel's sources, by our
preprocessor, are the objects made from gcc's preprocessed text byte for byte.

**The setup itself** was judged from scratch, outside the gate: a small machine in real mode on `/dev/kvm` with a BIOS of its own (video with VESA modes, memory, keyboard,
clock, a serial port) runs a `setup.bin` and writes each BIOS call with its registers, each port access, the screen, and at the jump the boot parameters and the segments. Over
11 command lines and video modes (menu, scan, VESA text, 80x50, `edd=`, early serial consoles) ours and gcc's give the same record, but for the image's own count of sectors
and the version string's address. It found what the fixtures had not: an object of 28 bytes stands at 4 on i386, not at 16, and the setup's table of video cards is such objects
laid end to end. The fixture `data` has the rule since.

**Size**: over the fixtures' 73 functions 5,257 bytes for gcc's 4,472, 1.18 times. The 20 setup units have 15,757 bytes of code for gcc's 12,121, 1.30 times; `setup.bin` 18,300
bytes for 14,652. With `--place` 15,034 and 17,564, and the same record.

Not ruled: a code generator of its own rather than the shared templates; the frame's memory is not zeroed at a function's entry on i386, where the other two machines do it
(C promises nothing there).

## 14. The frames (2026-12-27)

A stack of the kernel's is 16 KB, and K0 has no page behind it. What our functions take of it, why, and what makes it less.

### How near a boot came

The machine's memory after a boot, read by the kernel's own symbols: for each task the lowest byte of its stack that isn't zero (stacks are given out as zeros), and the word that ends
it. The monitor of these runs is a scratch copy of the demo's that writes the memory out when the guest halts.

| | the deepest task | the interrupts' stack |
| --- | ---: | ---: |
| K0 by gcc | 1,816 | 440 |
| K0 by our back end (native-6), both command lines | 5,328 | 3,360 |
| the Lisp machine's kernel by gcc, our `init` | 3,224 | 887 |
| the same, Alpine's `init` | 3,144 | 919 |
| the same, the Lisp machine's session as far as `leave-orphan`, where the run's time ended | 3,696 | 1,040 |

Bytes of 16,384. No boot of native-6 went past an end: every end word stands, no task is missing, and the 4 KB under the interrupts' stack are zero. The deepest is the idle task. A task that
has ended is seen only where its last page is still there. With K0's ratio, 2.9, the Lisp machine's kernel by our back end would take about 11 KB: an estimate, to be read out at its first boot.

### What fills them

All 40,143 functions of native-6, in bytes, and those on the deepest path of direct calls from a system call (180 functions; gcc's path has 128 and 9,704 bytes):

| | all | the path |
| --- | ---: | ---: |
| the return address and rbp | 642,288 | 2,880 |
| kept registers | 334,064 | 3,776 |
| slots | 775,632 | 7,880 |
| C objects and the compiler's own values in memory, with their padding | 446,376 | 6,648 |
| the rest, which the reading of the code doesn't place | | 1,000 |
| **together** | **2,198,360** | **22,184** |
| gcc's | 361,928 | 9,704 |

- **Slots share already.** 96,675 are laid out, and at the worst point of each function 96,611 are alive at once: nothing is left to win by sharing. Copies in their source's place would
  give half a percent. Only fewer values alive (registers, a load folded into its use) make them less: the back end's register steps.
- **Objects of scopes that never meet did not share**: a function's memory only grew.
- 48 functions of the path have no place of their own in gcc's kernel: 4,992 bytes. `--place` (§11) is for those.

### As built: `native-obj --small-frames` (off without the option)

Three steps, the first in the C builder and so for every machine:

1. **A statement gives its memory back** when it ends: the objects of its blocks and the values the compiler kept for it. The frame is as large as the most in use at once. A statement
   keeps its own, that is nothing after it stands there, when
   - the address of an object of a block in it, or an object that holds one, is stored in anything declared outside, or an asm statement is given it (C ends the object with its
     block, yet code that looks at it later finds it as before);
   - a compound literal of the enclosing block's is in it, or a statement expression's value;
   - it made something that the whole function keeps (a nested function's code, the arguments' copy);
   - the function has a computed goto.

   An address given to a function is not on the list: a callee that keeps it past the block breaks C's rule, and gcc shares such places too.

   Memory is given back in the order the builder goes, and used in the order the program runs. Where the two differ, a later object stood in bytes that an earlier statement still wrote
   (kadv2-1227, 27 December, programs that printed other numbers; cured the same day, fixtures `operands` and `lent`, a planted fault for each):
   - an operand: `f(({ ... asm ... }), &(struct x){ ... })` is built from the left and runs from the right, so the literal, or a structure by value, was overwritten by the asm
     statement's result (`share-operands`; AArch64 runs them from the left). In a statement expression nothing is given back now; the whole statement around it gives all back;
   - `else if`: the chain was built from its end, so a literal in a condition stood in the bytes of a way below it (`cond-last`). It is built from the start now;
   - `goto` back in one block: a literal, or an object declared below, still stands while the statements above it run again (`share-back`). Those between the label and the jump keep all theirs.
2. **Functions put in the place of their calls (`--place`) have their memory in the same bytes**, after the caller's own: no two of them run at once.
3. **A frame stands on 8** in a unit compiled with `-mpreferred-stack-boundary=3`. An object that asks for 16 is still put on 16 at run time.

The words that a declaration writes whole are left out of the zeroing at the entry; where objects share, only those that every use of the word writes so. Fixtures: `scopes` on both machines
(blocks one after another, in loops and switches; an address kept over a loop's turns, one through an asm statement, one inside a structure; literals; functions in place), planted faults
`share-any` and `once-frame`; `halves` (x86-64), planted fault `loose-align`. Each fault is found by the run. All fixtures were compiled with both switches besides,
74 for x86-64 and 52 for AArch64: with the cure of §11 every program is right.

What it wins is little beside `--place`. All functions' frames, in bytes:

| units of K0 | native-6 | the tree of today | with `--place` | and `--small-frames` | gcc |
| --- | ---: | ---: | ---: | ---: | ---: |
| `fs/read_write` | | 11,200 | | 11,168 (without `--place`) | 2,496 |
| `mm/mmap`, `fs/xattr`, `lib/buildid` | 32,832 | | 19,632 | 19,376 (steps 1 and 2) | 6,160 |
| `fs/xattr` alone | | | 10,096 | 9,704 (all three) | 3,216 |
| `fs/select`, `fs/read_write`, `fs/xattr` | 37,792 | | | 22,216 (all three) | 8,736 |

Units taken for their large objects, not evenly, so no figure for the kernel. Single functions win more: `do_mmap` 400 bytes, then 288. Over the first 126 units of K0 compiled again with
`--place` alone, all functions' frames went from 353,968 to 216,632 bytes, 39 % less; that has the day's other cures in it (a question of `__builtin_constant_p` answered early took
`_parse_integer_limit` from 544 to 128). A function with others in it has a larger frame than before; the path is shorter by the frames that are gone.

What is left is slots, a third and more of each frame: values that gcc has in registers. The static path is to be measured again when K0 whole is made with both.

**Wrong code, found the same day by kadv2-1227 and cured the same day** (the first of the three cures in step 1 above, `share-operands`): `two(rd(glob), &(struct big){ { v, 2 } })`, where `rd` is a statement expression with an asm output. Arguments are built from
left to right and evaluated from right to left. The statement inside the first argument gives its memory back when it is built; the literal of the second takes the same bytes, is written
first when the program runs, and the asm writes over it before the call. The rule "a statement's end" holds for a statement that stands in a block, not for one inside an expression: that
one's memory belongs to the whole statement around it. The fixtures of that hour had no such call; `operands` has it now (its function `left`). No whole kernel
is made with the switch: `bin/lib/kernel-build` does not pass it.

**K0 whole with `--place` (`native-7`)**, all functions' frames in bytes, by what they hold:

| | return address and `%rbp` | kept registers | slots | C memory | all | gcc |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `native-6` | 642,288 | 334,064 | 775,632 | 446,376 | 2,198,360 | 361,928 |
| `native-7` | 280,944 | 219,304 | 425,624 | 330,656 | 1,256,528 | |

The deepest task in its two boots used 5,272 bytes of 16,384, the interrupts' stack 2,928. On paper the longest path of direct calls from `do_syscall_64` has 18,744 bytes (`native-6`
22,184, gcc 9,704) and from `start_kernel` 17,384 (gcc 8,496): both pass a stack's end, and no boot came near. The two paths stand function by function in kernel-demo's
`results/k3/native-7.paths.tsv`; their largest frames are `__mmap_region` (1,184 bytes for gcc's 792), `__zap_vma_range` (768 for 232) and `truncate_inode_pages_range` (672 for 592).

## 15. The Lisp machine's kernel by our back end: what the switches decide (2026-12-28)

All 785 units of 64 bits and the setup part's 20 compile, link and boot. That kernel, its boots and its stacks stand in kernel-demo (`plan/KN.md`, "The Lisp machine's kernel, a trial"); it was
made with `--regs body --place --peep none`. The user decided on 28 December which of these a kernel object may have: the allocator, and functions that C says are `always_inline` written into
their callers (`--place-always`); the wide `--place`, which puts any static function with one call in its place, not. This section says what follows.

**A kernel's text counts on constants that go through a call.** Two forms:

- `if (feature()) f();`, where `feature` is a static function that returns 0 in this configuration and `f` is defined by no unit. gcc sees the 0 and leaves no name behind.
- an assertion of compile time in a static function, about a parameter that every caller gives the same constant.

Neither function need be `always_inline`. The wide `--place` hid most of it, for a function with one call stood in its caller. With `--place-always` alone gcc's own objects say which units count on it: 34 of the 785 units. 25 leave together
66 names that no object of the link defines; in 9 an assertion of compile time is still reached. None of the 66 stands in gcc's object of the same unit.

With the two rules below 32 of the 34 compile and leave no undefined name. Two are left. `mm/swap_state`: its assertion asks what a small inline function returns *for one constant argument*, and
neither rule says that; the function has another call, with a value that isn't known. So it has a trap by name: the function gives
2v + 1, the assertion wants 1 for 0, and never fails. `arch/x86/kernel/fpu/signal`: a local variable is 0 in this configuration, but a `goto` goes back over it, and at a label our passes know nothing
of a variable any more; what stands behind the variable names a function of the 32-bit code, `convert_from_fxsr`. It has a trap too.

**`native-obj --known-calls`** (off without the option; the user allowed it on 28 December 2026, 20:30 UTC, for kernel objects alone) has two rules, both over one unit, gone through until a round tells nothing new:

1. A call of a static function that does nothing and returns an integer constant is that constant. The arguments' effects stay. Where the constant follows from what rule 2 knows of a
   parameter, only a call that hands over that value is answered.
2. A parameter to which each call of a static function hands the same constant has that value in the function. Only of a function that calls alone reach: one whose address an object, an asm
   statement, an alias or an initializer has, or one the unit exports, is left as it is.

What is known of a function holds for the calls that are left, so it stands in the function's own code and never in the body that a caller has in it: there the caller's own arguments count.
The first version had it in both, and a function called with 0 from one place and written into another caller with 1 came out with 0 there, without a word (found by krev-native-1226 the same day, before any
kernel was made with it; fixture `smoker`, planted fault `known-placed`). Every call that is written out is held to what is known at last, and one that differs is refused by name.

No function is copied or put anywhere by them. The fixture `kiln` asks for both on both machines, with an argument that has an effect, a function reached by its address too, a call that hands
another value and a chain of two functions; planted faults `constant-none`, `known-one` (the first call speaks for all), `known-held` (a function whose address something has) and
`known-other` (one more than the value).

**The other way**, without the rules: `--absent NAME,...`, which makes a call of a name that nobody defines a trap. Each name then needs a reading why its call can't run. That gcc's object has no such
name is a witness for it: gcc left the call out because it can't be reached in this configuration. Without the rules that is 36 units, 68 names and nine units' assertions; compiled so, all 36 of them.
With the rules four units have a trap: the two above, and `kernel/sched/build_policy` and `fs/proc/array`, for what stands behind a loop that always ends by its own jump.

## 16. From the configuration file alone, with nothing foreign (2026-12-28; run on 2026-12-29)

`kernel-build SRC CONFIG OUT CC=gcc ... --own-cc --cc-with=FILE --programs --only-ours --xz=EXE` makes B4's `bzImage` with no program of another's: `CC=gcc` only says whose answers the makefiles' questions get
(asm/kbuild/answers.edn, asked of that gcc once and kept); no such program need be there. `--dry` lists 1,401 files: 812 by our compiler, 573 by our tools, 15 by the build's own C programs that ci runs, and `.vmlinux.export.c`,
which comes with `vmlinux.symvers`. `.config` alone is given.

What had been left before this, in the same list of 1,397 files:

| file | size | made by | in the image | now |
|---|---|---|---|---|
| `lib/crc/gen_crc32table` | 18,632 bytes | gcc, a program for the host | no | compiled for ci from the kernel's source |
| `lib/crc/crc32table.h` | 9,648 bytes of text | that program | its tables | the same program, run by ci |
| `arch/x86/include/generated/asm/orc_hash.h` | 118 bytes of text | the shell and a script of the kernel's | 20 bytes | `gentext` |

- **The ten programs' own C** needs no prepared folder any more: with `--programs` alone each is compiled for ci when its turn comes, from the commands the walk has for it. What a program's objects read of the build then stands before it: `modpost` asks for `elfconfig.h`, and so for `mk_elfconfig`, which a gcc's build has too.
- **The number of the unwind tables' form** is meant to be a digest of the lines that define the form. In the builds of B4 and of Alpine's configuration it is the SHA-1 of an empty text: busybox's awk refuses the script's pattern (`bad regex`), and the script goes on. Two kernels with different forms would so have the
  same number there. Ours is that number, since a module is loaded only by a kernel that has the same; not ruled. The word before it is read from the script, as for the other texts (§6).
- **`--cc-with`** says what our compiler is asked of each unit. Until now the units the build itself compiled (`compressed/misc.o`, the 20 of the setup part) had none of the switches of the others.
- **`--only-ours`** is the control: a file that only another's program would make is refused by name before anything is made, and at a run nothing is started but Arbace, ci and the packer: no shell. `OUT/.kernel-build.started` says how often each was, with its digest. A compiler called in another way than by starting a
  program would not be seen; we know of none.
- **What stays outside**: `bin/lib/kernel-build` is itself a shell script of ours (the shell, `sha256sum`, `cp`), which copies the configuration and starts one Arbace; and `.config`, which the kernel's `conf`, compiled by gcc, wrote.
- **The setup part** is entered as a PC's loader does it: kernel-demo's monitor has `-setup` (vmm/setup.go), real mode and a small BIOS without a display. gcc's image and ours boot that way as they do behind it.

**The run** (`b4-own`, from the kernel's branch as of 2026-12-29): 1,401 files from one commit, none refused; both boots as gcc's kernel, 0 problems. What it asked of our tools beyond the list:

- Our compiler refused the vDSO's four C units at first, for `-fasynchronous-unwind-tables`: until the day before it had taken the option and written no table, so that nobody could walk out of the vDSO of `b4-native-1`. It
  writes `.eh_frame` now (KERNEL-NATIVE-SURVEY.md), and our linker's `.eh_frame_hdr` over it is GNU ld's byte for byte.
- `--keep-going`: what can't be made ends nothing, and all of it is named at the end. A build of hours that stops at each first refusal tells one a day.
- Five units (`--alone`: `kernel/events/core`, `kernel/sched/build_policy`, `kernel/sched/build_utility`, `mm/memory`, `mm/slub`) take 8 to 20 minutes each on one core, one after another: at the end of a slice nothing else runs
  beside them. A slice should be long, or they should come first; the driver can't be told so.
  (Since native-exe-1229 it does so itself: of what is ready the driver begins the longest first, the `--alone` ones before all, and one that waits for another holds no job. `--times=FILE` takes the seconds of an earlier
  build, which each build now keeps in `.kernel-build.seconds`; it changes the order, nothing that is made. Reckoned, not run: with the census's seconds of B4's 785 units and 14 jobs, 64 minutes the old way, 44 the new one, which is
  the work divided by 14. Two `--alone` units at once would gain 0.1 minutes more, so they stay one at a time.)
- With 14 jobs at once it had 16.3 GiB of memory at most, with 8 jobs 9.6. The demo's `results/k3/b4-own.own.edn` has what each slice took.
- The setup part's and the wrapper's objects, the archives and the links are quick; the image is there 20 minutes after the last unit.
- **objtool's window** (corrected the same day: 73 calls were first taken for real ones). It warns 286 times of the window in which the kernel may touch a program's memory. 279 can't happen: a constant is
  written to the stack and asked again, and objtool takes both ways. 263 of them would go with one rule of our compiler, a jump past a question whose answer was just written; it isn't written yet. 7 are
  calls of four small functions marked only `inline`. The demo's plan/KN.md has the table, its `bin/window-check` the proof.

The checks: `bin/repr-asm recorded-check` (what is started, what is asked of a unit, a program's sources, a run whose time is over; a planted fault for two of these) and `gentext-check`. The demo's command is `bin/own-kernel`; its record is held by `test/own-kernel-test`.

## 17. Our tools compiled ahead of time (native-exe-1229; written on 2026-12-29, not built yet)

c2r, native-obj and the kernel's build are evaluated from the checkout by stage 0. `bin/core-kernel kernel-exe build` makes them one program (`bin/lib/core/kernel-exe`), which `KERNEL_EXE=compiled` takes in
`native-obj`, `c2r-objects`, `c2r-judge` and `kernel-build`. Stage 0 stays the default and the judge.

- **One program.** c2r loads 52 namespaces, 30 of them in no base; native-obj 101 and 76, c2r's among them; the build adds 26. Together 109 of no base: 94,000 lines, 6.9 MB, 1.4 times the Rust front (RF14a),
  whose build took 64 minutes.
- **When it is stale.** A compiled program runs the `arbace/kernel/` and `arbace/asm/` it was made of, whatever the checkout says: the runtime compares only the paths of its own list. So the program's manifest
  is asked when it is taken, once a `kernel-build`: every file it was made of by its digest, and with them what `--build-program` keys a program by (its scripts, `jdk/edge.edn`, `x509roots/`, the VERSION of Go's
  toolchain, the base executable's bytes), the base by its key, the program by its own digest. What doesn't agree is refused by name; `kernel-exe controls` plants each fault. Under a switch of c2j, j2g or the build
  (`J2G_CORE`, `ARBACE_CORE_CONTROL`...) none is built: it would be another program. The base's key is that of the base the build's log names, so a file changed and put back meanwhile isn't missed.
- **c2j first and alone.** `--build-program` goes on behind a namespace c2j refuses and leaves it evaluated. `kernel-exe build` compiles all of them alone first and ends at a refusal.
- **Many units in one process.** `kernel-build` has always done so, one process a slice; `native-obj -` now takes units from its input as they come. What stays between two units is caches alone: by a text's content, by a
  name, by an object's identity while it lives; no counter and no name but in `arbace.kernel.c2r.wayout`, whose terms are numbered as they come (`ids`, `places`): only `c2r-wayout-check` uses it, no build. `native-obj-order` and `c2r-objects-order` hold that: units of three machines forwards, backwards and handed to four threads give the same
  bytes, and with a planted leftover (a unit's names go on where the last one's ended) they don't. One limit: a header is read once a process (`pp/*stable*`), so a process must not outlive a change of a header.
- **Which unit first** is §16's `--times`. Lines of `OUT/.kernel-build.seconds` that are none are passed over with a word, those of `--times` refused.
- **A build is of one environment.** `.kernel-build.with` keeps the variables our tools read (`C2R_FAULT`, `ARBACE_ORC_FAULT`, `ARBACE_C_HOST`, `ARBACE_HOST_EXE`...), and `--resume` under others is refused by their names.
