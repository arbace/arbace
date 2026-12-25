# Alpine environment requirements

The host Arbace is developed on, and what of it Arbace needs. As of 2026-10-12.

## The host

- Alpine Linux edge, x86_64 (`/etc/alpine-release` 3.25.0_alpha20260805), kernel
  `linux-virt` (6.18), with /dev/kvm (nested KVM under the host's hypervisor).
- Repositories (`/etc/apk/repositories`): edge's `main`, `community` and `testing`
  (https://dl-cdn.alpinelinux.org/alpine/edge/).

## The host's packages as one line

`apk list --installed` shows 560 packages; `/etc/apk/world`, what was asked for by name, holds
84. 17 of these are already installed by the dependencies of others (bash, ca-certificates,
cloud-utils-growpart, curl, e2fsprogs, file, ghc, git, linux-headers, make,
openssh-sftp-server, python3, rlwrap, rust, tar, tzdata, unzip), which leaves 67:

```sh
apk add alpine-base alpine-sdk atop bash bat bison chrony cloud-init coreutils cpio curl dhcpcd \
  diffutils doas dosfstools e2fsprogs-extra elfutils-dev fastfetch ffmpeg findutils flex \
  github-cli gmp-dev grep grub-efi htop hyperfine ifupdown-ng libffi-dev libssh2 linux-virt \
  mkinitfs mosh mount mpc1-dev mpfr-dev nvme-cli openssh openssh-client-default openssh-server-pam \
  openssl-dev pahole pigz procps py3-pip qemu-aarch64 qemu-guest-agent qemu-system-aarch64 rlwrap \
  rsync sed strace tmux tree util-linux-misc vim wabt wasmtime wget zip
```

`util-linux-misc` (taskset) was installed on 2026-11-27 for `bin/java-check`'s interp level (the Mac's queue 612, the user's
612-1 (b): its runs capped at `JAVA_CHECK_INTERP_CPUS` processors by their CPU affinity; the level refuses to run uncapped
without taskset), so the line above holds 68.

`bison`, `elfutils-dev` and `flex` were installed on 2026-12-07 for kernel-demo's reference kernel build (Linux 7.3.8's
Kbuild: kconfig's parser, objtool's libelf; doc/KERNEL-DEMO-SURVEY.md, KDS3), and added to this line by the user's decision of the
same day, so the line above holds 71. The same day the user decided to match the line to the host ("Match the host"): it gains the eight
packages installed since without a place on it, chibi-scheme (Scheme's oracle tier, below), ffmpeg (the user's, below),
lld23 at 23.1.5-r0 and llvm23 with llvm23-test-utils (the LLVM, C++ and assembly crops' oracle tiers, below), nodejs,
wabt and wasmtime (WebAssembly's oracle tier, doc/wasm/WASM-SURVEY.md), and loses openjdk25-src, no longer installed.
Without openjdk25-src's dependencies the line's closure no longer holds a provider of six names that have several
(`/bin/sh`, `icu-data`, `ifupdown-any`, `initramfs-generator`, `java-jdk`, `openssh-client`), so the user put the
installed ones in world (`apk add busybox-binsh icu-data-en ifupdown-ng mkinitfs openjdk25-jdk openssh-client-default`, all six
installed already, by the rule `check` holds, below). busybox-binsh is then implied by the line's other names, so the line names
the five others and holds 83; `check` confirms it (world 103 entries, the closure with `install_if` the 661 installed).

On 2026-12-10 the user removed the system JDK and Go (`apk del openjdk25-jdk clojure maven go`, 14 packages, about 530 MB:
openjdk25's jdk, jre, jre-headless and jmods, java-common, java-cacerts, p11-kit-trust and four X libraries, go, and clojure and
maven, which depend on a JDK): the host is dedicated to Arbace, and nothing of Arbace runs them (every JVM is Java 26 from
jdk26u's build, `bin/lib/java26.bash`, the oracle tier's alone; every Go build uses TamaGo's Go, `ARBACE_GOROOT`; the masked
essential gate of 2026-12-09 ran with `/usr/lib/jvm` hidden). `bash` and `rlwrap`, implied before by clojure, are named now, so
the line above holds 81; `check` confirms it (world 99 entries, the closure with `install_if` the 647 installed). The Mac VM's
line is `apk del clojure maven go && apk add rlwrap` (the user, 2026-12-10; its world named no JDK, and rlwrap, implied there by
clojure alone, is named so the REPL keeps its line editing, doc/go/EXEC-NOTES.md, "Line editing: rlwrap", with libptytty, which it
needs; ca-certificates goes, HTTPS kept by ca-certificates-bundle).

The same day the user synchronized the two hosts ("keep the divergence minimal", below, "The Mac VM's packages"): this host's
world names ten packages it had installed as dependencies, as the Mac's world named them (`apk add alpine-conf apk-tools
build-base busybox busybox-mdev-openrc fakeroot openssl shadow xz xz-dev`: nothing installed, world 109 entries), and lld23 is
no longer pinned (`apk add lld23`: 23.1.5-r0 to 23.1.7-r0, the version of llvm23 beside it and of the Mac's; edge no longer offers
23.1.5 for either architecture, and no check runs `ld.lld`, below). The line above still holds 81; `check` confirms it (world 109
entries, the closure with `install_if` the 647 installed).

Then the user removed what nothing of Arbace's runs (`apk add libssh2 && apk del cargo rust cabal alex happy joker proot bubblewrap
zellij hdparm`, 11 packages with talloc, about 360 MB): Alpine's `rust` and `cargo` (1.100.1, not the pin: repr/rust, rsi and the
kernel demo run the pinned 1.99.1 extracted into `.tmp/rust-1.99.1/root`, whose `cargo` links `libssh2`, named so it stays), `cabal`
(it brought `ghc`, which the oracle tier's four Haskell steps run and the line now names), `alex` and `happy` (repr/haskell's tables
are made natively), `joker` (prior art, read, not run), `proot` (`bin/alpine-package`'s, on `arbace-for-java-26` alone), and
`bubblewrap`, `zellij` and `hdparm`, the user's. The line above holds 75: it loses those nine and gains `ghc`, `curl` (implied before
by cargo) and `libssh2`; `check` confirms it (world 100 entries, the closure with `install_if` the 636 installed). Then `apk del reptyr`
(the setup day's, 2026-08-24, nothing of Arbace's; edge builds it for x86_64 alone) and `apk add e2fsprogs shadow tzdata` (named
already: kept should cloud-init, which implies them, ever go): the line above holds 74 (world 99 entries, the 635 installed).
Then `apk del ocaml5-compiler-libs ocaml5` and `apk add patch` (below): 73 (world 98 entries, 632 installed). Then `apk del nodejs
icu-data-en` (the user, 2026-12-10, on both hosts: WebAssembly's oracle engine, run by no command, no record made by it; `icu-data-en`
named only to choose node's ICU data; Bun, should a JS engine be needed, pinned as extracted release builds when a command first needs
it, the user's deferral; `test/wasm/corpora.edn`'s `:oracle-packages`): 72, naming `ca-certificates`, implied by nodejs before
(world 96 entries, 624 installed). Then `apk del clang llvm23 llvm23-test-utils lld23` (the user, 2026-12-10: LLVM, Clang and lld at
their pin, extracted, below; eleven packages with `scudo-malloc`, about 480 MB): 68 (world 92 entries, 613 installed); the pinned tree compiles, links by its `ld.lld` and runs FileCheck with no
system LLVM 23 installed. Then `apk del ca-certificates` (the user, 2026-12-10: Mozilla's roots as separate files, their hashed
directory and `update-ca-certificates`, none of which Arbace reads; HTTPS takes `ca-certificates-bundle`'s one file,
`/etc/ssl/certs/ca-certificates.crt` and `/etc/ssl/cert.pem`, which curl, git and apk depend on: curl and git over HTTPS checked
after the removal): 67 (world 91 entries, 612 installed). Then `apk del chez-scheme && apk add lz4-libs` (the user, 2026-12-10:
the pinned Chez 10.3.0 is Arbace's only Chez, the system's 10.4.1 ran nothing; the tree's libraries stay, `lz4-libs` named so it does
not hang on rsync and ugrep alone, as `libssh2` is for the pinned rustc): 66 (world 91 entries, 611 installed; `lz4-libs` in world,
implied by rsync, so not in the line). Then `apk del chibi-scheme gcc-cross-embedded newlib` (the user, 2026-12-10: Chibi 0.12 and the
RISC-V GCC 16.2.0 with newlib at their pins, below; 36 packages, the ten other cross compilers among them, used by nothing of Arbace's,
kernel-demo's or ghidra-demo's): the line above holds 63 (world 88 entries, the 575 installed); the pinned Chibi and riscv-none-elf-gcc
run with no system copy installed. Then `apk del alsa-lib-dev cups-dev fontconfig-dev autoconf automake gdb perf` (the user,
2026-12-10: jdk26u's build dependencies, added back with the boot JDK to rebuild jdk26u, the table below; `automake` used by nothing,
`gdb` and `perf` by no project; 76 packages, about 290 MB, avahi, dbus, gettext, gnutls-dev, glib-dev, docbook's stylesheets, the sqlite
command and perf's `llvm22-libs` among them): the line above holds 56 (world 81 entries, the 499 installed). The jdk26u image's optional
libraries (freetype, alsa-lib) stay, through ffmpeg; no pinned tree loads a purged library; the pinned Python's pyexpat, sqlite3,
curses, bz2, lzma, ssl, ctypes and readline import. Then `apk add gmp-dev libffi-dev && apk del ghc` (the user, 2026-12-10, once GHC's pin
merged, below; 8 packages, ghc with GHC's `-fllvm` llvm15 and clang16, about 1.75 GB): the line above holds 57 (world 82 entries, the 491
installed); with no system ghc the pinned one compiles, and `bin/repr-haskell record-native-inputs --verify` gives its 337 entries, all
equal, in the namespace below. Then `apk del ugrep` (the user, 2026-12-21: no script calls `ug` or `ugrep`, and `/bin/grep` is GNU
grep; `bzip3-libs`, its only dependent library, purged with it, linked by nothing else): the line above holds 56 (world 81 entries, the
489 installed).

On 2026-12-25 the user installed `pahole`, `openssl-dev`, `mpc1-dev` and `mpfr-dev` on both hosts, for the plain C build of Alpine's own kernel (linux-virt 7.3.11,
the kernel demo's aim): `pahole` (1.32) makes the type data BTF from the debug information, `openssl-dev`'s headers build `certs/extract-cert` and
`scripts/sign-file`, which sign the modules, `mpc1-dev`'s and `mpfr-dev`'s headers gcc's plugin `latent_entropy`. `musl-obstack` came with pahole. No check and no
crop of Arbace's uses them. The recipe names `mawk` and `bpftool` too: busybox's `awk` serves, and `vmlinux.h`, bpftool's output, isn't made. The line above holds 60
(world 85 entries, the 494 installed; `bin/alpine-env check`, that day).

None of the line's names is implied by the others, so no shorter list of world's names gives the same
installation. The line's dependency closure is 431 packages, and the other 68 come by
`install_if`: the `-openrc` service scripts, the `-pyc` caches, `git-perl` and the like
(`bin/alpine-env check`, 2026-12-10). apk adds those on its own when what they name is present.

Packages installed on the host after 2026-10-12 for the user's own use are outside Arbace's set
and not in the line above: ffmpeg, installed to watch the user's screen recording about Moshi
(the touch terminal, [IOS-REPL-SURVEY.md](IOS-REPL-SURVEY.md)), and kept by the user's choice
(2026-10-16). (Since 2026-12-07 the line above names it too, by the user's decision to match the line to the host:
ffmpeg was installed to capture images from a short video the user recorded of the Moshi app's interface on the phone.) With it world holds 85, `bin/alpine-env world` derives a line of 68 (the 67 and
ffmpeg), and 636 packages are installed; `check` confirms that line.

`bin/alpine-env` derives and checks it:

- `world` prints the line, computed from `/etc/apk/world` and `/lib/apk/db/installed`.
- `check` confirms, offline, that the line's closure with `install_if` is exactly the installed
  set. A dependency name that has several providers (installed, or offered by the repositories' index cache: `/bin/sh` by
  busybox-binsh and bash-binsh, `java-jdk` by every openjdk `-jdk`) is apk's choice, not an edge: it counts as met only by
  an installed provider the line's closure holds, so the line must name one (`apk add` it on the host, which puts it in
  world); an installed package of the exact name wins and is the edge alone (`coreutils`, even with
  uutils-coreutils installed), one only offered makes the name apk's choice (it would take it over an installed provider), and `so:`, `cmd:` and `pc:` names count installed providers
  only (audit 065, GTS134).
- `simulate` runs `apk add --simulate` of the line into an empty root under `.tmp/alpine-env/`,
  against the repositories, and compares the result with the host.

On 2026-10-12 `simulate` installed the same 560 packages by name. 18 came in newer versions than
the host has, because edge moved after the last upgrade (2026-10-10): abuild, abuild-sudo,
fakeroot, linux-virt, libcap2, libcap-getcap, libfdt and util-linux's packages (blkid,
libblkid, libfdisk, liblastlog2, libmount, libsmartcols, libuuid, mount, partx, sfdisk,
util-linux-dev).

The line therefore mirrors the host by name, not by version. Edge keeps no snapshots, so
versions cannot be pinned there. Arbace's own inputs that must not move are pinned outside apk
(below).

## What Arbace uses

Most of the 67 serve other work on this host: cabal (GHC itself is repr/haskell's, below), Rust (rustc is repr/rust's, below), OCaml, Chez Scheme, joker,
cloud-init, the editors and the shells' tools. The table below lists what Arbace's scripts
(`bin/`) call, and what builds the inputs that apk does not provide. It is derived from the
scripts and has not yet been tried on a fresh host.

| Need | Packages |
|---|---|
| The scripts | `bash coreutils findutils grep sed diffutils tar xz unzip` (flock, setsid, awk, bc, timeout and `time -v` from busybox; `unzip -Z1` needs Info-ZIP's `unzip`, the package) |
| Java's interp level's CPU cap (`bin/java-check`, `JAVA_CHECK_INTERP_CPUS`, 612-1 (b); Alpine's busybox has no taskset applet) | `util-linux-misc` (taskset) |
| The gate's audit (`bin/gate --audit`, and `--clean`, whose every step runs under it; GT4, GT7: `strace -f --seccomp-bpf`, `bin/lib/gate-run.bash`) | `strace` |
| Helpers in some scripts (`alpine-env`, `arbace-go`'s REPL check, `box-arm64-vm`, `box-smoke`, `box-suite`, `goi`, `net-check`, `tamago-vendor`, `toolchain-vendor`, `gate-tests`' `test/java/timeouts-test.bash`) | `python3` |
| Sources, Clojure's suite's jars from Maven Central, the arm64 VM's netboot | `git curl` (with their dependency `ca-certificates-bundle`, the CA bundle; `ca-certificates` no longer, 2026-12-10) |
| The REPL's line editing (the executable runs its interactive REPL under it, doc/go/EXEC-NOTES.md; checked by `bin/arbace-go --smoke` and `bin/box-smoke`; optional) | `rlwrap` |
| arm64 executables run on amd64 (`bin/arbace-go`, `bin/jrt`, `bin/j2g-evalproof`, `bin/j2g-check`, `bin/clojure-tests`, `bin/net-check`, `bin/build-go test`, `bin/repr-go check`); amd64 hosts only | `qemu-aarch64` |
| The arm64 box's checks (`bin/box-arm64-vm`) | `qemu-system-aarch64 openssh-client` |
| The boot JDK for jdk26u (whose build tree and image are the oracle tier's and the recorders' alone since JO3-JO4: no step outside `bin/gate --oracle` runs a JDK) | none installed since 2026-12-10: `openjdk25-jdk` only to rebuild jdk26u, installed for that and removed after |
| Building jdk26u (headless; its build tree the oracle tier's reference and the recorders' input, JO3-JO4) | `alpine-sdk zip` installed; `autoconf alsa-lib-dev cups-dev fontconfig-dev` with the boot JDK, only to rebuild jdk26u (removed 2026-12-10, the user) |
| repr/c's oracle (`bin/repr-c host record` and `check --tokens --record` run `gcc -E`, `gcc -print-file-name=include`: gcc 15.2's answers recorded under `test/c/host` and `test/repr/c/pp-gcc.sha256`) | `gcc` (comes with `alpine-sdk`) |
| Bootstrapping TamaGo's Go from source | none installed since 2026-12-10: TamaGo's own Go bootstraps a rebuild (`GOROOT_BOOTSTRAP=/root/tamago-go`); Alpine's `go` was used for nothing else |
| repr/haskell's helper `tools/hsdump` and its checks (`bin/repr-haskell`, since 2026-10-17): GHC's parser through its `ghc` library, CPP through GHC's driver; the interface level (`roundtrip --iface`, since R2): `ghc --make`, `ghc --show-iface`, `hsc2hs`; R6 (2026-10-18): `hsc2hs` run by the helper, GHC's `unlit` through its driver | none installed since 2026-12-10 (the user): `ghc` (9.14.1, pinned by `tools/hsdump/GHC_VERSION` and checked; named by itself since 2026-12-10, `cabal` removed; the oracle tier's alone; its CPP and `hsc2hs` run `cc` from `gcc`, a dependency of `ghc`; `hsc2hs` and `unlit` ship in `ghc`); since the user's ruling of 2026-12-10 not the installed package but `ghc-9.14.1-r2`'s apk at its pin (`tools/hsdump/ghc-apks.sha256`, extracted into `.tmp/ghc-9.14.1/root`, below), with the host's `gcc`, `gmp-dev` and `libffi-dev` (`-lgmp`, `-lffi` of the libraries' package database), run in a mount namespace where it is `/usr/lib/ghc-9.14.1` |
| repr/rust's helper `tools/rsdump` and its checks (`bin/repr-rust`, since 2026-10-17): rustc's parser through its `rustc_private` crates (the helper is built against `rustc-dev`'s metadata and links the host's `librustc_driver`), std's sources as the corpus | none installed since 2026-12-10: Alpine's rust 1.99.1-r0 with its cargo, pinned by `tools/rsdump/RUSTC_VERSION` and `tools/rsdump/rustc-apks.sha256`, extracted into `.tmp/rust-1.99.1/root` (`bin/lib/repr-rust/rustc-pin.bash`, RIND11 (a)), with the host's `libssh2` (its cargo's) and the other libraries it links; `rustc-dev` and `rust-src` of the same build are fetched by `apk fetch` into `.tmp/repr-rust/apks/`, pinned by `tools/rsdump/apks.sha256`, and only extracted there, never installed; the behaviour level (RR5, 2026-10-18) links the UI suite's programs with `cc` from `gcc` (a dependency of `rust`), builds compiletest's C helper `rust_test_helpers.c` with it, and builds std by `cargo`'s `-Zbuild-std` (offline, `rust-src`'s vendored crates); `rustc-1.99.1-src.tar.xz` is downloaded into `.tmp/repr-rust/src/`, pinned by its SHA-256 in `test/rust/corpus-rustc-1.99.1-ui.edn` |
| repr/ocaml's helper `tools/ocdump` and its checks (`bin/repr-ocaml`, O1, 2026-10-30): OCaml's own parser, typer and Lambda through `compiler-libs` (`ocamlopt -I +compiler-libs ocamlcommon.cmxa`; no ocamlfind, no dune, no opam) | none installed since 2026-12-10 (`apk del ocaml5-compiler-libs ocaml5`, the user, on both hosts): `ocaml5`, `ocaml5-runtime` and `ocaml5-compiler-libs` 5.5.0-r0 (installed by the user 2026-10-30; Alpine's edge moved to 5.5.2 on 2026-11-27), pinned with the compiler by `tools/ocdump/OCAML_VERSION`, `test/ocaml/corpora.edn`'s `:host` and `tools/ocdump/ocaml-apks.sha256`, extracted into `.tmp/ocaml-5.5.0/root` with wrappers setting `OCAMLLIB` (`bin/lib/repr-ocaml/ocaml-pin.bash`, `bin/repr-ocaml ocaml fetch|take|which`; checked by `bin/repr-ocaml corpus check`); the corpus, OCaml's release tarball `ocaml-5.5.0.tar.xz`, is downloaded into `.tmp/repr-ocaml/src/` and pinned by its SHA-256 |

Since 2026-10-16 nothing Arbace builds needs a C toolchain: go-whim's tests and their C guests
(which needed `clang` and a linker), jrt's `--race` and `bin/j2g-race` (Go's race detector needs
cgo) are gone, every Go build runs with `CGO_ENABLED=0`, and `bin/build-go test` checks its
executables with Go's `debug/elf` (`tools/elfstatic`) instead of binutils' `readelf` and
`file` (doc/go/BOX-NOTES.md, "go-whim vendored whole"). The row `gcc musl-dev linux-headers
binutils` left the table and the line.

The bridges' checks are another matter: they run the host's compilers as their oracles, their answers
recorded as data. On main, repr/c records gcc 15.2's preprocessor (the row above). On the crops'
branches (until they merge): ci (c23) runs `gcc` and builds musl with `make`; repr/cpp, cppi and
repr/llvm (cpp-cx7) run `clang`, `clang++` and `g++` against libstdc++ (`libstdc++-dev`, from `g++`);
repr/ocaml and oi (ocaml-o1) run `ocamlopt` and `ocamlc` with `compiler-libs`; repr/scheme and si
(scheme-sm1) run Chez Scheme (`chez`) and Chibi (`chibi-scheme`). gcc, g++, make and binutils come
with `alpine-sdk`; the others are in the second line below.

As one line:

```sh
apk add bash coreutils findutils grep sed diffutils tar xz unzip python3 git curl \
  strace rlwrap qemu-aarch64 qemu-system-aarch64 openssh-client \
  alpine-sdk zip util-linux-misc
```

Since 2026-12-10 the line names neither `openjdk25-jdk` nor `go`, nor jdk26u's build dependencies: the boot JDK is added only to
rebuild jdk26u, with `autoconf alsa-lib-dev cups-dev fontconfig-dev`, and TamaGo's Go bootstraps its own rebuild (the table above).

The crops' checks add nothing since the pins of 2026-12-10 (below): `clang`, `chez-scheme` and `chibi-scheme` were their line until then.

Two oracles are not the installed packages since queue 637 (the user's (b) on report 635, 2026-12-10: Alpine's edge moved to
python3 3.14.11 and chez-scheme 10.4.1, while every Python and Scheme record names CPython 3.14.10 and Chez 10.3.0), and OCaml is the third
by the user's ruling of the same day (edge moved to 5.5.2 on 2026-11-27; the records name 5.5.0): their apks are
pinned (`tools/pydump/python-apks.sha256`, `tools/schemedump/chez-apks.sha256`, `tools/ocdump/ocaml-apks.sha256`), fetched once into the main checkout's
`.tmp/pinned-apks` (`bin/repr-python oracle fetch`, `bin/repr-scheme chez fetch`, `bin/repr-ocaml ocaml fetch`: dl-cdn, then mirror.latigo.net, which keeps the
files edge drops, each by its SHA-256) and extracted, never installed, into `.tmp/python-3.14.10/root` and `.tmp/chez-10.3.0/root` (and OCaml's into `.tmp/ocaml-5.5.0/root`),
as the pinned rustc is into `.tmp/rust-1.99.1/root`. The trees use the host's other libraries (Python's extension modules: OpenSSL,
SQLite, libffi, expat and the rest; Chez: liblz4, ncursesw, zlib), so `python3` stays in the lines above for its dependencies and the
scripts' helpers, at any version; `chez-scheme` went on 2026-12-10 (the user), its tree's libraries kept by other packages and
`lz4-libs` named.
OCaml's tree needs only the host's `gcc` and `as` (`ocamlopt` links through them); no OCaml package is installed since the user ran
`apk del ocaml5-compiler-libs ocaml5` on both hosts (2026-12-10; `ocaml5-runtime` went with them, 5.5.2-r0), and `apk add patch` (GNU patch,
`bin/javad`'s, implied by alpine-sdk, named so it stays): this host's line held 73 then (world 98 entries, the 632 installed), the Mac VM's 66.

Chibi-Scheme 0.12.0 and the bare-metal RISC-V GCC 16.2.0 with newlib are pinned the same way (the user's ruling of 2026-12-10: every oracle
toolchain pinned, since `apk upgrade` moves an oracle off the version the records name without a word). `tools/schemedump/chibi-apks.sha256`
holds chibi-scheme 0.12-r0, `tools/riscv/gcc-apks.sha256` gcc-riscv-none-elf 16.2.0-r0, binutils-riscv-none-elf 2.45.1-r0 and
newlib-riscv-none-elf 4.6.0.20260123-r0, each for x86_64 and aarch64 (all exist for both; fetched from dl-cdn on 2026-12-10, signatures by
`apk verify`, aarch64's with `--keys-dir /usr/share/apk/keys/aarch64`; the aarch64 trees are pinned, not extracted or run here), fetched once
into `.tmp/pinned-apks` (`bin/repr-scheme chibi fetch`, `bin/rv64i-torture gcc fetch`) and extracted, never installed, into
`.tmp/chibi-0.12/root` and `.tmp/riscv-none-elf-gcc-16.2.0/root` (`take`). Chibi has an absolute RUNPATH (`/usr/lib`) and module path
(`/usr/share/chibi:/usr/lib/chibi`), so `.tmp/chibi-0.12/bin/chibi-scheme` is a wrapper (`LD_LIBRARY_PATH` the tree's libraries,
`CHIBI_MODULE_PATH` the tree's modules with `CHIBI_IGNORE_SYSTEM_PATH=1`; `bin/lib/repr-scheme/chibi-pin.bash`); its `CHIBI` is what
`bin/si`, `bin/repr-scheme` and the gate's host `:chibi` run, `:chibi`'s identity (`fa919cb9...`) unchanged (the real executable's bytes,
`ARBACE_CHIBI_BIN`). The cross GCC needs no wrapper: it finds cc1, libgcc, binutils' `as` and `ld` and newlib's headers and libraries by the
driver's own location, so `bin/rv64i-torture` puts the tree's `usr/bin` first on PATH and names `ARBACE_RISCV_GCC` for its gcc16
(`bin/lib/rv64i-torture/riscv-gcc-pin.bash`). Proofs: `strace` of `bin/si r7rs --chibi` and of a cross compile and link reads nothing from
`/usr/lib/chibi`, `/usr/share/chibi`, `/usr/riscv-none-elf` or `/usr/lib/gcc/riscv-none-elf`; the same two runs in a private `unshare -m`
namespace with those, `/usr/bin/chibi-scheme` and `/usr/bin/riscv-none-elf-*` bind-mounted over by empty ones give the same results
(`make --only-rtlib gcc16` rebuilds `gcc16-rtlib.tar.xz` byte for byte). What stays the system's: chibi's libc (musl), the cross GCC's
gmp, isl, mpc, mpfr, zlib, libstdc++, libgcc_s and zstd (shared libraries, and `gcc-riscv-none-elf` depends on the `gcc` package). So the
host's `chibi-scheme`, `gcc-cross-embedded` (a meta package: it names all eleven cross compilers, xtensa, i386, x86_64, arm, msp430, or1k,
aarch64 and riscv, with their binutils and newlib; Arbace uses only riscv) and `newlib` (empty; names the same) follow `apk upgrade` or go:
`apk del chibi-scheme gcc-cross-embedded newlib` removes 36 packages, about 1.4 GB (`apk del --simulate` of it, 2026-12-10); the user
ran it the same day (above), the cross GCC's libraries kept by the system `gcc`.

LLVM, Clang and lld are the third oracle at its pin (the user's ruling of 2026-12-10: the host's llvm23, clang23 and lld23 moved to
23.1.6 and 23.1.7 by `apk upgrade`, while the crops' tarballs, records and corpora name llvm-project 23.1.5, and `bin/repr-llvm pins
check` and `bin/repr-cpp host check` failed on the newer ones): the ten apks of 23.1.5-r0 for each architecture (llvm23, llvm23-libs,
llvm23-linker-tools, llvm23-test-utils, clang23, clang23-libs, clang23-headers, lld23, lld23-libs, and scudo-malloc, the allocator
lld's multi-call driver `usr/bin/lld` links, found by the Mac VM's check of the aarch64 tree the same day) are pinned in
`tools/llvm/llvm-apks.sha256`, fetched once into the same `.tmp/pinned-apks` (`bin/repr-llvm llvm fetch`; edge dropped them from dl-cdn,
mirror.latigo.net keeps them; their signatures checked by `apk verify`, aarch64's with `/usr/share/apk/keys/aarch64`) and extracted, never
installed, into `.tmp/llvm-23.1.5/root`, with a wrapper a command in `.tmp/llvm-23.1.5/bin` (`bin/lib/repr-llvm/llvm-pin.bash`): the tree's
binaries have an absolute RUNPATH into `/usr/lib/llvm23` and clang a default configuration directory `/etc/clang23`, so each wrapper sets
`LD_LIBRARY_PATH` to the tree's libraries (and clang's `--config-system-dir` to the tree's), and the resource directory (clang's builtin
headers) is the tree's, found beside the real binary; `strace` of a compile, llvm-as, opt, lli and a link by `ld.lld` reads nothing from the
host's libLLVM, libclang-cpp, `/usr/lib/llvm23`, `/usr/lib/clang` or `/etc/clang23`. The tree still uses the host's gcc toolchain
(`/usr/lib/gcc`), libstdc++'s and musl's headers and its other libraries (libffi, libxml2, zlib, zstd-libs, libcurl for llvm-cov and
the debuginfod tools), as the records were made; so the system's llvm23, clang23 and lld23 can follow `apk upgrade` or go
(`apk del clang llvm23 llvm23-test-utils lld23`, eleven packages, about 480 MB here). The scripts put the tree's `clang`,
`clang++`, `clang-23` and `ld.lld` first on PATH and name `REPR_LLVM_BIN`, `REPR_ASM_MC`, `REPR_ASM_TBLGEN`, `ARBACE_CLANGXX` and
`ARBACE_LLD` (what `bin/gate` names for the hosts `:llvm`, `:cxx` and `:llvm-mc`: absent when neither the tree nor the host's tools are at
23.1.5). So `llvm23`, `clang23`, `lld23`, `llvm23-test-utils` and their libraries follow `apk upgrade` freely, or may be removed:
nothing of Arbace reads them once the tree is taken (clang23 and llvm23 stay in the lines below for their dependencies' sake: `clang`
brings `libstdc++-dev`, `musl-dev` and the fortify headers, which the pinned clang uses).

GCC 15.2.0, the C and C++ crops' oracle compilers (the hosts `:gcc` and `:cxx`, whose answers `test/c/host/` and `test/cpp/host/` record),
is the fourth (the user's ruling of 2026-12-10: every oracle toolchain pinned, since `apk upgrade` moves the host's): the 21 apks of
each architecture in `tools/gcc/gcc-apks.sha256` (gcc, g++, libstdc++-dev, libstdc++, libgcc, libgcc-static, libgomp, libatomic 15.2.0-r9,
binutils 2.45.1-r1, musl and musl-dev 1.2.6-r7, fortify-headers 3.0.2-r0, gmp-dev and pcre2-dev for the two headers
`test/c/host/headers.sha256` names beyond them, and gmp, mpfr4, mpc1, isl26, zlib, zstd-libs and jansson, which cc1, cc1plus, as and ld
load; from dl-cdn, `apk verify` OK, aarch64's with `/usr/share/apk/keys/aarch64`), fetched once into `.tmp/pinned-apks` (`bin/repr-c gcc
fetch`) and extracted, never installed, into `.tmp/gcc-15.2.0/root` (`bin/repr-c gcc take|which`, `bin/lib/repr-c/gcc-pin.bash`). GCC
finds cc1, collect2, as and ld relative to its driver; each wrapper (`.tmp/gcc-15.2.0/bin`: gcc, g++, cc, c++, cpp) execs the real
driver by its path with `--sysroot` the tree (musl's and fortify's headers, the crt files, libc), `LD_LIBRARY_PATH` the tree's libraries,
and `-iprefix` a directory that is not there, which keeps the search list in the installed order (a relocated driver's own `-iprefix`
puts gcc's include directory before `/usr/include` for C++). The search lists and `-print-file-name` read as the host's once the
tree's prefix is taken off, and the identities are the records' (`:gcc` b0a52aaa…, `:cxx` e2af4f03…: the same bytes, the headers
read under the tree by their recorded paths). The pinned clang's wrappers take the GCC tree as their `--sysroot` (its GCC installation,
libstdc++'s and musl's headers, crt files; the tree's ld loads the tree's libbfd) when it is taken. `strace` of a C and a C++ compile and
link opens nothing of `/usr/lib/gcc`, `/usr/libexec/gcc`, `/usr/include`, `/usr/bin/as` or `/usr/bin/ld`, only musl's loader
`/lib/ld-musl-x86_64.so.1` (and the programs built run on the host's libstdc++ and libgcc_s); `bin/repr-c host check` and `bin/repr-cpp
host check` pass with those hidden. The crops' scripts (`bin/repr-c`, `bin/repr-cpp`, `bin/ci`, `bin/cppi`, `bin/rsi`, `bin/rust-front`,
`bin/oracle-records`) put the tree's gcc and g++ first on PATH; every other tool (jdk26u's build, `ocamlopt`'s link, alpine-sdk) keeps the
system's, so `gcc`, `g++`, `binutils`, `musl-dev` and `libstdc++-dev` follow `apk upgrade` freely.

GHC 9.14.1 is the fifth (the user's ruling of 2026-12-10: every oracle toolchain at its pin, `apk upgrade` moving them off the
records' versions): `ghc-9.14.1-r2`'s apk for each architecture (one apk: the compiler, its libraries static and dynamic with their
interfaces, the package database, settings, `unlit`, `hsc2hs`, `ghc-pkg`, `runghc`; `ghc-dev`, the profiling libraries, and `ghc-doc`
were never installed and are not pinned) is pinned in `tools/hsdump/ghc-apks.sha256`, fetched once into the same `.tmp/pinned-apks`
(`bin/repr-haskell ghc fetch`; from dl-cdn, `apk verify` OK, aarch64's with `/usr/share/apk/keys/aarch64`) and extracted, never installed,
into `.tmp/ghc-9.14.1/root` (`bin/lib/repr-haskell/ghc-pin.bash`). The tree is relocatable as it comes (the binaries' RUNPATH is
`$ORIGIN`-relative, the package database names its directories by `${pkgroot}`, the settings name `unlit` by `$topdir` and the C
toolchain by name); only the apk's `usr/bin` scripts hold absolute paths, so `.tmp/ghc-9.14.1/bin` holds the same scripts with those
paths re-rooted (`-B` the tree's libdir, ghc-pkg's global database the tree's), the apk's bytes untouched, and `bin/repr-haskell` and
`bin/hsi` put them first on PATH; `bin/gate` names the wrapper `ARBACE_GHC` for the host `:ghc` (the same identity: the same bytes).
GHC writes its libdir's absolute path into what it makes (CPP's line markers, whose files the helper hashes by those paths and whose
text it digests as `:cpp :output`; the interfaces' `addDependentFile`; the native inputs' `LIBDIR` and `sysroot/`), and the records were
made at `/usr/lib/ghc-9.14.1`; so `bin/repr-haskell` and `bin/hsi`, when the oracle is the tree's wrapper, run themselves again in a mount
namespace of their own (`unshare -m`, util-linux-misc's; `ghc_pin_ns`) where the tree's `usr/lib/ghc-9.14.1` is `/usr/lib/ghc-9.14.1`
(bound over the host's when there is one, else the tree's `usr/lib` laid over the host's read-only) and `ghc` the apk's own scripts:
GHC runs at the recorded paths on the tree's bytes, the host untouched, the answers the records' (`ARBACE_GHC_NS=0` the wrappers'
paths, which differ by the libdir; without root the same). Run with the host's `ghc` hidden, nothing reads the system's. The tree uses the
host's `cc`, `ld`, `ar` and `ranlib` from `gcc` and binutils (by PATH; the pinned gcc's, which `bin/oracle-records` puts first,
taken off it: the records' CPP read the host's headers by their paths), the libraries `gmp-dev` and `libffi-dev` (the package database's
`-lgmp`, `-lffi`), the compiler's own `libgmp`, `libffi` and `libncursesw` (ghci too), and the package `system-cxx-std-lib`'s library
directory `/usr/lib/gcc/x86_64-alpine-linux-musl/15.2.0/../../../../lib` (libstdc++; a pinned gcc would be named there by a relocated copy
of the package database beside the tree, not done); `-fllvm`'s `llvm15` and `clang16`, absolute in the settings, are used by no step.
`-ltinfo` (`ncurses-dev`, removed by the user with `libedit-dev` on 2026-12-10) is only the packages `terminfo`'s and `haskeline`'s, which
no step's program links: the helper builds and links without it (NEEDED `libgmp`, `libffi`, musl). Then `ghc` can go: `apk add gmp-dev
libffi-dev && apk del ghc` (the two named so they stay; `apk del --simulate ghc` purges 8 packages, ghc with llvm15, llvm15-libs,
clang16, clang16-libs, clang16-headers, llvm16-linker-tools and llvm16-libs), after which the lines above lose `ghc` and gain those two;
the user ran it on both hosts the same day (above).

The LLVM IR crop (doc/llvm/LLVM-CROP-SURVEY.md, after the tag) adds LLVM's own tools at clang's version, `llvm-as`,
`opt -verify`, `llvm-dis`, `lli` and `FileCheck` (installed by the user 2026-11-03, 23.1.4). They live in
`/usr/lib/llvm23/bin`, not on PATH, and the tools name that directory (since the user's ruling of 2026-12-10 the pinned 23.1.5's, above, when taken), as Java 26 is named: GHC's `llvm15` and `clang16`
(its `-fllvm` back end's range) is another version beside them, not the reference (perf's `llvm22-libs` too, until perf's removal,
2026-12-10). Since 2026-12-10 none
of llvm23, llvm23-test-utils, clang23 or lld23 is installed (the user): the pinned tree is the only LLVM 23.

The assembly crop's oracle tier adds lld at the same version, `ld.lld` 23.1.7 (`lld23`, installed by the user 2026-11-10 for
AXS46 at 23.1.5, pinned there until 2026-12-10, when llvm23 had moved to 23.1.7: the linker's byte-level reference, by hand only;
`/usr/bin/ld.lld`; since the user's ruling of 2026-12-10 the 23.1.5 apks' ld.lld is the reference, above, and the host's lld23 follows edge). No check runs it, and x86i (doc/asm/AMD64.md §10)
needs nothing from apk: its tracer is pure Go over ptrace. The pinned tree's `ld.lld` (with `lld` and its `scudo-malloc`) is the
only lld 23 since the system's `lld23` was removed (the user, 2026-12-10).

The lines are amd64's. On an arm64 host `qemu-aarch64` is not needed (nothing runs amd64 executables
under emulation, and `bin/arbace-go --fixpoint` runs on amd64 only), and the host's line above loses
`reptyr`, which edge builds for x86_64 alone (checked 2026-11-01; removed from this host 2026-12-10); Arbace's line resolves on both
architectures.

## The Mac VM's packages

The user's arm64 VM on the Mac (Arbace864, the second host's session; aarch64, the same edge repositories and
apk-tools 3.0.11) keeps the same packages as this host but for what the two virtualizations and the two architectures make
different (the user, 2026-12-10: "keep the divergence minimal"). Its line, `bin/alpine-env world` there (50 names; `check`: world 71
entries, the closure with `install_if` the 350 installed; after the same day's removals of OCaml, node, the system LLVM 23,
ca-certificates, Chez (with `lz4-libs` named), Chibi and the cross compilers, and jdk26u's build dependencies, gdb and perf (81
packages there), and `ghc` (with `gmp-dev` and `libffi-dev` named), above; the pinned Chibi, riscv-none-elf-gcc and GHC taken
and run there (GHC's aarch64 apk, `:ghc` 1a4bb7ba there, the records' b9908216 x86_64's); no Chez there at all: Chez's pin is x86_64's alone, the reference's machine
ta6le, so the host `:chez` is this host's; each removal made there too; the pinned LLVM tree alone compiles, links and runs
FileCheck there; then `apk del ugrep` (the user, 2026-12-21, on both hosts: nothing of Arbace's calls it; `bzip3-libs`, which
only it needed, went with it; 49 names, 348 installed there); then `apk add pahole openssl-dev mpc1-dev mpfr-dev` (the user, 2026-12-25, on both
hosts, for the C build of Alpine's kernel, above; `libbpf` and `musl-obstack` came with them; 53 names, world 74 entries, the 354 installed):

```sh
apk add alpine-base alpine-sdk atop bash bat bison chrony coreutils cpio curl diffutils doas e2fsprogs elfutils-dev fastfetch \
  ffmpeg findutils flex github-cli gmp-dev grep grub-efi htop hyperfine ifupdown-ng libffi-dev libssh2 linux-virt=7.3.11-r0 \
  mkinitfs mosh mpc1-dev mpfr-dev openssh openssh-client-default openssl-dev pahole pigz procps py3-pip rlwrap rsync sed shadow \
  strace tmux tree tzdata util-linux-misc vim wabt wasmtime wget zip
```

49 names are the two lines'. The differences, each accepted:

- this host's alone (11): its cloud provisioning, `cloud-init` (with its 30 datasources and 17 Python libraries), `dhcpcd`,
  `dosfstools`, `e2fsprogs-extra`, `mount`, `nvme-cli`, `openssh-server-pam` and `qemu-guest-agent`, which the Mac's VM, booted
  directly (`console=hvc0 root=/dev/vda`), does not use; amd64's `qemu-aarch64` and `qemu-system-aarch64` (the arm64 box's emulated
  checks, `bin/box-arm64-vm`; an arm64 host runs arm64 natively); `linux-virt`
  unpinned;
- the Mac's alone (4): `linux-virt=7.3.11-r0` (its direct boot needs the kernel and its modules in step), and `e2fsprogs`, `shadow`
  and `tzdata`, which this host's line leaves out because `e2fsprogs-extra` and `cloud-init` imply them (installed on both).

Installed, at the sync (before the removal above), the hosts shared 499 package names at one version each (since it, this host 636, the Mac 499); this host's other 148 are cloud-init's and the provisioning's
(119), amd64's (qemu's aarch64 emulation with its libraries, `reptyr`, ffmpeg's `libvpl`: 17) and, until the sync, 12 the Mac then
installed (`ca-certificates`, in Arbace's line above; `tzdata`; `nodejs` with its 7 libraries, `wabt` and `wasmtime`, the
oracle tiers'). The sync of 2026-12-10 on the Mac: `apk add ca-certificates tzdata nodejs wabt wasmtime busybox-binsh ifupdown-ng
mkinitfs openssh-client-default`, `apk del gawk binwalk sudo openssl-dev readline-dev xorriso squashfs-tools mtools` (gawk made
`awk` GNU awk there, where the scripts are written for busybox's; the others were the VM's setup and an earlier CPython build's,
nothing of the repo's), then `apk add icu-data-en file ghc linux-headers make openssh-sftp-server rust unzip efibootmgr` (names
only, as this host's world names them). Compare the two by `apk info -v | sort`, `/etc/apk/world` and `bin/alpine-env world` on
each.
(On 2026-12-25 the Mac's line was derived and checked on this host from copies of its `/lib/apk/db/installed`, world and index, by `ALPINE_ENV_DB`,
`ALPINE_ENV_WORLD` and `ALPINE_ENV_INDEX`: python3, which the script runs, isn't used there.)

## What apk does not provide

These are built or fetched once, and pinned where Arbace depends on their bytes:

- **JDK 26**: jdk26u (https://github.com/openjdk/jdk26u) at
  `baf63fbe42b8758448fee570a9d9bb914272d259`, in `/root/jdk26u`.
  - Configured with `--enable-headless-only --disable-warnings-as-errors`, boot JDK
    `/usr/lib/jvm/java-25-openjdk`.
  - Its image, `build/linux-x86_64-server-release/images/jdk`, is the `java` on PATH (26.0.2).
  - It ran the bootstrap, the tools and the oracle's reference until S4; since then (2026-10-12)
    it runs only the frozen jar of `arbace-for-java-26-v4`: the oracle's reference, repr/java, j2g's edge
    (`bin/j2g-edge`), the fixtures' forms and the data generators.
  - Its sources are repr/java's input (`bin/jrt-convert update`). Since S1, the build itself reads
    `jdk/`, not the checkout.
  - Since JO1 (doc/JDK-OPTIONAL-SURVEY.md, 2026-12-02) the tools need not find its sources and tests here: the resolver
    `bin/lib/jdk26u.bash` takes `$JDK`, else `/root/jdk26u` when its HEAD is the pinned commit, else the tree `bin/jdk26u fetch`
    fetched (one shallow `git fetch --depth 1` of the commit from GitHub, about 150 MB down, 714 MB of files) into the main
    checkout's `.tmp/jdk26u/COMMIT`, checked by its commit and tree id `6620560f9141cd8d5f42152b03fa7232d720fc76`
    (`bin/jdk26u check`). The build tree, the image and the boot JDK stay the oracle tier's and the recorders'.
  - Since JO3-JO4 (2026-12-02, doc/JDK-OPTIONAL-SURVEY.md, "As built: JO3, JO4"; JDO5 (a), JDO6 (a), JDO7 (a)) its build tree
    and image are the oracle tier's and the recorders' alone: `javac-verify` reads records of the build tree
    (`jdk/javac/generated.sha256`, `jdk/javac/platform-gensrc.edn`), `gate-tests` runs on a fabricated JDK, `bin/gate --pins`
    checks the JDK and the frozen jar only with `--oracle`, and the oracle tier's steps are absent where no JDK (`:jdk`) or no
    tree (`:jdk26u`) is found. A host without the build, the image or `openjdk25-jdk` runs every tier but the oracle's.
- **TamaGo's Go**, go1.27.1 (https://github.com/usbarmory/tamago-go, VERSION 2026-08-28), in
  `/root/tamago-go` (`ARBACE_GOROOT`).
  - It builds everything Go: the executables, the box (its monitor, its guests and their tests),
    repr/go's helpers. Always with `CGO_ENABLED=0`: nothing Arbace builds uses cgo or a C compiler.
  - Its `src/` is pinned by `seed/goroot.sha256` (checked by `bin/seed --build` and `--verify`;
    `--check` checks the seed's own hash), and its tree by `bin/tamago-vendor`.
  - Since 2026-10-12 nothing runs Alpine's `go`, so an upgrade of the `go` package changes
    nothing.
- **Go's module cache**: `/root/go/pkg/mod`. No build needs it: the seed's module requires
  nothing, and the box takes TamaGo's goos module, purego and Mozilla's roots from their forms
  (`tamago/goos/`, `box/`, `x509roots/`; checked 2026-10-16 by building stage 0 with an empty
  cache). Only the checks that compare a vendored tree with its original (`bin/tamago-vendor
  verify`, `check`, `ARBACE_BOX_GO=orig`; `bin/box-vendor purego-check`; `bin/x509roots-vendor
  verify`, `check`) need these modules there, with `GOPROXY=off`, each checked against the go.sum
  hash its script names:
  - TamaGo's goos module `github.com/usbarmory/tamago v1.27.1`;
  - `github.com/ebitengine/purego v0.11.1`;
  - `golang.org/x/crypto/x509roots/fallback v0.0.0-20261011195143-3b414e3e8284`.

  `bin/x509roots-vendor` and `bin/box-vendor` download theirs when missing.

  The crops read corpora from it too, through TamaGo's `go env GOMODCACHE` (checked 2026-12-10, 555 MB on this host):
  `modernc.org/ccorpus2 v1.6.0`'s gcc torture tests (`bin/llvmi`, `bin/rv64i-torture`, ci's `check-aot`), `modernc.org/cc/v4
  v4.29.7` (`bin/repr-c`, by its ziphash), repr/go's native corpora (`bin/lib/repr-go/native-corpus`, `plan-check`) and
  `bin/corpus-dedup`; a missing module is downloaded first, so keep the cache. The Mac VM has no `/root/go` (empty, removed by the user 2026-12-10): its C and
  torture runs set `GOMODCACHE` to the main checkout's `.tmp/q409/gomod` (ccorpus2 alone), and the other checks are this host's.
- **Fetched by the scripts into `.tmp/`**:
  - Clojure's suite's jars from Maven Central (`bin/clojure-tests`, checked by SHA-1);
  - Alpine 3.24.2's aarch64 netboot for the arm64 VM (`bin/box-arm64-vm`).
- **/dev/kvm**, for the box on amd64 (`bin/arbace-go --smoke --box`, `bin/box-vendor kvm-tests`).
