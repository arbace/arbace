# The kernel on Arbace's own processor: survey (ksim-1226)

2026-12-25, branch `ksim-1226` from `kernel-next`. The question: x86i (go/arbace/x86i, doc/asm/AMD64.md §10) runs 64-bit user
programs; what does the boot of the demo's minimal Linux 7.3.11 (github.com/arbace/kernel-demo, `plan/k0.config`) ask of a
processor and a machine beyond that, what does each part cost, and in which order is it built? What it brings: a boot on a host
without /dev/kvm (an arm64 one), the same boot every time, the executed set by instruction, and the first difference between a C and a
Rust kernel found by comparing two runs. This is no revival of the parked box: nothing of `arbace.box.*` or `tamago/` is used.

Nothing here holds a text of the kernel's. Sources of meaning: the Intel SDM vol. 2 and 3, the AMD APM vol. 2 and 3, the KVM
interface as Linux documents it (Documentation/virt/kvm/x86/{msr,cpuid}.rst), the 8259A's, 8254's and 16550's data sheets.

*"Not ruled" below* says of a rule or a choice that it was never put to the user by itself. What was built until 2026-12-28 20:31 UTC the user has confirmed as built, in several batches, the whole and not the item; a design that
isn't built, and what was built later, no batch covers.

## 1. What was measured, and how

All on the reference's own image (demo `ref/build-k0.edn`: vmlinux `e2113e39…`, bzImage `4de78354…`) under the demo's kdvmm on this
host (AMD EPYC 7763), 128 MiB, `console=ttyS0`:

- **KVM's trace events of one boot** (a trace instance of its own, this process alone, removed afterwards): every exit, port, model
  register, local APIC access, cpuid and injected interrupt. 13,108 exits.
- **The executed blocks** (the demo's `bin/lib/k3_exec.py`, one boot): 13,481 of 96,578 blocks, 2,674 of 12,246 functions. Their
  instructions, decoded by x86i's decoder: **69,004 addresses, 371 distinct instructions** of LLVM's names.
- **cpuid** as `KVM_GET_SUPPORTED_CPUID` gives it, the APIC's number made 0 as kdvmm makes it: 60 rows.
- **The instructions of a boot**: a performance counter over the whole process gives 1.13 thousand million. That is an upper bound: in
  this nested host the counter does not separate the guest from KVM. The machine's own count, once built (§7), is **20,390,642
  instructions** from the 64-bit entry to the end marker; the first estimate here, 0.2 to 0.3 thousand million, was ten times too high:
  the reference boot's 0.28 s are its 12,400 exits.

## 2. The processor: what the boot uses that x86i lacks

x86i's families cover all the boot's general instructions. **33 executed names have no family**, and the alternatives the kernel
patches in at boot add about a dozen:

| group | instructions | size |
|---|---|---|
| flags | cli sti (252 places), popf with IF and AC, clac stac | small |
| control registers | mov to and from cr0 cr2 cr3 cr4 (14), dr7 (6), clts | small |
| model registers | rdmsr wrmsr; 47 accesses that leave the guest, the others below | middle: a table |
| descriptor tables | lgdt lidt sgdt sidt lldt ltr, mov to and from segment registers, far return | middle |
| bases | swapgs, rd/wr fs/gs base | small |
| exceptions | iretq, int3 through the IDT, the error codes, the interrupt stack table | middle |
| translation | invlpg invpcid, cr3 with a PCID | with paging |
| ports | in out, by immediate and by dx | small |
| the FPU's state | fninit fxsave fxsave64 xsaves xrstors xsavec xsaveopt xgetbv xsetbv | middle |
| time | rdtsc rdtscp (from the machine's clock), pause, hlt, mwait not used | small |
| vectors | pshufb; the kernel hashes its randomness with SSSE3 (blake2s) | small |
| hypercall | vmmcall (none executed in this boot) | small |

- **Paging**: four levels, pages of 4 KiB, 2 MiB and 1 GiB, NX, global pages, PCID, SMEP, SMAP, write protection for the
  supervisor, the accessed and dirty bits written by the walk. The kernel's first tables are filled by its own page-fault
  handler, so faults must be precise from the first thousand instructions on.
- **Exceptions**: #PF (early tables), #BP (the self test), #GP and #UD must be deliverable (the kernel's fixup tables rely on
  them), and interrupts by the local APIC and the 8259A. No nmi, no machine check, no user mode: the minimal kernel finds no init,
  so ring 3 is never entered. The second reference (boot2-1226) needs it: syscall, sysret, the user's page permissions.
- **Model registers met**: EFER, the APIC base, FS/GS bases, STAR LSTAR CSTAR FMASK, PAT, the MTRR's defaults, TSC_DEADLINE,
  SPEC_CTRL, ARCH_CAPABILITIES, TSC_ADJUST, the microcode's level, AMD's PMU (6 counters), VM_CR, XSS, and KVM's own 4b564d00 to 07.
  An unknown one stops the machine, by its number (KED7).
- **Instruction bytes change under way**: alternatives, static calls and jump labels are written over code, through a
  temporary mapping. x86i compares an instruction's bytes at every fetch (queue 315), so this needs no work, and neither does a page
  mapped elsewhere: a stale entry's bytes no longer agree.

## 3. The machine: what kdvmm and KVM give the boot

| device | what the boot does with it | size |
|---|---|---|
| memory | 128 MiB, the four-entry map, the zero page at 0x7000, the command line at 0x20000 | small |
| 16550A at 0x3f8 | 5,537 reads of the line status, 6,348 bytes written; the probe of its interrupt enable register (132 reads, 271 writes) | small, kdvmm's own rules |
| other serial places | 0x2f8, 0x3e8, 0x2e8: read as 0xff | none |
| 8259A pair | 22 interrupts acknowledged by hand: masks, initialisation, end of interrupt | small |
| 8254 | channel 0 periodic (4 writes): 21 ticks at vector 0x30 before the local timer takes over | small |
| local APIC | 60 accesses at 0xfee00000; the timer in TSC-deadline mode (11 deadlines, 10 interrupts at 0xec); LVT0 as ExtINT | middle |
| I/O APIC | not touched (no table announces one) | none |
| 8042 | 33 reads, all ones: "no controller" | none |
| kvm-clock | two pages written by the hypervisor (wall clock, system time), the scale from TSC to nanoseconds | small |
| KVM's end of interrupt | a bit in memory instead of the APIC's register, 11 times | none: the page is taken, the bit never set, so the kernel writes the register, as the interface allows |
| steal time | a page the kernel reads; zero is right | small |
| asynchronous page faults | one interrupt at 0xf3: the host's own paging, not the machine's; never raised here | none |
| cpuid | 251, by the recorded table; xsave's sizes follow XCR0 | small |

**Time is the number of instructions**: one instruction is one TSC cycle at the recorded 2,445.404 MHz; the timers fire between two
instructions at the count they name; `hlt` moves the count to the next event; rdrand and rdseed come from a generator with a fixed
start. Two boots are then equal to the last instruction. Four transcript lines carry the reference host's clock: the class
`:run-variance` (the sched offset) differs by design; the others follow from the frequency handed over by kvm-clock.

## 4. Speed

x86i runs a loop that lives in the decode cache at 50 to 57 million instructions a second (doc/asm/AMD64-SURVEY.md, queue 315).
Translation adds nothing on a hit when the walk's result goes into emu's software TLB. Measured (§7): 20 to 40 million a second, so
**one second for a boot from vmlinux**. An interpreter is enough for this kernel and
its mutants; translated blocks (KE9) matter for Alpine's whole kernel and for the ladder's many boots.

## 5. Decisions (recommended and built so; none ruled)

- **KED1: a mode of x86i, not a second interpreter.** (a) x86i's `CPU` gets a pointer to a supervisor state; nil is the user
  program's machine, unchanged; (b) a machine of its own that copies the families. **(a)**: 371 names are already proved
  against the CPU by x86i-check, and one meaning has one place. The price: a nil test where an exception, a privileged family or a
  segment is met, none in the loads and stores.
- **KED2: paging below emu's TLB.** (a) `emu.AS` gets a hook its misses go to, and an access that no page of bytes answers (a
  device's page); (b) x86i's own loads and stores. **(a)**: every family, vectors and strings included, then translates without a change.
- **KED3: the devices in a package of their own**, `go/arbace/x86m`, which knows no Linux process: memory, ports, interrupt
  controllers, timers, KVM's paravirtual pages, the loader. x86i asks it through an interface.
- **KED4: the entry.** (a) vmlinux's segments at their physical places and the 64-bit entry with an identity map; (b) the bzImage by the
  32-bit protocol. **(a) first**: the transcript is the same, the wrapper's work is saved, and 32-bit code
  is needed by nothing else in this configuration. (b) is KE7: x86i's tables hold 64-bit mode only, and the wrapper is what kasm-1226's
  last part and the whole bzImage's proof need. **Both are built** (§7); an ELF image is entered by (a), a bzImage by (b), or by the
  64-bit protocol with `--entry64`.
- **KED5: cpuid as a file**, the reference host's 60 rows (`test/asm/x86m/cpuid-epyc-7763.txt`), given by path. The kernel chooses its
  alternatives by it, so the same table gives the same code as the reference boot.
- **KED6: interpreted now, translated later** (§4).
- **KED7: an instruction or register outside the model stops the machine by name**, never #UD or #GP silently, unless the reference's
  processor raises it too (its cpuid lacks the feature).
- **KED8: the judge** is the demo's `bin/judge-boot` for the transcript, and for the processor KVM itself: the same image single-stepped
  under KVM, registers compared (KE5). In Arbace's repository only small kernels of our own writing.

## 6. Slices

| slice | what | size |
|---|---|---|
| KE1 | supervisor state, translation, exceptions, segments, model registers; own small kernels as fixtures | 1,200 lines |
| KE2 | the machine and the loader; the boot to the transcript's first line | 700 lines |
| KE3 | the timers, the whole transcript, judged | 300 lines |
| KE4 | the run's records: executed set, a digest of registers every N instructions, two runs compared to the first difference | 300 lines |
| KE5 | the lockstep with KVM's single step | 400 lines |
| KE6 | ring 3 for the second reference: syscall, sysret, user permissions, the serial line's interrupt | 300 lines |
| KE7 | 32-bit code and the bzImage's wrapper | dgen's tables for a second mode; not estimated. **Done** without them (§7) |
| KE8 | Alpine's own configuration, to its user programs' end: a disk, a clock, the x87 | **Done** (§7) |
| KE9 | translated blocks | not estimated |

## 7. As built: KE1 to KE8 (2026-12-25 and 26)

`go/arbace/x86i/{sys,sem_sys}.ae` (the supervisor: 1,760 lines of Go), `go/arbace/x86m` (the machine: 890), `test/asm/x86m-driver` (the driver:
1,210), `emu.AS`'s `Pager` (KED2). `bin/repr-asm x86m light|run|lockstep|compare` and `bin/repr-asm x86m-check`.

**The boots.** Each from vmlinux, on this host, by the demo's own judge (`bin/emulate` there), against the transcripts recorded under KVM:

| kernel | instructions | time | the judge |
|---|---|---|---|
| the minimal one (K0) | 20,390,642 | 1 s | pass: 122 of 129 lines byte for byte, 7 in its classes |
| the second reference (B2), with its first program in ring 3 | 40,584,342 | 2 s | pass: 174 of 189, 15 in its classes |
| the third (B3), a larger program | 131,056,162 | 5 s | all 244 lines but the clock, the stack's random address and the time stamps; its own judge passes it |
| K0 of 7.3.8 with 23 units in Rust | 21,253,179 | 1 s | reaches the end marker; its lines differ from the C kernel's in sizes and addresses alone (by hand) |

The judge's two seeded faults, another configuration and a changed string, fail on this machine as they do under KVM. Every run of an image
is the same, byte for byte: transcript, instruction count, coverage.

**The processor, compared (KE5).** `x86m lockstep` gives KVM the same registers and memory and runs it one instruction at a time beside
x86i: the sixteen registers, RIP and the flags after every step; the XMM registers and MXCSR after an instruction that names them;
the control registers, tables and segments after each exception and each load of one; the whole memory every million instructions and at
the end. Ports, device memory, the board's model registers, cpuid's table and interrupts are x86m's, handed to KVM, so the devices themselves are
judged by the transcripts and not by this. Left out by rule: flags the SDM leaves undefined, the values of rdtsc and rdrand, a difference
in an accessed bit alone. **Two whole boots are equal to their last instruction**: K0's 20,390,642 in six minutes, and B2's 40,584,342, its programs in ring 3
included, in eighteen. What it found while x86i was brought up:

- a `lock` prefix was an instruction of its own, so a fault's saved RIP was one byte late;
- an access across two pages reported the last byte's address, not the first that cannot be read (in emu, so user programs had it too);
- AMD's `sysretq` leaves the privilege bits of SS as STAR has them;
- a write refused by a read-only page marked the page's entry accessed; the kernel, which reads the entry when it copies the page, saw it;
- control registers' reserved bits, segments' privilege and `iretq`'s refusals were not checked.

Three stops of the comparison were its own faults and not x86i's: a breakpoint register passed over after a repeated string instruction (twice; the
likely cause is the resume flag a host interrupt leaves), so it stops at an int3 in KVM's memory; and that int3 overwritten by a kernel that
patches the instruction it is about to run, where the register serves.

**Eight small kernels of our own** (`test/asm/x86m`: traps, paging, state, user, timers; since 2026-12-28 intent, enabled and ring3 too), judged by their own verdicts and by the lockstep, are
`x86m-check`, with controls: a fault injected into x86i, found by the lockstep, a run judged by another's verdict, two programs compared.

