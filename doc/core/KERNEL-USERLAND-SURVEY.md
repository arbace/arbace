# What would run on the kernel: a userspace for a Lisp machine (kuser-1226)

Survey, 2026-12-26, branch `kuser-1226` on the kernel's branch. A proposal when written; **the user ruled its decisions the same day** (§6). The aim is the user's
(doc/AGENDA.md, 2026-12-25): Alpine, the kernel and some of its user programs, in Arbace alone from the ground up, "a contemporary Lisp machine whose
whole software stack is of one kind". The kernel's side has its surveys; the userspace had none. No text of the kernel's or of Alpine's programs stands here.

How a statement is marked: a file name is its source ("demo" is github.com/arbace/kernel-demo, branch `k4-next`). **[tried]** I ran it for this survey (§3.1).
**[host]** read off this Alpine 3.25.0 host. **[memory]** general knowledge, no source at hand. **[guess]** a guess.

## In short

1. **The first process can be Arbace today, by all signs.** Its executable is static and needs no libc. Alone in an empty root directory, as process 1, it gave a prompt, mounted
   `/proc`, started a child and reaped an orphan [tried]. That was in a namespace of this host's kernel; on the demo's own kernel nobody has tried it.
2. **So the smallest honest userspace is one program.** The kernel, one executable, one file of Arbace code that does an init's work. No musl, no busybox, no OpenRC.
3. **That alone is a Lisp machine from the kernel up, not yet a homogeneous one.** Go's compiler makes the executable, gcc nearly all of the kernel. "Of one kind" becomes true when the
   prompt can show the kernel's forms, change one, build the kernel with Arbace's own tools and start it.
4. **Recommended: shape 2 of §4**, "the REPL is the system and holds its kernel". Its first step is shape 1, inside the demo alone, with no change to Arbace.
5. **Compiling Alpine's own C programs is a second road, not a step of the first.** It shows the C crop; a Lisp machine does not need it.

## 0. Where the kernel's side stands

These are separate results. No single image has them all.

| result | which kernel | source |
|---|---|---|
| Alpine's busybox and OpenRC run from start to halt | compiled by gcc: the demo's B4 and B4c, and Alpine's whole configuration | demo `plan/B4.md`, `B4C.md`, `results/alpine/` |
| the same boot on Arbace's own x86-64 machine, in software, 4 minutes | Alpine's configuration, compiled by gcc | doc/asm/KERNEL-EMU-SURVEY.md §7 (KE8) |
| units in Rust that boot | 23 on 7.3.8; on 7.3.11 15 of 539, counted as rehearsals | demo `results/board/board.md`, 02:12 UTC |
| units compiled by Arbace's own back end that boot | 5 of `lib/`, and a sixth, a generated file | KERNEL-NATIVE-SURVEY.md §5; KERNEL-HOST-SURVEY.md §5 |
| linked by Arbace's linker, assembler sources by its assembler | the minimal one: `bzImage` equal byte for byte, the C objects still gcc's | KERNEL-HOST-SURVEY.md §5, §6 |
| bytes of `vmlinux` made by our tools | the minimal one: 14.77 %; 3.86 % of the bytes that aren't zero | KERNEL-HOST-SURVEY.md §5 |

## 1. From the kernel's first program to a login prompt

### 1.1 In order

Alpine as this host has it [host]. All of it is C or shell. "Asks" is read from the C library functions each program imports, not from a trace.

| | program | language, size | what it does | what it asks of the kernel |
|---|---|---|---|---|
| 1 | the initramfs's `/init` | shell, 1,229 lines, run by busybox | loads modules, finds and mounts the root, hands over | mounts, module loading, `switch_root` |
| 2 | `/sbin/init` | C, busybox | reads `/etc/inittab`, starts and restarts what it names, reaps | processes, signals, a terminal, `reboot` |
| 3 | `openrc sysinit`, `boot`, `default` | C, 42,920 bytes, with `librc` 55,056 and `libeinfo` 26,312 | orders the services | processes (`fork`, `posix_spawn`), file locks, `poll`, `dlopen` for plugins |
| 4 | a service, each through `openrc-run` | C, 47,008 bytes, and shell: 1,892 lines of OpenRC's own, 1,161 in the 14 services of a plain boot | one job each: device nodes, kernel settings, host name, file systems, log, network | as its job: mounts, `/proc/sys`, sockets |
| 5 | `mdev`, `syslogd`, `klogd` | C, busybox | device nodes, the logs | the kernel's device events, a unix socket, the kernel's log |
| 6 | `ifup` | C, 128,176 bytes, and small scripts | the network | sockets, netlink |
| 7 | `getty`, `login` | C, busybox | opens the terminal, asks for a name and a password | `setsid`, terminal settings, user and group ids |
| 8 | `ash` | C, busybox | the prompt | `fork`, `execve`, pipes, job control |

Under them: `busybox` (812,800 bytes, 309 commands), musl (670,312 bytes, loader and C library in one file), `libcap` (34,608 bytes).
To install software: `apk` (119,192), `libapk` (293,704), `libz` (108,376), `libssl` (851,832), `libcrypto` (4,997,904 bytes, six times busybox).

### 1.2 The least that is still "a plain Alpine"

| need | who does it | installed size | seen on a demo kernel |
|---|---|---|---|
| init, shell, commands, mounts, getty, login, log | busybox | 802 KiB | yes, but getty and login: the image's table names neither |
| the C library | musl | 654 KiB | yes |
| services | openrc | 1,434 KiB | yes: devfs, dmesg, mdev, sysctl, bootmisc, hostname; with B4c networking, syslog, klogd |
| network set-up | ifupdown-ng | 134 KiB | yes, `lo` alone: the machine has no card |
| packages | apk-tools, libapk, libcrypto3 and their libraries | 5.5 MiB and more | no |

The demo's image of this is an ext2 of 16 MiB, 207 files of 11 packages at B4b (`plan/B4.md`). It holds files of Alpine's packages, so it stays in the store.
**A login prompt itself has not been reached on a demo kernel**: every boot so far ends in a halt that a script asks for.

## 2. Keep, compile, or replace

(a) as it is, C by gcc, Alpine's own files. (b) held as Arbace's C forms and compiled by our back ends. (c) a program in Arbace instead.

| piece | (a) today | (b) what is missing | (c) what is missing |
|---|---|---|---|
| **musl** | works | little: the C crop has read its 1,329 units, and our executables contain the parts they reach | nothing: Arbace needs no libc |
| **init** | works | busybox's source | **one file of Arbace**: §3.2 |
| **shell** | works | the source; whether every construct is taken is not known | the REPL is the shell; pipes between outside programs through `ProcessBuilder`; job control is absent |
| **core commands** | works | the source | functions over files that exist in `java.io` and `java.nio`: list, show, copy, find, mount, processes |
| **OpenRC** | works | its source; `dlopen` (our executables are static); `libcap` | a table of services with what each needs, as data, and a loop: small [guess] |
| **device nodes** (mdev) | works | the source | `devtmpfs` makes them without a program; owners and modes from a table |
| **getty, login** | not yet reached | the source; `crypt` is in musl | leave out: one person, one console (KU-D5) |
| **network** | `lo` works | ifupdown-ng's source; sockets in our executables, not tried | `java.net` is there; addresses and routes by `ioctl` or netlink are to be written |
| **apk** | not tried | its source and its libraries', OpenSSL's by far the largest | reading an index, unpacking, checking signatures: `java.util.zip` and `java.security` exist, the formats have to be written |
| **ssh, time and the rest** | not tried | out of scope | out of scope |

### What our C road reaches today