*Three faults of the machine's that no comparison of two kernels could show, for both sides had them (2026-12-28; found by a second reader and beside them; each said by this host's processor in the
lockstep).* An instruction that reads a page and writes it (`add` to memory, `lock` forms, `xchg`, `cmpxchg`, `xadd`, `bts`, shifts, by 0 too) asked for an absent page as one to be read: error code 0 for
the processor's 2, so a program's first touch by such an instruction took two faults, and the first of them brought the page of zeros. `iretq` and `lretq` into a code segment of another level (0x13 out
of a kernel's) entered it instead of #GP with the selector. And a code segment that isn't present gave #GP for #NP. `intent.s` and `traps.s` hold them. Beside them, from the same reading: instructions on vector registers
now ask first whether the kernel switched them on (CR0.EM and TS, CR4.OSFXSR and OSXSAVE, XCR0: `enabled.s`), `rdtsc` in a program asks CR4.TSD (`ring3.s`), and a far jump or call through memory of 32 bits
and `cmpccxadd` stop by name, where they had run as a near jump, a near call and a `cmp`. Not there: the alignment check (vector 17; CR0.AM with a program's flag AC), which nothing refuses. **The counts of instructions of every boot that
reaches a program, recorded before that day, are those of the uncured machine: the next run of the same image has others.**

**Two runs compared (KE4).** `x86m compare A B` follows two builds of one program by the functions entered, by name (Rust's mangled names
by their last part), and the bytes sent, interrupts' handlers included. Two builds place, count and inline differently; what follows from that is
left out by rule (the head of `compare.ae` in `go/arbace/twin`, which x86m and a64m share), and what was passed over is listed:

- the time does not follow the instructions here: it moves on at each thing the program asks of the machine (the clock read, a port, a model register),
  so two builds have the same time and their interrupts come at the same place;
- a call that one compiler made part of the caller: no call to that function stands in the caller's code in the other image. Where one stands and
  was never made, the path was not taken, and that is a difference;
- what one of a function's two entries does besides, within that call; a table's walk by a function given its two ends, when the table's length differs;
  the digits of an image's address in a printed line, for which its symbol and offset stand.

The images' sizes are not left out: the sections that end on other pages are named, and a C kernel linked again with its sections filled up to the
Rust image's sizes has no such difference.

*What it said of the Rust kernels.* Before these rules two such runs went apart for good after some 390,000 events. Each kind of difference was
explained by an experiment. With four units in Rust (7.3.11), once the eleven constants of the C image that refer to the ends of its text and data were
given the Rust image's values: the same 855,095 functions entered and bytes sent, in the same order, to the panic's last line. With 23 units
(7.3.8), against the C kernel's own objects linked again with padding (without padding that link gives the reference's sections back): the same
781,085. There an allocation of constant size takes the general entry, with the same cache and the same pointer in all 4,010
allocations, and the table of alternatives has 1,030 entries for 1,040, of the same 115 kinds. **The bounds of this claim:** which functions run and what
is sent, not their arguments, nor what they compute; calls that one compiler inlined are passed over and listed, so an extra call in such a
function would stand in the list and not in the verdict.

**The judge.** `--judge SIGNATURES` compares, for the functions named there, what each call was given, what it returned and what it stored: every byte
outside its own frames that the machine recorded between its entry and its return, as it stands at the return; a store that only one build
makes counts when it changed something. The innermost function that shows a difference is told first. What is the same though the numbers differ, by
rule (the head of `judge.ae` there): an address of the image, by its symbol; an address of a stack; a distance to a place of the image; the digits of an
address in a text; the flags pushf saved, but for the arithmetic ones; a page fault's address, by its page. Counted and not judged: a result that comes from the
bytes of a call in the code; an argument neither build's code reads; a hash of an address, in other code than the units'; a function with more than
32,768 stores.

| kernel | calls judged | bytes stored | differences |
|---|---|---|---|
| four units, 7.3.11 | 10,404 of 13 functions | 1,122 | 0 |
| the same four, B2 (user programs, serial interrupts) | 18,224 of 16 | 2,276 | 0 |
| the same four, B3 (a rehearsal: three of their texts are others there) | 22,844 of 17 | 3,998 | 0 |
| 23 units, 7.3.8 | 64,569 of 163 functions | 514,098 | 0 |

For the last the C kernel also has its tables of options (162) and parameters (75) in the Rust image's order, checked to be the same entries: two
compilers write down a unit's entries in different orders, and the kernel walks them.

*Three limits that the ladder's kernels showed, cured (2026-12-26).* A function whose calls the other compiler made part of the caller at some of their places alone: the n-th
call of the one was judged against the n-th of the other, which stood elsewhere. Now, of the calls made one after another, the one that was given the same is taken, and the
others are passed over and listed. **The bound**: a call too many from a caller where the other build has fewer such places is listed there and is no difference. A
place of the code noted for patching, with its call's distance and the call as data, is known by the function it goes to. And a store counted as one in the 16 KiB before its own, so
that the first bytes of an object behind another program's stack were left out: no matter of a stack used again, as first thought. In return the judge
became stricter: two places in written data whose names both images have are the same by name alone, no more by holding the same bytes. The three kernels (k0 with one unit in Rust, a rehearsal): `kobject`
641 differences of the order and 24 of the judge, now none, 9,925 calls judged; `string_helpers` and `sha256` one each, now none.

*An entry of a table of distances (2026-12-26).* A pointer into the image was known by its symbol or by the bytes it points at. An entry of the table of the places where a fault is awaited has
neither in common: no name, and distances for bytes. It is now known by the places its first two words lead to. B3 with twelve units in Rust: the search in that table was the one difference left
of 23,122 calls judged, now none; in the order two were left, by C's code being 1,408 bytes larger.

*What follows from the code's size (2026-12-26).* The one image's code can be larger than the other's, and nothing can be taken away from it. Two things that a kernel does with that size are now
passed over by rule, where each run's number is its own image's: a loop over the code that makes a call for each so many bytes of it (so many calls as whole blocks between `_stext` and `_etext`, and the same
0 to 2 beside them in both), and the size of a part of the image in KiB in a line printed, with its digits. A call too many in that loop, and a size one too great, are found (two builds of `x86m-pair`). With this B3 is the same altogether: 1,823,859 functions entered and bytes sent.
A third thing follows from where code lies: a function given a place in the code with a page's end within the 7 bytes behind it may ask something besides. Its call is passed over with all that is done in it where the
one run's place has such an end and the other's has not; the same call without such an end is found.

*Two more, from the kernel with 23 units in Rust.* A table that has the same size and other bytes in the two images, as the alternatives when a unit's code writes them down in another order: the walk by a
function given its two ends must make the same calls, each with all that is done in it, as many of each, in any order; what is left over is a difference. (At first the rest of the walk was passed over from the first
difference on. ladder-1226 asked whether a fault in there would be found: it was not.) In the walk over the alternatives, 2,086 calls, 3 are done otherwise: a jump that is put in is written short when a byte reaches its
goal, and 264 of 270 are short in the one image, 261 in the other. As many calls of one function as jumps are short in one image alone are passed over, counted from the two images; one more is a difference.
A table that is longer in one image, whose walk was passed over whole until the same question was asked of it: the calls of the shorter one's walk must be among the longer one's. And a helper's call that is given constants alone, which one compiler works out itself: gcc knows the length of
a string that Rust asks `strlen` for. Both are listed, both have a control. **That kernel** (7.3.11, K0's configuration, all 23 units by one head of c2r but two by the next) against the C kernel, to the panic's
last line: 793,606 functions entered and bytes sent in the same order, and 64,587 calls of 164 functions judged, no difference; of 16 calls with more than 32,768 stores each the stores are not judged.
20 of the 23 units are entered and seen; `hexdump` is not entered, `ctype` has no function, and `map_kernel` runs before anything is watched. 382 functions of the units are never entered by this boot.

*From the kernel with 57 units* (the 23 and 34 of `lib/`): what a function is given as the place of a call. The units' functions stand in another order, so the n-th call to patch is in another function: such a place in the
units' code stands for one of the other image, the call going to the same function, and keeps it, also while the call there is written anew; the same place given for another is a difference. Counted as not judged. A copy that gcc
makes of a function for some callers (`.constprop`, `.isra`, `.part`) has its arguments elsewhere and is not judged by the function's signature, but counted by name. The digits of a printed size are known to the judge too,
in arguments and in bytes left. **That kernel** at K0: 788,045 functions entered and bytes sent in the same order, 86,405 calls of 238 functions judged, no difference; 593 functions with a signature never entered.

*From lots of 28 to 65 units and from Alpine's kernel (2026-12-26).* Five rules, each with its pair in `x86m-pair` and a fault that must still be found. Two calls of one function one after another, from two callers,
the first part of its caller in one image: the walk took them by the function's name alone, so the call left over was the wrong one; now by the caller too, and the first is listed as passed over. That was all of the 12 differences
of a kernel with 37 units of `lib/`; the control is the second call really not made. A constant known only at the start and written into the code at places that a table names (`__start_runtime_...`): the instruction stands at another
offset in each build, and one build can have more such places than the other, so the constant is compared once and every place of an image must have got it; controls: another number at one place, and a place left as it was. A variable that one image alone has, for the other compiler left out what nothing reads (gcc, once all readers have the value in their code): what is stored in it is counted by name and not judged; the control is a number left
in a variable that both have. A place in a table between two marks of the linker's is the same
at the same distance from them, whatever entry stands there: a search by halves in a sorted table meets another entry where the units' functions stand in another order. Counted as not judged; the control is the place one
further. And the end that `--limit` makes is no difference: the answer says how much the other run did after it.
At K0, 7.3.11, to the panic's last line, all the same, no difference of the judge's: 37 units of `lib/` (848,233 functions entered and bytes sent; 22,056 calls of 87 functions judged), 28 units (785,375; 72,795 of 257), 65 units (778,602; 94,851 of 344),
and, with the rules of the next two paragraphs, two kernels with units of `arch/x86/`: lot a (701,067; 76,732 of 326) and lot b (775,186; 74,287 of 363). By those rules the 28 units come to 781,191 and the 65 to 772,017, for what is done in a sort is no longer counted.
Later the same day, by the rules of all the paragraphs below: b-2's 141 units (702,372 entered and sent; 244,479 calls of 501 functions), b-4's 73 (780,355; 73,999 of 365), b-5's 72 (778,034; 74,349 of 371) 180 units (693,591; 100,264 of 519) 382 units (620,098; 276,347 of 908) and, a rehearsal that is not recorded, 521 units (617,364; 280,555 of 1,223). On 27 December 378 units, printed anew (654,504; 91,873 of 948), also not recorded here.
Alpine's kernel with ten units, its first 1,000 million instructions of 2,541: the same, 30,180,578 entered and sent, 164,316 calls of 36 functions judged. What had stood apart there, more calls in the walk over its return sites, were LLVM's jumps with a prefix.

*Static calls, and what is inlined in what is inlined (2026-12-26).* A static call is a place in the code whose target is written into it; a table names the places, each with the pointer it calls by. The kernel sorts the table and walks it.
A function that one compiler makes part of another brings its places along, so the images have another number of them. The sort is passed over with all that is done in it; what is compared is that the entries stand by the pointers' addresses then, and lead to the same pointers. Of the calls made for the
places each image must make one for each of its own, none twice and none left out (but those in code thrown away after the start); at a function's places by one pointer, where both images have as many, the two calls are judged against each other,
and at the others against a call for the same pointer at a place where the same kind of instruction stands; places without one like them in the other image are counted, and what is left there. The calls made for one place one after another belong together. A call or a jump that is
written into the code, or put together in data for a place it is given, is known by the function it goes to. Controls: a place left out, a place that gets another function (a call; a jump on a condition), a table left unsorted.
And a call was taken for part of its caller only when its own caller's code had none in the other image; when that caller is itself part of another, it is now asked of the outer one, unless the other run enters the caller too, by way of a function that is part of another here. The controls: the inner call stands there and is not made, in either case.

*More from the same two kernels.* The same number of a page, whatever each image has there, is the same argument. A place in a caller's frame is named from the arguments, and also by way of a word that leads there; such a word can be left over from an earlier call, in one build alone,
so two places are the same when any of their names is. And of the walk of the table of alternatives, at most so many calls of each function may be done otherwise as one image has entries of a kind that the other has fewer of: when they are put in, the lengths, the first bytes of the two instructions, and whether a jump that is put in can be a short one. The walk of a table of distances to jumps takes a step more for one that a compiler wrote with a prefix, so as many calls of each function may be done otherwise as the shorter table has more of these, counted from the two images. A number that calls raise, when the calls come in
another order in the two, stands otherwise after each, and must have been raised by as much. A function that calls one that sorts is asked for the order that the table was left in, and which entries it marked, not for the bytes; a pointer to the first
entry of a static call's own is known by that call. Where a call or a jump is put together for one place after another, what is left there at the end is the last place's, which is another in each image: when the same stands in the code, only the function it goes to is asked.
Where the same static call is a call in one image and a jump on a condition in the other, what is done for it is compared with the like places by the same pointer, and counted when there are none.
A variable whose fields LLVM made variables of their own (NAME.0, NAME.1) is compared field by field; where in the variable one was is written nowhere, so it is the place at which both images did the same in every call so far, and none left is a difference. Two variables of one name, one taken apart and one not, are told apart by their sizes. Where each of several functions has a variable of the same name
and one compiler gives each a number, they all go by that name. An entry of a table of pages and
an interrupt's gate hold an address in parts: they are the same when it is one thing's and the bits besides are equal. An address in the row of all memory (from
0xffff888000000000 on, without KASLR) that leads to a place of the image is that place's.
A number that a function returns, as far in both images from a place of the image it was given, is that place's address in the memory, and the same. A variable of one number that only ever is what it was at the start or one other number
can be a flag of one byte in LLVM's image: 1 must stand for the same number every time, which is said; that it is the right one is seen only where it is read. **A bound:** an address that the units' own code puts into another slot of a table of 1,024 bytes or more is
counted and not judged, and so is a pointer back to that slot, for a hash of addresses chooses the slot (`kernel/ucount.c`'s table); a wrong slot there is found only by what doesn't find it later. The same holds for such a slot given as an argument, when the call was also given an address of the image that is another in each (`__wake_up_bit`, by the word that is waited for); without one it is judged, and the control is a call given another slot and no such address.
A variable without a size (an empty structure) stands where the next one does, which is another in each image: its address is known by its own name as well. **A bound:** where one image has such a variable at an address, a pointer to it and one to its neighbour cannot be told apart there.
A kernel that has started gives the memory of its start back (`free_initmem`, which first copies from it) and hands it out again, with the gaps between its sections and what is left of `.brk`. From then on the names that the image had there mean nothing: a place is known by how far in it lies, for what is stored there and for
its address. Before, such a store was judged by the section that had been there, or, where nothing had a name, not judged and not told; what is still left at a place without a name is now counted. Controls: a word further in the start's memory, the address of the next word there, a word further behind the last variable.
At B4 (a disk, an init, an ordered halt), the first kernel with Rust, 7 units: the same, 872,903 entered and sent, 1,650 calls of 41 functions judged, with `--hold irq_randomness:32`; those 32 bytes take only the clock, the place that an interrupt came at and its number.
With 15 units and with 19 five more things of the images' own showed, none of them the kernel's: a stack that a process left, given back before the call returned, still holds its frames, so what a stack's own address stored last at a word is not judged, and a
store there by any other address is; the address of an entry of a table whose entries are the compiler's variables, one name and a number each, is held to be the same place of the same table (**a bound:** which entry stands at that place is counted, not judged);
a constant that only the second image writes into its code, because the first one's has none, is counted, and the other way round is a difference; five bytes that look like a call in one image only are compared as bytes; and of two calls of one function, one by a
function that is part of the caller in the other image and one by the caller itself, the one that was given the same stands for the other's (a serial port's three writes, in the same order in both). With these, 19 units: 864,840 entered and sent, 38,399 calls of 159
functions, no difference. Before, each was a difference, and the build `~` of the pairs has a fault of each kind.
What a kernel of 521 Rust units needed besides, most of it where a kernel writes its own code: the page of a program's half that it writes through is another address of the image; a note of a call holds its length, its kind and what stood
there before, which differ where one compiler has a jump on a condition or at a function's end and the other a call, so only the function it leads to is held then, as of the bytes of the call kept as data; a function that decodes a call leaves its
distance, and a pointer behind it, which are held to be that call's; and in the walk of a longer table of alternatives a function that is part of its caller in one image is no call there, and where the calls still differ only which
functions are entered in each counts, not how often, for a loop's rounds follow from the lengths of the instructions at the entry. **A bound:** where the kinds differ, those bytes are counted and not judged.
What is done for a place of a table is compared without what is part of its caller in the other image, as everywhere else. Of the ways to go on where both runs are in what is part of its caller in the other, the one that leaves the fewest judged calls without the other's is taken, not only the shortest;
of two ways as short, the one over calls that the other never makes itself, not over some that it makes at fewer places (`a64m-pair/twice.s`: a function that gcc divided was entered twice, and the walk went one call wrong behind it, to a false difference later);
and where two calls given different things meet there, the nearest given the same: **the bound** is the one said above, a call too many of such a function is listed as passed over and is no difference. Each has its control in `x86m-pair`.
The parts that LLVM makes of a variable can also have C's name alone, `NAME.0`, as a function's own statics have (2026-12-28, not ruled): they are taken for parts where the other image has `NAME` whole and no
`NAME.N`, and where the parts together are no larger than it. No two parts lie in one place: a part that only another's place would explain is told. An empty string has a symbol of its
own in one image (`.Lc2r_str_1`) and is the end of some other in the other's: it is told by its text. `test/asm/x86m-pair/parts.s`: the same, but for six faults, each told by name.

*A fault in each function judged.* `--fault NAME:CALL` changes the lowest bit of what one call of a function returned, or with `:store` of the first byte it left, in the second image's run, and the run goes on
with it. On B3 with twelve units in Rust, one call in the middle of each of the 22 functions judged: the 21 that return something with a wrong result, 9 with a wrong byte left, 30 faults one at a time.
The first time 29 were named by function, call and place, and one was missed: a byte of a pointer to another program's stack, for two addresses of stacks were the same whatever they were. Now it must be
the same stack; an address stored must have the same place within 4 bytes; and one returned must be as far from an argument that points there (a frame's own size differs between builds, so no more can be asked). **What it doesn't say:** of the twelve units seven have code in Rust that this
boot runs and the judge sees (`bsearch`, `cmdline`, `hexdump`, `int_sqrt`, `sort`, `string`, `timerqueue`); `kasprintf` is seen through its part in C; `bust_spinlocks` and `llist` are never entered; `ctype` and
`reciprocal_div` have no function to judge. 35 functions of the units are never entered.

*Controls.* In copies of the four units' Rust (the demo): a length one too great from a string's copy changes no function's order and no line but the clock's, and
the judge names the function, its 45 calls and both numbers; bytes left behind a string's end, the same way, named by place; a command line's option not
split, which the demo's transcript judge is known to pass, named by the argument through which it shows. A fault put on a path the boot does not take is not
found, by any judge that watches a boot. `test/asm/x86m-pair` keeps seventy such faults, fifty-three of which the judge alone finds, in `x86m-check` (nineteen and fifteen when this section was first written).

A line a function (`of NAME: ...`) gives its calls, bytes stored, differences and what was left out: the demo's `bin/compare` makes of them its record, a line a unit.

*Its bounds.* Only what the boot runs: at K0 about two thirds of the units' functions are never entered in both. The demo's `ref/reach.tsv` says which boot enters
which unit: K0 2,618 functions of its 541 C units, B2 4,311, B3 3,626, together 4,683. B2 and B3 boot on the machine and pass the demo's judge (174 of 189 and 230 of 244 lines byte for byte, the
others in their classes). Functions with Rust's own calling convention
have no signature, and one that a compiler inlined has no call; both are seen only through their callers. A pointer into a stack is taken for the same
as any other, and other programs' stacks are left out.

**Two compilers of which one makes no function part of another (`--units`, 2026-12-27).** Arbace's own C compiler (doc/core/KERNEL-NATIVE-SURVEY.md) leaves
nearly every function of the source a function: K0 from it has 40,986 function bodies, gcc's 12,254. The walk above takes a call that one build alone makes
for an exception, and here it is the rule. So `go/arbace/twin/nest.ae` compares the two runs as trees of calls:

- *Fixed points.* A compiler can only make part of its caller what it sees, so within a unit. A call from one unit into another, and a byte sent, is one event
  in both runs, in one order. `--units A,B` says of which unit each function is (the demo's `bin/lib/units_of.py`, from the objects' symbol tables).
- *The rest by its caller.* A call within a unit that the second run alone makes is taken for one that the first compiler made part of the caller; what
  that one calls is asked of the function that stands for the caller. Every other call stands for one, made by the function that stands for its caller.
- What stands for one is judged by the judge above, with all its rules. A call that the second alone has is counted by its name and by nothing else.
- `--ways NAMES`: functions that the source chooses by `__builtin_constant_p`, which our compiler answers for written numbers alone; a call of one may stand in one run alone,
  and is counted. What it gave is seen in what its caller does with it. `--walks NAMES`: a walk of a table that the two images have with other contents (what the compilers' own
  code asked for: alternatives) is passed over whole, and counted; so is one of a table that is empty in one image. Of static calls each image has as many places as its compiler made copies of the callers. What is done for a place is then passed over in both, and what
  the places of one pointer were given, one after another, must be the same.

*What it never sees*: a function that the boot does not enter; what a function reads; what stays in a frame; a call within a unit that ours makes too often or
not at all, when the function called enters no other unit and stores nothing outside: it is taken for one that gcc folded; what is passed over, above.

*What it said.* native-5 is K0 with all 541 units of 64-bit C compiled by our own compiler, native-6 the next one, in which objtool sees the static calls, each linked again as long as gcc's, which is linked again as
long as ours. Three numbers, which are not one another's:

| | native-5 | native-6 |
|---|---|---|
| events of gcc's run that stand for one of ours, in order | 811,240 of 876,375 | 827,913 of 893,047 |
| of these, calls between units and bytes sent | 258,320 | 259,063 |
| differences in order | 0 | 0 |
| calls judged by arguments, result and what they stored | 346,769 of 1,582 functions, 24,186,801 bytes | 349,029 of 1,582 functions, 24,217,435 bytes |
| differences there | 27 | 7 |
| calls of ours alone, counted by name | 4,034,071 of 3,050 functions | 3,916,813 of 2,854 functions |

The rest of gcc's events lie in what is passed over (`apply_alternatives`: its table has 1,039 entries, ours 534; in native-6 the static calls' places), or are helpers of the compilers' own. The differences have two causes:

- *Fewer places to patch.* What the kernel counts of its own patching differs. native-5's table of static calls was empty: our code loaded the trampoline's address and called by a register, and objtool finds a call
  only where it is direct. The comparison found that departure; no line of the log shows it. native-6 has 91 places for the 50 pointers of gcc's 208, and what they are given is the same; the three
  differences left are one counter, raised by 24 in gcc's and by 6 in ours in one call: three times for each place and for the trampoline, which the judge asks since 2026-12-27 (§8,
  "What two compilers' builds of an arm64 kernel needed besides"; this pair was not run again).