| | reached | source |
|---|---|---|
| read, checked, run on `bin/ci` | SQLite, Lua, zlib and QuickJS are corpora of the crop, beside compilers' own test suites | `test/c/corpora.edn` |
| **`native-exe`**: C to a static executable by our back end, **no gcc, no Go, no libc of the host** | hello 205,488 bytes, 2 MB resident, about 1 ms; signals, threads, `fork`, `posix_spawn` | BACKEND-PILOT.md §27.7, §29 |
| C printed as Go or as Rust, then compiled by their compilers | also works for hosted programs (hello through Go: 5,594,322 bytes); it adds a foreign compiler, so it is not the road here | §27.7; core/SPEC.md §14, §15 |
| what `native-exe` refuses | decimal floats, `pthread_cancel`, some atomics; machine code in the source; past 48 MiB of code. SQLite's size there was not established | §29.2, §29.6, §29.7 |
| system calls | its programs make the machine's own, any number (`arbace/kernel/native/exe.ae`, by reading). `bin/ci`'s do not: `epoll` and sockets answer ENOSYS there | core/LIMITS.md §2 |
| a kernel's build tools under `ci` | 11 of 12 give what the gcc-built ones give | KERNEL-HOST-SURVEY.md §1 |
| a first program of ours as process 1 | a static one written in assembler, 36,280 bytes, by our assembler and linker, booted on B2 | queue `reports/kernel-boot2-1225.md` §5; report boot2-1226 |

**The missing piece of (b), by name: the sources.** Neither busybox's nor OpenRC's nor apk's is on this host. KERNEL-HOST-SURVEY.md §4 looked for busybox's and names the archive.
Fetching one is a download, so the user's word (KU-D8).

## 3. The Lisp machine: process 1 is Arbace's REPL

### 3.1 What was tried

Seven short runs of stage 0 (`target/seed/amd64/arbace`, 849,113,248 bytes, version a53c2f8) on 2026-12-26 between 05:30 and 05:47 UTC, one of them void by a slip in my script. Five were in throwaway namespaces
(`unshare`), where a process is number 1, may mount, and changes nothing of the host. **The kernel under it was this host's own Alpine 7.3.11, not one of the demo's.**