- *One store of the breakpoint's self-test* into the stack of what it interrupted, seen from four functions, eight bytes further in gcc's: the processor aligns that stack to 16, and the interrupted frames
  have other sizes.

*native-7 (2026-12-28)*: our compiler now makes static functions part of their callers too, though not the same ones as gcc: K0 has 17,484 function bodies, gcc's 12,254. The walk by trees needed nothing new for that. A call within a
unit that either run has alone is counted, and what it calls is asked of its caller. 730,855 of gcc's 870,469 events stand for one of ours, in order, 257,408 of them between units or bytes sent; 0 differences in order.
345,577 calls of 1,581 functions judged, 25,088,469 bytes, 4 differences: the store of the breakpoint's self-test again, seen from the same four functions. Ours alone has 1,008,288 calls of 1,001 functions, a quarter of native-6's.
Our run takes 95,286,216 instructions, gcc's 18,277,861. The counter of patched places is counted, not told, by the rule for it in §8.
The control: the same kernel with one branch of `lib/sort.c`'s `__sort_r` turned departs at the second call of the sort, inside `__sort_r`, after 337 events the same.

*Faults in one object of ours.* Sixteen places drawn from a seed in functions that both runs enter, one instruction's number changed or one condition turned round, the object made again
and native-5 linked with it (the demo's plan/COMPARE.md has the list; the same link with nothing changed gives the same 27 and the same log):

| of sixteen | the comparison | the boot's log alone |
|---|---|---|
| 2 stand on a way the boot does not take | nothing | nothing |
| 2 write a number that is overwritten before anything reads it | nothing | nothing |
| 12 change what the kernel does | 12 found, the function named or the caller through which it shows | 4 |

Three of the twelve are reads of the wrong field: they are found because what was read reached a result or a store. One whose value only chose between two ways with the same outcome would not
be. So this is no measure for other faults: of six that ladder had picked because a boot misses them, the comparison found one.

*Reads (not built).* A judged call's reads could be compared like its stores, by the object they lie in, told and not judged. native-5's boot reads 4.7 million times
through a register or a name (and 27 million times from its own frames, which are left out), so the record costs less than that of the stores. Two builds do not read alike:
ours reads a value again that gcc keeps in a register, and gcc reads a whole word where ours reads a byte. So only the set of objects can be held against each other: a named
one by its symbol, one that an argument leads to by its place in it. What both name and one alone reads would be told by function.

`test/asm/x86m-pair/nest.s` is a program of our own for this, one build with functions folded and one without; the two are the same, and nine faults and what each of the two options is for are told by name, in `x86m-check`.
The time: a kernel that asks the machine for nothing is moved along after 2^26 instructions (2^24 before: our compiler's code needs some eight times as many in all, and three such moves put its clock ahead of gcc's); on arm64 too.

*A program that waits by its own work (2026-12-27; a64i's rule, by ksim64).* A user's program is the same in both runs, what the kernel does for each of its calls is not. So a program that calls the kernel until a
timer has come was moved along at another place in each build. Now the program's own instructions are counted from the last thing asked of the machine, each of its system calls as 600, and after 2^20 of them the time goes to the next
timer, at that very instruction. The kernel's 2^26 count from the last thing asked or the last entry from the program. `test/asm/x86m-pair/waits.s` is a program of our own for it, whose calls take some 600 instructions more in one build:
both end after the same number of calls, and with one instruction more in the program's loop they don't (before, neither came to its end within 100 million instructions).

*What passed by less than could be asked for (2026-12-28; the rules are built, not ruled).* A second reader wrote eighteen pairs of small programs, each with a real fault, of which every one came out
with "0 differences". So first all that passes so is counted and told, each line beginning "not judged", and then the way is made narrower:

- *A pointer to another thing that begins alike.* Two addresses with different names counted as the same when the same string, or the same 16 bytes, stood there. Now a name that both images give to one
  thing decides alone, with the distance into it, and so do two different names of any other kind. What stands there says something only where a side has no name, or one that a compiler or c2r numbered;
  strings are compared to their end, 4,096 bytes at most, and an empty one of c2r's counts only at its beginning. Still let pass, and counted with the names: the same string, an empty one, the first 16
  bytes, for things without a name; and one name that several things have, though other bytes stand there.
- *Keys (`--units`).* What each jump label and static call was given is compared also where one run gave it nothing, if both images have a place for it. And what a judged function leaves at a label's place
  is compared: a jump, whichever width the distance asks for (`nest.s`, s), none, or another byte.
- *A table's walk (`--units`).* A walk from one linker's mark to another was passed over as soon as the table's bytes differed, which moved code alone brings about. Now the entries are read by the names of
  what they lead to; where these are the same in the same order, the walk is followed as any other call. One that is still passed over says what was done in it, in each run.
- *A call that returns in neither run* counts as entered, not as judged: what it was given is compared, what it stored isn't.
- *Registers that nobody gave.* A function was passed over, with all it calls, when its first argument's register held a table's mark or a label's place. Now it must have such an argument, by its type,
  or by its code, which reads that register.
- *A call that one run alone makes (`--units`)*, though as many calls of it stand in the code of its caller in the other: no compiler is known to have folded it, so it is told apart from those that one did.

- *What one image alone has (`test/asm/x86m-pair/lone.s`).* Where a call left something in one variable that only the first image has and in one that only the second has, their bytes are held together. The
  same bytes are told and let pass; other bytes are only told, for no name says that the two are one variable. A question that one run alone asks of a helper that only reads was told before and passed;
  it is a row now. And a function that counts as part of its caller must be of the caller's unit, or it is a difference: for the trees that was so, for the path it needs the lists too (`--path --units A,B`).
  Without lists the path's comparison says once that it can't know. Limits: which helpers a run asks is not told for the trees, where compilers write out too many of them; and of two variables in each
  image nothing is held together.

- *A question of constants.* A helper's call that is given addresses of constants alone is passed over where the other run stands elsewhere, for a compiler can work it out. It was passed over too where the
  other made the same call a moment later, behind something that is part of its caller here; then the questions behind it met the wrong ones, or none: in a kernel with 773 units in Rust five times "another
  order" in the search of sysctl's tables, and in `lone.s` (g) a wrong argument of strlen that nothing told. Now it waits for its like, at most 16 calls ahead.

- *A sort.* A call that sorts a table of the image's own addresses (it is given where the table begins, how many entries and how long one is) compares and swaps as the entries stood before, which is each image's own.
  Its events are passed over, by path and by trees; the bytes of the table alone are taken out of what it stores, and every other byte is judged. Two things are held: the entries are the same ones as before the sort, in
  each image, as they are or by where their distances lead (so an entry that is changed on the way is seen though its thing's name stays); and they lead to the same things in both, in one order or each in the order of its own
  addresses. `order.s`: another order, another thing, a changed entry, a store beside the table, each by path and by trees. Before, the trees passed the sort over and never looked at the table.
- *A physical address* that is written to a register is named by the thing of the image's or of a processor's own that stands there (`unsaid.s`, l to n: the same variable elsewhere; another one; another bit below).
- *A name that several things have* (`attr` in each of many units) decided before, and was told where other bytes stood. Now the thing's words decide, those that lead somewhere by the text or the name there; it is told when they
  aren't the same. A function's code can't be asked so: of as many functions of a name in both images, it is the one at the same place among them. A compiler that orders a unit's functions otherwise makes a wrong one of that name
  pass there. `named.s`: r, the other thing; s, the other function.
- *A place in a caller's frame* (2026-12-29, not ruled by the user; `twin/prove.ae`, `frames.s`). Each compiler lays its frames out otherwise, so the address of such a place says nothing, and the memory doesn't say which variable is meant,
  either: another can hold the same bytes, two can share a slot one after the other, one can be in a register alone. A first rule that judged them by what the calls read there passed eleven planted programs with a real difference each,
  found by a second reader the same day. So every such pointer is told, and what the two calls did there, from it on, as far as the thing reaches (`p40` in the signatures: 40 bytes; where it isn't said, up to the next
  place that the call was given) and 256 bytes at most, only sorts the rows:
  `other bytes in a frame`: they read other bytes, or an address in one run alone, or of another thing; the first is shown (a wrong variable, or what a structure's copy takes along unset). `another place of a frame`: the place went with
  another one before, under the same caller (a wrong variable, or a slot shared). `filled in a frame`: a call stored there what was read afterwards. `same bytes in a frame`: every byte that either read was the same in both.
  `unread in a frame`: nobody was seen to read there or what was left there; another processor's reads aren't seen. `into a frame`: nothing of that is known: a result, a word in the memory, another program's stack, an address there that leads
  into a stack itself, or a load or a store beside all things given, for it can have come there from the ones around (a structure around the one that was given). A row of these isn't a judgement, and a line of `--known` for them says that no more than this was asked.
  Three things have no row: an argument that is an earlier one once more, in both; the very place that a caller was given itself, by the same argument in both (either has its own row); and what the processor pushed at an interrupt, by its
  distance to the interrupted program's stack pointer. A place behind one that a caller was given had none either for some hours: another variable can lie there, and its address can come from the memory (A). That another call names the same
  pair of places says nothing any more: two variables in one slot pass so. Nor that two arguments lie as far from each other in both (x).
  *One silence is left, and known* (found by a second reader): a function calls itself, and one build has the inner call as a part of the outer. Then the outer call of the one is laid beside the inner of the other, and a wrong variable can
  pass as "the very place". The cure, not made: a caller counts only where its two calls were judged as a pair.
  Loads are seen by the emulator's own table of pages: a page of a stack lacks the bit by which a load goes the short way, so other pages cost nothing (`AS.Watch`). a64m has it not yet, and there all are `into a frame`.
  What would judge them is a list of each frame's variables by place and time, which a compiler writes with its debugging information; neither image has it.
- *Things of one name by their sort.* The first place of a static call is that call's own by its key, once in each table (`frames.s`, o). Of several variables of a name (`param`) the only one that can be written to is the
  same in both, and the only one that can't be (q). A linker's `.rodata` counts as what can't, whatever its flag says. A string that stands in what can be written has a row of its own (r).
- *A function called or not by what a compiler knows* (`--ways`), beside `--path` with `--units`: a call of one that one run alone makes, in a function of another unit, is a row, `chosen`, and no difference (`lone.s`, d).
- *A caller that is part of another function* (`lone.s`, h): what it calls, of another unit, is called from that function in the other run, and was a difference beside `--path` with `--units`, in a right build too. Where the callee is called as
  often in both, counted over the run by the nearest function around each call that both enter, it is a row, `called in a part`: neither the order (l) nor each entry by itself (m) is held. One call too few is a difference (i, k).
- *Names for what had one line*: calls that store more than is compared (`stores`), bytes in a sleeper's callers' frames that others left (`without a name`), and bytes put back at another place of a variable, which made no row at all.
- *What still passes without a row.* An address that is the same number in both images and names another thing in each: numbers that agree are not asked for names. In the kernel with 541 units (native-19b)
  24 such addresses were stored or given, 16 at the beginning of the constants (a `__func__` and the mark `__pi___start_rodata`), 8 where `set_reset_devices` stands in one
  image and `init_setup` in the other; in Alpine's with 2,229 units, up to 900 million instructions, none. And with `--limit` a second run that ends inside its `strchr` for the first's `strstr` is told as one difference that isn't there (`nest.s`, a and b with
  3,330 to 3,370 instructions): loud, so nothing is hidden.

*A status of its own.* A comparison ends with 0 when nothing differs and nothing was only told, 1 when something differs, 2 when it couldn't be made, 4 when the two were lost on the way, and 3 when nothing differs but something was only told
and nobody has said that this is known. Each such thing is a row, KIND|NAME (`twin/known.ae`): the names above, and every line of the output that begins "not judged" or says that a run was cut off or that the two
asked other things of the machine, by its words. `--known FILE` holds the rows that are known, each with its reason; a line without one is an error, and a line that no row has is told. How often a row
comes is printed, not compared: a row that is known hides one more of the same name. What `--ignore`, `--apiece` and `--ways` name makes no row, for the caller has said it.

**A long run says how far it is, and gives up before the system ends it.** A judged run of a distribution's kernel takes an hour or more, and one that is killed for its memory or its time
has said nothing. `--state FILE` adds a line to the file every two minutes: of each machine the instructions, the calls kept, what is open, and the program's own memory; then the calls
compared and the differences so far. `--most MIB` ends the machines at two thirds of so much memory, as the limit would, and the comparison at the whole; with either of the two, SIGTERM (what
`timeout` sends) ends the machines so, or the comparison. What was compared until then is told as ever, and the status is 4, whatever was found.

Two runs that differ too often, or don't come together again, are followed no further. Such a comparison judges few calls and so finds little: it ends with status 4, whatever it found, and every comparison says how many of the judge's
calls in each run were judged, passed over and not reached.

A comparison made before 28 December 2026, 11:12 UTC, has none of these lines: its "0 differences" doesn't say how much rests on them. `test/asm/x86m-pair/told.s`, `named.s` (builds m to q)
and `nest.s` (o) hold the rules.

*Several names at one address.* A function's name goes before a mark's, a symbol without a kind and a size, even where the mark is global and the function is not: the linker script's end of one section stood in one image where a function of the next
began, and the two runs entered "other" functions there (ladder, in a kernel of 541 units in Rust; `waits.s` has such a mark).

`run --executed FILE` gives every instruction executed and how often; of the 13,481 blocks a boot under
KVM runs, 13,201 are run here, and the rest are the 32-bit entry, the host's asynchronous page faults and more ticks of the timer (the boot
under KVM lasts 0.35 s, here 8 ms of the machine's time).

**On an arm64 host** (Linux, 2026-12-26; run there, as reported): `x86m-check` 5 of 5 by verdict, the lockstep refused by name, and K0 boots to its last
line in 1.7 s with the x86-64 host's transcript byte for byte (sha256 52a2a582bad206b4…, 6,343 bytes). Its count of 20,447,232 instructions was
`--until`'s, which looked every 65,536; it now stops at the instruction that ends the line, 20,390,642.

**32-bit code and the bzImage (KE7; the way chosen is not ruled).** A bzImage is loaded as a boot loader does it, its own setup header in the
zero page, and entered in 32-bit protected mode with paging off, as the demo's kdvmm enters it. The decoder's tables stay those of 64-bit
mode: a front (`x86i/mode32.ae`) spells a 32-bit instruction with an address size of 32 bits, respells what the same bytes mean otherwise there
(`inc` and `dec` of one byte, a displacement without a base) and gives the stack's words, the calls, the returns and the tables' operands
routines of their own. The alternative, a second set of tables, would double 2.7 MB of tables for the first page of a wrapper. The way
into long mode is the processor's: PAE, EFER.LME, CR0.PG, then a far return.

- K0's bzImage is equal to this host's processor after each of its first 3,000,000 instructions (the 32-bit entry, the wrapper's move of itself,
  the start of the unpacking), and from the 460,500,000th to the 463,500,000th (the wrapper's end, its jump into the kernel and what follows), the
  memory compared every 500,000. The 457 million between, the unpacking's loops, were run on x86i alone.
- K0, B2 and B3 boot from the bzImages of their records, untouched, to the demo's judge's pass, with as many lines byte for byte as from vmlinux: 481.6, 530.4 and
  238.0 million instructions, 16 to 32 s; from vmlinux K0 takes 20.4 and B3 131.1 million, the rest is the unpacking. By the 64-bit entry K0's transcript differs from vmlinux's in one line,
  the clock's offset, which counts the time since the start.
- `test/asm/x86m/mode32.s` is the check's small kernel: 32-bit code entered from long mode, an exception taken from it, long mode left and entered again;
  6,955 instructions, equal to the processor. Before, the machine refused it at its first far return.
- The lockstep itself had three faults, found here: a breakpoint in a page that a string instruction reads was copied with it, the trap
  flag was cleared in a pushed word of eight bytes only, and a register in the last page of the addresses made it walk without end.

**Alpine's own configuration (KE8; nothing here is ruled).** The kernel is our own build of Alpine's linux-virt 7.3.11 by its configuration; nothing
of it is in this repository. It needed four things more:

- *The x87*, for a long double: a program of 64-bit C computes in it, and its printf and strtod set the control word. `x86i/x87.ae` does its arithmetic in words of 64
  bits: the three precisions, the four roundings, the six exceptions' flags, the condition codes, the stack's faults, the state byte for byte. The rules are those of the
  assembler's meaning table (doc/core/SPEC.md §46.4), which the processor had judged. The crops' long double (`go/arbace/crt`'s) was not extended: it
  has no precision control, no denormal flag, no C1 and no stack, and every crop's key would have moved.
  **`x86m x87`** holds it to the processor: the same few instructions on both machines restore a drawn state, do the instruction and store all of it,
  and what they leave is compared byte for byte. **401 instructions, 20,000 cases each from the seed 20261226,
  8,020,000 in all, none differs** (`x86m x87 --cases 20000`, 70 s; `x86m-check` does 500 of each). 163 encodings of these opcodes are no instruction, and twelve
  instructions are refused by name. The control, one bit of one square root changed, is found.
- *The model registers* of the machine check (32 banks), of the memory's types and four of AMD's, with KVM's values; `test/asm/x86m/model.s` has KVM
  answer them itself in the lockstep, which showed that a bank's control register begins as 0.
- *A disk and a clock*: the demo's virtio block device (its commit 29482ed) and its CMOS clock, which stands still (5b14bac), taken over; `--disk FILE`, `--disk-out FILE`
  and `--rtc`; `compare` gives each image a disk of its own. This package is meant as the disk's source from here on (the demo's file has since got two more of virtio's features, 2c14a68, not taken over yet). The disk is not in the lockstep, whose processor has a memory of its own.
- *Nine features hidden* (`test/asm/x86m/cpuid-epyc-7763-sse.txt`): AVX and what lies in its registers, AES, SHA and the carry-less product, which x86i has no
  meaning for under a kernel. The reference under KVM is given the same rows. The one instruction then missing was `palignr`.

**It boots to its halt** (the demo's `bin/emulate-alpine`, `results/alpine/`, 2026-12-26): from the bzImage's 32-bit entry, unpacked, moved by its random base, a small archive of
Alpine's busybox that loads three modules, the disk mounted, OpenRC through its runlevels and its shutdown. 2,540,673,028 instructions, four minutes; two runs give the
same transcript and the same disk, byte for byte, and e2fsck finds the disk clean. Against the same under KVM, by the demo's judge: 214 lines of the kernel and 72 of the
programs are the same in the same order; three lines that threads of the kernel print beside the boot are the same and stand elsewhere, and two lines have a number of the
clock. Seven boots under KVM differ from one another in just this. **Its bound**: the transcript is compared, not each instruction; the lockstep covers the two small
kernels and not this boot. It is no step of the gate: it is run by hand.

**Two builds of it compared (2026-12-26).** `x86m compare` takes this kernel too: a boot from vmlinux to the halt is 1,907,879,619 instructions and 76,303,502 functions entered and bytes sent.
An event is 24 bytes, and with `--spill DIR` the events and the calls judged go to files without a name, so that the system may write them out; `--together` runs the two at the same time, seven
minutes for both and the walk. What was shown, with the demo's `bin/compare` and its reference `alp`:

- the C kernel linked again from the build's own objects has the build's 42 sections with contents, byte for byte, and its whole boot is the same as the build's: 72,570,120 functions entered and bytes
  sent, in the same order. The two images are alike, so this says that the boot repeats and that the comparison holds one of this length, no more;
- a kernel linked with 64 bytes put before its code, its constants, its data and the two of its start, so that nearly everything has another address: over the first 100 million instructions the
  same order, and 557,311 calls of 22 functions judged, no difference. Over the first thousand million (260 s, 6.2 GiB at the most with the files' pages): 1,573,181 calls of 81 functions judged, no
  difference; in the order 40,268,303 the same and 6 differences. The five printed are one thing: a function that looks at the 7 bytes behind a return in the code asks once more when a page ends among them, and the 64
  bytes moved some returns over such an end. That is a rule since (below). **The whole boot of this pair is not shown.** No kernel with a unit in Rust was compared in this configuration.

That second pair found a fault of the demo's link: the C kernel had the other image's table of symbols with that image's addresses, so it found wrong names for its own, those of the system calls among
them. It now has the other's names, in the other's order, at its own addresses. B3 and B4 have such a table too; K0 and B2, on which the units were judged, have none.

**What is not there**, each refused by name: in 32-bit code a segment that does not begin at 0, 16-bit addresses, stack words of 16 bits, `pusha`,
`les`, far calls and jumps by their immediate forms, the decimal instructions and an exception before long mode; 32-bit paging, 16-bit code and
real mode; 32-bit programs of a user; hardware breakpoints and single-stepping, CR8, CET,
protection keys, LA57, performance counters beyond their registers, more than one processor, the I/O APIC, PCI, receiving on the serial line, an x87
exception that is not masked, its transcendental and decimal instructions, `fnsave` and `frstor`. `invlpg` empties the whole software TLB. A mode with no PV end of interrupt and no asynchronous page fault is
a difference from KVM, by design.

**Next** (`x86m-check` is a step of the gate's full tier since; it needs /dev/kvm for its second half and says so without): the lockstep over B3;
KE9, translated blocks: the boot of Alpine's kernel takes four minutes.

## 8. The second architecture: an arm64 kernel (ksim64-1226, 2026-12-26)

The question again, for a64i (go/arbace/a64i, doc/asm/ARM64-SURVEY.md): what does an arm64 Linux need of a processor and a machine from its entry to its first
program, and what of it is built? The first kernel in view is Alpine's linux-virt 7.3.11, which QEMU's `virt` machine boots here for reference; this host
has no KVM for arm64. **Sources of meaning**: the Arm ARM (DDI 0487), the GICv2's architecture (IHI 0048), the PL011's manual (DDI 0183), PSCI (DEN 0022), the SMC
calling convention (DEN 0028), the devicetree specification, Linux's documentation of its arm64 boot protocol, and QEMU's *outputs* alone: the device tree it hands over, its logs
(`-d int`, `-d cpu`) and transcripts. Nothing was taken from QEMU's or Linux's sources.

### 8.1 What the kernel asks for

| part | what is needed | here |
|---|---|---|
| entry | the Image's 64-byte header (text offset, size, flags), loaded at a 2 MiB boundary; x0 the device tree, x1 to x3 zero; translation off, interrupts masked | an Image so, an ELF file at its entry |
| exception levels | EL1 and EL0, 64-bit. A kernel entered at EL1 never asks for EL2 | EL2 and EL3 do not exist: `hvc` is the machine's PSCI, `smc` is undefined, a return to them or to 32-bit code stops by name |
| processor state | SP_EL0 and SP_EL1 by SPSel, DAIF, NZCV, PAN, SSBS, DIT; ELR, SPSR, ESR, FAR, VBAR | all; UAO, single stepping and tags are not shown |
| translation | 4 KiB pages, both halves (TTBR0, TTBR1) of 25 to 48 bits, blocks of 1 GiB and 2 MiB, the tables' own limits (APTable, PXNTable, UXNTable), the access flag and write protection by faults, UXN, PXN, WXN, the top byte ignored where TCR says so, ASIDs of 16 bits | all. 16 and 64 KiB pages, 52 bits, and the flags written by hardware (HAFDBS) are not shown by the ID registers, and stop by name when TCR asks |
| PAN | the kernel may not touch a page the user may; `ldtr` and `sttr` go as the user | the two loads and stores. PAN itself is written but stays behind the table of ID registers, which has it not (a Cortex-A53 has none): **no program has tried it** |
| exceptions | the sixteen vectors, the syndrome of each: SVC, BRK, undefined, the aborts with level, direction and address, alignment of PC and SP, the FP unit's trap (CPACR), what EL0 may not do (SCTLR's UCI, UCT, UMA, DZE, nTWI) | all of these; no SError is ever raised |
| TLB and caches | `tlbi` in some twenty forms, `dc`, `ic`, `isb`, `dsb` | every `tlbi` empties the software TLB; cache maintenance does nothing but fault where its address does not translate; `dc zva` writes. Instructions are compared with their bytes at each fetch, as a64i does |
| `at` | the kernel asks for a translation to tell a spurious fault | `at s1e1r, s1e1w, s1e0r, s1e0w` into PAR_EL1 |
| time | the generic timer: CNTVCT, CNTFRQ, the virtual timer (interrupt 27) and the physical one (30), CNTKCTL | both; time is the count of instructions (KED7's reason holds) |
| interrupts | a GIC. The configuration has v2, v3 and v5; v2 is the smallest: two pages of registers, no system registers | GICv2 with one processor or two: 288 interrupts, priorities, levels, software interrupts; one group |
| console | a PL011, by polling for the kernel's lines, by its transmit interrupt for a program's | its registers, its ID, both interrupts; what is sent leaves at once |
| the date | a PL031, read once | its counter from `--clock` on, by the count of instructions |
| firmware | PSCI by `hvc`: version, features, SYSTEM_OFF, SYSTEM_RESET; the SMC convention's version and its questions about workarounds | PSCI's; the convention's version is "not supported", which a kernel reads as 1.0 without workarounds, as the reference has it; so is any other function |
| the machine's description | a device tree: memory, one processor or two, psci, timer, gic, clock, serial line, date, the command line, the initial disk, a seed for the random source where one is given | written by the machine, at QEMU `virt`'s addresses, so that one small kernel runs on both |
| the processor's description | some forty ID registers | a table by path (KED5): `test/asm/a64m/idregs-cortex-a53.txt`, the values QEMU's Cortex-A53 shows to a kernel of ours (`idregs.s`) without what a64i has not: 32-bit programs, big-endian data, 64 KiB pages, performance counters |

| debugging a program | `ptrace`'s single step, breakpoints and watchpoints: MDSCR, the state's SS, DBGBVR and the rest | software step, breakpoints, watchpoints of a program at EL0. A linked breakpoint and the kernel's own debugging (KDE) stop by name |
| what the processor has not | an instruction of an extension the ID registers do not name is undefined | a64i's extensions are held against the table (`sys_features.ae`); a word a64i does not know is undefined to a program and told at the run's end, and stops the machine in the kernel |

**What is left out, each stopping by its name**: EL2, 32-bit programs, performance counters,
SVE, SME, pointer authentication, branch targets, memory tags, GICv3 with its LPIs and message interrupts, PCI, GPIO, a third processor (a second is below), an address where nothing is.
An unknown system register stops the machine at EL1 by its encoding and its place; at EL0 it is the processor's undefined instruction, which the kernel handles.

### 8.2 Decisions (recommended and built so; none ruled)

- **KEA1: beside a64i, not in it.** `CPU` gets one pointer; the supervisor's step is its own function (`sys.ae`), which decodes the instructions a user program has not
  (`sem_sys.ae`), and calls a64i's `exec` for all others. a64i's step, fetch, loads and stores do not change, so user programs keep their speed.
- **KEA2: a software TLB for each view.** Three address spaces of emu over the same memory: EL0's, EL1's, and EL1's under PAN. A change of level or of PAN chooses one
  and empties nothing, and an unprivileged load at EL1 is a load through EL0's. x86i empties its TLB there.
- **KEA3: the second opinion is QEMU's Cortex-A53**, by hand and never in a check: the small kernels' transcripts, and its log of the registers before each instruction (`-d cpu` with one
  instruction a block) against ours (`a64m follow`). The lockstep under KVM belongs to an arm64 host with KVM and is not built.
- **KEA4: the machine is `go/arbace/a64m`**, with addresses and interrupts as QEMU `virt` has them, which its device tree states.
  Its devices, the tree and the loader are a package of their own since 31 December 2026, `go/arbace/a64m/board`, which knows no processor: memory as bytes, a clock and
  what the firmware does to a processor as functions, all under one lock of the caller's. a64i's processor stands on it in a64m; another monitor may put its own there.
- **KEA5: time**: one instruction is a nanosecond, the counter runs at 62.5 MHz (QEMU's for this processor), one tick for 16 instructions; `wfi` moves the time on to the next timer.

### 8.3 As built (2026-12-26)

Sizes: the processor's side about 1,300 lines of Go, the machine 750, the driver 600, as forms. A user program's path in a64i is untouched (`a64i-check --essential`: 113 of 113 programs
both ways, forms 113 of 113).

**The small kernels** (`test/asm/a64m/`, `bin/repr-asm a64m-check`): twenty-one, each a question with its verdict in its head, and twenty-two faults of the machine's, each told by its kernel; the check holds the twenty-two by name, so that one missing from the list, or beside a kernel whose own run was wrong, is a failure.

| kernel | asks | against QEMU 11.1.4's Cortex-A53 |
|---|---|---|
| idregs | what the processor says it is | equal but for the three registers narrowed on purpose |
| traps | exceptions at EL1: vector, syndrome, state, return | console and registers before each instruction equal |
| paging | each refused access by level, direction, address; blocks, table limits, two pages, `at`, unprivileged loads | equal (22,641) |
| user | a program's calls, what it may not do, its pages | equal but for one syndrome, below (21,488) |
| timers | GICv2 and both timers: masks, priorities, nesting, software interrupts, the serial line's | equal (6,541) |
| code | code made, patched, seen through two addresses, over a page's end | equal (3,974) |
| debug | software step, breakpoints, watchpoints | console equal, and the registers but for FAR where the manual leaves it unknown |
| cost | what a refused instruction takes of the time, by kind | equal (90,901) |
| manual | where QEMU is no judge | the manual's verdict |
| aligned | accesses that aren't aligned, with translation off, to a device's page, to memory and with SCTLR_EL1.A: loads, stores, pairs, vectors, exclusives, `dc zva` | equal but for three kinds of line, below |
| tagged | a branch to a tagged address, and what the program counter, the link and ELR hold then | equal |
| undefined | instructions of extensions the processor has not; `dc ivac` to a page that is read only | equal but for `dc ivac` |
| owed | what a kernel leaves out and one memory lets pass, below | not asked: QEMU says nothing of it |
| unknown | memory and registers a reset leaves unknown; store-exclusives that fail for nothing | not asked: this machine's own options |
| echo | the serial line receives, by polling: a typed line, the buffer's flags, when the interrupts rise and go, the levels | not asked: the manual's verdict, below |
| typed | the same by interrupt, the kernel asleep in `wfi`, or busy when it comes | not asked: the manual's verdict |
| slots | the device tree's nodes of virtio-mmio devices, each one's registers and its interrupt | not asked: devices of the check's own |
| tree | the device tree walked: where the memory is, the seed; the memory's first and last bytes | not asked: the devicetree specification's verdict |
| bytes | the distributor's registers of a byte an interrupt, stored and loaded at each of a word's four places; who gets an interrupt so aimed | not asked: the manual's verdict |
| reborn | a processor switched off inside an interrupt's handler and on again: its interface as a reset leaves it; a shared interrupt aimed at the one and the other | not asked: the manual's verdict, from memory |

**What each processor has of the interrupt controller** (1 January 2027). CPU_ON leaves the interface (GICC_CTLR, GICC_PMR, GICC_BPR, the priorities running) as a reset does; until then a processor that went off inside
a handler was never signalled again. What the distributor has for it, enabled, pending and active, stays, as the convention says nothing of it (read from memory). Which shared interrupts go to whom is kept for
each processor and changes when a target is written; it was worked out anew, over 256 interrupts, each time another processor asked.

**The serial line receives** (31 December 2026; `a64m run --type TEXT --after TEXT --late TEXT`). The buffer is the PL011's of revision 1, 16 bytes, or one with FEN off. The board asks its owner for the next byte only
while the guest has UARTEN and RXE set and there is room; the rest waits outside, so no byte is lost and none of the error bits is ever set. The receive interrupt rises when a byte comes
and the level (UARTIFLS) is reached, so after UARTICR it waits for the next byte; reading below the level takes it back. The timeout's rises when bytes are left and no other comes for 32 bit times: here
at once, for the line is as fast as it is asked. The manual (DDI 0183), from memory, says no more of a timeout cleared by UARTICR while bytes are left: here it rises again when a byte comes or
is read. With the buffer switched off what it still held is given out byte by byte, where a device would drop it. No loopback, no break.

**Places for virtio-mmio devices** (31 December 2026): the board is given a list of them (address, size, a shared interrupt, two functions for the registers), writes a node for each into the device tree
(`virtio_mmio@ADDRESS`, the interrupt a level, `dma-coherent`) and hands the accesses over by their offset. It knows nothing of virtio. A place that lies on a device or in memory, or shares an interrupt, is refused at the start.

**A seed for the guest's random source** (31 December 2026; `a64m run --seed TEXT`; that a guest gets random numbers from the host at its start: the user, 31 December 2026, relayed by main). The board is given bytes (`Seed`) and writes them as `/chosen/rng-seed`; without them its tree is byte for byte
the one of before. It makes none, checks none and says them nowhere: one who wants a guest's keys to be secret gives each start 32 new ones of the host's. With a device tree that isn't the board's own a seed is refused, for it wouldn't be in it. Linux 7.3.11 (read)
takes them while it looks through the tree, before its first word and before it reads its command line, counts eight bits for each byte, has enough with 256 bits, and overwrites them in the tree. a64m's machine has none by itself.

**An access that isn't aligned** (28 December 2026) is an alignment fault (class 0x25, status 0x21) where the memory is a device's, and with translation off all of it is; and wherever
SCTLR_EL1.A asks it. Until then such an access went through, so a kernel that makes one before its MMU is on would have booted here and hung on a machine. QEMU 11.1.4 raises nothing
in three kinds of line where the manual, from memory, asks the fault: `dc zva` to a device's memory; `ld1` and `st1` of words to a device's page; a load that runs from memory into a
device's page. `dc ivac` to a page that is read only is the fourth thing it lets pass. None of the four was established on a processor. An exclusive to a device's memory that is aligned
is left to the implementation; it passes here, and nothing is told. With this, gcc's kernel, a64-boot-27 and the kernel with 94 units of Arbace's own back end boot `small.cpio` to
SYSTEM_OFF, one processor, without one such fault (of 340, 312 and 642 exceptions).

**Where QEMU is no judge**, each from the Arm ARM: it checks no stack pointer's alignment; `dc` and `ic` by address do not fault there on an absent page; a store exclusive at an odd address does not fault; the syndrome of a trapped
`msr daifset` has Op1 and Op2 exchanged; it clears the flags at an exception. The first three are also what an arm64 machine showed a program, and
a64m's lines are that machine's.

**A Linux kernel beside QEMU.** Alpine's linux-virt 7.3.11 (C, gcc's) with a small first program, both machines given one device tree and one table of ID registers: 349,861,068 instructions, and
each of the 338 exceptions (275 interrupts, 56 system calls, 7 faults) comes at the same instruction with the same syndrome and address; the consoles are equal byte for byte. The registers before *each*
instruction were held to the end too, in all the code but the 320 blocks of 128 bytes that are executed most (some 90 % of the instructions, of which the first 17.4 million were held besides):
QEMU logs parts of the addresses (`-dfilter`), which `a64m follow --range @FILE` takes; 17 minutes. That run and a small kernel after it (`cost.s`) found three faults of a64i's:

- an instruction whose own address or whose access is refused took an instruction's time; QEMU's clock counts none for it (it does for svc, brk and an undefined one). Found as three
  instructions between two clocks after 348.6 million;
- an exclusive, acquiring or atomic access that is not aligned to its size went through where it lies within 16 bytes, which is FEAT_LSE2's rule, on a processor without it;
- SCTLR_EL1 kept the switch of the memory tags, which the Cortex-A53 has not.

With the PL031 in the tree the clocks part while its driver starts, and later interrupts come a few instructions apart. The reads of the counter say how: QEMU is 9 to 22 instructions ahead from
instruction 176.42 million on, and before 177.44 million it stands at the old distance again. A count of instructions cannot fall back, so this is QEMU's reckoning there and no instruction
that a64m leaves out; its cause in QEMU is not looked for.

**Kernels with units in Rust** (22 units; the C kernel beside them), on a64m's own tree at 17 to 23 million instructions a second, a boot in 17 to 32 seconds:

| run | against the C kernel here | against QEMU's transcript |
|---|---|---|
| `small.cpio` | equal in the program's lines | equal but for what the tree has not (PCI, GPIO, GICv2m) and counts of interrupts |
| `second.cpio`, 230 lines | 230 equal | 229, and the stack pointer's line, where a64m has the real machine's |
| the kernel with one planted fault, `second.cpio` | two lines differ, the two its maker foretold | |
| `fourth.cpio`, 502 lines from the first program on: timers, futexes, sockets, softirqs (1,500 million instructions) | equal byte for byte | C equal byte for byte; with Rust units but for the place of one line of the kernel's |
| `third.cpio`, some 630 lines | equal but for random addresses of stacks and the audit's times | equal but for the 32-bit part, the PMU's register, and the five lines where QEMU is no judge |

Of the 541 lines of `third.cpio` that are expected the same everywhere, seen on an arm64 machine, 540 are here; the one other ("memory never both written and run", one number of seven) is as in
QEMU's transcript; why the machine differs there is not established. It found one fault of a64m's own, a watchpoint met by the page probe of a store beside it, which `debug.s` now asks for.

**Two builds compared.** `a64m compare` is x86m's (§3, "Two runs compared"; "The judge"): the package `go/arbace/twin` holds the pairing of the calls, the places' names, the rules and the report; each
driver has what asks something of its processor behind an interface: how a call and a jump look, where arguments and results are, when a call is over, what a constant filled in at the start
looks like, whether code reads a register. On arm64 no return address lies on the stack, so a call is over when its return address is reached with the stack as it was. The clock follows
what the program asks of the machine there too (`--beat`). `test/asm/a64m-pair` has two builds of one program that are the same, and twenty faults, each found by name.
Two more builds of a program of our own, `nest.s`, are compared by their trees of calls (`--units`): the same, but for eight faults. A literal with a place of its own has gcc's name `__compound_literal` or our compiler's `clit`; they are one name here.

**Two processors** (`--smp 2`; `smp.s`). One runs at a time, over one memory and one clock, so every run comes out the same. A turn ends where the program waits: at `wfi`, `wfe`, `yield`, and when the timer's tick is taken; these stand in the
source, so two builds have them at the same places. After 2^26 instructions without one the turn is ended, counted and told. `--turn N` ends it after N instructions, too; that is for the machine's own check.
Each has its registers, timers, translations and its part of the interrupt controller (the first 32 interrupts, priorities' mask, what it handles); the shared interrupts go where their target says. A turn clears the mark of a load-exclusive, which the
architecture allows at any time. `tlbi` with `is` empties both processors' translations, the others one's own. PSCI starts one, says whether it is on, and lets it go off.
`smp.s` does each of these; its transcript is QEMU's (`-smp 2`, with one thread and with two) and the same with turns of 3, 7, 50 and 1,000 instructions. Three faults change a line each: the mark kept, a `tlbi` that reaches one processor alone, an interrupt sent to
the wrong one. A first form of it wrote another number into the cell and then the old one again between the other's `ldxr` and `stxr`: QEMU with two threads lets the store succeed, a64m has it fail, as the architecture's text says. QEMU
seems to compare the value; the program now leaves another number, on which both agree.
What it can't show: the order of memory accesses, since each store is seen at once (a missing barrier changes nothing), and races within a turn.
C's kernel boots `small.cpio` with two to its power-down (354.5 million instructions, 402 turns, one of them forced). Its console is QEMU's with the same device tree but for the 32-bit lines, clocks, counts of interrupts, the moment the
initial disk is unpacked, and reserved memory. The kernel with 93 units in Rust prints the same as C's there but for the audit's time and counts of interrupts; C's with a turn after every 20,011 instructions, too, but for two lines that come at another moment.
`compare --smp 2 --processor N` pairs the calls of one processor; the other goes on beside it, and what it stores while a call of the first lasts isn't that call's. A task can begin a call on one processor and end it on the other: such a call is closed
when the task is seen on the other one, and its result isn't judged. The order of the turns, and why each ended, is compared in every run; the first that differs is told. `wfe` and `yield` ask the machine once, so time moves while a program waits for
the other processor, and with `--beat` a turn ends after 2^21 of time (these are choices of the tool's, not ruled). `both.s` is a program of our own for this: two builds that are the same on both processors, and three faults, each found on its processor.
C's Linux beside the one with 93 units in Rust (`small.cpio`), by the path alone, nothing judged: processor 1 has 0 differences in 1,393,059 events paired, processor 0 the 6 it has alone in 1,848,543; the 416 turns are the same in order and reason. With a
second processor C's kernel enters 135 functions it doesn't enter with one (5,961 for 5,826), 90 of them in 20 of the 93 units; 133 were compared so, 2 are part of their caller in ours.

**Two kernels with 93 units by our own native compiler** (a64-relinked-19a beside C's, `small.cpio` to the power-down): the path had 146 differences until two roots were taken away, and has 6 since, with 3,102,118 events paired and the same counter at the end:
- The list of functions without kprobes has an entry for each function in two sections of the text, and ours has more functions there. Each entry is an allocation, so every later object lay elsewhere. For the comparison alone
  `kprobe_add_ksym_blacklist` returns at once in a copy of both images; that function isn't judged.
- Our code needs 2.24 times the instructions (782 million for 349), so it came three times to 2^26 instructions without asking for anything, C's once; from there the clocks differed, and with them ticks and random numbers.
  `--still 268435456` moves neither. A pair is only comparable while both runs' lines say as many forced ticks.
- Judged by the trees of calls, the whole boot with one processor: 2,994,737 calls of 4,369 functions, 1,194 differences in 48 functions (713,496 before the list was taken away); in the 93 units 1,455,752 calls of 1,250 functions, 9 differences. The
  first difference of each function was read, the rest of a function is taken to share its cause: the order of two tables, the images' own code and its places, variables our compiler splits, a hash by an address, a way for a number known when compiling,
  an argument nobody reads. None of those read is a wrong result. 18 minutes, 1.8 GB.
- The copy of ours has the names in kallsyms put in the order of their addresses. In the pair they stood in another order than the functions, so that lookups by name failed. It is the pair's linking, not the image's.

What two compilers' builds of an arm64 kernel needed besides (rules of `twin`, for either processor unless it is said):

- An address of the image by the linear map's alias is the image's (arm64: the alternatives are put in that way), and what is put into the units' own code through it is counted, not judged.
- A processor's own variable has its name and the processor's number, wherever each image keeps it. A page that is a stack's is a stack's by its other address too.
- `--hold NAME[:N]` keeps a variable, or its first N bytes, as the first image has it, in both: gcc's `latent_entropy`, which one build alone mixes numbers into, and `compiletime_seed`, which it fills (64 bytes, all 0 in the Rust unit: its random pool starts with less), and the pool that an interrupt mixes the interrupted
  place's address into (`irq_randomness:32`). Without it every random number after the first interrupt differs, and what follows from them.
- Where a task's registers are kept while another runs (arm64: in the task, by `cpu_switch_to`), they are what the compiler put there: the words are learnt from that function's stores, counted, not judged.
- A word that says where a function was called from, when that function is part of its caller in one of the two, or of its caller's caller, up to four levels: in the other image that caller's code must lead there by direct calls through functions
  that the first doesn't have, and the outermost be called from the same function in both (`from.s`; a place in a caller outside that chain is told); a static of a function under gcc's name and c2r's; a number that a compiler gave (`__UNIQUE_ID_`): by what they stand for.
- A number that a call raises once, or m times, for every place of a static call, when one image has more of these places: how often a function that is given such a place is entered in the call is counted in either run,
  and the number must have been raised by m times that in both, with one m. Any other is told (`places.s`: raised once more, or four times for three). It was found on B4 with 181 units in Rust, whose table has 15 places for gcc's 7:
  0x18 and 0x30, three for each place and for the trampoline, in the count that is raised when addresses are given up and in the processor's own copy of it. The report names each number that it counts so.
- A place in a caller's frame that has a name of its own in each build, for a word left by an earlier use of the frame leads to it in one of them, is compared by what is stored there, not by its bytes, from the
  second run's side too: an address is another number in each image, and saved flags have bits that say nothing (`leads.s`; found on native-7, two calls of `prb_reserve`).
- Four things that each build has elsewhere (`apart.s`; found on B4 with 323 units in Rust):
  - What a function leaves in the frames of a program that an interrupt cut off. It is given that one's registers, but how far the frames' contents lie behind them is each compiler's. They begin where the processor's five words say
    (x86-64: the place, the code's selector, the flags, the stack pointer, its selector); behind that a word is compared by what it is, not by where, and each stands for one of the other run's. A missing one is told, or another number.
    On arm64 the processor pushes nothing, and the rule doesn't apply.
    On B4 with 323 units the rule passes nine calls of `common_interrupt`, each read in both runs. In all of them the word is the flags of the entry by which the one task 0xffff8880001a3b00 waits on the console's
    `write_wait` (0xffff8880003ffda0, whose list leads to that entry), at 0xffffc9000000bdc8 in C's stack and 0xffffc9000000bd98 in Rust's; it was 0 and is 2, and nothing else is left there. That task is the program cut off.
    The interrupt wakes the queue as often in both:
    - call 4: 3 times
    - call 8: 2 times
    - call 12: 2 times
    - call 23: 5 times
    - call 32: 5 times
    - call 44: 8 times
    - call 59: 9 times
    - call 79: 8 times
    - call 83: 2 times
  - The slot that a hash of a variable's address chooses in a table: also when what is put there is an address outside the image. The table must hold the same address at another slot in the other run. The same for code outside the units, when the table is a large one.
  - A place some bytes into a static call, as a patching in three steps is given it: as far into one by the same pointer, of the same kind.
  - The address where a function is called, which its caller gives it: in both the caller has the same name and the address is that of the call instruction itself. Only one thing may lie between, instructions that
    put a number into the register of another argument (x86-64: `mov $n` to a 32-bit register), and the address must be the beginning of one: LLVM's label for "here" stands behind the first argument's instruction,
    before the second's. On B4 there are two such calls, both of `__local_bh_enable_ip`: from `bdi_register_va` and `fpu_flush_thread`. gcc's address is the call's own in both; LLVM's is 5 bytes before, one `mov` to
    `esi`. Any other place is told: two bytes further on, inside the `mov`, or with a `nop` between. On arm64 nothing may lie between.
- Six things of the same kind (`again.s`; found on B4 with 368 units in Rust, each read in both runs):
  - A question asked again. `strlen` and the other helpers that only read are calls that a compiler keeps or makes anew: `parse_args` asks for the length of the same name once in C, before the loop over the
    parameters, and at every parameter in Rust. A call is passed over when the same call of its caller made it before with the same arguments and got the same result. Another argument, or another result, is told.
  - A question that the other doesn't need. For the first entry of an empty tree `insert_header` has nothing to compare; gcc asks for the name's length behind the test, LLVM before it. Such a call is passed over when the
    other run's same call of the caller asks nothing of that helper, or, when nothing else brings the two together, asks the same later. What isn't seen so: a loop that goes once too often and does nothing but ask the same.
  - A count that the interrupted program was about to change. The processor takes no interrupt between `sti` and the end of the next instruction. In `uart_write` gcc has a `jmp` there and LLVM the `decq` of
    `__preempt_count`, so an interrupt that waits comes before the count goes down in C and after it in Rust: 42 of the serial line's, all at these two places. The judge reads the two places: at the one the instruction that
    changes the count must stand, at the other the same one must lie right behind, and `sti` before that. Then the two counts must differ by just that all through the interrupt; two that are the same are told, too. An
    interrupt's own stack belongs to it. On arm64 nothing holds an interrupt back so, and the rule doesn't apply.
  - What another program stores in the callers' frames. `wb_wait_for_completion` is given a thing in its caller's frame, and the worker writes into another thing there (the work's number of pages and its list), which lies
    behind the first in C and before it in Rust. Such a byte stands for one of the same word that another program left in the other's frames where no argument leads. A store of the function's own is told.
  - A page that was cleared and served as a stack in the same call. What a stack's frames leave there isn't compared; now it isn't either where the frames left something in one run alone (`schedule_timeout`,
    `schedule`, `__schedule`: a word of 0xffff888000347000, a stack of another program's at that time, by its other address).
  - A loop that one compiler wrote out: four calls of `set_inverse_transl` stand in Rust's `con_set_default_unimap`, one in C's. That looked as if C had made some of them part of the caller. Now the run must have fewer
    of these calls, too.

  With these the 368 units and C are the same: 762,770 functions entered and bytes sent in the same order, 432,177 calls of 1,864 functions, 0 differences (1,200 before, and 22 in the order).
- What each run asks of the machine (`twin/asks.ae`). The clock moves on by what a program asks for, so one reading of the time more in one run puts its clock ahead, and every later reading differs without a word about
  why. The two runs' requests (the time, a port, a model register) are now held together one by one, and the report names the first that one run alone makes, with the instruction and the functions it is in; `--asks N` for more
  than three. Where many of one kind stand in a row, the one too many is put where the functions that ask have the most names in common. `--list NAME,...:FILE` writes down each call of a few functions with four arguments, the
  result and what it is in, for the search behind that.
  - The first use, on alp-8 (2,227 units in Rust, the first 300 million instructions of each image): 246 differences of the clock. Ours read the time once more in `refill_objects`, which SLUB does when a cache has no partial
    slab left. The cache of 64 bytes had five objects more: `kprobe_add_ksym_blacklist` allocates one for each symbol of the area without probes, 398 in C's image and 403 in ours. Three of the five are helper functions of
    c2r's with their prefixes, two are `ct_kernel_exit_state` and its prefix, which gcc put at the place of `ct_kernel_enter_state`. With that function made to return at once in copies of both images, both ask for the same
    22,534 things in the same order, and both clocks end at the same tick.
- What the comparison of the demo's B4 with 552 units in Rust needed (rules of `twin`, for every processor; built 2026-12-28, not ruled; each with a build that has it and one or more faults that must be told,
  `test/asm/x86m-pair/named.s` and `places.s`). Of 358 differences none was a fault of the Rust:
  - *A frame that a word outside the stacks leads to.* A task keeps the head of a list that lies in some caller's frame. What is stored there was named by its distance from an argument, which is another in each build. Such a place now
    has a second name, by the word that leads to it. It counts only where both calls have it: another value, another distance and a store left out are told. (Ours and C's were also logged and compared by hand: 39 calls of
    `bio_split_rw`, 1,040 of `ext2_get_block`, the same bytes left.)
  - *A number that history has moved.* Each place of a static call that is written raises two numbers of the kernel by three. The image with more such places is ahead from then on, by exactly that. Where such a number was first
    raised as often for each place, the difference must from then on be exactly the calls made more, times what each raised it by: one more is told.
  - *Of the places more that one image has*, one in the units' code is judged beside one of the other's in the units' code, where there is one: what is put into that code isn't compared.
  - *A slot of a table that leads back to the thing it holds*, chosen by an address: where a thing's pointer back leads to its own slot in both, the slots are the same.
  - *A result on the stack* that is as far from a thing that both were given by the same word.
  - *Things that a compiler numbers as it comes by* (`__UNIQUE_ID_`) are the same when their contents are: their words, of those that lead to a string the string, to another place that place's name. Until now two of one name counted
    as one, whatever they held.
  - *A variable without a size* in one image is the one of the same name that has a byte in the other: Rust gives an empty lock key one.
  - *An address in the row of all memory that isn't there yet* is named by the place of the image that it will lead to: a kernel asks for the page so.
  - *`--apiece NAME,...`*: variables that each image fills by its own layout. Their bytes are counted, not compared. In B4 that is the unwinder's lookup table; its 13,226 entries were checked apart, each against its own image's
    sorted table: right in both.
- **alp-8, parts 1 to 7, on changed copies** (2026-12-28). The first 300 million instructions of each image; the units of seven eighths of the 2,227 judged in one run. In copies of both images `kprobe_add_ksym_blacklist`
  returns 0 at once (the same 7 bytes put at its start), and `mm/vmscan` is C in both: the two known splits of the heap are out so. 1,221,328 calls of 1,970 functions judged, 35,714,585 bytes stored, 6,629 differences in 84
  functions and 668 in the order of the calls. No fault of the Rust was found. The causes:
  - *Calls that pair shifted*, by far the most. Gcc makes `strstr` for a string of one character `strchr` (1,237 calls), so the n-th `strstr` of one was another of the other's. The 1,500 trace events pair shifted by one from the
    1,166th on; both images register the same ones in the same order with the same numbers.
  - *Jump labels.* The kernel sorts their table by the address of the code, and the functions stand in another order in each image.
  - *Tables in the order of the link*: 716 maps of trace points' names and 1,867 descriptors of debug lines, checked apart: the same as sets, and the maps meet each event as often.
  - *Each image's own numbers*: page tables, the processors' memory, the build's id, the size of its data in a printed line, return addresses and their hash, names of c2r's with a prefix or `.c2r_weak` behind.
  - *The comparison's own*: c2r gives some functions a parameter more (the size of an object, whether a number is known), which C's lack. The demo's signatures leave those out now.
  - The single differences that are left (about thirty) were put down to these causes by their kind, not each by a proof of its own.
- **alp-8 to 900 million instructions, on changed copies** (2026-12-28): only the functions that parts 1 to 7 had not judged. To the two changes above a third was made in both copies: `trace_event_update_all` returns at once, for its
  table of maps stands in the link's order and used up the 1,000 differences by itself. 141,376 calls of 1,584 functions judged, 50,125,351 bytes stored, 9 differences, none a fault of the Rust, each with its cause:
  - four are the distance of a jump, left in a static buffer by the code that patches it (`crc32_mod_init`, `blake2s_mod_init`, `timer_update_keys`, `hrtimer_hres_workfn`);
  - two are a hash that is salted with the address of `init_net` (`full_name_hash`);
  - two are one static under c2r's name for it (`arp_packet_type`);
  - one is the `struct page` of `uprobe_trampoline_entry`, a page of the image: 0x200f in C, 0x2019 in ours, as the symbol's address says (`arch_uprobes_init`).
  - The order of the calls was followed to instruction 307 million in C and 339 million in ours, where 1,000 differences were reached. 921 of these are one place: gcc made the beginning of `kernfs_put` part of its callers, and ours enters
    it. Beyond that nothing was compared but what the two asked of the machine, which was the same.
- **alp-9v on changed copies** (2026-12-28; both images are changed, and this isn't a judgment of the images as they boot). In copies of both, `kprobe_add_ksym_blacklist` and `trace_event_update_all` return 0 at once, behind
  the `endbr64` that they begin with; neither is judged. (The first copies, those of alp-8 too, had the `endbr64` overwritten: the kernel, in both images, printed a warning for each with its registers.) The console is not quiet:
  to 260 and 290 million instructions both images print the same 143 lines, each as long as the other's; four hold other digits (the clock's offset, the sizes of the image, a time, and the machine's own last line). Out of the order by name, and so not judged: the return
  thunks, `__static_call_return0` (C reaches it by a jump at a function's end) and `kernfs_put` (gcc made its beginning part of its callers). `strscpy` of a known text may stand in one alone.
  - *Why copies.* As they boot, the two part early: the first of the two functions allocates an object for each function of some areas, and there our image has others. From there on heap and random numbers differ.
  - *Parts 1 and 2, first try* (10,260 signatures): lost at 297 million instructions of C, for `kernfs_put` had a signature there and stayed in the order. 405,579 calls judged till then, 97 differences, each held by a check. They were run again, below.
  - *Parts 3 and 4* (10,921 signatures): 1,566,902 calls judged, 277,704,416 bytes stored; all of our image's 900 million instructions, to 859,918,794 of C's, where ours ended (the judge calls that lost: C's tail of 70,576 calls
    has nothing beside it). 390 departures in the order: `seq_write` for `__seq_puts` (151) and the check of an object's size before `_copy_to_user` (172), which gcc leaves out where it knows the size; steps of the two images' tables of
    exceptions; places of labels and of static calls; the rest as before. 3,124 differences, 3,122 of them each held by a check. The largest: 2,493 are the descriptor of one page of the image, or stores in it, which the two have at another
    place; 260 are `sized_strscpy`, given the text's length and one where C gives all the room (the size of the object is known to c2r's code, not to gcc's): text, result and bytes are the same; 220 are the tables of exceptions, each searched to the
    entry of the very place; 56 are a module's places of static calls, in the order of the keys' addresses, the same set in both.
    Seven are the number of free pages in the processor's own list, one higher in ours: our text is a page shorter, and the kernel frees the pages behind it, 0xd1 instead of 0xd0 (`free_reserved_area` says so in the next run; the kernel prints 836K and
    832K). Two are not held: a number raised with every place patched, of which our image has more.
    No fault of the Rust was found.
  - *What is only told*, by no table yet, so each of these runs would end with a status of its own even without its differences: 1,112 rows in parts 3 and 4, 1,096 in the next run. Most are pointers into a caller's frame, numbers that both raised as much in calls
    of another order, calls that one image makes and that the other has as part of the caller, the calls of a compiler's copies of a function, and addresses of the image that are the same number in both and lead to other variables there (the memory of what
    is only needed at the start, freed and used again). They weren't read one by one.
  - The checks are the demo's `bin/lib/compare_held.py`; two planted rows are found by it.
  - *Parts 5, 6, 7 and 0* (20,673 signatures), by the judge with the two rules of the afternoon: 3,254,968 calls of 2,780 functions judged, 349,612,706 bytes stored, to the same end (C's tail: 268,277 calls). 239 departures in the order, of the
    kinds above without the texts of `seq_puts`. 3,572 differences, 3,171 of them each held by a check. The 401 others were read by group, not each held:
    253 are the address of its own code that `__fpu_restore_sig` hands on (part of `fpu__restore_sig` in ours); 38 are the mark of a waiter that an interrupt wakes on the stack it cut off: C writes its four bytes, ours the lowest (`orl` and `orb` in `woken_wake_function`);
    89 are what the patching of a module's static calls leaves, in the order of the keys' addresses; 10 are the hash of a backtrace, whose addresses are each image's own; 5 the number raised with every place patched; 3 the distance to a variable of the processor's in a
    module; 3 the ends of printed addresses and a size. No fault of the Rust was found.
  - *Parts 1, 2 and 0*, whole now (15,546 signatures): 3,381,590 calls of 2,218 functions judged, 223,834,955 bytes stored, to the same end (C's tail: 338,464 calls). 239 departures, the same. 3,199 differences, 2,775 of them each held by a check. The 424 others
    were read by group: 337 are the places of static calls in modules, sorted by the keys' addresses, which are each image's own; 70 are one jump label with 11 places in C and 7 in ours (gcc made `psi_show` part of four callers), all pokes at places of
    it; 9 the hash of the backtrace; 7 the number raised with every place patched; one a count of pages where ours frees one more. No fault of the Rust was found.
- **B4, all 773, by the two rules of the afternoon** (names that several things have; places in a caller's frame): 545,907 calls judged, 0 differences, 738 rows told instead of 903, 583 of them not in the demo's table. They are: 547 functions' arguments that
  lead into a caller's frame, to a place that no second call confirms (50,345 pointers; 24,852 are judged now); 4 rows of a place that goes with two (`lookup_address_in_pgd_attr`, called four times by one function with variables of
  their own, whose slots a compiler shares; one word at `kthread_park`); 9 counters that the places of static calls raise; `___done` and `param`, too small to be told apart by their words; one empty string; and 20 lines of a kind each.
- **K0 with all 541 of its C units in Rust, the shared crate in it** (2026-12-29), by the rules of that day, with the sizes of what 8,111 of 11,415 pointer arguments lead to: 303,733 calls of 1,476 functions judged, 0 differences, the same
  order; 413 rows told, 232 of them pointers into a caller's frame: 75 `filled`, 64 `into`, 53 `same bytes`, 31 `unread`, 9 `other bytes`. Those nine were read: the flags as they were saved, arithmetic ones and all (`__do_once_done`), the end
  of a piece of code that lies elsewhere in each image (six of the instruction decoder's), and what lies behind a thing whose size isn't said (two). 17,242 pointers more lead to the very place that a caller was given.
  Compared once with eight times the stores a call (2^18): 46 of the 92 calls that store more were judged then, and one store differs, the address of the page structure of the zero page, which lies elsewhere in each image. A rule for such
  addresses is missing; the limit stays.
- **B4 with all 773 of its C units in Rust** (2026-12-28, the images as they boot), by the kernel demo's own run: 724,843 events in order, 545,981 calls of 3,016 functions, 66 differences and 5 in the order. Those read here, 59 of the 66 and the 5, are
  no fault of the Rust; seven are not in this record (three variables that LLVM took apart, and four that follow from one empty string):
  - The 5 and 18 more (`strlen`, `memcmp`) are the pairing, at the directories of `sysctl`: LLVM put `find_entry` into three functions, gcc into none. Listed apart, the 1,197 steps there (what is compared and how long, what is allocated, what is released)
    are the same one by one and in order. With signatures for 22 functions only, these differences aren't there.
  - 36 are the empty string: a string of its own in C, the last byte of another in ours.
  - Five are a flag, below.
- **A variable with two values is one byte in LLVM's object**, and may stand the other way round: `__sched_clock_stable_early` starts as 1 and is set to 0 in C; ours starts as 0, is set to 1, and the reader asks for 1. `perf_nmi_window` is 0 or 100 in C and
  a flag in ours, which each reader turns into 100. The judge tells such a store; the readers' code shows whether it is right.
- Rules made for that (2026-12-28, not ruled), each with its fault in `test/asm/x86m-pair/`:
  - *Jump labels, where the two images have them in other functions or in another order.* The calls for a place are passed over. What each key's places were given, to jump or not, is compared, one after another (`nest.s`, build m: one
    place of a key is left out of it). What this doesn't see: in which order the places of one key are written.
  - *A table of places noted that begins in the middle of eight bytes*: its words are read from where it begins (`two.s`, in build a).
  - *`strstr` for a string of one character is `strchr`.* It is entered as that, whose calls the comparison leaves out as it does those of every function that compilers make and unmake. So each is held apart against the other
    run's calls of `strchr`, in their order: one must have been given the same text and the same character and have found the same (`nest.s`, build n: another character). Behind the last one found, where the limit ended the
    other run, they are counted, not told.
  - *A place of the stack that lies closest behind the same argument in both, but not as far behind it, is another place*, whatever else the two are as far behind. Before, a byte that gcc stores again unchanged with its word,
    and LLVM doesn't store, was held against another byte that happened to lie as far behind another argument (`named.s`, `mask`; build k sets one more bit there).
  - *A call that the limit ended one run in* is counted, not told as one that doesn't return (`nest.s`, build b with a limit). Without a limit it is told as before; no fixture has that.
- **Heap addresses by their object: a design, not built and not ruled.** On alp-8 those five objects move every later address of the heap. A draw of random numbers more moves it, too, for the free lists are shuffled. Compared as
  numbers, thousands of addresses then differ and hide what else does. Gcc will go on putting two functions at one place, so at least one split of this kind stays with every kernel.
  - *Which object.* An address is named by the allocation that it lies in, and the offset. An object of one run stands for an object of the other when the two calls that allocated them stand for each other in the pairing of the
    calls, which exists already. The allocation comes before every use, so the pair is known by then. The size that was asked for, the cache and the flags are arguments of that call and are compared there. They are not the
    object's name: a name made of the kind alone (the caller, the size, the cache) would let a pointer to the wrong object of the same kind pass.
  - *When a call has no partner.* It is told once, with its caller and size, as an allocation that one run alone makes. An address in such an object has no partner, either: it is told where it is given to a function, returned or
    stored in one that stands in both. Where the pairing has passed over the calls around it (`--walks`), the order among the allocations of the same caller, size and cache is used, and the report counts these.
  - *Where the names come from.* A table given with the images (`--heap FILE`): the functions that allocate, with the argument that is the size or the cache, and those that free. It is the kernel's knowledge and
    belongs to the demo, not here. Of nested ones the outermost counts, so that a copy that a compiler made doesn't matter. Pages, `vmalloc` and the processors' own memory are spaces of the same kind, and the address of a
    `struct page` is its page's, in another space. What the kernel takes before its allocator runs keeps its number.
  - *Free, and a second use.* An object lives from the return of its allocation to the call that frees it. An address is named when it is stored or given, by what lives there then. After the free the place still has the
    dead object's name, marked as dead, until another is allocated there: a dead object stands for the other's partner only when both are dead. A second use is another call, so another object, though the address is the same. An
    old pointer that is stored again after its place was used anew in one run alone is told. The list through the free objects is the allocator's own: a word there is compared by its cache alone and counted as not judged.
  - *Numbers no longer pass by being equal.* Today two equal addresses are the same whatever they are. An address in an object must be compared by the object even when the numbers agree, or a wrong object that happens to
    lie at the same place passes.
  - *What it cannot name* and still tells as a difference: a number made from an address (a hash, a slot chosen by it), an order by address (a tree, two locks taken by address), and random numbers themselves.
  - *Why a wrong pair hides nothing.* If two objects were paired crosswise, every use of either would have to be crossed, too, for nothing to be told. Then the two heaps are the same but for the places. Two allocations whose order
    a compiler changed are told, not hidden: a false alarm.
  - *The fixture* (a program of our own with a small allocator of its own). One build allocates one object more and frees in another order, so that nearly every address differs: only the extra allocation may be told. Then the
    faults, each of which must be told by name:
    1. a pointer to the object before, of the same caller, size and cache;
    2. the right object, eight bytes further on;
    3. the wrong object at an address that is the same number in both runs;
    4. the wrong object of the same kind freed;
    5. a pointer kept after the free, whose place has another object of the same kind in one run alone;
    6. a store right behind an object's end;
    7. two objects of one kind that change places in a list;
    8. an object of another size from the same cache;
    9. an allocation left out;
    10. an object freed in one run alone.
  - *Changed copies of both images instead of a rule.* The same few bytes are written into a copy of each, as was done above. That is the better way to show a cause: what is taken out is one named thing, and what goes with it
    was its consequence. It is also the better way past a split that a build's own symbols or places make, when the function does nothing else that a unit is judged by. It is no way where the function is judged itself, where the
    split comes from what the Rust does, or where several such places would have to go: then a rule is needed. What the changed function does is not compared, nor what the kernel does with it later (there, that a probe is
    refused in that area). A record of such a run names both copies, the function and the bytes, and never stands as a run of the kernel itself.
  - *What the copies gave on alp-8* (the first 300 million instructions, an eighth of the units judged): 1,002 differences instead of 5,228, and one heap address left among them, whose cause is known. So far no split is left that only
    a rule could remove, and the design can wait. To 900 million instructions, with the third function changed, none of the nine differences is a heap address: the page that differed there is one of the image.
  - *alp-9v gave the same answer* (parts 3 and 4, 900 million instructions, two functions changed in both copies): of 3,124 differences none is an address of the heap; the pages that differ are the image's. As it boots, the two heaps
    part at the first of the two functions. So a changed copy, whose changes are named, does what the rule would do, and asks nothing of the judge. What it can't do is judge the images as they boot.
- An entry of a table of pages (arm64: bits 47 to 12) by the symbol of the page and its other bits: `empty_zero_page` stands elsewhere when its unit is another compiler's.
- What a function that is part of its caller calls itself is asked of that caller, but not where the other build comes to the function through another one that is part of the caller here; and such a call is not
  passed over for want of a better match when that caller makes one like it itself (SLUB's `next_slab_obj` and a cache's constructor).
- Of the ways in which two runs come together again, one that pairs two judged calls which were not given the same counts as one that loses a call.
- A function whose beginning gcc made part of each caller (`NAME.part.N`) can be entered earlier or later in either.
- An empty string is any other's end; a call that a function puts together in data stands at a multiple of an instruction's length (else a function's address that ends in 0x94 or 0x14 looks like one on arm64).
- A function that is entered through a pointer in one run alone. No compiler makes such a call part of the caller without knowing where the pointer leads, so what is entered so and passed over must be
  passed over as often in the other run, or it is told (`two.s`, build m; x86-64: `ff /2` and `ff /4`, and by way of the kernel's `__x86_indirect_` code). Before, the rule for calls that are part of their caller
  took both: with `earlycon=pl011,ADDRESS` on the command line C's kernel sets the line up by `sbsa_uart_early_console_setup` and the Rust one by `pl011_early_console_setup`, and neither was told (below). What it tells besides
  has to be read: a loop over a constant table of functions, which a compiler wrote out, looks the same.
  A name that has been read and is given to `--ignore` is counted with both numbers, not told; every other name still is (a64m-check, build m with both names given to the judge).
- How large the result of `strcmp`, `strncmp` or `memcmp` is says nothing: their sign alone has a meaning (C11 7.24.4). A result of another size and the same sign is counted, not told; one of another sign is told (`two.s`, build S).
  arm64's assembly compares words, and what it returns goes by where the strings begin in them, which is the linker's affair: 136,417 calls of one boot, the same code in both kernels, every sign the same.
- A sort of a table whose entries are each kernel's own addresses. Its bytes are not the same before, so no call of its comparison function is; the order that it leaves is compared: both by address, and the entries by what they lead to.
  A comparison function that orders two entries otherwise is told (build B), an entry that leads to another thing is told with its name (D). On x86-64 `order.s` has the three faults (builds c, d, e). The calls of the comparison itself, 25,853 in the kernel's sort of its jump table, are not judged one by one then.
- The rules for a helper that one compiler asks again, later or not at all (made for x86-64) hold on arm64 as well, each with its fault (builds n, o, q). The rule for a slot of a table that is chosen by the hash of an address works on arm64, but no fault of
  `two.s` tests it there. Those for frames that are cut off and for what is counted at `sti` don't apply.
- `--ignore` for the walk of a stack, whose depth is that of the frames; for a trace point's inline function that one compiler left out of line (`trace_kmalloc`); for `next_slab_obj`, of which gcc has the calls
  that hand objects out and has made the others part of the loop.
- On the kernel's command line `norandmaps` (gcc takes 16 random bits for a stack's place where the Rust unit takes 32: `__builtin_constant_p` of an inline function's argument is answered before it is inlined) and
  `kfence.sample_interval=0` (it notes the stack's frames of a sampled allocation, and a hash of them).
- Where a user's program asks the machine for nothing, its time still has to pass at the same place in both: its own instructions are counted for that, and each of its calls as 600, not the instructions that
  the kernel needs for one (640 of C's and 591 of Rust's in the first loop where it told). `fourth.cpio`, which waits by loops of calls and for processor time, ends at the same tick in both so, with 384,070
  entries from user space each; before, the runs went apart after its first such loop. `a64i` had this first; `x86i` has it since.
- The image's own per-processor section lies in the memory that arm64 gives back after the start: a processor's variable, which is named by its place there, is not that memory.
- The kept calls go to files (`--spill`), whose pages are written out and let go every few seconds: the whole boot of `small.cpio` on two kernels takes 1.3 GiB, not 5.7. The bytes that a call left are kept by runs (one word's, or equal words side by side): the fourth program had filled 8 GiB a kernel without; and by blocks of 256 KiB, compressed.

What was compared, `small.cpio` from the first instruction to the machine's end, both kernels laid out alike :

| units in Rust | entered and sent, the same | judged calls, of functions | bytes stored | left over |
|---|---|---|---|---|
| 46 | 3,119,108 | 506,902 of 383 | not noted here | 2: kfence's number of stack frames |
| 96 | 2,769,847; 3 differences | 1,484,055 of 1,338 | 116,228,502 | 4: names |
| 144 | 2,700,074; 4 differences | 1,565,879 of 1,753 | 133,335,814 | 11: names, and below |
| 144, `fourth.cpio` | 21,639,406; 17 differences | 10,323,038 of 2,383 | 2,183,395,160 | 741: below |

None of what is left over was traced to a fault of a unit. With 144: two literals without a name in common and a static `initialized` (4 calls), the place of a lock's key that takes no byte (5), the kernel's own
`BUILD-ID` (1), a pointer into a stack's buffer (1). The path: a table sorted by addresses, a recursion that gcc unrolled, a function whose beginning gcc made
part of its caller, and `__check_object_size`, which gcc leaves out of `load_elf_binary` where it knows the size (`__builtin_constant_p`) and the Rust unit asks once more. A wrong result planted in one call
(`--fault kthread_is_per_cpu:40`) was found there, and nothing else besides.

`fourth.cpio` (1,281 million instructions of C's kernel, 1,180 of the other) is compared to where it has the kernel print the stacks of its processor on the console (`dump_backtrace`): one more function is a line more
there, and the two do not come together again within 400 calls; what follows, some five million functions entered, is not compared. Of its 741 differences 578 were the judge's naming of bytes on the stack
(`dequeue_signal`, `_copy_to_iter`), which is mended since: its first 620 million instructions, compared again (8,968,823 in step, 4,171,999 calls of 2,324 functions), have none of them, and 21 others beside the
calls that the end cut off. Most of the rest are what `/proc/PID/wchan`, `/proc/PID/stack` and that print say of return addresses and frames, and places in a waiter's frame, which are each build's own.

**2,087 of 2,105 units in Rust** (2026-12-28), `small.cpio` from the first instruction to the end. C's image is as it was built; in the other the entries of nine tables of the linker's were put in C's order by
a script here before the run, so nothing below speaks of that order:

| entered and sent, the same | judged calls, of functions | bytes stored | told |
|---|---|---|---|
| 3,465,132; 53 differences | 2,948,888 of 4,328 | 170,998,157 | 165,892, by the rules before the two above |

136,417 of them are the first rule's and 25,853 the second's. The other 3,622 are in 65 functions: code that is patched at jump labels (2,032 in 5), sizes of functions (786 in 3), registers and places in code written at the start for the hypervisor (343 in 12), the place
of a caller given to an allocation (216 in 1), where the profiler found the processor (103 in 4), the distance of a call from a BPF program (88 in 1), and 54 in 39 functions. **Of the kinds one example each was read, of the 54 all**; none was traced to a fault of a unit.
Stores of 1,086 calls with more than 32,768 of them were not judged. `fourth.cpio` by the path alone, 900 million instructions: 14,905,603 the same, 65 differences, each kind read.

**`fourth.cpio` judged, the first 620 million instructions of each**, with the two rules above: 9,624,715 the same, 78 differences (the path alone tells fewer, for the judged run pairs by the arguments too: 12 of them are `strspn`, which gcc writes out in one place);
7,077,484 calls of 5,326 functions, 516,179,530 bytes, **10,414 told in 84 functions**: where the profiler found the processor (6,495), jump labels (2,060), functions' sizes (786), code written for the hypervisor (343), an allocation's caller (217), the entry of the
exception table for the instruction that faulted (177: a copy by another path where its source stands otherwise on the stack), an argument that neither code reads (123), a BPF call's distance (88), the address a signal's handler returns to (39: 0x8cc in our vDSO, 0x900 in
C's, the same instructions there), a waiter in a frame (11), calls the limit cut off in one run (22), and 53 of `small.cpio`'s 54. Of the kinds one example or more was read; none is a unit's fault. Stores of 3,619 calls were not judged; 33,616 functions were never entered in both.
It took 50 minutes at 8 GiB on a loaded host, some 20 of them the judge's.

**What was found is the order of a table.** With `earlycon=pl011,ADDRESS` the kernel takes the first of two entries, and rustc had put a unit's statics in another order than gcc: the Rust kernel wrote 0x301 into the line's control register, C's leaves it alone. a64-boot-27,
whose tables a step at the link puts in C's order, leaves it alone too (14 million instructions of each; the images as sent), and nine tables of its vmlinux are C's, entry by entry.

A static variable that is only ever given one value besides 0 is one byte in LLVM's object, and the value stands in the code that reads it: 48 variables of these images, by their symbols. The judge tells it (three functions here), and it is no fault; who reads the memory by C's sizes reads a wrong number.

### What the machine lets pass

Where a64m is laxer than a processor, so that a wrong kernel would boot in it (a review, 30 December 2026). First what is told since. None of it changes a run: a processor may do each time what a64m does, or not. The driver
writes a line for each kind on stderr at the end, `a64m: processor K: KIND: N, first ...` (`go/arbace/a64i/sys_owed.ae`); `owed.s` leaves each out once or twice, and all other small kernels owe nothing, which `a64m-check` holds.

| told | when |
|---|---|
| code changed without `ic` | a word is executed that isn't the one executed there before, and since that one was decoded no `ic` was given for its line or for all. Not when code was replaced that had never run, nor when the word ran again behind an `ic` before it was changed. A kernel with two processors may be right all the same: one runs a changed branch before the other gives its `ic` |
| a page led elsewhere without `tlbi` | the tables lead a page to another place than when they were last asked, for the same ASID or for all, and no `tlbi` since would have reached that entry: by the page, the ASID, or all. A `tlbi` for another page or ASID empties this TLB too, but doesn't count. For an old entry that is a block of 2 MiB any page in it counts; one of 1 GiB isn't asked; nor is less permission |
| memory reached before the `isb` after a register of the translation | a load or store that asks the tables after TTBR0, TTBR1, TCR, MAIR or SCTLR was changed, with no `isb` and no exception between |
| the floating-point unit used before the `isb` after CPACR_EL1 | the same |
| a device's register that isn't modelled | read as 0, or a write lost: the GIC's two sides, the PL011, the PL031 |
| an interrupt given back that wasn't the last taken | GICC_EOIR with another number, or another sender, than GICC_IAR gave last |

**Of two builds** (`a64m compare`) both numbers of each kind are told, for each processor, and by function how often in each run and the first place there, those with another number first (`--first` of them). Another number of a kind is a difference. The same
number in other functions is told alone, as one compiler puts a function into its caller and another doesn't; and where the limit ended a run, or it gave up, nothing here is judged, which the line says. `test/asm/a64m-pair/owe.s` has three
faults of which nothing else in the comparison tells: the floating-point unit used before its `isb`, memory reached before it, and `ic` for another line of the code than the changed one (the lines of code that `ic` is given are not compared, as the code has another length in each build). A kind counts
each time, so two builds that both leave out an `isb` differ if one makes two loads there and the other one.

Two options of `a64m run` make what the architecture leaves open come out badly; a kernel must boot with both (`unknown.s`); `compare` takes them too, for both runs:

- `--litter`: the memory where nothing was loaded, an Image's `.bss` too, and the registers that a reset leaves unknown hold 0xaa bytes, not zeros. x1 to x3 stay 0, as the boot protocol says.
- `--fickle N`: each Nth store-exclusive that could succeed fails. With one processor none ever fails otherwise, so a loop that goes wrong behind a failure isn't seen.

**Still let pass**, with what it would take:

| what | what a wrong kernel gets away with | to tell it |
|---|---|---|
| the order of memory accesses | a missing `dmb`, `dsb`, acquire or release, everywhere | stores held back for a time in a buffer of each processor's own, let go at barriers: a new way through every load and store, not cheap |
| caches of data | a missing `dc` before `ic`, or before memory is reached with the cache off | the age of each line's last store: every store pays |
| a missing `dsb` before `tlbi` or `isb` | all of it | a mark at a store into a table, which a store doesn't know itself to be; not cheap |
| VBAR_EL1 used, and an instruction fetched, before the `isb` | the first exception, the next instructions | cheap, but right kernels do it with interrupts masked and with translation off |
| less permission without `tlbi` | a page still written to after it was made read only | cheap; not told, as a right kernel may be asked between its store and its `tlbi` |
| reserved bits: a TTBR not aligned to its table, a block's address with low bits, SH 0b01, VBAR's low bits, T0SZ outside 16 to 39 | rounded or taken as they are | cheap, a refusal by name in `walk` and `msr`; the Cortex-A53 leaves most of them unsaid too |
| the serial line sends though UARTEN and TXE are 0 | a driver that never turns it on | cheap; but an early console relies on a firmware that did |
| an ASID used again | entries of the program before | seen only as far as the second line of the first table goes, as a write of TTBR0 empties the TLB |
| races within a turn, `wfe` without an event | see "Two processors" above | |

### What a judge does not see

"0 differences" says that calls went the same way, were given and gave back the same, and left the same bytes in the memory. A reader of this comparison (28 December 2026) made pairs with
one fault each that passed all the same. Those below are told now, on both machines (`test/asm/{x86m,a64m}-pair/unsaid.s`; the last by `both.s`):

| the fault | what tells it | verdict |
|---|---|---|
| the second image goes round for good, until `--limit` | the limit ended one run and the other ended by itself; or one enters nothing more for 2^20 instructions and 64 times the other's gap | a difference |
| the runs end for another reason: halted, no handler | the reasons, without their numbers | a difference |
| another value to a port, a model or system register, a device's memory | both runs' writes elsewhere than to the memory, held together in their order by place, width and value | a difference |
| a store behind the wrong thing of the caller's frame, as far behind another argument | an argument that lies between the thing and the place, and elsewhere in the other call: the place isn't that thing's | a difference |
| a value stored and put back in one run alone, as a lock that the other never takes | such bytes are counted by function and place | told |
| a pointer to another thing of the caller's frame | pointers into a stack that no name in both says anything of are counted by function | told |
| what a call stores after it went on on another processor | calls that end in both without coming back are counted by function | told |

On x86-64 (30 December 2026) two more, by `test/asm/x86m-pair/control.s`, a planted fault for each kind:

| the fault | what tells it | verdict |
|---|---|---|
| a control instruction left out, added, or with another operand: a move to a control or debug register, `invlpg`, `invpcid`, `lgdt`, `lidt`, `lldt`, `ltr`, `xsetbv`, `wbinvd`, `swapgs`, `clts`, `hlt`, `cli`, `sti`, `popfq` and `iretq` and `sysretq` (of the flags they take, the interrupts' alone, for the arithmetic ones are each compiler's), `clac`, `stac`, `verw`, `clflush`, `clflushopt`, `clwb`, `wrfsbase`, `wrgsbase`, a segment register, where `fxrstor` and `xrstor` take the state from and which parts | "done to the processor itself": both runs' together in their order, apart from the writes elsewhere | a difference |
| interrupts on in one image alone, DF, NT or AC set, at the entry or the return of a judged function | the processor's switches are kept with each call | a difference |

Control instructions in a table's walk that is passed over are counted by the walk and not held together: two images have another number of places whose code is written anew. What still passes:
`pause`, which changes nothing, and `std` and `cld` between a function's entry and its return, whose work the memory shows;
the flags beside the interrupts' that `popfq`, `iretq` and `sysretq` take, but where a judged function is entered or returns;
a translation that should have been forgotten and is used, for x86i forgets all of
them at every flush; what one image alone reads of a device, which is told ("asked of the machine") and no difference. a64m's: below.

**The order of the stores** (`go/arbace/twin/order.ae`, `test/asm/x86m-pair/between.s`). What a call leaves doesn't say in which order it was written. So every write elsewhere is a point that both runs' memories are held at: on x86-64
a write to a port, a device's memory or a model register, a control instruction as above (`invlpg`, a move to CR3), `mfence`, `sfence`, `lfence`, an instruction with a lock prefix and an `xchg` with the memory. (Every store of x86-64 has a release's order and every
load an acquire's; they are no points.) All kinds stand in one row, so a `wrmsr` that changes places with a fence is a difference. Between two points the memory changes, by words of 8 bytes at even addresses, outside the stacks:

- the state's digest is the sum, modulo 2^64, over the bytes that a point finds changed, of the byte's growth times a hash of its place, a symbol and the offset, else the address; a word that is an address of the image or leads into a stack counts as a whole, by the name of what it leads to
  or as "a stack". It depends on how the memory stands and on nothing in between: two stores the other way round between the same two points, one done twice, or one overwritten, change nothing;
- the places' digest is the exclusive or of the hashes of the places that changed, by a symbol and the eight bytes from it on that a changed byte is among, each once: 1 to 2 and 1 to 258 change one place.
  So two variables of four bytes in one word are two places, and one that lies in the other half of its word in the other image is the same.

D is one run's change of the state's digest less the other's. Where some neighbouring D come to 0 together within 8 points, or one is another's opposite, the memories were unlike and are alike again: a difference, when in one of these stretches the changed places are not the same; else
another value stood there for a while, and that is counted, as is a D that nothing takes back. What passes with a line: `P=3, P=1 | P=2` against `P=3 | P=1, P=2`, and a store moved over more than 8 points. A number that isn't the same in both and grows alike differs at a carry from one byte into the next, and is counted. Not held: what a program in ring 3 or another processor stores; which variable of a stack is locked (counted); the image's code, places without a name that both images know, the registers that
a task's switch keeps. twin's copy of the memory holds the stores of the program's instructions alone: not a device's, not the accessed and dirty bits, not the frame that the processor pushes for an exception.

Without `--judge` there is no copy, and a line says so. A stack is the 16 KiB around the stack pointer, or, where that is in a variable of the image, that variable alone; a line names these. A stack that
the kernel maps at an address of its own (an interrupt's, the entry area's) is the 16 KiB there: the image's variables beside it are written by their own addresses, which are no stack's.
In the comparisons of the kernels K0 and B4 no stack is a variable of the image that the stack pointer enters by its own address, but for the first, which is 16 KiB and aligned so.
A variable that one image alone has isn't in the digest: the judge counts what is left in it.
A place of the image that the kernel writes by another address goes by the image's own, asked at the store: arm64's kernel writes its own code through a page that leads there for a moment and elsewhere at the next `dsb`, and these words lie at another place of the page in each
image. They are the image's code now, so when it writes its code isn't held (`a64m-pair/window.s`); in a judged arm64 boot 863 stretches stay unlike, not 1,408. In 198 the table's entry for that page is another for a while, and is counted: it leads to another page of the code in each image, which has no name in both.
What stays unlike in the others: each processor's variables, which lie apart where the images have another number of them, numbers of pages, and texts without a symbol. The judge reads what a call left at the call's end, so it finds nothing of what was written through such a page, closed by then.
So the stores into the image's code are kept as they were made, and both runs' held together (`go/arbace/twin/patch.ae`; `x86m-pair/left.s` and `patch.s`, `a64m-pair/window.s`, `patch.s` and `apart.s`), but for those that a judged call holds and whose address still leads there when the
run is over: these the judge has. In each function the places written are held together by their order in it, and at each place what was written there, one after the other: the bytes, or, where a call, a jump or an address formed by its distance is among them, the name of what
it leads to, also when the bytes are the same. An instruction written in pieces is read with its first bytes. Two adjacent `str` on arm64 are read word by word, and an `adrp` with the `add` behind it. A line says how many are the same. Each that the other run has none like is
told by its bytes, and is no difference: a compiler may write a conditional jump where another writes a plain one. What the other has in other functions alone, by the same writer and the same bytes, is counted on a line of its own: a compiler makes a
function with such a place part of its callers. The filling behind functions, past the last one's own size, counts as one function: which function stands before it isn't the program's. Not asked: in which order two places were written, and where among the fences or an `ic`; an `adrp` alone goes by its page's address. Left out: one byte all over eight or more, in the code that the kernel gives back later (its poison).
On arm64 an address that is no stack's counts as one's from then on when it stays in SP for more than eight instructions or is used there. The line of unlike memories calls memory by x86-64's `0xffff888…`: arm64's linear map is "elsewhere" there.
What went into a variable by such a page is in the digest, and only counted. Three more things are told with their number and are no differences:

- what judged calls stored into the 16 KiB of another stack, by code that didn't run on it. A block where the stack pointer was once is a stack for good: another number stored there after it was given back, for whatever use, is none of the judge's and not in the digest.
  No place is compared there, for a frame's is the compiler's choice, but the values are, as many of each: of every word stored to by code on another stack, to a former stack, or beside the stack that the code runs on, above where its pointer has been, the bytes stored
  before the next point, or the name of what they lead to (`x86m-pair/patch.s`, letters j and k, `a64m-pair/beside.s`, c and d). An address of a stack counts as any other, and so does a place in the code;
- what they stored at an address that leads nowhere any more when the call is over. Where it leads elsewhere by then the judge reads what stands there, and isn't told;
- a point before which not the same places had changed though the digests are alike: one address of a stack was stored for another, or one of a thing without a name, before the point in one run and behind it in the other.

In K0 (its C against the one with units in Rust, 30 December 2026): 229 and 252 stores into the code that no judged call answers for, 208 of them the same, 59 by the name of what they lead to. 20 and 37 are in other functions of the other, nearly all of them the number that
`arch_cpu_finalize_init` puts into each place that asks for the end of a program's memory, in functions that gcc and ours make part of others. 1 and 7 have none like them there: one such number each, and in ours `amd_pmu_add_event` and `amd_pmu_del_event`, a conditional jump where gcc's
has a plain one, to the same function. 3,344 and 4,068 bytes into other stacks, counted once for each judged call they were made in, by the calls of 13 and 14 functions, `__schedule` (724), `complete` (628) and `swake_up_locked` (560) the most in both; of 97 words so stored
in each, before the points, the values are all the same; no point of the third kind.
With `cli`, `sti` and their kin told: 90,470 control instructions, fences and locks in each, all the same. Of 90,851 points three have a store on the other side, each from the images' layout, and stay told: two at the `sti` in
`process_scheduled_works`, where the worker goes into the bucket that the hash of `deferred_probe_work`'s address chooses, 4 in C's and 47 in ours, of one table; one at the `cli` in `free_one_page`, where the poison over the freed init memory
reaches `__apicdrivers`, which lies a page later in ours.
An address that a lock names in a stack of the kernel's own, whose frames each compiler lays out, is no operand: x86m's driver frees its bits, and
such events are counted; never of a flush or a register. With `--spill DIR` the writes lie in a file, room for a fourth of `--events`; when it is full a line says so and the status is 4.

`--ruling FILE` names every function of each image whose code, as the file has it, holds an instruction that rules the processor or orders the memory (IMAGE|FUNCTION|entered or never entered|the instructions, `*` behind one that was executed); without it the
comparison prints the totals. What a run writes into the code itself isn't in that list.

The state at a judged call's entry and end holds IF, DF, NT and AC, CR4, CR8, and of CR0 TS, EM and WP; CR3's value is in its event.

Of the writes elsewhere, the return address of an interrupt that came into the kernel's own code may differ, and so may the flags with it: each image has its own code. They are counted. The
serial line's bytes are not among the writes; they are compared as events. The thresholds 2^20 and 64 are a choice of the work's, not ruled.

### The instructions that rule the processor: the event's shape

An instruction that forgets a translation, orders the memory, masks interrupts or writes a system register leaves no trace in a result or in the memory, so the comparison is told of each
(`twin.Wrote`, `Kind` 8, `ToControl`), in the order in which they ran, and holds the two runs' together one by one. The same goes for the accesses that order others, an acquire or a release. This text is the contract
for both machines. On arm64 the events are `go/arbace/a64i/control.ae` and the driver's `control.ae`, the digest is `twin`'s.

**An event's fields,** in the order of `Wrote`:

| field | what it holds | on arm64 |
|---|---|---|
| `Kind` | 8 | the same |
| `At` | what the instruction is, with every part of its operand that is no address; compared exactly | bits 15 to 0 which (a register's or a `sys` instruction's encoding; a barrier's `op2<<4 \| CRm`, its kind and its domain; a hint's number; PSTATE's field; an argument's number), bits 23 to 16 of what (1 a barrier, 2 a hint, 3 `msr` of a PSTATE field by a number, 4 `tlbi`, `dc`, `ic`, `at`, 5 `hvc` or `smc`, 6 `eret`, 7 `msr` of a register, 8 an access that orders others, with its size, 9 an argument of a call to the firmware, 10 the end of a row), bits 63 to 44 the operand's other bits: the address space and the level of a `tlbi`, the address space of a TTBR |
| `Size` | 8 where `Value` counts, else 0 | the same |
| `Value` | the operand, an address where it is one, so that two images' addresses of one thing are the same (`likewise`) | the address of the page or the line, the place of an access that orders others, a register's new value, the number of `daifset`, x0 of `hvc`, SPSR of `eret` |
| `Free` | bits of `Value` that may differ | the arithmetic flags of an SPSR that leads back into the kernel; a return address there; the whole address of an ordering access to a stack |

Then what `twin` notes itself: the instruction's number, its place, the functions it is in. Beside it stands the digest of the memory (below).

- **A row:** `tlbi`, `dc` and `ic` of one page or line after the other, by the same instruction and with nothing written between them, are one event with the first address, and a second one behind the last,
  "the end of a row", whose value is how many there were. For the image's own code each address counts as the code's beginning and the number as 1: two images' code has other lengths. For the image's data the address is that of the first thing that
  begins in the page or line, else its place in the thing it lies in: the line's beginning belongs to whatever stands before it.
- **A call to the firmware** is one event for x0 and one for each argument that the function has by its number (PSCI, DEN 0022; SMCCC's own); of a function that isn't known x0 alone, for the other registers can hold anything.
- **An ordering access to a stack** has another address in each build, for each compiler lays out its frames: there the address isn't compared, only the instruction and its place among the others. Where the two differ they are counted in a
  line. In the image a stack is as far as its symbol goes.
- **Not told** besides those below: what a program at EL0 executes, and an instruction that a64m doesn't model, at which the run ends.

**Which instruction is of which kind** on arm64 (`bin/repr-asm a64m-check` holds these lines to the code, by `test/asm/a64m-pair/kinds.s`):

- Control instructions: `isb`, `sb`, `yield`, `wfe`, `wfi`, `sev`, `sevl`, `esb`, `csdb`, `msr daifset`, `msr daifclr`, `msr spsel`, `msr pan`, `msr dit`, `msr ssbs`, `msr REGISTER`, `tlbi`, `dc`, `ic`, `at`, `hvc`, `smc`, `eret`
- Ordering points: `dsb`, `dmb`, `ldar`, `ldapr`, `stlr`, `ldaxr`, `ldaxp`, `stlxr`, `stlxp`, `cas{a,l,al}`, `casp{a,l,al}`, `swp{a,l,al}`, `ldadd{a,l,al}`, `ldclr{a,l,al}`, `ldeor{a,l,al}`, `ldset{a,l,al}`, `ldsmax{a,l,al}`, `ldsmin{a,l,al}`, `ldumax{a,l,al}`, `ldumin{a,l,al}`
- Not told: `nop`, `paciasp`, `autiasp`, `xpaclri`, `bti`, `clrex`, `msr nzcv`, `dc zva`, `ldr`, `str`, `ldxr`, `stxr`, `cas`, `casp`, `swp`, `ldadd`, `prfm`, `mrs`, `svc`, `brk`

`ldapur` counts as `ldapr`, `stlur` as `stlr`, each also of a byte or a half; the other atomics without `a` or `l` are as `ldadd`. Both kinds are held together in one row, in the order in which they ran; the line of a difference says of an ordering point
"orders the memory". A compiler may move a store across a control instruction whose `asm` names no memory; across an ordering point it may not.

**What is equal.** The same instructions in the same order with the same operands. A barrier that is stronger than the other's, of a wider domain, or one more, is a difference: C's text names the barrier, so no build has a choice. There is no named exception. An instruction that
the kernel itself writes over another when it starts (an alternative, as `casal` for a loop of `ldaxr` and `stlxr`) is told as what stands there when it runs. Both images start on a processor with the same ID registers, so both choose alike; where one image's code
has the alternative and the other's hasn't, that is a difference, and told.

**The digest of the memory and its rule** are those of "The order of the stores" above, with every event here as a point. On arm64 a point is before the stores of its own instruction, so that a store moved behind an `stlr` is seen, and one moved before it. By `control.s`: a store on the
other side of a `tlbi`, a `dsb`, a `dmb`, an `stlr`, a `daifset` or a `daifclr` is a difference, told with the point and what orders the memory there; also over 8 points; over 9 it is counted.

**The state at a call's end** (`twin.Stater`), at a judged function's entry and return: PSTATE's D, A, I and F, PAN and the stack pointer's choice, and a digest of SCTLR, CPACR, TCR, MAIR and CNTKCTL. The registers that hold addresses are not in it; their writes are events.

**What no comparison covers.** An event is only told where a run comes. So `a64m compare` finds these instructions in each image's code, by its symbols, and says how many functions hold one, in how many the run was, and which it was never in (`--ruling FILE`: all of them, with their
instructions and which of these were executed). An instruction told at a place where the image's file has it and the list hasn't is a fault of the list, and the comparison fails; one that the image wrote there itself is counted.

### 8.4 Owed

- A step of the gate for `a64m-check` (its cost: some 10 seconds with the driver built), and the compile check of the new namespaces at landing.
- Privileged access never (PAN), above.
- GICv3, more than two processors, LSE in the kernel: a Neoverse N1's machine, if it is wanted.