| question | answer |
|---|---|
| does it start with nothing around it? An empty root, no `/proc`, `/dev`, `/etc` or libraries, one processor | **yes**: `user=>`, `(+ 1 2)` gives 3 |
| can the prompt make system calls? | yes, by Go's `syscall` package: `(require '[go.syscall :as sc])`, then `sc/Mount`, `Unmount`, `Reboot`, `Wait4`, `Sethostname`, `Socket`, and `Syscall6` for any number |
| does mounting work? | yes: `/proc` and a tmpfs mounted, a file written and read, unmounted; the host name set |
| does it start programs? | yes, `ProcessBuilder`, the exit status right |
| does it reap orphans? | **not by itself**: a grandchild whose parent had ended stayed a zombie. One raw `wait4(-1)` from the prompt took it |
| memory at the start | 624 MB at the peak: 198 MB its own, 425 MB pages of the file, which the kernel can drop |
| time to start and end | 0.8 s on a busy host |

`sc/Reboot` was looked up and not called. One thing it writes: a `.cache/arbace` directory in `$HOME`, so the root must be writable (or `$HOME` a tmpfs).

**What the executable asked of the kernel**, by `strace` over one small script:

| class | calls | the demo's kernels |
|---|---|---|
| threads and waiting | `clone`, `futex`, `sched_yield`, `sched_getaffinity`, `nanosleep`, `gettid` | from B2 (FUTEX) |
| memory | `mmap`, `munmap`, `madvise` | all; `madvise` from B3 (ADVISE_SYSCALLS) |
| signals | `rt_sigaction`, `rt_sigprocmask`, `rt_sigreturn`, `sigaltstack`, `tgkill` (how Go interrupts a running thread) | all |
| files | `openat`, `read`, `write`, `lseek`, `fcntl`, `newfstatat`, `fstat`, `close` | all |
| waiting for files | **`epoll_create1`, `epoll_ctl`, `epoll_pwait`, `eventfd2`** | **from B3** (EPOLL, EVENTFD); B2 lacks them |
| the rest | `getrandom`, `prlimit64`, `arch_prctl`, `prctl`, `getpid`, `getppid` | all |

So **B4 is the first kernel that fits**: it has these, and a disk to hold a file of 849 MB. B4's boots use 128 MiB of memory, and this program needs more: 1 GiB is
the size Alpine's configuration already boots with. In B4c there are sockets besides.

### 3.2 What an init must do, and what is there

| duty | there | missing |
|---|---|---|
| `/proc`, `/sys`, `/dev`, `/run`, `/tmp` | `sc/Mount` | the list, as data |
| reaping | `wait4` by number | a loop that doesn't take the statuses `ProcessBuilder` waits for: a plain `wait4(-1)` can. Better: find in `/proc` the ended children nobody started here, and wait for each by its number |
| children restarted | `ProcessBuilder`, threads | the table and the loop |
| signals | Go's runtime handles them; `sun.misc.Signal` is used for the prompt's interrupt | what the machine's own signals mean (Ctrl-Alt-Delete arrives as SIGINT [memory]) |
| never ending | | if process 1 ends the kernel panics, so the prompt's end has to mean "power off" or a new prompt |
| shutdown | `sc/Kill`, `sc/Sync`, `sc/Unmount`, `sc/Reboot` | the order: stop, wait, sync, remount read-only, power off. Without ACPI the demo's kernel halts instead, which its judge knows |
| the console | the kernel's own line editing on the serial line | history and editing: `rlwrap` does it today, a C program. An editor of our own needs the terminal's settings by `ioctl` |
| devices | `devtmpfs` | owners and modes; module loading, by number, once a kernel has modules |
| network | sockets | addresses and routes |

This is a few hundred lines of Arbace [guess]. It is ordinary code: no new machinery in Arbace, no new dependency.

### 3.3 What "of one kind" adds

Three questions, asked of every byte that runs: **can the prompt show its source as forms? Did our tools make the machine code? Can it be changed from the prompt?**

| part | its source as forms | machine code by | changed from the prompt |
|---|---|---|---|
| Arbace's own namespaces | yes, embedded in the executable | Go's compiler, over Go that Arbace prints | **yes, at once**: a function redefined, its callers see it |
| its runtime (jrt, the crops' machines) | yes, as Go and Java forms in the repository | Go's compiler | no: a new executable |
| Go's runtime and library | patched parts as forms (`overlay/`), the rest the pinned toolchain's | Go's compiler | no |
| the kernel's C, 539 units | **yes, all**: on 7.3.8 read and printed back byte for byte, and the kernel from the printed C boots; on 7.3.11 our preprocessor gives gcc's tokens for all, the units are read again one after another, for the Rust | gcc; ours for 6 | no: §3.4 |
| the kernel's assembler sources | yes, 27 of 27 | **ours** | no |
| the link and the image | | **ours** | |
| Alpine's programs, if kept | no | gcc | no |

The forms of kernel units are never committed anywhere (KDS1, `plan/DECISIONS.md`): a disk image that holds them stays in the store, as the images of Alpine's packages do.

The largest gap is not in the kernel but in the executable: **every byte of its code is written by Go's compiler.** Our back end compiles the flat dialect, C's and its kin;
managed code goes to Go (core/SPEC.md §32.1). To close it takes Go's runtime, its collector and jrt through our back end. No plan for that exists.
A nearer fact: Arbace has carried Go's compiler inside itself and built itself so, byte for byte, with no other system around (BOX-NOTES.md, S8). That line is parked; it is named only as evidence.

### 3.4 How a running system changes its kernel

| way | what it is | needs | honest? |
|---|---|---|---|
| **a. build, then boot it inside** | the prompt changes a form, builds the unit, links, and runs the new kernel on our own x86-64 machine as a program | the link's inputs on the disk, the namespaces of the back end and the machine, about 2 GiB. The minimal kernel boots there in 1 s, once built | yes: it changes the *next* kernel and shows it |
| **b. kexec** | the running kernel starts the new one; everything restarts but the machine | KEXEC in the configuration (the road's step 11, demo `plan/ROAD.md`); `reboot` with its command | yes: "the system replaced its own kernel" |
| c. modules | a part loaded and unloaded while all runs | the road's step 2 (83 units); a module of ours, and so `ld -r` over it | yes, for what is a module |
| d. live patching | one function replaced in place | ftrace and more [memory] | far off |

Recommended: a, then b. A unit through our back end takes 10 s to 5 minutes, and five of `lib/`'s are taken today; one that holds inline assembler or takes structures by value was refused by name
on that day (KERNEL-NATIVE-SURVEY.md §5; both are taken since, §6 and §7 there). So "change the kernel from the prompt" begins with `lib/ctype.c`, `sort.c`, `hexdump.c`, `cmdline.c` and `kstrtox.c`.

### 3.5 The others who did this

**All of this is from memory.** No source was opened; nothing here should be repeated elsewhere without a check.

| system | what it did | what it says to us |
|---|---|---|
| Lisp machines, Genera | the operating system in Lisp, in one address space, on processors built for it; source at hand and changeable while running | the measure of the word; no Unix kernel under it, no protection between programs either |
| Smalltalk-80 | the whole system an image of live objects, saved and resumed; a small virtual machine under it in another language | a line below which the system does not reach is normal. Say where ours is |
| Oberon | system, compiler and language designed together, small enough for a book | smallness was the point, not coverage |
| Mezzano | an operating system in Common Lisp for ordinary PCs, drivers and all | the kernel written anew. We keep Linux's and hold it as forms: another claim, not a smaller one |
| Guix System | Linux and GNU's programs, described and built from Scheme; its init, the Shepherd, is a Scheme program | the nearest kin of shape 1: a Lisp as process 1 on Linux works in daily use. The programs around it stay C |
| TamaGo | Go programs on bare metal, no kernel | Arbace's pinned toolchain is its; that a prompt runs so was shown (BOX-NOTES.md, S1). Parked |

What is ours and in none of them as far as I know [guess]: an ordinary kernel, in the C its authors wrote, held as forms by the Lisp that runs on it.

## 4. Three shapes

### Shape 1: the REPL is the first program

*Type and see.* `bin/kdvmm` starts; the kernel's lines go by; then `user=>`. `(mounts)`, `(ps)`, `(ls "/")` answer. A function is redefined and the next call uses it. `(power-off)` halts the machine and `e2fsck` finds the disk clean.

| ours | not ours |
|---|---|
| everything a person meets after the kernel: init, shell, commands, all Arbace, its source embedded | the kernel's machine code, gcc's |
| the monitor (`vmm/`), or our own machine in its place | the executable's machine code, made by Go's compiler |

| step | needs |
|---|---|
| 1.1 a disk with the executable and one script; `init=` names it; it prints lines and halts | B4's kernel, 1 GiB; nothing of Arbace changes |
| 1.2 the prompt itself, its session typed by `-type` and `-after`, which kdvmm has | 1.1 |
| 1.3 the init: §3.2's table as one file | 1.1 |
| 1.4 commands as functions; services as data | 1.3 |
| 1.5 the boot recorded and judged, as B2 to B4c are | 1.2, 1.3 |

*Hardest unknown:* the size. 849 MB of file and 600 MB of memory at the start are out of proportion to a kernel of 2.7 MB. A program with only what the prompt needs can be built (`--build-program`); how small it
comes out today is not established. In October 2026 the whole executable was 101 MB (STANDALONE-NOTES.md, S6).
*Proof:* a transcript of a typed session, line for line over three boots; one mutant each for reaping, for the clean unmount and for a redefinition that does not take.

### Shape 2: the system holds its kernel (recommended)

*Type and see.* Shape 1's, and: `(kernel)` lists the running kernel's units, each with its functions, who compiled it and whether a boot has entered it. `(form "lib/ctype" 'NAME)` shows a function as forms, or as C, or as Rust.
One is changed at the prompt; `(build-kernel)` compiles that unit, links, says what differs, and `(boot-inside)` runs the result: its lines come out in the same session. Later `(kexec)`, and the machine itself runs it.

| ours | not ours |
|---|---|
| all of shape 1; the kernel's forms, its assembler, linker, image; the units our back end takes (6 of 539 on that day; all of K0's since 27 December, KERNEL-HOST-SURVEY.md §8) | the other units' objects, gcc's, carried on the disk and named as such |
| the account of whose tool made each byte, printed from inside | the executable's machine code |

| step | needs |
|---|---|
| 2.1 shape 1's 1.1 to 1.3 | |
| 2.2 the index of units and their forms on the disk; the commands that show them | the 539 read again at 7.3.11 (the demo's K1); image and forms in the store only |
| 2.3 one unit built inside the guest by `native-obj`; the object equal to the one built on the host | 2.1; Arbace's sources on the disk; a guest of 3 to 4 GiB [guess] |
| 2.4 the link inside the guest: `bzImage` equal to the host's | 2.3; the recorded link's inputs. `kernel-link` is a shell script today: its steps have to be called from Arbace |
| 2.5 the new kernel booted on our own machine, inside | 2.4; the machine (`x86m`) is a Go program with a driver: callable from the prompt is new |
| 2.6 `kexec` | 2.4; KEXEC brought forward from the road's step 11 |
| 2.7 a kernel most of whose C is through our back end | KN3 to KN8, the kernel line's own plan |

*Hardest unknown:* 2.3 and 2.4 inside a guest: memory and time. On the host a unit takes up to five minutes at 2 GiB, evaluated and not compiled. It may need the back end compiled ahead of time, which is a build of Arbace.
*Proof:* a session in which `lib/ctype.c` is changed so that one known line of the boot differs, the inner boot shows exactly that line changed, and the change undone gives the first `bzImage` byte for byte.

### Shape 3: no foreign tool

*Type and see.* Shape 2's, on a machine where the account says 100 %: no byte by gcc or by Go's compiler. Packages come by a manager written in Arbace. Alpine's own C programs run beside it, compiled by Arbace, if they are wanted.

| ours | not ours |
|---|---|
| all machine code, all sources as forms | the designs: Linux, musl, busybox, Go's library remain their authors' work, under their licences |

| step | needs |
|---|---|
| 3.1 every C unit of the kernel by our back end | KN8 |
| 3.2 busybox, then musl beside it, by `native-exe`: one program that is most of Alpine | its source (KU-D8). Independent of shapes 1 and 2 |
| 3.3 packages: reading Alpine's index, fetching, checking, unpacking | a network card (the road's step 10), and the user's word for a network that leaves the host (RD-D4) |
| 3.4 Go's runtime, library and jrt through our back end | a design that does not exist; the collector and the scheduler are its heart |
| 3.5 the kernel at Alpine's configuration | the road's fourteen steps |

*Hardest unknown:* 3.4, by far. It is the own native back end's long-term goal (doc/core/PLAN.md §5.1), larger than everything else here together [guess].
*Proof:* the account over the whole running image, and a build of that image from inside it, byte for byte.

### The recommendation

**Shape 2, begun by shape 1.** Shape 1 is near and makes the words "Lisp machine" true, but Guix's init is already a Lisp on Linux, and nothing in shape 1 uses what the kernel's side built. Shape 3 has no date anybody could give.
Shape 2 is where the two halves of the work meet: the forms of the kernel, the back end, the linker and the machine become things a person uses at one prompt. Each kernel unit won by the kernel line makes it
truer, without a change of plan.

**The first step** (1.1, in the demo alone): `bin/diskimage`'s way makes an ext2 of about 1 GB with stage 0's executable and a script of ours; B4's kernel boots with `root=/dev/vda init=/arbace -- /init.ae` (what follows `--` goes to the first program [memory]) and 1 GiB. The script
mounts `/proc`, prints the kernel's version, a sum, what it reaped, and powers off. Then the same without the script, and the prompt answers what is typed. It needs no line of Arbace changed, no download, one light run.
What could go wrong, in order of my worry [guess]: something in Go's start that a small kernel answers otherwise than this host's; the memory; the disk of 1 GB, which kdvmm reads whole into its own memory.

## 5. Risks, and what not to do

| | |
|---|---|
| **Don't write a libc, or port musl, for Arbace's sake** | its executable has none. musl matters on the C road alone |
| **Don't rewrite busybox command by command** | 309 commands are a count, not a system. Write what the prompt needs; a person who wants `sed` has the string functions |
| **Don't call shape 1 homogeneous** | one table (§3.3) beside every demonstration, with "Go's compiler" and "gcc" in it, as the kernel's account has |
| **Don't let the kernel line wait** | the userland runs on the C kernel from its first day, and takes units of ours as they come. Neither blocks the other |
| **Don't put the kernel's or Alpine's text into a repository** | forms of the kernel are the kernel's (GPL-2.0). Images and indexes stay in the store. Anything handed to others is a separate question of licences, the user's |
| One process is everything | a fault of the prompt is the machine's end: a panic. The old Lisp machines lived with it [memory]. Programs that may fail run as children |
| No protection | process 1 is root and evaluates what it is given. Never on a network that leaves the host without a decision on who may connect |
| Transcripts that vary | threads of Go beside the kernel's printing thread: B2 found that two writers mix on the wire. The init must drain its line as `init.c` does |
| Our own machine is slow and has no keyboard | about 10 million instructions a second at Alpine's boot, and it receives nothing on the serial line: a typed session needs kdvmm until that is built |
| Size | §4, shape 1. If the small program needs a change of Arbace's build, that is a proposal to main, not the demo's to make |
| The parked box | an Arbace without any Linux under it was shown there. Nothing here depends on `arbace.box.*` or proposes work on it |

## 6. Decisions (ruled by the user, 2026-12-26)

**KU-D1: (a)**, "Lisp machine, step by step": Arbace as process 1 with its REPL first, then the REPL holds its own kernel's forms. **KU-D2 to KU-D7, KU-D9 and
KU-D10: (a)**, each as recommended. **KU-D8: no download now**: nothing that needs busybox's source; the second image's busybox is the one installed on this host,
as B4's is. The choices as they were put:

- **KU-D1, the shape.** (a) Shape 2, begun by shape 1; (b) shape 1 alone, then look again; (c) the C road first: Alpine's own programs by our back end. Recommended **(a)**.
- **KU-D2, what process 1 is.** (a) Arbace itself; (b) a small static C program of ours, by `native-exe`, that mounts, reaps and keeps Arbace running as its child. Recommended **(a)**: it is the claim. (b) is the fallback if a fault
  of the prompt too often ends the machine, and it would be ours too.
- **KU-D3, which executable.** (a) Stage 0 as it is, 849 MB; (b) a program built for this with `--build-program`, its size measured first; (c) wait for a smaller Arbace. Recommended **(a)** for the first step, **(b)** right after.
- **KU-D4, which kernel.** (a) B4, then B4c for sockets, compiled by gcc, units of ours swapped in as they come; (b) Alpine's whole configuration at once; (c) wait for a kernel in Rust or by our back end. Recommended **(a)**: small, fast to boot, already judged.
- **KU-D5, users and login.** (a) None: one person at the console is root, as on a Lisp machine; (b) a login in Arbace. Recommended **(a)**, until a network reaches the machine.
- **KU-D6, how much of Alpine stays on the disk.** (a) Nothing in the shown image, and a second image with busybox beside for work; (b) busybox and musl always there; (c) nothing at all. Recommended **(a)**: the first image keeps the claim clean, the second keeps the work easy.
- **KU-D7, how the kernel is changed.** (a) Built inside and booted on our own machine inside, then `kexec`; (b) `kexec` first; (c) modules first, in the road's order. Recommended **(a)**: it needs no new option of the kernel, and its result can be judged.
- **KU-D8, busybox's source.** (a) Fetched and pinned in the demo's store when the C road is wanted; (b) now; (c) never. Recommended **(a)**. It is a download, so asked either way; it would also give the kernel's build its `awk` and `bc` (KERNEL-HOST-SURVEY.md §4).
- **KU-D9, what is counted.** (a) §3.3's three questions for each part, and the kernel's account of bytes extended to the whole image, zeros apart; (b) lines or units in Arbace. Recommended **(a)**: (b) rewards rewriting.
- **KU-D10, where the code lives.** (a) The init, the commands and the images in the demo; into Arbace only what serves any program (a terminal's settings, a netlink reader), each proposed by itself; (b) an Arbace namespace of its own. Recommended **(a)**.

## 7. Not found out

- Whether Arbace starts on one of the demo's kernels. All of §3.1 ran on this host's.
- How little memory it can start with, and how small a program with only the prompt is today.
- Whether our C crop takes busybox, OpenRC or apk whole: no source is here.
- Which calls each of Alpine's programs makes: the imports were read, no trace taken.
- Whether `java.net` works on B4c's kernel, and whether a `native-exe` program with sockets does.
- What a unit's build and the link need inside a guest. The figures here are the host's, under load.
- Sizes of the steps in time: only the kernel line's own surveys give any, and I have none that I could defend.
