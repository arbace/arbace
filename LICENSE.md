# Licenses

All licenses of the code in this repository are collected here: first which license covers what (with each part's origin and the
compliance notes), then the license texts, each text once.

Arbace itself, all code and documentation in this repository not listed below, is Copyright (c) the Arbace authors and licensed
under the Eclipse Public License 1.0, the same license as Clojure (text below).

Arbace vendors code from the projects below; each part stays under its own license, reproduced in full in this file. Source files
keep the copyright and license notices they came with (EPL 1.0 §3 and the BSD 3-Clause License require it), but not the Java forms
that repr/java converts (`jdk/forms/`, `jdk/javac/forms/`, `test/java/`): there a file's first line names its source, and the notice
stands in the source. Some ports, named below, have no notice either. This file is the one place that states which license covers what.

How to read it: a heading of the coverage part names a license; each entry names the files or directories (in backticks), the
origin (repository and commit, tag or version, or the pinned tarball) and, where it matters, a compliance note. "Own" means
Arbace's own under the EPL 1.0. A phrase such as "text below, NAME" names the section of the license texts that holds the text.
Where several licenses' texts share paragraphs, the paragraphs are kept once, in the first section that has them, and the others
point to it.

### Eclipse Public License 1.0 (Arbace's own code and Clojure's)

Everything not listed elsewhere in this section is Arbace's own, Copyright (c) the Arbace authors.

- `arbace/`: the vendored Clojure, renamed `arbace.*` with its Java converted to Java forms. Origin:
  https://github.com/clojure/clojure at `98d735fab02f337cee654cb0629bddc09883a75a` (the frozen tree `clojure/` of the branch
  `arbace-for-java-26`; derivation in doc/VENDOR-NOTES.md). Not part of it, Arbace's own: the tools `arbace/classes/`,
  `arbace/repr/`, `arbace/build/`, `arbace/j2g/` and `arbace/c2j/`, except the ports listed in the sections below. A file in
  `arbace/` that is Arbace's own says so in its header (such as `arbace/lang/KeywordInvokeSite.ae`). The Go-build variants of
  vendored files (`arbace/lang/go/`, read by j2g only) derive from the files they vary; `arbace/lang/go/` now holds only the
  generated `CompilerNodes.ae` and `CompilerAOTFn.ae`.
- ASM, https://gitlab.ow2.org/asm/asm at `0460f74ba64230e5b846967c81a52628b5dd0596`, BSD 3-Clause License (text below, "ASM"): the
  frozen tree held it renamed `arbace.asm`, with Clojure's bytecode back end. No file of main derives from it now (`arbace/asm/`
  holds the assembly crop's assembler, Apache 2.0 with the LLVM Exceptions, nothing of ASM). Its license stays because the JVM
  jars the project uses embed it: `seed/arbace-seed.jar` (on the branch `arbace-for-java-26`) and the frozen jar of
  `arbace-for-java-26-v4`, the oracle's reference, built from its tag; and because `jdk/edge.edn` holds ASM's declarations.
- `arbace/lang/Murmur3.ae`: from Guava (Copyright (C) 2011 The Guava Authors), as included in Clojure, Apache License 2.0; the
  MurmurHash3 algorithm it implements was written by Austin Appleby and placed in the public domain.
- `arbace/repl.ae` (Copyright (c) Chris Houser) still carries a header naming the Common Public License 1.0, the EPL's
  predecessor; upstream Clojure distributes it under the EPL and ships no CPL text.
- `arbace/spec/` (`arbace/spec/alpha.ae`, `gen/alpha.ae`, `test/alpha.ae`): spec.alpha, https://github.com/clojure/spec.alpha at
  `v0.6.249` (`3d1efb353b8a95c699b4051ba8273568c21f874e`), Copyright (c) Rich Hickey; renamed `arbace.spec.*`.
- `arbace/core/specs/alpha.ae`: core.specs.alpha, https://github.com/clojure/core.specs.alpha at `v0.6.133-alpha10`
  (`75875946b7e827a1cec91ce645d5e1dcfc475e49`), under the repository's `LICENSE` (the file carries no notice); renamed
  `arbace.core.specs.alpha`.
- `test/oracle/forms/harvest/` and the expected results recorded from it (`test/oracle/expected/forms/harvest/`): forms harvested
  by `bin/oracle harvest` from the assertions of Clojure's test suite (https://github.com/clojure/clojure at
  `98d735fab02f337cee654cb0629bddc09883a75a`, `test/clojure/test_clojure/`), renamed `arbace.*`; as Clojure.
- `test/java-fixtures/forms/` (test/java-fixtures/README.md): the Java forms of Clojure's suite's Java fixtures (`test/java` of
  https://github.com/clojure/clojure at `98d735fab02f337cee654cb0629bddc09883a75a`; the files carry no notice, Copyright (c) Rich
  Hickey per Clojure's readme.txt), renamed by repr/clojure and converted by repr/java. `test/java-fixtures/provenance.edn` and
  `README.md` are Arbace's own.
- `go/`: jrt's hand-written Go forms (`go/arbace/jrt.ae`, `go/arbace/jrt/`) and the Go build's main package
  (`go/arbace/cmd/arbace/`), except the parts listed in the sections below.
- The kernel work's tools, fixtures and records, Arbace's own but for the files named at the end: `arbace/asm/`'s linker, archiver, object copier, readers of makefiles, of a script's sentences and of a shell's commands
  (`arbace/asm/{said,shell}.ae`), BTF and the unwinder's tables; `arbace/c/{btf,target}.ae`; `arbace/kernel/c2r/`, `arbace/kernel/native/`; `go/arbace/{x86m,a64m,twin}`; `bin/lib/kernel-*`; `tools/{abiprobe,kernel-link}/`;
  `c/target-aarch64/`, `c/target-i386/`, `asm/arm64/gcc-predefined.h`, `asm/kbuild/answers.edn` and `asm/amd64/gas-{note,pad}.edn` (gcc's and GNU as's answers, measured); `test/asm/` but its corpora;
  `test/core/{kernel,kernel-host,native-obj}/`. No text of the Linux kernel (GPL-2.0) is in them but the words and shapes named here: the kernel is read from the user's own copy of its sources, and so are the fixed words
  of its scripts, when `arbace/asm/{gentext,genmake}.ae` write a build's files. The files of `test/asm/gentext/said/` and `test/asm/genmake/said/` stand in the place of thirteen files of the kernel: `Makefile`,
  `init/Makefile`, `kernel/time/timeconst.bc`, `drivers/tty/vt/conmakehash.c`, `arch/x86/tools/{cpufeaturemasks,gen-insn-attr-x86}.awk`, `arch/x86/kernel/cpu/mkcapflags.sh`, `scripts/{mkcompile_h,orc_hash.sh,syscallhdr.sh,
  syscalltbl.sh,xen-hypercalls.sh}` and `scripts/kconfig/confdata.c`. Their sentences are ours. The order of what is printed, the names of the variables and the short expressions between the sentences are the kernel's, for the
  tools look for just these. The records beside the fixtures are measured outputs of GCC, GNU binutils, GNU make, pahole, LLVM and the kernel's build tools, run on files of our own; those of `test/asm/{gentext,genmake}/want/`
  were written by the kernel's scripts with sentences of our own in the place of theirs, and of what the scripts write in their own words only digests are kept. Names of the kernel's files, options, macros and variables stand where
  a rule or a test needs them. The warnings that `arbace/asm/regions.ae` gives are in objtool's words, so that the two can be compared, and the names of functions there and in `arbace/asm/orc.ae` are objtool's measured answers.
  Of objtool's source (GPL-2.0) the names of functions, the order of its steps and 158 lines were read, and no line was taken; the details are in doc/asm/KERNEL-OBJTOOL-SURVEY.md. `MODULE_LICENSE("GPL")` and
  `EXPORT_SYMBOL_GPL` in `test/core/kernel-host/` are data for a check of modules, no license of ours. `tools/kernel-link/xz.c` is ours and is built with liblzma (public domain, pinned with Python's libraries:
  `tools/pyi/clib/xz/lib.conf`). After musl (MIT, text below, "musl") in `test/core/kernel/`: `mach-longjmp.c` with the `mach-{amd64,arm64,riscv64}-longjmp*.s` made from it, and
  `rungs/{c/r7_string.c,go/r7_string/main.go,rust/r7_string.rs}`; in `test/core/native-obj/`, setjmp and longjmp of `hosted-again.main.c` and `hosted-leaves.main.c`.
- `test/asm/corpora/a64-box/board/boot_arm64.s` and `test/asm/corpora/a64-box/guest/cmd/bare/bare_arm64.s`: two of the box's
  arm64 assembly files, kept as the assembly crop's corpus `:a64-box` (`test/asm/corpora.edn`) when the box left at the fresh
  repository's trim (GG4; the box is arbace-2026's, `box/go/arbace/box/board/` and `guest/cmd/bare/`). `boot_arm64.s` vendored from
  go-whim, https://github.com/arbace/go-whim at `80c49bf53cd6340487ac623f3d6d135b77ac1db6` (`guest/tamago/board/`);
  `bare_arm64.s` rewritten in Go's assembly from go-whim's `guest/rt/entry_arm64.S`. go-whim's repository-wide `LICENSE` is Vim's
  licence, which covers the modified vim go-whim's README names as its product; these files are not derived from vim. Their
  history in go-whim has a single author, the user (`rhz`), and the files carry no other notice; the user stated (arbace-2026's
  doc/go/BOX-SURVEY.md §10) that they are licensed to Arbace under the EPL 1.0.
- `tools/tlsserver/`: the TLS test server of the TLS checks.

- `test/asm/corpora/a64-box/purego/` (`sys_arm64.s`, `sys_unix_arm64.s`, `zcallback_arm64.s`, `internal/fakecgo/asm_arm64.s` and
  `internal/fakecgo/trampolines_arm64.s`): purego's arm64 assembly, https://github.com/ebitengine/purego v0.11.1 (go.sum
  `h1:2zpWRSQNVKN4eKsKO9eM1ILDgWfYMY9GwqRmK6XeQ/0=`), as the box vendored it (arbace-2026's `box/go/arbace/box/purego/`), kept as
  corpus data of the assembly crop when the box left: Copyright 2022 The Ebitengine Authors, Apache License 2.0 (text below,
  "purego").

### BSD 3-Clause (Go, TamaGo and their relatives)

The Go tree meant here is TamaGo's go1.27.1, https://github.com/usbarmory/tamago-go at the tag `go1.27.1` (`VERSION` "go1.27.1",
the Go distribution with TamaGo's changes; the GOROOT pinned by `seed/goroot.sha256`, SHA-256
`5745170fd3c83cb77ec88bc50aee8606f0436e718c222b48376b5943ac0cebe5`). Each Go file's notice ("Copyright 20XX The Go Authors. All
rights reserved. Use of this source code is governed by a BSD-style license that can be found in the LICENSE file.") is kept in
the converted forms as `;;` lines. Text below: "Go: BSD 3-Clause License"; the notices of others in Go's files (FreeBSD's msun, Cephes,
Inferno, fiat-crypto and more): "Third-party parts of Go's standard library and of its compiler".

- `overlay/go/runtime/proc.ae`, `overlay/go/runtime/runtime2.ae` and `overlay/go/runtime/panic.ae`: `src/runtime/proc.go`,
  `runtime2.go` and `panic.go`, converted by `bin/repr-go read` and patched (doc/go/JRT-NOTES.md).
  `overlay/go/runtime/arbace_local.ae` and `overlay/go/runtime.ae` are Arbace's own (EPL 1.0).
- `overlay/go/reflect/arbace_named.ae` (goi's run-time named types, doc/go/GOI-SPEC.md): Arbace's addition to package `reflect`,
  written on `src/reflect/type.go`'s own types and helpers; under this license for the parts it adapts. `overlay/go/reflect.ae` is
  Arbace's own.
- `bin/lib/jsi/go-overlay/crypto/tls/handshake_client.go` (JSS93 (a), the user 2026-12-13): `src/crypto/tls/handshake_client.go`,
  Copyright 2009 The Go Authors, kept as Go text with its notice and patched (a Config whose `Rand` has a `SignatureSchemes()`
  method offers only those; and, JSS100 (a), a zone id taken as an address's only in Node's grammar for SNI), given to the Bun
  driver's own go builds by `go build -overlay`; its `.base.sha256` pins the original.
- `bin/lib/jsi/go-overlay/crypto/x509/parser.go` (JSS100 (a), the user 2026-12-13): `src/crypto/x509/parser.go`, Copyright The Go
  Authors, kept as Go text with its notice and patched (an IPv4-mapped IPv6 iPAddress SAN, and one of another length than 4 or 16,
  load as BoringSSL loads them; matching unchanged), given to the Bun driver's own go builds the same way; `parser.go.base.sha256`.
- `bin/lib/jsi/go-overlay/crypto/rsa/fips.go` (queue 695, DECISION 695-5 (a), not ruled): `src/crypto/rsa/fips.go`, Copyright 2024
  The Go Authors, kept as Go text with its notice and patched (SignPSS's SaltLength -23063 signs with an empty salt), given to the
  Bun driver's own go builds the same way; `fips.go.base.sha256`.
- `go/arbace/pytls.ae` and `go/arbace/pytls/` (the TLS stack under pyi's `_ssl`): Go's `src/crypto/tls` with its in-GOROOT
  dependencies (`src/vendor/golang.org/x/crypto`'s cryptobyte, chacha20poly1305, chacha20, internal/poly1305 and internal/alias;
  `src/crypto/internal/fips140/tls12` and `tls13`; `src/crypto/tls/internal/fips140tls`), patched (doc/python/pytls-vendor.md,
  pytls-vendor.diff) and converted. golang.org/x/crypto's LICENSE is the same text. The `arbace_*.go` files' new code is Arbace's,
  under the same license as the files it extends.
- `go/arbace/gomath.ae`, `go/arbace/gomath/`, `go/arbace/gomath/cmplx.ae` and `go/arbace/gomath/cmplx/` (queue 675's slice 6,
  674-Q4 (a): `math` and `math/cmplx` with no multiply-add fused, for scm's complex functions and mliri's `--complex-naive`): the
  pure-Go functions of `src/math` (`asin.go`, `asinh.go`, `atan.go`, `atan2.go`, `atanh.go`, `exp.go`, `hypot.go`, `log.go`,
  `log1p.go`, `pow.go`, `sin.go`, `sincos.go`, `sinh.go`, `trig_reduce.go`, `bits.go`'s constants) and of `src/math/cmplx`
  (`abs.go`, `asin.go`, `conj.go`, `exp.go`, `isinf.go`, `isnan.go`, `log.go`, `phase.go`, `pow.go`, `sin.go`, `sqrt.go`,
  `tan.go`), edited (the edits in each package's documentation: the assembly dispatch taken out, unused functions left out, every
  floating-point product converted by `tools/fmacheck -w`) and converted by `bin/repr-go read --full`. `gomath/doc.go`'s text is
  Arbace's, under the same license. Since slice 9 (675-M6 (d)) `go/arbace/gomath/` also holds `src/math`'s `acosh.go`, `cbrt.go`,
  `erf.go`, `erfinv.go`, `expm1.go`, `gamma.go`, `j0.go`, `j1.go`, `jn.go`, `lgamma.go`, `log10.go`, `tan.go` and `tanh.go`, and
  `asin.go`'s Acos and `exp.go`'s Exp2, edited the same way; and `go/arbace/gomath/gcamd64.ae` with `go/arbace/gomath/gcamd64/`,
  goi's math: `exp.go` and `log.go` port `src/math/exp_amd64.s` (its method and constants from Naoki Shibata's SLEEF, which its
  README places in the public domain, as the file's notice says) and `log_amd64.s` to Go, `acosh.go`, `asinh.go`, `erf.go`,
  `erfinv.go`, `gamma.go`, `j0.go`, `j1.go`, `jn.go`, `lgamma.go`, `log10.go`, `pow.go`, `sinh.go` and `tanh.go` are gomath's
  copies; `gcamd64/doc.go`'s and `gcamd64/gomath.go`'s text is Arbace's, under the same license.
- Excerpts of Go's standard library in repr/go's cases, tests and spec: `test/repr/go/cases/s14_2_utf8.go`
  (`src/unicode/utf8/utf8.go`), `s14_3_sort.go` (`src/sort/sort.go`, `zsortinterface.go`), `s02_search.go` (`src/sort/search.go`),
  their converted `.ae` forms, `test/repr/go/convert/search.go` with the expected forms
  `test/repr/go/convert/expected/s02_search.ae`, `s14_2_utf8.ae` and `s14_3_sort.ae`, and the code and forms in doc/go/SPEC.md §2,
  §14.2 and §14.3.
- `tools/gocmp/errorcheck.go`'s judge of errorcheck programs: `splitOutput`, `errorCheck`, `wantedErrors`, `matchPrefix`,
  `partitionStrings`, `replacePrefix` and the regexps of `// ERROR` comments, from `src/cmd/internal/testdir/testdir_test.go`. The
  rest of `tools/gocmp/` is Arbace's own.
- `tamago/` (tamago/README.md, doc/go/BOX-NOTES.md): the box guest's own Go as Go forms, converted by `bin/repr-go read`
  (`bin/tamago-vendor`), with the assembly, headers, embedded files and module files they came with:
  - `tamago/goroot/`: the standard library of the tree above, every package of `go list std` with Go files for `tamago/amd64` or
    `tamago/arm64` (but `internal/trace/traceviewer` and `encoding/json/internal/jsontest`, which embed third-party data), and the
    headers `src/runtime/cgo/abi_amd64.h` and `abi_arm64.h`: Copyright The Go Authors and, for TamaGo's additions, their authors
    as the files state.
  - `tamago/cmd/` (tamago/cmd/README.md): Go's toolchain, the 105 packages of `src/cmd/` that `cmd/compile`, `cmd/link` and
    `cmd/asm` build from, with `cmd/vendor/golang.org/x/telemetry/...` (vendored from https://go.googlesource.com/telemetry at the
    version `src/cmd/go.mod` names), their assembly, and `src/cmd/go.mod`, `go.sum`, `vendor/modules.txt` and
    `compile/default.pgo`.
- `asm/riscv64/go/cmd/vendor/golang_org/x/arch/riscv64/riscv64asm.ae` and `riscv64asm/` (asm/riscv64/go/README.md):
  golang.org/x/arch's `riscv64/riscv64asm` (https://go.googlesource.com/arch) at `v0.27.1-0.20260521044007-9c1a596a2c97`, as the
  tree's `src/cmd/vendor/modules.txt` pins it; its `LICENSE` is the Go text word for word but its first line, `Copyright 2015 The
  Go Authors.`.
- `go/arbace/repr/go/internal/syntax.ae` and `syntax/`: a renamed copy (`arbace/repr/go/internal/syntax`, by
  `arbace.repr.go.syntax/copy-texts`) of `tamago/cmd/`'s forms of `cmd/compile/internal/syntax`.
- `go/arbace/repr/go/internal/gc/`: a renamed copy (under `arbace/repr/go/internal/gc/`, by `arbace.go.gc/copy-texts`) of
  `tamago/cmd/`'s forms of `cmd/compile`'s closure (`cmd/compile/internal/...`, `cmd/internal/...`,
  `cmd/vendor/golang.org/x/telemetry/...`) and of `tamago/goroot/`'s forms of the internal packages it imports.
  `go/arbace/repr/go/gccompile/compile.ae`'s `Compile` is `src/cmd/compile/main.go`'s `main` ported as forms (Copyright 2015 The
  Go Authors).
- `wasm/web/arbace.js`, its part derived from `lib/wasm/wasm_exec.js` (the `Go` class, memory helpers, value table, id pool, the
  gojs imports, `run`, `_resume`, `_makeFuncWrapper`, `enosys`, `writeSync`, `constants`, the `process` stub; Copyright 2018 The
  Go Authors; its notice is kept at the top of the file, doc/wasm/ARBACE-JS-PROVENANCE.md). Nothing of
  `lib/wasm/wasm_exec_node.js` is in it. The rest of `arbace.js` and `wasm/web/index.html` are Arbace's own (EPL 1.0).
- `arbace/go/escape.ae`: a port to Arbace of gc's escape analysis and inliner: `src/cmd/compile/internal/escape/`,
  `inline/inl.go`, `inline/interleaved/interleaved.go`, `devirtualize/devirtualize.go`, `ir/scc.go`, `ir/reassignment.go`,
  `ir/fmt.go`, `types/fmt.go`, `loopvar/loopvar.go`, `typecheck/stmt.go`, `typecheck/subr.go`, `walk/expr.go`, `noder/writer.go`
  and `ssagen/intrinsics.go` (the amd64 entries, as data).
- `go/arbace/repr/go/gcsyntax/errors.ae`: besides Arbace's own driver, ports of gc's noder's pragma handling
  (`src/cmd/compile/internal/noder/noder.go`, `lex.go`, `writer.go`, `ir/node.go`) and of `types2`'s `range.go`, `stmt.go`,
  `index.go` and `operand.go` checks.
- `x509roots/` (`x509roots/go/arbace/x509roots/fallback/bundle.ae` and `bundle/`, with `bundle/bundle.der`; x509roots/README.md):
  the package `bundle` of the module `golang.org/x/crypto/x509roots/fallback`, https://go.googlesource.com/crypto at
  `3b414e3e8284a71c817c4d1009acdd5d3a464ff9` (version `v0.0.0-20261011195143-3b414e3e8284`, go.sum
  `h1:vbII1qQTqQ3ya1k/bfJWuHiUNzCkFD7LRbGiO3gSwVE=`), import path renamed `arbace/x509roots/fallback/bundle`, converted by
  `bin/x509roots-vendor`; `bundle.der` unchanged. Copyright 2023-2026 The Go Authors (the generated `bundle.go` carries no
  notice); the module's `LICENSE` is the Go text byte for byte. The certificates are the roots of Mozilla's NSS trust store,
  extracted from NSS's `certdata.txt`; by the user's decision they are recorded under NSS's licence as well, the Mozilla Public
  License 2.0 (text below), distributed unmodified. The Go build's executables contain them.

### C: repr/c and its corpora

- `arbace/repr/c/`: `lex.ae` and `pp.ae` (the lexer and preprocessor) port function by function modernc.org/cc/v4 v4.29.7 as
  go-whim carries it (https://github.com/arbace/go-whim at `80c49bf53cd6340487ac623f3d6d135b77ac1db6`, `crefactor/cc/scanner.go`,
  `cpp.go` and the parts of `etc.go` and `cc.go` they use); `parse.ae` ports likewise `crefactor/cc/parser.go` with go-whim's
  `c23.go` and the parts of `ast.go`, `ast2.go`, `cc.go` (`Builtin`), `etc.go` the parser uses; `tree.ae` holds the node types'
  table derived from cc's generated `ast.go` and the kinds' names of `stringer.go`. Copyright (c) 2014 The CC Authors, BSD
  3-Clause (text below, "cc (modernc.org/cc/v4) and go-whim's C23 delta"; each file carries cc's notice). What derives from
  go-whim's own C23 delta to cc (marked `go-whim`: the scanner's digit separators and `u8'a'`, the productions of `c23.go`) is
  licensed to Arbace by its author under the EPL 1.0, as are Arbace's changes (marked `Arbace:`). `arbace/repr/c.ae`,
  `convert.ae`, `print.ae`, `layout.ae` and `rtcheck.ae` port the rules of go-whim's `crefactor/cemit` and `crefactor/clisp` at
  the same commit, licensed to Arbace by their author under the EPL 1.0. The rest (`host.ae`, `ppcheck.ae`, `parsecheck.ae`,
  `check.ae`, `annot.ae`, written from N3220 and gcc 15.2's behaviour with nothing of cc's `check.go`, `type.go`, `value.go` or
  `abi.go`) and the helper `tools/ccdump/` (which imports go-whim's cc, or upstream's under its build tag `upstream`, and copies
  none of it; `tools/ccdump/types.go`) are Arbace's own.
- `test/c/c23/`: the 49 files of go-whim's `crefactor/c23conf/testdata/` at `80c49bf53cd6340487ac623f3d6d135b77ac1db6`, copied
  unchanged (each file's git blob as `test/c/corpora.edn` records it), licensed to Arbace by their author under the EPL 1.0; the
  files `pp_*.c`, `lib_*.c` and `pp_embed.dat` beside them are Arbace's own.
- `test/c/run/`, `test/c/judge/`, `test/c/synth/`: Arbace's own.

ci (`bin/ci`), C's eval, and its checker (against cc's checker) are Arbace's own, written from N3220 and gcc 15.2's documentation. GCC's
sources (GPL 3) were studied too, not copied, to learn what gcc accepts and how it computes; comments there cite the file and line.

### PSF License Agreement for Python 3.14 (CPython)

Ports to Arbace or Go, by hand, of CPython's C and Python sources. Origin: the release tarballs
https://www.python.org/ftp/python/3.14.10/Python-3.14.10.tar.xz (SHA-256
`de414a57119abef52784d8993e341d53aed635fc2b05c2607d9f98a2c5b72032`) and, for the 3.15 parts,
https://www.python.org/ftp/python/3.15.2/Python-3.15.2.tar.xz (SHA-256
`8b5536d280142ecf6cdfe15d12a21ba1c65e300bbf7b28a8d0cdb849575797de`; its LICENSE is the same bytes as 3.14.10's, the text below).
Copyright (c) 2001 Python Software Foundation, All Rights Reserved. The Unicode data of the 3.15 tables is under the Unicode
License V3 as CPython distributes it. The software CPython itself took from others (Mersenne Twister, SipHash24 and more), as far as these ports
follow it: text below, "CPython's incorporated software".

- `arbace/python/scope.ae` (pyi's scope analysis): `Python/symtable.c` and `Python/future.c`'s `future_parse` and
  `future_check_features`; with 3.15's deltas of `Python/symtable.c`, `codegen.c`, `compile.c` and `ast_preprocess.c` (also in
  `compile.ae`). `arbace/python.ae` and the rest of `arbace/python/` are Arbace's own (EPL 1.0).
- `arbace/repr/python/lex.ae`: `Parser/lexer/lexer.c` and `state.c`, the errors of `Parser/tokenizer/helpers.c`,
  `readline_tokenizer.c`'s underflow, `Python/Python-tokenize.c`'s iterator and `Lib/tokenize.py`'s `detect_encoding` (and 3.15's
  message). `arbace/repr/python/pegen.ae` (`Tools/peg_generator/pegen`'s metagrammar, `grammar.py`, `parser_generator.py`,
  `sccutils.py`, `c_generator.py`'s code shapes), `arbace/repr/python/peg.ae` (`Parser/pegen.c`, `Parser/action_helpers.c`, with
  3.15's helpers), `arbace/repr/python/parser.ae` (generated from `Grammar/python.gram`, its actions translated),
  `arbace/repr/python/parser315.ae` (generated by `arbace/repr/python/pegen.ae` from 3.15.2's grammar),
  `arbace/repr/python/ucn.ae` (`Modules/unicodedata.c`'s `_getcode` and its DAWG lookup). The rest of `arbace/repr/python/` and
  `tools/pydump/` are Arbace's own.
- `go/arbace/py/builtins_csv.ae`, `builtins_mmap.ae`: `Modules/_csv.c`, `Modules/clinic/_csv.c.h`, `Modules/mmapmodule.c`'s UNIX
  paths and `Modules/clinic/mmapmodule.c.h`.
- `go/arbace/py/builtins_io.ae`, `builtins_io_iobase.ae`, `builtins_io_bytesio.ae`, `builtins_io_stringio.ae`,
  `builtins_io_fileio.ae`, `builtins_io_buffered.ae`, `builtins_io_textio.ae`, `builtins_io_zguard.ae`: `Modules/_io/_iomodule.c`,
  `iobase.c`, `bytesio.c`, `stringio.c`, `fileio.c`, `bufferedio.c`, `textio.c` with their `clinic/*.c.h`, and 3.15.2's
  differences.
- `go/arbace/py/builtins_faulthandler.ae`, `builtins_lsprof.ae`, `builtins_termios.ae`, `builtins_tracemalloc.ae`,
  `monitoring.ae`: `Modules/faulthandler.c` with `Python/traceback.c`'s dump functions, `_lsprof.c`, `termios.c`, `_tracemalloc.c`
  with `Python/tracemalloc.c`'s API, `Python/instrumentation.c` and `legacy_tracing.c`'s call events.
- `go/arbace/py/sentinel.ae`, `frozendict.ae`, `builtins_unicodedata_table315.ae`, and the 3.15 parts of `builtins_math.ae`,
  `bytearray.ae`, `exc.ae`, `class.ae`, `attr.ae`, `sys.ae`, `builtins_unicodedata.ae`: 3.15.2's `Objects/sentinelobject.c`,
  `dictobject.c`'s frozendict, `Modules/mathintegermodule.c`, `bytearrayobject.c`'s `take_bytes`, `exceptions.c`'s
  `ImportError_repr`, `typeobject.c`'s slots, `Python/preconfig.c`'s UTF-8 mode, `unicodedata.c`'s 3.15 parts and the tables of
  `Objects/unicodetype_db.h`, `Modules/unicodedata_db.h`, `unicodename_db.h` (UCD 17.0.0), taken by
  `tools/pyi/unicodedata_table.py --suffix 315`.
- `go/arbace/py/lazyimport.ae` and the 3.15 parts of `import.ae`, `eval.ae`, `aot.ae`, `func.ae`, `sys.ae`, `registry.ae`,
  `load.ae`, `bytecode.ae`: 3.15.2's `Objects/lazyimportobject.c`, `Python/import.c`'s lazy imports, `ceval.c`'s
  `_PyEval_LazyImportName` and the reification of `_PyEval_LoadGlobalStackRef` and `_PyEval_LoadName`, `moduleobject.c`'s getattr,
  `sysmodule.c`'s lazy-import API, `initconfig.c`'s `config_init_lazy_imports`, `bltinmodule.c`'s `__lazy_import__`,
  `Lib/types.py`'s fallback.
- `go/arbace/py/builtins_ssl.ae`, `builtins_ssl_cert.ae`, `builtins_ssl_conn.ae` (pyi's `_ssl` over Go's crypto/tls): written
  after `Modules/_ssl.c`, `Modules/clinic/_ssl.c.h`, `Modules/_ssl/cert.c` and `distrusted_spki.h` (its digests copied). The OIDs,
  NIDs, names and alert reasons are values OpenSSL 3.5 gives (facts of its interface); the pipe adapter, cipher-string evaluator
  and DER walker, and the test certificates `test/python/pyi/ssl/` (with `ssl/levels/`), made with `openssl req`/`x509`, are
  Arbace's own (EPL 1.0).

### GNU LGPL 2.1 with the OCaml linking exception (OCaml)

Origin: the OCaml 5.5.0 release tarball, https://caml.inria.fr/pub/distrib/ocaml-5.5/ocaml-5.5.0.tar.xz (SHA-256
`fcc6ae665d1ec51d52510eaac7834a86a9806bf5a258bb7cca78733fccf015ba`), Copyright INRIA and its contributors; the files carry their
notices. Ports are by hand: most of those in `arbace/repr/ocaml/` keep the notices, those in `go/arbace/oi/` and
`jdk/ocaml/` do not. They are under the license of the text below, "The OCaml Core System"; the holders are listed in "OCaml's holders of
copyright".

- `go/arbace/oi.ae` and `go/arbace/oi/` (oi, the interpreter of OCaml's Lambda): the core (values, the compiler of Lambda,
  application, exceptions, effects, the toplevel) is Arbace's own (EPL 1.0); the externals are ports to Go of the runtime,
  `runtime/*.c`: `ext_num.ae`, `ext_str.ae` (ints.c, floats.c, str.c), `compare.ae`, `hash.ae`, `ext_array.ae`, `marshal.ae`
  (extern.c, intern.c), `ext_io.ae`, `ext_sys.ae` (sys.c, signals.c, gc_ctrl.c, weak.c, finalise.c, backtrace.c, memprof.c,
  domain.c), `ext_digest.ae` (md5.c, blake2.c, bigarray.c's minimal part, the LXM generator), `ext_lex.ae` (lexing.c, parsing.c),
  `ext_bigstring.ae`, the parts of `ext.ae`, `ext_domain.ae`, `exn.ae`, `run.ae` and `thread.ae` that follow obj.c, sync.c,
  domain.c, fiber.c and printexc.c, `ext_unix.ae` (otherlibs/unix's `unixsupport.c` and the C stubs of unix.ml's externals),
  `ext_unix_fd.ae`, `ext_thread.ae` (otherlibs/systhreads' `st_stubs.c`), `ext_unix_sock.ae`, `ext_signal.ae` (runtime/signals.c,
  otherlibs/unix's signals.c, kill.c, spawn.c, wait.c, itimer.c), `ext_str_re.ae` (otherlibs/str's `strstubs.c`),
  `ext_bigarray.ae` (bigarray.c's compare, serialization, float16, reshape; otherlibs/unix's `mmap_unix.c`), and
  `go/arbace/oi/ext_runtime_events.ae` (following `runtime/runtime_events.c` and
  `otherlibs/runtime_events/runtime_events_consumer.c`).
  The OCaml units oi compiles are not copied into the tree: `bin/oi stdlib` compiles them from the pinned tarball into `.tmp/oi/`:
  the Unix library (`otherlibs/unix/unix.mli`, `unix_unix.ml`, `unixLabels.ml{,i}`), the threads library, compiler-libs' units
  (`utils/`, `parsing/` with `boot/menhir/parser.ml` and `menhirLib.ml`, `typing/`, `file_formats/`, `lambda/` with
  `runtimedef.ml` generated by the tarball's own scripts, `bytecomp/`, `driver/`, the toplevel's `toplevel/` units and
  `tools/ocamltex.ml{,i}`, ocamlc, dumpobj and `tools/opnames.ml{,i}`), ocamldoc's `ocamldoc/` and the Str library, unmodified
  (`.tmp/oi/unixlib/`, `threadlib/`, `complib/`, `toplevel/`, `bytecomp/`, `ocamldoc/`, `strlib/`). The test data
  `test/ocaml/oi/testdata/` and the tables in `go/arbace/oi/lexdata*_test.ae` and `parsedata_test.ae` are outputs of the host's
  OCaml 5.5.0 over Arbace's own test programs.
- oi's C API on ci: `go/arbace/oicapi.ae`, `go/arbace/oicapi/`, `go/arbace/oi/ext_capi.ae` and `test/ocaml/capi/` (the headers
  `include/caml/*.h`, `runtime.c`, `main.c`, `cnodes.ae`) are Arbace's own (EPL 1.0), clean-room from OCaml's manual (chapter 22)
  without OCaml's headers or sources; `runtime.c`'s BLAKE2b is written from RFC 7693. Two exceptions, under this license:
  `test/ocaml/capi/include/caml/runtime_events.h` and `runtime_events_consumer.h` take their enumerations and declarations from
  `runtime/caml/runtime_events.h` and `otherlibs/runtime_events/caml/runtime_events_consumer.h`; `runtime.c`'s consumer over oi's
  ring is Arbace's own.
- `test/ocaml/depend/ocamldep.ml` (`bin/oi depend`): `driver/makedepend.ml` with its reading of a source and its arguments'
  parsing put in place of `driver/pparse.ml`'s and `driver/compenv.ml`'s.
- `test/ocaml/objinfo/oiobjinfo.ml`: modified from `tools/objinfo.ml` (Copyright INRIA and Mehdi Dogguy) and
  `driver/compile_common.ml`'s steps up to typing.
- `test/ocaml/toplevel/topeval.ml` and `test/ocaml/toplevel/trace.ml`: modified from `toplevel/byte/topeval.ml` (the Lambda
  written as oi's forms after `tools/ocdump/ocdump.ml`'s printer, Arbace's own) and `toplevel/byte/trace.ml`.
- `test/ocaml/ocamldoc/oicmi.ml` is Arbace's own (EPL 1.0), written against compiler-libs' interfaces.
- repr/ocaml's native reader: `arbace/repr/ocaml/lex.ae` (parsing/lexer.mll, the parts of stdlib/lexing.ml that update positions,
  utils/misc.ml's Utf8_lexeme), `docstrings.ae` (parsing/docstrings.ml), `ast.ae`'s constructors and docstring attributes
  (parsing/ast_helper.ml, docstrings.ml, location.ml's mkloc), `actions.ae` (parser.mly's header and actions), `report.ae`
  (parsing/location.ml's report printer, utils/format_doc.ml's pp_two_columns, stdlib/format.ml's break rule) and the generated
  `tables.ae` (parser.mly's automaton). `parser.ae`'s engine follows MenhirLib's (`boot/menhir/menhirLib.ml`: Engine,
  TableInterpreter) and `menhir.ae` follows Menhir 20250912's documented construction, reproduces nine rules of its standard
  library (standard.mly) and decodes MenhirLib's table format: under MenhirLib's terms (below, "Menhir and MenhirLib"). `ast.ae`'s
  dump (which ports Arbace's own tools/ocdump/ocdump.ml), `native.ae` and the LALR(1) construction of `menhir.ae` are Arbace's own
  (EPL 1.0).
- `arbace/repr/ocaml/prep.ae`: `mucppo` ports mucppo (Copyright 2023-2024 Marek Kubica,
  https://github.com/Leonidas-from-XIV/mucppo, as vendored in yojson 3.0.0's `lib/mucppo/mucppo.ml`), released by its notice under
  the CC0 1.0 Universal Public Domain Dedication (https://creativecommons.org/publicdomain/zero/1.0/); `sync-stdlib-docs` ports
  the perl substitutions of `tools/sync_stdlib_docs` (Copyright 2020 INRIA, John Whitington), under this license. The rest and
  `test/ocaml/own-build-controls.txt` are Arbace's own.
- `arbace/repr/ocaml/ocamllex.ae`: ports `lex/` (lexer.mll, parser.mly, cset.ml, table.ml, lexgen.ml, compact.ml, common.ml,
  output.ml, main.ml) and the parts of stdlib/set.ml it relies on. `bin/repr-ocaml ocamllex-check`, `test/ocaml/oc185.ae` and
  `test/ocaml/ocamllex/` are Arbace's own; `test/ocaml/ocamllex-expected.edn` records the host's ocamllex 5.5.0's output digests.
- `arbace/repr/ocaml/ocamlyacc.ae`: ports `yacc/` (main.c, reader.c, symtab.c, error.c, lr0.c, closure.c, warshall.c, lalr.c,
  mkpar.c, output.c, skeleton.c, verbose.c). yacc/ is Berkeley yacc as OCaml adapted it ("Based on public-domain code from
  Berkeley Yacc"; Berkeley yacc itself is public domain); each file carries INRIA's notice (Copyright 1996 INRIA) placing OCaml's
  adaptation under this license. `bin/repr-ocaml ocamlyacc-check` and `test/ocaml/ocamlyacc/` are Arbace's own;
  `test/ocaml/ocamlyacc-expected.edn` records the host's ocamlyacc outputs' digests.
- oi's native front end (doc/ocaml/TYPER.md), `arbace/repr/ocaml/typer/`: `types.ae` (typing/types.ml, btype.ml, ctype.ml,
  predef.ml, printtyp.ml with out_type.ml and oprint.ml), `env.ae` (env.ml, typetexp.ml, typedecl.ml, datarepr.ml, subst.ml,
  mtype.ml), `parmatch.ae` (patterns.ml, parmatch.ml), `typecore.ae` (typecore.ml, typemod.ml's structure items), `lambda.ae`
  (lambda.ml's helpers, switch.ml, printlambda.ml's names), `matching.ae`, `translcore.ae` (translcore.ml, translprim.ml,
  translmod.ml's bytecode structure, debuginfo.ml's Scoped_location), `simplif.ae`, `tmc.ae`, `typemod.ae` (typemod.ml,
  includemod.ml, mtype.ml's nondep_supertype), `translmod.ae`, `format.ae` (stdlib/format.ml's engine), `printtyp.ae` (oprint.ml's
  printers), `typeclass.ae`, `translclass.ae` (translobj.ml, translclass.ml), `valuerec.ae` (value_rec_check.ml's
  classification and judgments, value_rec_compiler.ml). `arbace/repr/ocaml/typer.ae` (the driver and the judge) and `bin/lib/oi/typer.bash`
  are Arbace's own; test/ocaml/typer/'s samples are Arbace's own, their `.out` files outputs of the host's OCaml 5.5.0 toplevel,
  the dumps of `test/ocaml/typer/oracle/` outputs of tools/ocdump on the host's compiler-libs.
- `jdk/ocaml/` (OCaml's runtime as Java forms, package `ocaml.rt`) and `arbace/o2j.ae` (Lambda to Java forms): the values,
  application and start (`Block`, `Closure`, `Pap`, `Native`, `Code`, `Exn`, `Exit`, `Fatal`, `I64`, `NInt`, `Custom`, `Rt`,
  `Main`, `Gil`, `Dom`, `TState`) and o2j are Arbace's own (EPL 1.0). The externals are ports to Java forms of oi's Go ports of
  the same runtime sources: `ExtNum`, `ExtStr`, `Compare`, `Hash`, `ExtArray`, `Marshal`, `ExtIo`, `Channel`, `Fd`, `ExtSys`,
  `ExtGc`, `ExtDigest`, `Blake2`, `ExtLxm`, `ExtBigarray`, `BigArray`, `ExtLex`, the parts of `ExtCore`, `Effects` and `Fiber`
  that follow obj.c, alloc.c, lazy.c, sync.c, domain.c and fiber.c, `ExtUnix`, `ExtSignal`, `ExtProc`, `ExtStrRe`, `BaOps`: under
  this license.

- `arbace/repr/ocaml/typer/types.ae` (typing/types.ml, btype.ml, ctype.ml's levels, unification, generalization and instances,
  predef.ml, printtyp.ml with out_type.ml and oprint.ml): ports of OCaml's typer, LGPL 2.1 with the linking exception like the
  rest of oi's native front end.

### GNU GPL 2 with the Classpath Exception (OpenJDK)

Origin: https://github.com/openjdk/jdk26u at `baf63fb` (JDK 26.0.2.1; `jdk/provenance.edn` records the commit). Copyright (c)
Oracle and/or its affiliates. Text below: "OpenJDK (jdk26u)". The tools `bin/jrt-convert` and `bin/javac-vendor` make these files
and verify them byte for byte.

- `jdk/` (jdk/README.md): the JDK's Java forms and resource data that the Go build reads.
  - `jdk/forms/`: Java forms converted by repr/java from jdk26u's Java sources: the files jrt translates, of java.base
    (`src/java.base/{share,unix,linux}/classes`) and of other modules (`jdk/sources.txt` names each file's module), the sources the JDK
    build generates (`CharacterData*`, java.nio's buffers, `ScopedMemoryAccess`, the CLDR locale data, `LocaleEquivalentMaps`, the
    JCA's `sun.security.util.math.intpoly` fields made by the build's `FieldGen`; generated by `bin/jrt-convert` with jdk26u's
    build tools from jdk26u's data) and `jdk/internal/jrt/LocaleDataIndex` (generated by `test/jrt/jrt_sources.ae`). The
    third-party data they hold is under the licenses below (the Unicode Character Database's, ICU4J's and CLDR's under the Unicode
    License V3). Form files converted from jrt's own Java (the first line names `overlay/jdk/java.base/...`) are under
    `overlay/jdk/`'s licenses (below). Some of the sources have a notice of a third party (java.time, the PKCS#11 wrapper, Taligent and
    IBM, SAX, FundsXpress, Apache Xerces and others): the texts and the files are below, "The JDK's other third-party notices (in jdk26u)".
  - `jdk/data/`: the JDK's resource data (below, "The JDK's resource data").
  - `jdk/provides.txt`: the world's module provides, generated by `bin/jrt provides` from jdk26u's `module-info.java` files (names
    of services and providers).
  - `jdk/edge.edn` (j2g's edge, recorded by `bin/j2g-edge`): the declarations (names, modifiers, signatures, constants,
    annotations) of the classes outside the forms, as the JVM reports them: of the JDK's classes under GPL 2 with the Classpath
    Exception; of ASM's (the frozen jar's) and Arbace's runtime classes, their sources' licenses (ASM's BSD 3-Clause, the EPL
    1.0).
  - `jdk/sources.txt`, `jdk/provenance.edn`, `jdk/README.md`: Arbace's own (EPL 1.0).
  - `jdk/javac/` (javac's forms; `bin/javac-vendor`): `jdk/javac/forms/`, converted by repr/java from jdk26u's
    `src/jdk.compiler/share/classes`, `src/java.compiler/share/classes`,
    `src/jdk.internal.opt/share/classes/jdk/internal/opt/CommandLine.java`, the sources the JDK build generates for jdk.compiler
    (`support/gensrc/jdk.compiler`, generated by `bin/javac-vendor` from the `.properties` with the build's langtools tools;
    `FlagsEnum` from `Flags.java`), 6 files of `src/java.base/share/classes` (`jdk/javac/sources.txt` lists them; each form
    file's first line names its source), jdk.javadoc's doclint (`src/jdk.javadoc/share/classes/jdk/javadoc/internal/doclint/`:
    Checker, DocLint, Env, Messages; `.../html/HtmlAttr.java`, `HtmlTag.java`; `.../tool/AccessLevel.java`; its resource bundles
    generated from the `doclint*.properties`, `support/gensrc/jdk.javadoc/jdk/javadoc/internal/doclint/resources/`), the JDK
    build's tools that `bin/jrt-convert`'s generate step runs (`make/jdk/src/classes/build/tools/`, with interim copies of
    `src/java.base/share/classes/java/time/zone/` in package `build.tools.tzdb`), the langtools tools
    `make/langtools/tools/compileproperties/`, `propertiesparser/` and `flagsgenerator/`, and java.xml's SAX parser and the
    classes it names (`overlay/jdk/javac/closure.txt`, from `src/java.xml/share/classes`), and files of
    `src/java.xml.crypto/share/classes`: each form file is under its source's license, GPL 2 with the Classpath Exception, or, for
    files derived from Apache Xerces (`src/java.xml/share/legal/xerces.md`) or Apache Santuario
    (`src/java.xml.crypto/share/legal/santuario.md`; "Licensed to the Apache Software Foundation (ASF)"), the Apache License 2.0 (text
    below, "Murmur3 (Guava)"); `org.w3c.dom`'s are under the W3C's license and the CUP runtime's under CUP's (texts below, "The JDK's
    other third-party notices (in jdk26u)", with Apache's own notices). Form files
    converted from jrt's own Java for javac's world (the first line names `overlay/jdk/javac/...`) are under `overlay/jdk/`'s
    licenses.
  - `jdk/javac/edge.edn`: declarations of the JDK's classes, as `jdk/edge.edn`. `jdk/javac/sources.txt`,
    `jdk/javac/provenance.edn`, `jdk/javac/platform.sha256` (the pin of javac on Arbace's platform): Arbace's own (EPL 1.0).
  - The own platform: `jdk/javac/platform-gensrc.tar.xz` (the generated sources of jdk26u's 16 modules that have some, made by the
    JDK build's own tools on javac's tool from jdk26u's templates and data; each file keeps its template's notice, if it has one, and
    jdk.localedata's CLDR-derived files the Unicode License, jdk26u's `src/java.base/share/legal/cldr.md`, as the CLDR data
    below), `jdk/javac/platform-records/` (`java.base/jdk/internal/lang/CaseFolding.java`, the build's generated file;
    `java.base/lib/security/cacerts`, the build image's, as `jdk/data/lib/security/cacerts`), and
    `jdk/javac/platform-own-known.edn`, `platform-gensrc-known.edn`, `platform-descriptors-known.edn`, `platform-build.edn`,
    `platform-gensrc.edn` (Arbace's own, EPL 1.0).

### zlib License (zlib 1.3.2 and its ports)

Copyright (C) 1995-2026 Jean-loup Gailly and Mark Adler (https://zlib.net), and the Arbace authors for the ports. Text below:
"zlib: zlib License".

- `overlay/jdk/java.base/java/util/zip/Deflater.java` and `Inflater.java`: jrt's ports to Java of zlib 1.3.2's compressor and
  decompressor as jdk26u bundles it (`src/java.base/share/native/libzip/zlib/`: `deflate.c`, `deflate.h`, `trees.c`, `inflate.c`,
  `inflate.h`, `inftrees.c`, `inftrees.h`); their public APIs follow jdk26u's documented `java.util.zip.Deflater` and `Inflater`.
- `go/arbace/py/zlib_zutil.ae`, `zlib_deflate.ae`, `zlib_trees.ae`, `zlib_inflate.ae` (pyi's module `zlib`): zlib 1.3.2 ported to
  Go from the two Java ports and, for the paths they leave out (deflate_rle, Z_FIXED, the gzip wrapper, inflate's gzip header),
  zlib's C (deflate.c, trees.c, inflate.c, inftrees.c).
- `go/arbace/js/bun/zlibdeflate.ae` and `zlibinflate.ae` (node:zlib on the Bun host): zlib 1.3's `deflate.c`, `trees.c`, `inflate.c`
  and `inftrees.c` ported to Go.

### C libraries compiled for pyi (`go/arbace/clib/`)

Each is built by ci's builder into one node program, generated by `bin/pyi-clib build NAME`, with the part of musl 1.2.6 it
reaches (https://musl.libc.org/releases/musl-1.2.6.tar.gz, pinned in test/c/corpora.edn; Copyright (C) 2005-2020 Rich Felker, et
al., MIT, text below "musl") and a glue file of Arbace's own under `tools/pyi/clib/` (EPL 1.0). The tarballs are those CPython
3.14.10's `Misc/externals.spdx.json` pins, from https://github.com/python/cpython-source-deps. The Go side of each Python module
is a port of the CPython 3.14.10 tarball's module source (PSF License, above); `go/arbace/clib.ae`, `go/arbace/clib/clib.ae` and
`clib_test.ae`, the host they run on, are Arbace's own.

- Expat, `go/arbace/expat.ae`, `go/arbace/expat/` (for pyi's `pyexpat`): Expat 2.9.0 (`Modules/expat/` of the CPython 3.14.10
  tarball, https://www.python.org/ftp/python/3.14.10/Python-3.14.10.tar.xz, SHA-256 `de414a57...b72032`; xmlparse.c's first line
  names Expat's commit `e3ca8454...` "2.9.0+"): `xmlparse.c`, `xmltok.c`, `xmltok_impl.c`, `xmltok_ns.c`, `xmlrole.c`, `xcs.c`,
  `siphash.h` and the headers they need ported to Go statement for statement, with `go/arbace/pyexpat.ae` and `go/arbace/pyexpat/`
  (package `arbace/pyexpat`, a port of `Modules/pyexpat.c`, PSF License). Expat: Copyright (c) 1998-2000 Thai Open Source Software
  Center Ltd and Clark Cooper, Copyright (c) 2001-2025 Expat maintainers, each file with its own list of holders, MIT (text below
  "Expat"); but `go/arbace/expat/siphash.ae`, siphash.h's port (SipHash-2-4 by William Ahern after Jean-Philippe Aumasson's and
  Daniel J. Bernstein's reference), under the CC0 1.0 Universal Public Domain Dedication its notice states
  (https://creativecommons.org/publicdomain/zero/1.0/).
- bzip2, `go/arbace/clib/bzip2.ae`, `go/arbace/clib/bzip2/`: bzip2 1.0.8 (`blocksort.c`, `huffman.c`, `crctable.c`, `randtable.c`,
  `compress.c`, `decompress.c`, `bzlib.c` and headers) of
  https://github.com/python/cpython-source-deps/archive/refs/tags/bzip2-1.0.8.tar.gz (SHA-256 `ab8d1b0c...7427e2`) with
  `tools/pyi/clib/bzip2/pybz2.c`: Copyright (C) 1996-2019 Julian R Seward, bzip2's license (text below "bzip2").
  `go/arbace/pybz2.ae`, `go/arbace/pybz2/` (package `arbace/pybz2`): a port of `Modules/_bz2module.c` (PSF).
- XZ Utils, `go/arbace/clib/xz.ae`, `go/arbace/clib/xz/`: XZ Utils 5.2.5's liblzma (`src/liblzma`'s `liblzma.la` files and
  `src/common/tuklib_physmem.c`) of https://github.com/python/cpython-source-deps/archive/refs/tags/xz-5.2.5.tar.gz (SHA-256
  `a15c168e...ad282`) with `tools/pyi/clib/xz/pylzma.c` (`tools/pyi/clib/xz/config.h` is the tarball's configure's output): public
  domain (text below "XZ Utils"). `go/arbace/pylzma.ae`, `go/arbace/pylzma/` (package `arbace/pylzma`): a port of
  `Modules/_lzmamodule.c` (PSF).
- zstd, `go/arbace/clib/zstd.ae`, `go/arbace/clib/zstd/`: zstd 1.5.7 (`lib/common`, `lib/compress`, `lib/decompress`,
  `lib/dictBuilder`) of https://github.com/python/cpython-source-deps/archive/refs/tags/zstd-1.5.7.tar.gz (SHA-256
  `f24b5247...499c8e`) with `tools/pyi/clib/zstd/pyzstd.c`: Copyright (c) Meta Platforms, Inc. and affiliates; zstd is dual
  licensed (BSD or GPLv2) and taken under the BSD License of its `LICENSE` (text below "zstd"). `go/arbace/pyzstd.ae`,
  `go/arbace/pyzstd/` (package `arbace/pyzstd`): a port of `Modules/_zstd/` (PSF); `tools/pyi/clib/refmod.bash`, Arbace's own,
  builds that module unchanged for the reference (not kept).
- SQLite, `go/arbace/clib/sqlite.ae`, `go/arbace/clib/sqlite/`: SQLite 3.50.4's amalgamation (`sqlite3.c`, `sqlite3.h`) of
  https://github.com/python/cpython-source-deps/archive/refs/tags/sqlite-3.50.4.0.tar.gz (SHA-256 `fb5ab81f...31e8d0`) with
  `tools/pyi/clib/sqlite/pysqlite.c`: public domain (text below "SQLite"). `go/arbace/pysqlite3.ae`, `go/arbace/pysqlite3/`
  (package `arbace/pysqlite3`): a port of `Modules/_sqlite/` (Copyright (C) 2004-2010 Gerhard Häring, under the zlib-style notice
  its files carry, and the Python Software Foundation, PSF).
- CPython's own C, compiled unmodified against its `Include/` (the release tarball test/python/corpora.edn pins,
  `:cpython-3.14.10`, SHA-256 `de414a57...b72032`; Copyright (c) 2001 Python Software Foundation, PSF License) with Arbace's own
  glue (EPL 1.0):
  - `go/arbace/clib/ctypestest.ae`, `go/arbace/clib/ctypestest/` (the C world of pyi's ctypes and C API):
    `Modules/_ctypes/_ctypes_test.c` and `_ctypes_test_generated.c.h`, `Modules/_testlimitedcapi.c` and
    `Modules/_testlimitedcapi/`, `Modules/_testcapimodule.c` (with `Modules/_testcapi_feature_macros.inc` inlined) and parts of
    `Modules/_testcapi/`, `Modules/_testclinic.c` (with `Modules/clinic/_testclinic.c.h`, `_testclinic_depr.c.h`),
    `_testclinic_limited.c`, `Modules/_testbuffer.c`, `Modules/_testmultiphase.c` (with its clinic header),
    `Modules/_testsinglephase.c`, and the accelerators `Modules/_datetimemodule.c`, `Modules/_decimal/_decimal.c` (over libmpdec,
    `Modules/_decimal/libmpdec/`, Copyright (c) 2008-2020 Stefan Krah, BSD 2-Clause, text below "libmpdec"),
    `Modules/_zoneinfo.c`, `Modules/_elementtree.c` (over the tarball's Expat, `Modules/expat/`, MIT), `Modules/_pickle.c` (with
    `Modules/clinic/_pickle.c.h`) and `Modules/_json.c`, through the glue files `tools/pyi/clib/ctypestest/accel_*.c`
    (`accel_elementtree.c` copies `Modules/pyexpat.c`'s capsule table and unknown-encoding handler, `accel_pickle.c`
    `Objects/bytesobject.c`'s `_PyBytesWriter` functions and `Python/codecs.c`'s `Py_hexdigits`; PSF); their export tables are
    `tools/pyi/lib-dynload/*.arbace-314.so`. Arbace's own: `tools/pyi/clib/ctypestest/pyctypes_test.c` and `pycapi.c` (but its
    `_Py_ctype_table`, `_Py_ctype_tolower`, `_Py_ctype_toupper` are the tables of `Python/pyctype.c` and its
    `_Py_ascii_whitespace` that of `Objects/unicodeobject.c`; PSF). `tools/pyi/capi/include/pyconfig.h`: Arbace's own
    configuration for CPython's `Include/`. `go/arbace/pyctypes.ae` and `go/arbace/pyctypes/` (package `arbace/pyctypes`):
    libffi's part over ci, Arbace's own, written from libffi's documented interface (`ffi_prep_cif`, `ffi_call`,
    `ffi_prep_closure_loc`; no libffi code); the rest a port (PSF) of `Modules/_ctypes/` and, in `capi_limited.ae`,
    `capi_objects.ae`, `capi_types.ae`, `capi_more.ae`, `capi_mirror.ae` (the layouts of `Include/cpython/`,
    `Objects/typeslots.inc`'s offsets, `PyType_Ready`'s part), `capi_unicode.ae`, `capi_getargs.ae`, `capi_heaptype.ae`,
    `capi_parts.ae`, `capi_port.ae`, `capi_watchers.ae`, `capi_monitoring.ae`, of the C API's functions in CPython's `Objects/`
    and `Python/` (`unicodeobject.c`, `getargs.c`, `abstract.c`, `typeobject.c`, `funcobject.c`, `codecs.c`, `pytime.c`,
    `errors.c`, `longobject.c`, `dictobject.c`, `ceval.c`'s `PyEval_EvalCodeEx`, `codeobject.c`, `context.c`,
    `instrumentation.c`).
  - `tools/pyi/clib/pytokenizer/` and `go/arbace/clib/pytokenizer.ae`, `go/arbace/clib/pytokenizer/` (lex-check's own reference):
    CPython's C tokenizer, `Parser/lexer/` (`lexer.c`, `state.c`, `buffer.c`), `Parser/tokenizer/helpers.c`,
    `readline_tokenizer.c`, `Parser/token.c`, `Python/Python-tokenize.c` (with its clinic header), `Objects/unicodectype.c` (with
    `unicodetype_db.h`), `Python/pyctype.c`, with `tools/pyi/clib/pytokenizer/tokharness.c`, Arbace's own but for its copies (PSF,
    marked in the file) of `Objects/unicodeobject.c`'s `_PyUnicode_ScanIdentifier` and `_Py_ascii_whitespace` and
    `Parser/pegen.c`'s three `_PyPegen_byte_offset_to_character_offset*` functions.
  - `tools/pyi/clib/pyparser/` and `go/arbace/clib/pyparser.ae`, `go/arbace/clib/pyparser/` (parse-check's own reference):
    CPython's parser, `Parser/parser.c`, `pegen.c`, `pegen_errors.c`, `action_helpers.c`, `string_parser.c`, `peg_api.c`,
    `Python/Python-ast.c`, `asdl.c`, `pyarena.c`, `future.c`, `ast_preprocess.c`, `mystrtoul.c`, the tokenizer's files above with
    `Parser/tokenizer/string_tokenizer.c` and `utf8_tokenizer.c`, with `tools/pyi/clib/pyparser/parseharness.c`, Arbace's own but
    for its copies (PSF, marked in the file) of `Modules/unicodedata.c`'s normalization and name lookup (Copyright (c) Corporation
    for National Research Initiatives; the tables are read from the tarball's `Modules/unicodedata_db.h` and `unicodename_db.h` at
    run time), `Objects/unicodeobject.c`'s `_PyUnicode_DecodeUnicodeEscapeInternal2`, `_PyUnicode_ScanIdentifier` and
    `_Py_ascii_whitespace`, `Objects/bytesobject.c`'s `_PyBytes_DecodeEscape2`, `Objects/longobject.c`'s `_PyLong_DigitValue`,
    `Python/ast.c`'s `_PyAST_GetDocString`, `Python/pystrcmp.c`'s `PyOS_mystrnicmp` and `Python/codegen.c`'s `_Py_CArray_*`.

#### jrt's Go forms following jdk26u

`decodeUTF16` and `encodeUTF16` in `go/arbace/jrt/codec.ae`, and `indent`, `stripIndent` and `translateEscapes` in
`go/arbace/jrt/string.ae` follow `src/java.base/share/classes/sun/nio/cs/UnicodeDecoder.java`, `UnicodeEncoder.java` and
`java/lang/String.java` of jdk26u at `baf63fb` (GPL 2 with the Classpath Exception).

#### The JDK's resource data (`jdk/data/`)

`bin/jrt-convert update` writes them from https://github.com/openjdk/jdk26u at `baf63fb`; `bin/j2g --program` embeds them, so the
Go build's executables carry them.

- `jdk/internal/icu/impl/data/icudata/nfc.nrm`, `nfkc.nrm` and `ubidi.icu` (copied) and `sun/net/idn/uidna.spp` (ICU4J's
  StringPrep profile for IDNA, RFC 3491): ICU4J's data (ICU 78.1, jdk26u's `src/java.base/share/legal/icu.md`), under the ICU4J
  License, the Unicode License V3 (text below).
- `conf/net.properties`: jdk26u's `src/java.base/share/conf/net.properties` followed by `src/java.base/unix/conf/net.properties`
  (as `make/modules/java.base/Copy.gmk` makes it), Copyright (c) Oracle and/or its affiliates, GPL 2 with the Classpath Exception.
- `java/lang/uniName.dat`: generated as the JDK build does (`make/modules/java.base/Gendata.gmk`:
  `make/jdk/src/classes/build/tools/generatecharacter/CharacterName.java` on
  `src/java.base/share/data/unicodedata/UnicodeData.txt`): the character names of the Unicode Character Database 17.0.0, Unicode
  License V3 (jdk26u's `src/java.base/share/legal/unicode.md`).
- `lib/tzdb.dat`: generated as the JDK build does (`make/modules/java.base/gendata/GendataTZDB.gmk`:
  `make/jdk/src/classes/build/tools/tzdb/TzdbZoneRulesCompiler.java` on `src/java.base/share/data/tzdata/`, tzdata2026b): the IANA
  time zone database, public domain as each file states ("This file is in the public domain"), in jdk26u's copies under jdk26u's
  GPL 2 with the Classpath Exception.
- java.xml's resources (as `make/modules/java.xml/Java.gmk` puts them into the module; `.properties` files cleaned of comments and
  sorted by `make/common/JavaCompilation.gmk`'s rule, `bin/jrt-convert`'s `xml_clean`), from `src/java.xml/share/classes`:
  `com/sun/org/apache/xerces/internal/**/*.properties` (Apache Xerces' messages; `src/java.xml/share/legal/xerces.md`),
  `com/sun/org/apache/xalan/internal/res/XSLTInfo.properties` and `com/sun/org/apache/xml/internal/serializer/*.properties`
  (Apache Xalan's; `xalan.md`), under the Apache License 2.0 (text below, "Murmur3 (Guava)");
  `javax/xml/catalog/CatalogMessages.properties`, `jdk/xml/internal/jdkcatalog/JDKCatalog.xml` and
  `jdk/xml/internal/jdkcatalog/java/dtd/*.dtd`, Copyright (c) Oracle and/or its affiliates, GPL 2 with the Classpath Exception;
  and the JDK catalog's W3C files, `jdk/xml/internal/jdkcatalog/w3c/` (XML Schema 1.0's DTDs and schemas, XHTML 1.0's and 1.1's
  DTDs, modules and schemas, the XML specifications' DTD, the `xml:` namespace's schema), Copyright World Wide Web Consortium,
  each under its W3C notice as jdk26u's `src/java.xml/share/legal/` records it (`schema10part1.md`, `schema10part2.md`,
  `xhtml10.md`, `xhtml10schema.md`, `xhtml11.md`, `xhtml11schema.md`, `xmlspec.md`, `xmlxsd.md`; texts below, "The JDK catalog's
  W3C files").
- java.xml.crypto's resources, from `src/java.xml.crypto/share/classes`:
  `com/sun/org/apache/xml/internal/security/resource/xmlsecurity_en.properties`, `config.dtd`, `config.xml`: Apache Santuario's
  (`src/java.xml.crypto/share/legal/santuario.md`; notice "Licensed to the Apache Software Foundation (ASF)"), Apache License 2.0.
- `conf/security/java.security`: generated as the JDK build does
  (`make/jdk/src/classes/build/tools/makejavasecurity/MakeJavaSecurity.java` on `src/java.base/share/conf/security/java.security`
  for linux): jdk26u's file, GPL 2 with the Classpath Exception.
- java.base's CLDR locale data of the root and English locales (`sun.text.resources.cldr.FormatData`, `FormatData_en`,
  `sun.util.resources.cldr.TimeZoneNames`, `TimeZoneNames_en`, `CalendarData`, `sun.util.cldr.CLDRBaseLocaleDataMetaInfo`,
  `java.time.format.ZoneName`), generated by `bin/jrt-convert` as the JDK build does
  (`make/jdk/src/classes/build/tools/cldrconverter/` on `make/data/cldr/common`, CLDR 48): the Unicode Common Locale Data
  Repository's data, Unicode License V3 (`src/java.base/share/legal/cldr.md`), in sources generated by jdk26u's tool under GPL 2
  with the Classpath Exception. Likewise jdk.localedata's CLDR data of the locales `bin/jrt-convert` selects (`JRT_LOCALES`: none
  by default; `common`, the 27 locales of `test/jrt/jrt_sources.ae`'s `text-locales` with their parents; `all`), generated by the
  same `CLDRConverter` (`sun.text.resources.cldr.ext.FormatData_*`, `sun.util.resources.cldr.ext.TimeZoneNames_*`,
  `CurrencyNames_*`, `LocaleNames_*`, and java.base's `CurrencyNames`, `LocaleNames`). With them, jdk26u's own files: the JRE
  collation rules (`src/jdk.localedata/share/classes/sun/text/resources/ext/CollationData_*.java`,
  `sun/text/resources/CollationData.java`, `sun/util/locale/provider/CollationRules.java`), `java/util/currency.data` (from
  `src/java.base/share/data/currency/CurrencyData.properties` by `build/tools/generatecurrencydata/`),
  `sun/text/resources/WordBreakIteratorData`, `LineBreakIteratorData`, `SentenceBreakIteratorData` (from `BreakIteratorRules.java`
  and `UnicodeData.txt` by `build/tools/generatebreakiteratordata/`: GPL 2 with the Classpath Exception, the Unicode License V3
  for the character data), all GPL 2 with the Classpath Exception.
- Code transcribed from jdk26u for the locales: `overlay/jdk/java.base/sun/util/resources/LocaleData.java`,
  `sun/util/cldr/CLDRParentLocales.java`, and additions to `ResourceBundle.java` (`Control`), `Calendar.java` (week parameters,
  display names), `LocaleProviderAdapter.java`, `LocaleResources.java`, `CalendarDataUtility.java`,
  `ResourceBundleBasedAdapter.java` (from `java/util/ResourceBundle.java`, `Calendar.java`, `sun/util/resources/LocaleData.java`,
  `sun/util/locale/provider/{LocaleProviderAdapter,JRELocaleProviderAdapter,LocaleResources,CalendarDataUtility,ResourceBundleBasedAdapter}.java`,
  `sun/util/cldr/CLDRLocaleProviderAdapter.java`); `test/jrt/jrt_sources.ae`'s `default-list` and `cldr-candidates` follow their
  candidate lists; `overlay/jdk/variants/BreakIteratorResourceBundle.ae` keeps the code of the method it replaces
  (`sun/util/resources/BreakIteratorResourceBundle.java`).
- The executables also hold translated jdk26u code derived from Unicode's and ICU's work (the `CharacterData*` tables generated
  from the Unicode Character Database, `jdk.internal.icu`'s normalizer ported from ICU4J): those files are
  covered by GPL 2 with the Classpath Exception and, for their Unicode and ICU parts, by the licenses below.

### repr/java's native lexer and parser (GPL 2 with the Classpath Exception)

`arbace/repr/java/lex.ae` and `arbace/repr/java/parse.ae`: Arbace forms porting method by method https://github.com/openjdk/jdk26u
at `baf63fb`, `src/jdk.compiler/share/classes/com/sun/tools/javac/`'s `parser/UnicodeReader.java`, `JavaTokenizer.java`,
`JavadocTokenizer.java` (its comments), `Tokens.java`, `JavacParser.java`, `tree/TreeInfo.java` (`getStartPos`, `getEndPos` and
the helpers the parser calls) and `TreeMaker.java` (its factories' positions). Copyright (c) Oracle and/or its affiliates; each
file carries the notice of the files it ports.

- `arbace/repr/java/tree.ae` (non-javac branches of `skip-parens`, `tree-name`, `full-name`, `diamond?`, `class-kind`):
  reimplement `tree/TreeInfo.java`'s `skipParens`, `name`, `fullName`, `isDiamond` and `tree/JCTree.java`'s `JCClassDecl.getKind`.
- `arbace/repr/java/decls.ae`, `arbace/repr/java/scope.ae`, `arbace/repr/java/expr.ae`, `types.ae`, `arbace/repr/java/nattr.ae`,
  and the later tiers `overload`, `infer`, `sym` (repr/java's native attribution, the declarations, scope, members, types,
  overload and inference tiers): Arbace forms reimplementing for the native parser's trees, from https://github.com/openjdk/jdk26u
  at `baf63fb`, `src/jdk.compiler/share/classes/com/sun/tools/javac/`'s `comp/Check.java`, `Resolve.java`, `TypeEnter.java`,
  `MemberEnter.java`, `Enter.java`, `ConstFold.java`, `Annotate.java`, `Attr.java` (the visit methods),
  `MatchBindingsComputer.java`, `Flow.java`'s `AliveAnalyzer`, `code/Types.java`, `code/Symbol.java`, `code/Flags.java` and the
  further files listed below; each file carries the notice, except `attr.ae` and `sym.ae`.
- The tiers' further sources, all of `src/jdk.compiler/share/classes/com/sun/tools/javac/` (the overload, inference and
  last-decline tiers: `arbace/repr/java/overload.ae`, `arbace/repr/java/infer.ae`, `attr.ae`, `model.ae`, with the choices in
  `arbace/repr/java/expr.ae` and ClassReader's method flags, inner constructors, synthetic members and deprecation flags in
  `decls.ae`): `comp/Resolve.java`, `comp/Infer.java`, `comp/InferenceContext.java`, `comp/DeferredAttr.java`,
  `comp/ArgumentAttr.java`, `comp/Operators.java`, `comp/Attr.java`, `comp/Flow.java`, `comp/Check.java`, `comp/TypeEnter.java`,
  `comp/MemberEnter.java`, `code/Type.java` (`UndetVar`), `code/Types.java`, `code/Symbol.java`, `code/Symtab.java`,
  `code/Scope.java`, `code/ClassFinder.java`, `jvm/ClassReader.java`, `tree/TreeInfo.java` (`isExpressionStatement`),
  `util/GraphUtils.java` (`tarjan`).

Files of the attribution tiers by exact path: `arbace/repr/java/types.ae` (with `arbace/repr/java/expr.ae`, the members and types
tiers), as `arbace/repr/java/infer.ae`, `arbace/repr/java/nattr.ae`, `arbace/repr/java/scope.ae`.

### `overlay/jdk/` and `go/arbace/jrt/`: jrt's own Java, with code transcribed from jdk26u

`overlay/jdk/` (with `overlay/jdk/javac/`, javac's tool build's, and `overlay/jdk/javac/buildtools/` and `buildtools-world/`, the
tool-world variants of the JDK build's tools and the API they call) holds jrt's own Java sources and Go-build variants of JDK
classes, written for Arbace in place of jdk26u's files of the same names from their documented APIs, without their code: Arbace's
own, EPL 1.0. The jdk26u files `bin/jrt-convert` translates are read from the jdk26u checkout; their forms are in `jdk/forms/`.

Exceptions: the files below hold code transcribed from https://github.com/openjdk/jdk26u at `baf63fb` (each file's header names
the parts; "keep the code of the jdk26u methods they replace where they keep it"), Copyright (c) Oracle and/or its affiliates,
under the GNU General Public License version 2 with the Classpath Exception (text below, "OpenJDK (jdk26u)"). Kept so by the
user's decision (rather than rewritten from the documented behaviour); the rest of each file is Arbace's own (EPL 1.0).

- Dates and time: `overlay/jdk/java.base/java/util/Calendar.java`, `GregorianCalendar.java`,
  `overlay/jdk/java.base/java/util/ResourceBundle.java`; in `overlay/jdk/java.base/sun/util/locale/provider/`:
  `LocaleProviderAdapter.java`, `LocaleResources.java`, `CalendarDataUtility.java`, `TimeZoneNameUtility.java`,
  `JavaTimeDateTimePatternImpl.java` (from the files of the same names, `CalendarNameProviderImpl.java`,
  `TimeZoneNameProviderImpl.java`, and `sun/util/cldr/CLDRCalendarDataProviderImpl.java`, `CLDRTimeZoneNameProviderImpl.java`,
  `CLDRLocaleProviderAdapter.java`); `go/arbace/jrt/date.ae`'s `dateParse`, `dateWords`, `dateActions` (`java/util/Date.java`'s
  `parse(String)` and its tables) and `overlay/jdk/variants/Util.ae` (`sun/rmi/server/Util.java`). Not these:
  `overlay/jdk/variants/FileInputStream.ae`, `HostFiles.ae`.
- Sockets: `overlay/jdk/java.base/jdk/internal/jrt/HostSocketImpl.java` (follows `sun/nio/ch/NioSocketImpl.java`; I/O replaced by
  jrt's socket table); the variants `overlay/jdk/variants/Socket.ae`, `InetAddress.ae`, `Inet4AddressImpl.ae`,
  `Inet6AddressImpl.ae`, `Inet6Address.ae`, `IPAddressUtil.ae`, `Exceptions.ae` (from `java/net/Socket.java`,
  `InetAddress.java`, `Inet6AddressImpl.java`, `Inet6Address.java`, `sun/net/util/IPAddressUtil.java`,
  `jdk/internal/util/Exceptions.java`).
- Reflection: `overlay/jdk/java.base/jdk/internal/jrt/ReflectSupport.java` (the bodies of the generic members of
  `java/lang/Class.java`, `java/lang/reflect/Executable.java`, `Method.java`, `Constructor.java`, `Field.java`, their receiver a
  parameter); Arbace's own: `overlay/jdk/variants/TypeVariableImpl.ae`, `go/arbace/jrt/classdata.ae` (whose Class members follow
  the same rules), `go/arbace/jrt/record_test.ae`. `go/arbace/jrt/record.ae` transcribes `java/lang/reflect/RecordComponent.java`;
  `overlay/jdk/java.base/sun/management/ManagementFactoryHelper.java` also holds `PlatformLoggingImpl`.
- Serialization: `overlay/jdk/java.base/java/io/ObjectStreamClass.java` and `ObjectInputStream.java` are jdk26u's files edited by
  `test/jrt/serialization/variants.py` (the edits Arbace's own); `overlay/jdk/variants/SerializedLambda.ae`
  (`java/lang/invoke/SerializedLambda.java`'s `toString` format; the kinds' names of `MethodHandleInfo.java`) and the
  `readObject`s of `DESKey.ae`, `DESedeKey.ae`, `PBEKey.ae`, `PasswordCallback.ae` (jdk26u's as repr/java converts them, less the
  Cleaner's registration). Arbace's own: `overlay/jdk/java.base/java/io/ClassCache.java`, `jdk/internal/jrt/SerialAlloc.java`,
  `overlay/jdk/java.base/jdk/internal/jrt/SerialLambdas.java`; `arbace/lang/Compiler.ae`'s `Compiler$ProxySupport` and
  `Compiler$ProxyFn` follow the rules of `java/lang/reflect/Proxy.java` and `ProxyGenerator.java` (their messages quoted).
- Security and the JCA: `overlay/jdk/java.base/javax/crypto/JceSecurity.java` (the `getInstance` methods of
  `JceSecurity.java.template`), `overlay/jdk/java.base/sun/security/provider/SeedGenerator.java` (`getSystemEntropy`,
  `longToByteArray`), `overlay/jdk/java.base/javax/crypto/JceSecurityManager.java` (the names and signatures of jdk26u's); the
  variants `overlay/jdk/variants/Provider.ae`, `Security.ae`, `ProviderConfig.ae`, `SunEntries.ae`, `DigestBase.ae`,
  `NativePRNG.ae` (of `java/security/Provider.java`, `Security.java`, `sun/security/jca/ProviderConfig.java`,
  `sun/security/provider/SunEntries.java`, `DigestBase.java`, `src/java.base/unix/classes/sun/security/provider/NativePRNG.java`),
  and `PBES2Core.ae`, `HmacPKCS12PBECore.ae`, `PBMAC1Core.ae`, `HKDFKeyDerivation.ae`, `ConstructKeys.ae`, `DESKey.ae`,
  `DESedeKey.ae`, `PBEKey.ae`, `PBKDF2KeyImpl.ae` (`com/sun/crypto/provider/`), `KeyUtil.ae`, `ECUtil.ae` (`sun/security/util/`),
  `PKCS8Key.ae` (`sun/security/pkcs/PKCS8Key.java`), which keep the members they replace as repr/java converts them. Arbace's own:
  the digests' variants `MD5.ae`, `SHA.ae`, `SHA2.ae`, `SHA5.ae`, `SHA3.ae`, the JCA's variants that only cut or set
  (`SecretKeySpec.ae`, `EncodedKeySpec.ae`, `Signature.ae`), `jdk/internal/jrt/HostRandom.java`, `CryptoAccess.java`,
  `sun/security/provider/JrtServices.java`, `com/sun/crypto/provider/JceServices.java`, `sun/security/rsa/RsaServices.java` (their
  service class names are jdk26u's providers').
- Files and processes: `go/arbace/jrt/filesystem.ae` (`src/java.base/unix/native/libjava/canonicalize_md.c`'s `JDK_Canonicalize`,
  `path_util.c`'s `collapse`, the results of `UnixFileSystem_md.c`); the variants `overlay/jdk/variants/ProcessImpl.ae`,
  `Process.ae`, `ProcessBuilder.ae`, `ProcessHandleImpl.ae` (`ProcessImpl.java`, `Process.java`, `ProcessBuilder.java`,
  `ProcessHandleImpl.java`); `overlay/jdk/java.base/jdk/internal/jrt/RuntimeExec.java` (`Runtime.exec`);
  `go/arbace/jrt/process.ae` and `hostproc_linux.ae` (`ProcessImpl_md.c`'s exception texts, `childproc.c`'s `JDK_execvpe` search,
  `ProcessHandleImpl_unix.c`, `src/java.base/linux/native/libjava/ProcessHandleImpl_linux.c`); the errno texts of `process.ae` are
  musl's `strerror`'s, facts of its interface.
- Concurrency: `overlay/jdk/java.base/jdk/internal/jrt/ThreadPerTaskExecutor.java` (states, `ensureNotShutdown`, `tryTerminate`,
  `tryShutdownAndTerminate`, `shutdown`, `shutdownNow`), `DefaultThreadFactory.newThread` and
  `AutoShutdownDelegatedExecutorService` in `overlay/jdk/variants/Executors.ae`, `arrangeTimeout` in
  `overlay/jdk/variants/CompletableFuture.ae`, `doInvokeAny` in `overlay/jdk/java.base/jdk/internal/jrt/ForkJoinPools.java`, the
  default methods of `Future` in `go/arbace/jrt/executor.ae` (`Future_ResultNow__O`, `Future_ExceptionNow__Throwable`,
  `Future_State__Future_State`), `ForkJoinPool`'s `InvokeAllUninterruptibly` and `SubmitWithTimeout`'s timeout action in
  `go/arbace/jrt/forkjoin.ae`; from `java/util/concurrent/ThreadPerTaskExecutor.java`, `Executors.java`, `CompletableFuture.java`,
  `AbstractExecutorService.java`, `Future.java`, `ForkJoinPool.java`. The last five also carry the notice of their original
  version: "Written by Doug Lea with assistance from members of JCP JSR-166 Expert Group and released to the public domain, as
  explained at http://creativecommons.org/publicdomain/zero/1.0/". Arbace's own: the other variants and overlay classes of
  concurrency, `varhandle.ae`.
- java.io, zip, jar: `overlay/jdk/java.base/java/util/zip/ZipFile.java` and `java/util/jar/JarFile.java` (jdk26u's files
  transcribed with the changes their headers name; `overlay/jdk/java.base/java/util/jar/JarFile.java` holds jdk26u's verifier
  code), `overlay/jdk/java.base/java/io/FileDescriptor.java` (`attach`, `closeAll`), the variants
  `overlay/jdk/variants/RandomAccessFile.ae`, `Adler32.ae`, `CRC32C.ae`, `URLJarFile.ae` (`java/io/RandomAccessFile.java`,
  `java/util/zip/Adler32.java`, `CRC32C.java`, `sun/net/www/protocol/jar/URLJarFile.java`). Arbace's own:
  `overlay/jdk/java.base/java/io/FileCleanable.java`, `jdk/internal/jrt/ZipAccess.java`, `Utf8Coder.java`, the variants
  `ZipCoder.ae`, `ZipUtils.ae`, `JarFileFactory.ae`, `go/arbace/jrt/checksum.ae` (zlib's adler32 algorithm written from RFC 1950).
- Threads and references: `go/arbace/jrt/threadgroup.ae` (`java/lang/ThreadGroup.java`). Arbace's own: the PhantomReference and
  "Reference Handler" thread in `go/arbace/jrt/reference.ae`, the thread groups' members of `thread.ae`.
- java.util.logging: the variants `overlay/jdk/variants/LogManager.ae`, `Logger.ae`, `Level.ae`, `LogRecord.ae`,
  `SimpleFormatter.ae`, `LoggingFileHandler.ae` (`src/java.logging/share/classes/java/util/logging/` `LogManager.java`,
  `Logger.java`, `Level.java`, `LogRecord.java`, `FileHandler.java`, and `jdk/internal/logger/SimpleConsoleLogger.java`, whose
  `Formatting.getSimpleFormat` and `isFilteredFrame` `SimpleFormatter.ae` and `LogRecord.ae` transcribe). Arbace's own:
  `overlay/jdk/java.base/sun/util/logging/internal/LoggingProviderImpl.java` (jdk26u's names and signatures of its access
  interface).
- `overlay/jdk/variants/TreeMap.ae`: its two `buildFromIterator` methods are `buildFromSorted` of `java/util/TreeMap.java` without
  the deserializing branch.
- Permissions, JAAS's core and PKI: the variants `overlay/jdk/variants/Password.ae`, `PasswordCallback.ae`, `LoginContext.ae`,
  `Configuration.ae`, `SignatureAccess.ae`, `X500Principal.ae`, `X500Name.ae`, `SignatureUtil.ae`,
  `JceKeyProtector.ae`, `PKCS12KeyStore.ae`, `Sun.ae`, `SunEntriesPki.ae` (which keep the jdk26u members they replace or add, as
  repr/java converts them, with the changes they name). Arbace's own: the variants `Subject.ae`, `PortConfig.ae`,
  `RegisteredDomain.ae`, `overlay/jdk/java.base/jdk/internal/event/EventHelper.java` (jdk26u's names and signatures),
  `jdk/internal/jrt/PkiAccess.java`, `sun/security/provider/PkiServices.java`.
- The JCA's tail and SASL: the variants `overlay/jdk/variants/GaloisCounterMode.ae` (`overlapDetection`, `GCMDecrypt.doFinal`) and
  `ProviderConfig.ae`'s SunSASL case (`com/sun/crypto/provider/GaloisCounterMode.java`, `sun/security/jca/ProviderConfig.java`).
  Arbace's own: the rest of those files and the cases added to `overlay/jdk/java.base/com/sun/crypto/provider/JceServices.java`
  and `sun/security/provider/JrtServices.java`.
- Small members, charsets, file channels, datagrams:
  `overlay/jdk/java.base/java/util/concurrent/atomic/AtomicIntegerFieldUpdater.java`, `AtomicLongFieldUpdater.java`,
  `AtomicReferenceFieldUpdater.java`, `java/nio/DirectByteBuffer.java` and `DirectByteBufferR.java` (derived from the JDK build's
  generated `HeapByteBuffer.java` and `HeapByteBufferR.java`: `make/modules/java.base/gensrc/GensrcBuffer.gmk` over
  `java/nio/Heap-X-Buffer.java.template`), `java/nio/MappedByteBuffer.java`, `sun/nio/ch/FileChannelImpl.java` (jdk26u's public
  members' documented behaviour, checks, messages and some of their code), `java/io/FileInputStream.java` and
  `FileOutputStream.java` (`getChannel` and the channel's close); the variants `overlay/jdk/variants/Timer.ae`,
  `PropertyResourceBundle.ae`, `Charset.ae`, `CsStandardCharsets.ae`, `CsStringUTF16.ae`, `GB18030.ae`,
  `AbstractInterruptibleChannel.ae`, `RandomAccessFile.ae`'s close, `DatagramSocket.ae`. Arbace's own:
  `overlay/jdk/java.base/jdk/internal/jrt/FieldUpdaters.java`, `java/sql/DriverManager.java` (jdk26u's names and signatures), the
  variants `Scanner.ae`, `NetworkInterface.ae`, `InterfaceAddress.ae`, `sun/nio/cs/JrtCharsets.java` (class names jdk26u's
  charsets'), `sun/nio/cs/ext/ExtendedCharsets.java` (names and aliases jdk26u's), `jdk/internal/jrt/CharsetStrings.java`,
  `HostFileChannels.java`, `java/net/HostDatagramSocketImpl.java`, `jdk/internal/jrt/HostDatagram.java`. The data `uprops.icu`
  (ICU's, Unicode License V3 as jdk26u's `legal/icu.md` says, beside `ubidi.icu`) and `sun/net/www/content-types.properties` join
  `jdk/data/`.
- Selectors and socket channels, in `overlay/jdk/java.base/sun/nio/ch/`: `Net.java` (derived from
  `share/classes/sun/nio/ch/Net.java`; its multicast natives), `PollSelectorImpl.java`
  (`unix/classes/sun/nio/ch/PollSelectorImpl.java`), `SocketOptionRegistry.java` (from `SocketOptionRegistry.java.template`),
  `NativeDispatcher.java`, `UnixDispatcher.java`, `EventFD.java`, `NativeThread.java`, `Util.java`'s `ungrowableSet`,
  `overlay/jdk/java.base/sun/nio/ch/NativeSocketAddress.java`, `DatagramDispatcher.java`,
  `overlay/jdk/java.base/sun/nio/ch/UnixDomainSockets.java` (jdk26u's `share/classes` file derived by asserted replacements), the
  variants `overlay/jdk/variants/SelectorProvider.ae` and `overlay/jdk/variants/DatagramChannelImpl.ae`, and
  `go/arbace/jrt/channels_linux.ae`, a port to Go forms of
  `src/java.base/unix/native/libnio/ch/{Net,IOUtil,SocketDispatcher,UnixDispatcher,PollSelectorImpl,DatagramChannelImpl,DatagramDispatcher,UnixDomainSockets}.c`,
  `src/java.base/linux/native/libnio/ch/{EPoll,EventFD}.c` and `src/java.base/unix/native/libnet/net_util_md.c`'s
  `NET_SetSockOpt`, `NET_GetSockOpt` and `NET_Bind` (their system calls, flags, conversions, sockaddr_un layout, results and
  errors). Arbace's own: `IOUtil.java`, `SocketDispatcher.java`, `Poller.java`, `EPoll.java`, `FileDispatcherImpl.java` (jdk26u's
  names and signatures, jrt's code), `jdk/internal/jrt/HostChannels.java`, the variants `SocketChannelImpl.ae`,
  `DatagramSocketAdaptor.ae`, `go/arbace/jrt/channels_other.ae`,
  `channels_test.ae`, `go/arbace/jrt/datagrams_test.ae`.
- java.nio.file: derived by asserted replacements, in `overlay/jdk/java.base/`: `java/nio/file/Files.java`, `FileSystems.java`,
  `FileChannelLinesSpliterator.java`, `spi/FileSystemProvider.java`, `sun/nio/fs/UnixNativeDispatcher.java`,
  `LinuxNativeDispatcher.java`, `LinuxWatchService.java`, `UnixFileSystem.java`, `UnixChannelFactory.java`, `UnixPath.java`,
  `NativeBuffer.java`, `NativeBuffers.java`, `UnixUserDefinedFileAttributeView.java`; `sun/nio/ch/FileChannelImpl.java`'s
  `setUninterruptible`; `go/arbace/jrt/nio_fs_linux.ae` (a port of
  `src/java.base/unix/native/libnio/fs/{UnixNativeDispatcher,UnixFileSystem}.c` and
  `src/java.base/linux/native/libnio/fs/{LinuxNativeDispatcher,LinuxWatchService}.c`); `go/arbace/jrt/thread.ae`'s
  `Thread.interrupt` and `blockedOn`. Arbace's own: `go/arbace/jrt/nativemem.ae`, `nio_fs_other.ae`, `nio_fs_linux_amd64.ae`,
  `nio_fs_linux_arm64.ae`, `nio_fs_test.ae`, `jdk/internal/jrt/NioStrings.java`, `HostThreads.java`, `HostFiles.java`'s `adopt`.
- Other Go-build variants, which keep the code of the jdk26u members they replace where they keep it:
  `overlay/jdk/variants/BitSet.ae`, `CRC32.ae`, `Collectors.ae`, `File.ae`, `FileHandler.ae`,
  `ParseUtil.ae`, `TimeZone.ae`, `TzdbZoneRulesProvider.ae`, `URI.ae`, `URL.ae`, `ZoneInfoFile.ae`,
  `ZoneOffset.ae` (of `java/util/BitSet.java`, `zip/CRC32.java`,
  `stream/Collectors.java`, `java/io/File.java`, `src/java.base/unix/classes/sun/net/www/protocol/file/Handler.java`,
  `sun/net/www/ParseUtil.java`, `java/util/TimeZone.java`, `java/time/zone/TzdbZoneRulesProvider.java`, `java/net/URI.java`,
  `URL.java`, `sun/util/calendar/ZoneInfoFile.java`, `java/time/ZoneOffset.java`), and
  `overlay/jdk/java.base/jdk/internal/jrt/StandardStreams.java` (`System.newPrintStream`).
- TLS: the variants `overlay/jdk/variants/SSLContext.ae`, `SNIHostName.ae`, `SSLSocketImpl.ae`, `InetAddressAccess.ae`,
  `ProviderConfig.ae`'s SunJSSE case; `overlay/jdk/java.base/sun/security/ssl/SSLLogger.java` (transcribed). Arbace's own: the
  rest of the variants, `overlay/jdk/java.base/sun/security/ssl/JsseServices.java` (SunJSSE's class names),
  `jdk/internal/jrt/NetAccess.java`. `sun/net/idn/uidna.spp` joins `jdk/data/`.
- URL and HTTP: the variants `overlay/jdk/variants/DefaultProxySelector.ae`, `HttpClient.ae`, `HttpConnectSocketImpl.ae`,
  `HttpCookieAccess.ae`, `HttpURLConnectionImpl.ae`; `overlay/jdk/java.base/sun/util/logging/PlatformLogger.java` (transcribed,
  its `JulBridge` from `src/java.logging/share/classes/sun/util/logging/internal/LoggingProviderImpl.java`). Arbace's own:
  `ProxySelector.ae`, `NetProperties.ae`, `overlay/jdk/java.base/jdk/internal/misc/InnocuousThread.java` (after jdk26u's
  documented factories), NetAccess's cookie access. `conf/net.properties` joins `jdk/data/`.
- javax.script and JNDI: the variants `overlay/jdk/variants/ScriptEngineManager.ae`, `VersionHelper.ae`, `NamingManager.ae`
  (`src/java.scripting/share/classes`, `src/java.naming/share/classes`).
- jdk.httpserver:
  `overlay/jdk/java.base/sun/net/httpserver/{ServerImpl,ExchangeImpl,HttpConnection,HttpContextImpl,ServerConfig}.java` are
  jdk26u's files of the same names (`src/jdk.httpserver/share/classes/sun/net/httpserver/`) with the exact replacements
  `test/jrt/derive.ae` makes (the derivation Arbace's own); `overlay/jdk/java.base/jdk/internal/jrt/SystemLoggers.java` holds
  jdk26u's `java.lang.System.Logger` interface (`java/lang/System.java`) and the System.Logger half of
  `LoggingProviderImpl.JULWrapper`; the variants `overlay/jdk/variants/HttpServerProvider.ae` and `LogManager.ae`'s
  `LoggingProviderAccess`.
- Crypto policy and trust anchors: `overlay/jdk/java.base/javax/crypto/JceSecurity.java` also holds `setupJurisdictionPolicies`,
  its static initializer, `getDefaultPolicy`, `getExemptPolicy` and `isRestricted` (its `@@JCE_DEFAULT_POLICY@@` as `unlimited`),
  and `JceSecurityManager.java` `getCryptoPermission` (but the code base's walk) and `getDefaultPermission`. The resource data
  `jdk/data/conf/security/policy/` (README.txt and the limited and unlimited policies,
  `src/java.base/share/conf/security/policy/`) and `jdk/data/lib/security/cacerts` (the JDK build image's, made by
  `make/modules/java.base/Gendata.gmk`'s GenerateCacerts from `src/java.base/share/data/cacerts/`, jdk26u's CA list: public
  certificates, under the same license as jdk26u's tree) are jdk26u's; `go/arbace/jrt/javahome.ae` and its test are Arbace's own.
- Derived overlays: jdk26u's files of the same paths with the exact replacements and cuts `test/jrt/derive.ae` makes (its tables
  hold the replaced text as OLD strings; each file's header says so; the derivations are Arbace's own, EPL 1.0):
  `overlay/jdk/java.base/jdk/internal/net/http/{HttpClientImpl,ExchangeImpl,Exchange,HttpConnection,Response,AltSvcProcessor,Http1Response,WindowController,RawChannelTube,HttpClientFacade}.java`,
  `common/{Log,Logger,DebugLogger,Utils}.java`, `hpack/HPACK.java` (`src/java.net.http/share/classes/jdk/internal/net/http/`);
  `sun/security/krb5/{Config,PrincipalName}.java`, `sun/security/jgss/ProviderList.java`
  (`src/java.security.jgss/share/classes/`), `sun/misc/Unsafe.java` (`src/jdk.unsupported/share/classes/`);
  `jdk/internal/foreign/{Utils,AbstractMemorySegmentImpl,LayoutPath}.java`, `jdk/internal/foreign/layout/AbstractLayout.java`,
  `jdk/internal/access/JavaNioAccess.java`, `java/nio/Buffer.java`, `overlay/jdk/java.base/java/nio/Bits.java`; `com/sun/jmx/...`
  and `javax/management/...` (21 files), `java/lang/management/ThreadInfo.java` (`src/java.management/share/classes/`),
  `java/lang/reflect/AccessFlag.java`, `sun/reflect/annotation/{TypeAnnotationParser,AnnotationType,AnnotationSupport}.java`;
  `java/lang/invoke/{MethodType,MethodTypeForm,LambdaMetafactory}.java`, `sun/invoke/util/VerifyAccess.java`;
  `overlay/jdk/java.base/java/lang/reflect/Parameter.java`; `overlay/jdk/java.base/java/rmi/server/RMIClassLoader.java`,
  `sun/rmi/{transport/GC,runtime/Log}.java` (`src/java.rmi/share/classes/`),
  `javax/management/remote/{JMXConnectorFactory,JMXConnectorServerFactory}.java`,
  `com/sun/jmx/remote/internal/{ClientCommunicatorAdmin,ServerCommunicatorAdmin,ClientNotifForwarder}.java`,
  `javax/management/remote/rmi/RMIConnector.java` (`src/java.management.rmi/share/classes/`). `test/jrt/derive.ae`'s tables also
  hold, as OLD and NEW strings, text of jdk26u's `sun/nio/ch/Net.java`, `SocketOptionRegistry.java.template`,
  `overlay/jdk/java.base/sun/nio/ch/UnixDomainSockets.java`, `PollSelectorImpl.java`, F9's thirteen files and the generated
  `HeapByteBuffer.java`, `HeapByteBufferR.java`: Copyright (c) Oracle and/or its affiliates, GPL 2 with the Classpath Exception;
  the rest of `test/jrt/derive.ae`, the bodies and helpers it writes and `test/jrt/vet.ae` are Arbace's own.
- Members transcribed from jdk26u: `overlay/jdk/java.base/jdk/internal/jrt/BufferPool.java` (`jdk.internal.misc.VM.BufferPool`),
  `sun/nio/ch/FileChannelImpl.java`'s `getMappedBufferPool` and `getSyncMappedBufferPool`,
  `sun/management/ManagementFactoryHelper.java`'s `getBufferPoolMXBeans` and `createBufferPoolMXBean`
  (`src/java.management/share/classes/`), `java/nio/DirectByteBuffer.java` and `DirectByteBufferR.java`'s constructors,
  attachment, Deallocator and cleaner (`Direct-X-Buffer.java.template`);
  `jdk/internal/jrt/{AccessFlagSupport,TypeAnnotationSupport}.java` (bodies of `Class.java`'s,
  `java/lang/reflect/Executable.java`'s, `Method.java`'s, `Constructor.java`'s, `Field.java`'s and
  `jdk/internal/reflect/ReflectionFactory.java`'s members their headers name), `jdk/internal/jrt/ClassFileAccess.java` (the names
  and values of `java/lang/classfile/ClassFile.java`'s access flags),
  `overlay/jdk/java.base/jdk/internal/jrt/ParameterSupport.java` (`Executable.getAllGenericParameterTypes`),
  `AccessFlagSupport.parameterAccessFlags` (`Parameter.accessFlags`), `go/arbace/jrt/system.ae`'s `Version.parse` (jdk26u's
  `Runtime.java`: `Version.parse`, `isSimpleNumber`, `VersionPattern`, `toString`, `compareTo`, `equalsIgnoreOptional`,
  `compareToIgnoreOptional`); `overlay/jdk/java.base/java/net/URLClassLoader.java`'s `findClass`, `getAndVerifyPackage`,
  `defineClass(String, URL)`, `definePackage(String, Manifest, URL)`, `isSealed`, `getPermissions`, and
  `go/arbace/jrt/reflect.ae`'s `InvocationHandler_InvokeDefault_O_Method_O1__O` and `findProxyInterface`
  (`java/lang/reflect/InvocationHandler.java`, `Proxy.java`'s `findProxyInterfaceOrElseThrow`);
  `overlay/jdk/java.base/java/lang/invoke/MethodHandleStatics.java` and `MethodHandleNatives.java`, `MethodHandle.java`,
  `MethodHandles.java` (the argument checks and messages, the lookup modes, `in`, `dropLookupMode`, `toString`, the varargs
  collector's `asTypeUncached`, `dropArgumentsToMatch`, `tableSwitch` and the loops' checks), `CallSite.java`,
  `ConstantCallSite.java`, `MutableCallSite.java`, `VolatileCallSite.java`,
  `overlay/jdk/java.base/java/lang/invoke/VarHandle.java` (the API: access modes, `AccessMode`, `VarHandleDesc`, the fences),
  `VarHandleImpl.java`'s combinators' checks (`java/lang/invoke/VarHandles.java`), `ConstantBootstraps.java`, `SwitchPoint.java`,
  `MethodHandleProxies.java`, `overlay/jdk/java.base/java/lang/invoke/StringConcatFactory.java` (makeConcat,
  makeConcatWithConstants' checks and messages, parseRecipe, argumentMismatch, constantMismatch, makeSimpleConcat, unaryConcat,
  and `StringConcatHelper.stringOf`); `go/arbace/jrt/serial_locks.ae` (the serial forms and hooks of
  `java/util/concurrent/locks/{ReentrantLock,ReentrantReadWriteLock,AbstractQueuedSynchronizer,AbstractQueuedLongSynchronizer,AbstractOwnableSynchronizer}.java`,
  `Semaphore.java`, `ForkJoinTask.java`, written by Doug Lea with members of JCP JSR-166 and released to the public domain as
  their headers say, in files under Oracle's notice). Arbace's own among these: the adapters in place of StringConcatFactory's
  hidden class, `test/jrt/scf-diff/`, `jdk/internal/jrt/VarHandleMemory.java`, `jdk/internal/jrt/VarHandles.java`,
  `go/arbace/jrt/varhandle.ae`, j2g's run-time handles (`arbace/j2g/{reach,code,vh}.ae`, `arbace/classes/analyze.ae`'s
  `vh-runtime-access`), the test programs `test/java/jls/{VarHandleKinds,VarHandleViews,InvokeExtras,InvokeCombinators}.java`,
  `java/lang/invoke/DirectMethodHandle.java`, `MethodHandleImpl.java`, `ProxyLambdaMetafactory.java`,
  `jdk/internal/jrt/Invokers.java`, `jdk/internal/jrt/TypeAnnotationData.java`, `jdk/internal/reflect/ConstantPool.java` (jrt's
  own, in place of jdk26u's), `arbace/classes/annot.ae`'s type annotation records, `go/arbace/jrt/classdata.ae`'s natives,
  `arbace/classes/analyze.ae`'s rewrite, `go/arbace/jrt/natives.ae`'s two natives, `arbace/j2g/dyn.ae`'s `dynDefaultMethod`,
  `test/j2g/unit/typeann/`, `test/j2g/typeann.ae`, `go/arbace/jrt/rmi.ae` (GC.maxObjectInspectionAge's native, after librmi's
  `GC.c`, written anew over Go's runtime/debug) and its test, `overlay/jdk/java.base/jdk/internal/jrt/JmxProviders.java`, jrt's
  Thread context class loader (`go/arbace/jrt/thread.ae`), the throws records (`arbace/classes/annot.ae`),
  `jdk/internal/jrt/NativeArrays.java`'s `adopt`, `go/arbace/jrt/nativemem.ae`'s `NativeArrays_Adopt0_B1__J_native`, its test in
  `go/arbace/jrt/nio_fs_test.ae`, the ProviderConfig variants' JdkLDAP lines.
- Also transcribed or derived from jdk26u: `overlay/jdk/java.base/sun/nio/ch/InheritedChannel.java`
  (`src/java.base/unix/classes/sun/nio/ch/InheritedChannel.java`), `overlay/jdk/java.base/jdk/net/ExtendedSocketOptions.java` and
  `LinuxSocketOptions.java` (`src/jdk.net/share/classes/jdk/net/ExtendedSocketOptions.java`,
  `src/jdk.net/linux/classes/jdk/net/LinuxSocketOptions.java`; the derivation by `test/jrt/derive.ae`),
  `go/arbace/jrt/channels_linux.ae`'s inherited-channel and extended-options sections
  (`src/java.base/unix/native/libnio/ch/InheritedChannel.c`, `src/jdk.net/linux/native/libextnet/LinuxSocketOptions.c`);
  `overlay/jdk/java.base/java/lang/management/{ManagementFactory,ThreadInfo}.java`,
  `sun/management/{ManagementFactoryHelper,VMManagementImpl}.java`,
  `overlay/jdk/java.base/com/sun/management/internal/OperatingSystemImpl.java` (`src/java.management/share/classes`,
  `src/jdk.management/unix/classes`); `overlay/jdk/java.base/javax/swing/table/{AbstractTableModel,TableModel}.java`
  (`src/java.desktop/share/classes/`, an import dropped by `swing-derivations`; the added sources
  `javax/swing/event/{EventListenerList,TableModelListener,TableModelEvent}.java` join `jdk/forms/`);
  `go/arbace/jrt/annotation.ae` (`AnnotationObj`'s `Equals_O__Z`, `HashCode__I`, `ToString__String`, `Element` and helpers,
  `withDefaults`, `hashMapOrder`, `classAnnotations`, `directlyAndIndirectlyPresent`, `containerFirst`, `containerType`, the
  `AnnotatedElement_*` default functions, and `go/arbace/jrt/reflect.ae`'s Field primitive accessors, following
  `sun/reflect/annotation/{AnnotationInvocationHandler,AnnotationParser,AnnotationType,AnnotationSupport}.java`,
  `java/lang/Class.java`, `java/lang/reflect/AnnotatedElement.java`, `java/util/HashMap.java`'s iteration order,
  `jdk/internal/reflect/FieldAccessorImpl.java`); `go/arbace/jrt/fdlibm.ae` and the `FdLibm` part of `go/arbace/jrt/math.ae`
  (`Log`, `Cbrt`, `Pow`; `java/lang/FdLibm.java` as written); `go/arbace/jrt/serial_classes.ae` (the `writeObject` and
  `readObject` of `java/lang/{Throwable,StringBuilder,StringBuffer}.java` and `java/util/Date.java`, their serialVersionUIDs and
  serial fields) and `StackTraceElement`'s `toString`, `equals`, `hashCode` in `go/arbace/jrt/throwable.ae`;
  `arbace/classes/suid.ae` (`java/io/ObjectStreamClass.java`'s `computeDefaultSUID` and the parts of
  `src/jdk.compiler/share/classes/com/sun/tools/javac/comp/Lower.java` that name a serializable class's synthetic members:
  `outerThisName`, `shouldEmitOuterThis`, `assertFlagTest`). Arbace's own among them: `jdk/internal/jrt/HostManagement.java`,
  `com/sun/management/internal/JrtPlatformBeans.java`, the variants `overlay/jdk/variants/ThreadImpl.ae`,
  `BaseOperatingSystemImpl.ae`,
  `go/arbace/jrt/management{,_linux}.ae`, `go/arbace/jrt/annotation_test.ae`, `arbace/classes/annot.ae`, j2g's annotation
  types, `HostChannels.java`'s natives, the samples `test/jrt/serialization/suid/`, the recorders
  `test/jrt/serialization/{SerialRecord,DefaultSUIDs}.java` and `suid/runner/`.

- `overlay/jdk/java.base/java/util/zip/Inflater.java`: jrt's `Inflater`, a port to Java of zlib 1.3.2's decompressor (`inflate.c`,
  `inflate.h`, `inftrees.c`, `inftrees.h`): Copyright (C) 1995-2026 Jean-loup Gailly and Mark Adler, and the Arbace authors for
  the port, zlib License (text below, "zlib"). `overlay/jdk/java.base/sun/util/cldr/CLDRParentLocales.java`: holds code
  transcribed from jdk26u at `baf63fb` like the other locale classes above (GPL 2 with the Classpath Exception; the CLDR data
  Unicode License V3).

### Rust (MIT License or Apache License 2.0, taken under the MIT License)

Origin: rustc 1.99.1, https://github.com/rust-lang/rust at `58cf8f9c3` (the sources of Alpine's `rustc-dev-1.99.1-r0` and
`rust-src-1.99.1-r0`, pinned by `tools/rsdump/apks.sha256`). Copyright the Rust project's contributors (The Rust Project
Developers). Text below: "Rust (rustc 1.99.1)". Arbace forms and Rust written after these sources, function by function (the files
carry the notice where they port code):

- `arbace/repr/rust/lex.ae`, `parse.ae`, `parse/expr.ae`, `parse/pat.ae`, `parse/item.ae` and the meta items, literals and
  identifiers' names of `native.ae` (repr/rust's native reader): `compiler/rustc_lexer/src/lib.rs`, `rustc_parse/src/lexer/`
  (`mod.rs`, `tokentrees.rs`, two entries of `UNICODE_ARRAY` from `unicode_chars.rs`), `rustc_parse/src/parser/` (`mod.rs`,
  `attr.rs`, `path.rs`, `generics.rs`, `ty.rs`, `expr.rs`, `stmt.rs`, `pat.rs`, `item.rs`, `function.rs`, the accepting paths of
  `diagnostics.rs`), `rustc_ast/src/` (`token.rs`, `ast.rs`, `util/classify.rs`, `util/parser.rs`, `util/literal.rs`,
  `attr/mod.rs`), `rustc_span/src/symbol.rs`; with the escapes' checks of the crate rustc-literal-escaper 0.0.8 that rustc calls
  (https://github.com/rust-lang/literal-escaper; its `.crate` pinned by rustc's `Cargo.lock`, SHA-256
  `bfe6f213fb658c8fb95baabd5420393438cf5a98d707f5dd701d9197c705f71e`; `license = "MIT OR Apache-2.0"`). The rest of `native.ae`
  (the facts after `tools/rsdump`'s visitor, the dump and the check) and `test/rust/native-check.txt` are Arbace's own (EPL 1.0).
- `arbace/repr/rust/unicode.ae` (generated by `bin/rust-unicode` and `test/rust/unicode_gen.ae`, Arbace's own code) holds data
  from two crates that `rustc_lexer` links, from https://crates.io, pinned by `tools/rsdump/unicode-crates.sha256` and rustc's
  `Cargo.lock`: unicode-ident 1.0.24 (`.crate` SHA-256 `e6e4313cd5fcd3dad5cafa179702e2b244f760991f45397d14d4ebf38247da75`),
  `src/tables.rs`'s XID_Start and XID_Continue ranges, `license = "(MIT OR Apache-2.0) AND Unicode-3.0"` (the code under the MIT
  License; the Unicode data under the Unicode License V3, copyright 1991-2023 Unicode, Inc., text below); and unicode-properties
  0.1.4 (`.crate` SHA-256 `7df058c713841ad818f1dc5d3fd88063241cc61f49f5fbea4b951e8cf5a8d71d`), `src/tables.rs`'s `EMOJI_STATUS`,
  `license = "MIT/Apache-2.0"`. The file carries the notice.
- `arbace/rust/front/` and the helper's `tools/rsdump/` files, each with the rustc sources it reads (the rest of each, the judges,
  the samples `test/rust/front/*.rs` and the docs are Arbace's own, EPL 1.0):
  - `arbace/rust/front/mir.ae` (the printer), `arbace/rust/back/codegen.ae`, `arbace/rust/front/collect.ae`,
    `tools/rsdump/mirdata.rs`: `rustc_middle/src/mir/{pretty,syntax,terminator,consts,statement,traversal,mod}.rs`,
    `rustc_codegen_ssa/src/mir/`, `rustc_mir_transform/src/remove_noop_landing_pads.rs`, `rustc_monomorphize/src/collector.rs`,
    `rustc_codegen_llvm/src/{intrinsic,consts}.rs`; `bin/rust-front`.
  - `arbace/rust/front/cfg.ae` (the gated cfgs and their features): `rustc_feature/src/builtin_attrs.rs`;
    `test/rust/front/cfg-rustc-1.99.1.txt` is what rustc prints.
  - `arbace/rust/front/expand.ae`, `expand_format.ae`, `expand_derive.ae`, `resolve.ae`, `tools/rsdump/front.rs`:
    `rustc_expand/src/{expand,config}.rs` and `mbe/`, `rustc_builtin_macros/src/` and `deriving/`,
    `rustc_parse_format/src/lib.rs`, `rustc_resolve/src/{build_reduced_graph,imports,ident,late}.rs`,
    `rustc_middle/src/metadata.rs`, `rustc_metadata/src/creader.rs`; judges `expand_check.ae`, `resolve_check.ae`, samples
    `test/rust/front/expand1.rs`, `resolve1.rs`. The names given twice in `resolve.ae` (rust-dup-1222):
    `rustc_resolve/src/diagnostics/impls.rs` too, `rustc_hir_analysis/src/collect.rs`,
    `rustc_hir_analysis/src/coherence/inherent_impls_overlap.rs`; judge `dup_check.ae`, samples `test/rust/front/dup/`. The
    ambiguous names there and, in `typeck.ae`, the statics not Sync and the impls that overlap (rust-refuse-1223):
    `rustc_resolve/src/lib.rs`, `rustc_hir_analysis/src/check/wfcheck.rs`, `rustc_trait_selection/src/traits/coherence.rs` too. A macro's name by its scopes in `expand.ae` (rust-front-left-1223):
    `rustc_resolve/src/{macros,ident}.rs`. The attributes' names in `resolve.ae` (rust-leads-1225): `rustc_feature/src/builtin_attrs.rs`; the target
    features that imply others in `collect.ae`: `rustc_target/src/target_features.rs`.
  - `arbace/rust/front/pp.ae`, `lower.ae`, `hir_pretty.ae`, `ast_pretty.ae`: `rustc_ast_pretty/src/` (`pp.rs`, `pp/ring.rs`,
    `pprust/state.rs`, `pprust/state/{expr,fixup,item}.rs`), `rustc_ast/src/util/{classify,parser}.rs`,
    `rustc_ast_lowering/src/`, `rustc_hir_pretty/src/lib.rs`, `rustc_hir/src/hir.rs`, `rustc_ast/src/util/literal.rs`,
    `rustc_macros/src/print_attribute.rs`; judge `hir_check.ae`, sample `test/rust/front/lower1.rs`.
  - `arbace/rust/front/collect.ae` and the `--std-names` additions of `tools/rsdump/front.rs`:
    `rustc_resolve/src/def_collector.rs`, `rustc_hir_analysis/src/collect/`, `constrained_generic_params.rs`, `hir_ty_lowering/`,
    `rustc_metadata/src/rmeta/decoder/cstore_impl.rs`, `rustc_middle/src/ty/print/`, `ty/generics.rs`; judge `collect_check.ae`,
    samples `test/rust/front/collect1.rs`, `collect2.rs`.
  - `arbace/rust/front/typeck.ae` (and the helper's `--typeck`, `--std-iface` modes in `tools/rsdump/front.rs`):
    `rustc_hir_typeck/src/` (`expr`, `expectation`, `coercion`, `callee`, `op`, `place_op`, `pat`, `fallback`, `writeback`,
    `closure`, `method/{probe,confirm}`, `upvar`, `expr_use_visitor`, `cast`, `fn_ctxt/checks`, `gather_locals`),
    `rustc_infer/src/infer/` (variables, `relate/{generalize,lattice}`, `region_constraints/mod.rs`),
    `rustc_infer/src/traits/util.rs`, `rustc_type_ir/src/elaborate.rs`,
    `rustc_trait_selection/src/traits/{select,project,fulfill}.rs`, `rustc_middle/src/ty/{typeck_results,adjustment}.rs`; judge
    `typeck_check.ae`.
  - `arbace/rust/front/unsafety.ae` (queue 827): `rustc_mir_build/src/{check_unsafety,diagnostics}.rs`.
  - `arbace/rust/front/mutability.ae` (items 312 and 424): `rustc_borrowck/src/{lib,borrowck_errors}.rs`,
    `rustc_borrowck/src/diagnostics/{mutability_errors,mod,conflict_errors}.rs`,
    `rustc_mir_build/src/builder/{expr/as_operand,matches/mod}.rs`.
  - `arbace/rust/front/borrowck.ae` (rust-refuse-2-1223): `rustc_borrowck/src/lib.rs`, `rustc_mir_dataflow/src/move_paths/builder.rs`.
  - `arbace/rust/front/nll.ae` (rust-regions-1224), the shape followed, no text copied: `rustc_borrowck/src/{lib,places_conflict,path_utils,
    place_ext,borrow_set,dataflow}.rs`, `rustc_borrowck/src/type_check/{mod,relate_tys}.rs`, `rustc_borrowck/src/region_infer/{mod.rs,opaque_types/}`,
    `rustc_borrowck/src/diagnostics/region_errors.rs`. Its table of hashbrown's types is from hashbrown 0.17.1's `map.rs`,
    `set.rs`, `raw.rs` and `rustc_entry.rs` (library/vendor of the pinned rust-src; MIT OR Apache-2.0); its table of std's written bounds is
    from the type declarations of library/{core,alloc,std} of the same rust-src (MIT OR Apache-2.0).
  - `arbace/rust/front/build.ae`, `arbace/rust/front/build_run.ae`, `arbace/rust/front/passes.ae`,
    `arbace/rust/front/capture_check.ae` and the helper's `--captures`: `rustc_hir_analysis/src/check/region.rs`,
    `rustc_middle/src/middle/region.rs`, `rustc_mir_build/src/{thir/cx,thir/pattern,builder}/`,
    `rustc_hir_typeck/src/{upvar,expr_use_visitor,fn_ctxt/_impl}.rs`, `rustc_passes/src/upvars.rs`,
    `rustc_middle/src/ty/{typeck_results,print/pretty,layout}.rs`, `rustc_middle/src/mir/{pretty,terminator,traversal,consts}.rs`,
    `rustc_abi/src/layout.rs`, `rustc_mir_transform/src/` (`lib`, `lint_and_remove_uninhabited`, `simplify`, `promote_consts`,
    `cleanup_post_borrowck`, `remove_noop_landing_pads`, `deref_separator`, `add_call_guards`, `post_analysis_normalize`,
    `elaborate_drops`, `elaborate_drop`, `abort_unwinding_calls`, `erase_deref_temps`, `elaborate_box_derefs`, `lower_intrinsics`,
    `remove_place_mention`, `patch`), `rustc_const_eval/src/check_consts/qualifs.rs`, `rustc_mir_dataflow/src/`,
    `library/core/src/num/{int_macros,uint_macros}.rs` (MIN, MAX, BITS), `rustc_expand/src/mbe/transcribe.rs`,
    `rustc_span/src/{lib,hygiene}.rs`; the byte-array statics after `rustc_middle/src/ty/print/pretty.rs`; judge `build_check.ae`,
    `ci_batch.ae`, sample `test/rust/front/opaque1.rs`. A float formatting there ports rustc_apfloat 0.2.3's
    (`rustc_apfloat-0.2.3+llvm-462a31f5a5ab`, `src/ieee.rs`, `impl Display for IeeeFloat`), itself a port of LLVM's
    APFloat::toString, under the Apache License 2.0 with LLVM Exceptions (text below, "LLVM (clang)").
  - `arbace/rust/front/mono.ae`: `rustc_symbol_mangling/src/{lib,v0}.rs`, `rustc_span/src/def_id.rs`,
    `rustc_middle/src/{mono,ty/print/mod,ty/instance,ty/layout}.rs`, `rustc_mir_transform/src/cross_crate_inline.rs`,
    `rustc_metadata/src/rmeta/{mod,encoder}.rs`, `rustc_attr_ir/src/weak_lang_items.rs`, `rustc_monomorphize/src/collector.rs`,
    `rustc_abi/src/{layout,layout/simple,lib,wrapping_range}.rs`, `rustc_ty_utils/src/layout.rs` (x86_64 and SIMD layouts),
    `library/stdarch/crates/core_arch/src/macros.rs`; and rustc-stable-hash 0.1.2 (https://github.com/rust-lang/rustc-stable-hash,
    the version rustc's Cargo.lock pins: `src/sip128.rs`, `src/stable_hasher.rs`). Judge `mono_check.ae`,
    `test/rust/front/std-crates.edn`.
  - `arbace/rust/back/codegen.ae`, `arbace/rust/front/collect.ae`: `rustc_codegen_ssa/src/mir/` (`place.rs`, `rvalue.rs`),
    `rustc_codegen_llvm/src/intrinsic.rs` (generic SIMD), `rustc_target/src/callconv/mod.rs`; `arbace/rust/back/shim.ae`: the
    allocator shim of `rustc_codegen_llvm/src/allocator.rs` with `rustc_ast/src/expand/allocator.rs`,
    `rustc_middle/src/mir/mono.rs`, `rustc_data_structures/src/base_n.rs` (`check`, `emit-list`, `bin/rsi shim-check` are Arbace's
    own); `arbace/rust/back/inline.ae`: LLVM 23's always-inliner, the llvm-project of the pinned `rustc-1.99.1-src.tar.xz`
    (`src/llvm-project`: `llvm/lib/Transforms/IPO/AlwaysInliner.cpp`, `Utils/InlineFunction.cpp`, `Utils/CloneFunction.cpp`,
    InstSimplify's phi rule), Copyright the LLVM Project contributors, Apache 2.0 with LLVM Exceptions (text below); its pure
    cases `test/rust/front/inline_test.ae` are Arbace's own.
  - `arbace/rust/front/core_check.ae` and the edits of `arbace/rust/front/expand.ae`, `resolve.ae`, `arbace/rust/front/build.ae`:
    `rustc_expand/src/{module,expand}.rs`, `mbe/{metavar_expr,transcribe,macro_rules}.rs`,
    `rustc_builtin_macros/src/cfg_select.rs`, `rustc_resolve/src/late.rs`, `rustc_span/src/hygiene.rs`; the driver's judge, core's
    index, `bin/lib/repr-rust/core-build.bash`, `test/rust/front/core-modules.txt` are Arbace's own.
  - `arbace/rust/front/lib_unit.ae` (its v0 decoder after the grammar `rustc_symbol_mangling/src/v0.rs` prints),
    `arbace/rust/front/std_names.ae` (`rustc_resolve/src/{build_reduced_graph,imports}.rs`, `rustc_builtin_macros/src/lib.rs`),
    `arbace/rust/front/cargo_meta.ae` (Cargo 0.100.0 / cargo 1.99.1, https://github.com/rust-lang/cargo at `5f94df478`, the pinned
    `rustc-1.99.1-src.tar.xz`'s `src/tools/cargo`: `src/compiler/build_runner/compilation_files.rs`,
    `src/workspace/{package_id,source_id,profiles,manifest}.rs`, `src/compiler/{build_config,lto,compile_kind,crate_type}.rs`,
    `crates/cargo-util-schemas`; semver 1.0.28's `Version` hash and rustc-stable-hash 0.1.2's writes from the tarball's `vendor/`;
    copyright the Cargo, semver and Rust project contributors, dual-licensed MIT or Apache 2.0). Arbace's own: the census, keys
    and judge, `lib-unit-run`, `bin/rust-front lib-unit`, `std-names-native`, the JSON reader,
    `test/rust/front/std-build-units.edn`, `bin/rsi std-build --units`, `bin/rust-front std-crates --native|--units`,
    `eval-promoted`, the rsi switch (`bin/rust-front rsi-build`, `bin/lib/rsi/check`'s `--front own`).
  - The own-verdict judge of `arbace/rust/check.ae` (`own-verdict`, `run-class`, `verdict-met?`, `directives`): after the pinned
    tarball's compiletest, `src/tools/compiletest/src/runtest/ui.rs` (`run_ui_test`'s RunResult and the run-pass, run-fail,
    run-crash checks) and `directives.rs` (the `//@` and `//@[REV]` directive lines and output directives). The rest of
    `check.ae`, `native.ae`'s tree texts (after Arbace's own helper `tools/rsdump`'s transcoder) and
    `test/rust/roundtrip-controls.edn` are Arbace's own.

- Arbace's own, EPL 1.0, in Rust's crop: the forms' shapes, `doc/rust/MIR.md`, the judges, `bin/rust-front`; the allocator shim's
  check and `bin/rsi shim-check` against rustc's recorded IR packs in `test/rust/ir/`.

### Glasgow Haskell Compiler License (GHC 9.14.1)

Origin: GHC 9.14.1, https://downloads.haskell.org/ghc/9.14.1/ghc-9.14.1-src.tar.xz (SHA-256
`2a83779c9af86554a3289f2787a38d6aa83d00d136aa9f920361dd693c101e77`, the corpus's pin; the tarball names the Alex and Happy sources
`*.x.source` and `Parser.y.source`). Copyright 2002, The University Court of the University of Glasgow, a BSD 3-Clause License
(text below, "GHC: the Glasgow Haskell Compiler License"); many files carry GHC's notice, not all. Ports are by hand.

- repr/haskell's native reader, `arbace/repr/haskell/`: `arbace/repr/haskell/lex.ae`, `header.ae`, `post.ae`, `post_decl.ae`,
  `rules_module.ae`, `rules_decl.ae`, `rules_expr.ae`, `haddock.ae`, `haddocklex.ae` port `compiler/GHC/Parser/Lexer.x` (with
  `Lexer/String.x`, `Lexer/Interface.hs`, `String.hs`, `CharClass.hs`), `GHC/Parser/Header.hs`, the language extensions of
  `GHC/Driver/{DynFlags,Flags,Session}.hs`, `GHC/Parser.y`'s actions, `GHC/Parser/PostProcess.hs`, `PostProcess/Haddock.hs`,
  `HaddockLex.x` and the builders of `GHC/Hs/{Utils,Type}.hs`. `arbace/repr/haskell/tables.ae` is generated from
  `compiler/GHC/Parser.y.source` by `happy.ae` (Arbace's own port of Happy's LALR(1) construction; no Happy code).
  `arbace/repr/haskell/doc.ae`, `errors.ae`, `pprhs.ae` port `GHC/Utils/Ppr.hs`, the combinators of `GHC/Utils/Outputable.hs`,
  `GHC/Parser/Errors/Ppr.hs`, `GHC/Types/Hint/Ppr.hs`, the parser's codes of `GHC/Types/Error/Codes.hs`, `GHC/Types/Error.hs`,
  `GHC/Utils/Error.hs`, `GHC/Driver/Errors.hs`, `GHC/Utils/Logger.hs` and the Outputable instances of
  `GHC/Hs/{Expr,Pat,Type,Lit,Binds,Decls}.hs` and `GHC/Parser/Types.hs`. `arbace/repr/haskell/fileargs.ae` ports
  `GHC/Parser/Header.hs` (getOptions', toArgs, checkExtension, checkProcessArgsResult), `GHC/Driver/CmdLine.hs`,
  `GHC/Driver/Session.hs`, `GHC/Driver/Pipeline/Execute.hs`. `arbace/repr/haskell/flags.ae` is generated by the helper's `flags`
  verb from GHC's `flagsDynamic` and `supportedLanguagePragmas`. `happy.ae`, `ast.ae`, `parse.ae`, `native.ae`, `mutate.ae`,
  `front.ae` (the driver) and `test/haskell/run_record.ae` are Arbace's own (EPL 1.0).
- `arbace/repr/haskell/famenv.ae`: `compiler/GHC/Core/FamInstEnv.hs` (`reduceTyFamApp_maybe`, `lookupFamInstEnv`'s matching,
  `chooseBranch`, `findBranch`, `apartnessCheck`, `compatibleBranches`, `computeAxiomIncomps`) with `GHC/Core/Unify.hs`
  (`tcMatchTys`, `tcUnifyTysFG`). `arbace/repr/haskell/libcheck.ae`, `bin/lib/repr-haskell/lib-check`, `typecheck.ae` (GHC's
  `compiler/GHC/Tc/` read as specification) and the judges are Arbace's own; `arbace/repr/haskell/deriv.ae`'s second-slice tables
  (primOrdOps' ordOpTbl, boxConTbl, postfixModTbl of `GHC/Tc/Deriv/Generate.hs`) are under the file's GHC notice.
- `arbace/repr/haskell/ownface.ae`: after `mkIface_` of `GHC/Iface/Make.hs`, `addExternal`/`trimId` of `GHC/Iface/Tidy.hs`,
  `GHC/Driver/Config/Tidy.hs`, `GHC/IfaceToCore.hs`'s tcIdInfo, `GHC/Types/Id/Make.hs`'s `dataConSrcToImplBang`,
  `GHC/Builtin/Types.hs`' wired-in definitions and `GHC/Builtin/Types/Literals.hs`; also `arbace/repr/haskell/simplify.ae`'s
  stable-unfolding mode (`GHC/Core/Opt/Simplify/Utils.hs`) and `arbace/repr/haskell/rename.ae`'s `integral-fl`
  (`GHC/Rename/Pat.hs`); judge `compare-ifaces`, `arbace/repr/haskell/libcheck.ae`'s verbs are Arbace's own.
- `arbace/repr/haskell/primiface.ae`: genprimopcode's lexer and parser (`utils/genprimopcode/Lexer.x`, `Parser.y`),
  `AccessOps.hs`, `Main.hs`'s desugarVectorSpec, tvsIn and ppTyVarBinders, `GHC/Builtin/Types/Prim.hs`, `GHC/Builtin/Utils.hs`,
  `GHC/Types/Id/Make.hs`'s ghcPrimIds; `typecheck.ae`'s Typeable bindings follow `GHC/Tc/Instance/Typeable.hs`.
- `arbace/repr/haskell/rename.ae`: `mkOpAppRn`, `mkNegAppRn`, `mkConOpPatRn`, `mkHsOpTyRn` of `GHC/Rename/HsType.hs` and
  `compareFixity` of `GHC/Types/Fixity.hs` (the rest of `GHC/Rename/` read as specification); the helper's `rn` and `iface` verbs,
  `tools/hsdump/HsRn.hs`, are Arbace's own.
- `arbace/repr/haskell/desugar.ae`, `arbace/repr/haskell/tostg.ae`: after `GHC/HsToCore/Match.hs`, `Match/Constructor.hs`,
  `Match/Literal.hs`, `GuardedRHSs.hs`, `ListComp.hs`, `GHC/Core/Utils.hs`, `GHC/CoreToStg/Prep.hs`, `CoreToStg.hs`,
  `GHC/Stg/Unarise.hs`, `Stg/FVs.hs`, `GHC/Types/Id/Make.hs`, `GHC/Core/Make.hs`, `GHC/HsToCore/Foreign/{Decl,C,Prim,Call}.hs`,
  `GHC/Types/RepType.hs`, `GHC/Core/Opt/Simplify/Env.hs`; `stgcmp.ae` (the STG judge) is Arbace's own.
- `arbace/repr/haskell/simpleopt.ae`, `arbace/repr/haskell/constfold.ae`: `GHC/Core/SimpleOpt.hs`, `GHC/Core/Opt/OccurAnal.hs`,
  `GHC/Types/Id/Make.hs`, `GHC/Core/Opt/ConstantFold.hs`, `GHC/Types/Literal.hs`. `arbace/repr/haskell/simplify.ae`,
  `arbace/repr/haskell/occanal.ae`, `arbace/repr/haskell/core.ae`, `arbace/repr/haskell/primops.ae`: `GHC/Core/Opt/Simplify.hs`,
  `Simplify/{Iteration,Utils,Env,Inline}.hs`, `OccurAnal.hs`, `Arity.hs`, `GHC/Core/Unfold.hs`, `Unfold/Make.hs`,
  `GHC/Core/Utils.hs`; `arbace/repr/haskell/primops.ae` is generated by `tools/hsprimops/primops.awk` (Arbace's own) from
  `compiler/GHC/Builtin/primops.txt.pp`; `simplcmp.ae` is Arbace's own.
- `arbace/repr/haskell/deriv.ae`: the generators of `GHC/Tc/Deriv/Generate.hs` (`gen_Eq_binds`, `gen_Ord_binds`, `gen_Enum_binds`,
  `gen_Bounded_binds`, `gen_Ix_binds`, `gen_Read_binds`, `gen_Show_binds`) and `GHC/Tc/Deriv/Functor.hs`; the context inference
  and strategy choice of `GHC/Tc/Deriv/{Infer,Utils}.hs`, `Deriv.hs` are read as specification, written anew in `typecheck.ae`.
- `target.ae`, `configure.ae`, `hsc2hs.ae` (the native reads' inputs derived): hadrian's `src/Rules/Generate.hs`
  (generateSettings' order, templateRules) and `bindist/Makefile`, `rts/configure.ac`'s ghcplatform.h and ghcautoconf.h steps,
  `rts/gen_event_types.py`'s two outputs, the packages' `configure.ac`s' defines and `aclocal.m4`'s FPTOOLS_CHECK_HTYPE and
  FP_CHECK_CONST, and `utils/hsc2hs/src/{HSCParser,C,DirectCodegen,UtilsCodegen}.hs` (hsc2hs 0.68.10's direct mode); autoconf's
  config.status header rewrite is written from its documented behaviour. `arbace/repr/haskell/cabal.ae`: a port of the tarball's
  `libraries/Cabal/Cabal-syntax` 3.16.0.0 (`Distribution/Fields/{Parser,Pretty}.hs`,
  `Distribution/FieldGrammar/{Parsec,Pretty}.hs`, `Distribution/Types/InstalledPackageInfo/FieldGrammar.hs`,
  `Distribution/Types/Condition.hs`), under Cabal's BSD 3-Clause License (text below, "Cabal").
- `target.ae`'s `libffi-vars` and `libffi-headers`: the substitution rules of libffi 3.8.0's `configure.ac` and `configure.host`,
  ported by hand from https://github.com/libffi/libffi/releases/download/v3.8.0/libffi-3.8.0.tar.gz (SHA-256
  `7da3e2d9a171eb0a038f592ecad3ff2bb2550f3496d87b3b29ad0cf4430c0db4`, `test/haskell/target/libffi.edn`'s pin); the headers they
  make (`include/ffi.h.in` substituted, `src/x86/ffitarget.h`) are libffi's text, made in `.tmp/` and not committed. libffi:
  Copyright (c) 1996-2026 Anthony Green, Red Hat, Inc and others, MIT (text below, "libffi").
- `arbace/repr/haskell/unlit.ae`: a port of the tarball's `utils/unlit/unlit.c`. `arbace/repr/haskell/driver.ae` (GHC's driver's
  preprocessing: `GHC/SysTools/Cpp.hs`'s doCpp, the package database's units as `GHC/Unit/State.hs` closes them) is Arbace's own,
  written from those sources.
- `arbace/repr/haskell/cpp.ae` (the native C preprocessor in GCC's traditional mode) is Arbace's own: a clean-room implementation
  written from the documented behaviour of traditional mode and judged against Alpine's gcc 15.2.0 `cpp -traditional` run as a
  black box; no code of GCC's (it replaced a port of GCC's libcpp, GPL version 3, on the branch `haskell-pp` and never merged).
- `tools/ppref/` (the C++ token checks' reference): `ppref.cc` and `shim.c` are Arbace's own, no line of GCC's in them.
  `bin/repr-cpp ppref build` links the harness, in `.tmp` only, with GCC 15.2.0's libcpp (GPL-3.0-or-later) and libiberty's files
  (LGPL-2.0-or-later) from the pinned gcc-15.2.0 tarball, unmodified, built by Arbace's own C++ and C (or, `--native`, by the
  host's g++, the oracle tier's); the result stays in `.tmp` and the gate's local caches: run, never committed, packed or pushed
  (GPLv3 section 2: a covered work one makes and runs without conveying it). No GPL code enters the tree.

### Scheme (psyntax, SRFIs, Chibi)

- `scheme/psyntax/` (origins in `scheme/provenance.edn`): `expander.ae`, `library-manager.ae`, `builders.ae`, `config.ae` are
  psyntax, the R6RS library and syntax-case system of Abdulaziz Ghuloum and R. Kent Dybvig, as Ikarus Scheme carried it
  (https://github.com/lambdaconservatory/ikarus at `1f2b250ed9e8cb1c2466c939a9a305461db71739`, `scheme/psyntax.*.ss`, each file's
  notice kept), as Scheme forms; `psyntax.pp.ae` is generated from them (psyntax expanded by itself); `tools/psyntax/boot.ss` and
  `tools/psyntax/boot-si.sps` follow the structure of `psyntax-buildscript.ss` of the portable psyntax-r6rs (revision 4, 2007, by
  the same authors): MIT (text below, "psyntax"). `compat.ae`, `internal.ae`, `patches.edn`, `tools/psyntax/chez/`,
  `tools/psyntax/run.ss`, `tools/psyntax/expand.ss` are Arbace's own (EPL 1.0); Ikarus's own `psyntax.compat.ss`, GPL version 3,
  is not vendored.
- `scheme/lib/srfi/` (the SRFIs' reference implementations ported as R6RS libraries, their tests in `test/scheme/srfi/`): each
  SRFI's section below, "SRFI 1" to "SRFI 133", names its repository, its revision and its license.
- `scheme/vendor/chibi/` (Chibi Scheme 0.12's `(chibi test)` and the libraries it imports, with three of their tests;
  `scheme/vendor/chibi/provenance.edn`) and `scheme/lib/chibi/optional.sls`, derived from it: BSD 3-Clause (text below, "Chibi
  Scheme").

### Haskell's runtime pieces (hsi)

- `go/arbace/libm.ae` and `go/arbace/libm/` (the package `arbace/libm`, musl's libm in Go, shared by hsi and pyi; also
  `go/arbace/hs/prim_scalar.ae`'s `fmaf`, musl 1.2.6's `src/math/fmaf.c`; formerly `go/arbace/hs/libm.ae` and `libm_data.ae`):
  ported to Go by hand, then converted to Go forms, from musl 1.2.6's `src/math`
  (https://musl.libc.org/releases/musl-1.2.6.tar.gz, SHA-256 `d585fd3b613c66151fc3249e8ed44f77020cb5e6c1e635a616d3f9f82460512a`,
  the pin of `test/c/corpora.edn`): musl, Copyright (c) 2005-2020 Rich Felker, et al., MIT (text below, "musl"); its exp, log,
  pow, expf, logf and powf code and tables Copyright (c) 2017-2018 Arm Limited, MIT; the rest from FreeBSD's msun, Copyright (C)
  1993 Sun Microsystems, Inc. ("Permission to use, copy, modify, and distribute this software is freely granted, provided that
  this notice is preserved"), the float kernels and argument reductions as optimized by Bruce D. Evans and David Schultz
  (Copyright (c) 2003-2011, "extremely permissive terms", musl's COPYRIGHT). `go/arbace/hs/` otherwise and
  `test/haskell/hsi/libm-ref.c` are Arbace's own.
- `go/arbace/hs/cbits.ae` and `go/arbace/hs/cdata.ae` (hsi's C for bytestring and text): bytestring's `cbits/itoa.c`,
  `fpstring.c`, `shortbytestring.c`, `is-valid-utf8.c` (its result by Go's `unicode/utf8`) and the tables of
  `cbits/aligned-static-hs-data.c` (`go/arbace/hs/cdata.ae`, generated by `bin/lib/hsi/cdata-gen`) ported to Go, and text's
  `cbits/is_ascii.c`, `measure_off.c`, `reverse.c`, `utils.c`, from GHC 9.14.1's source tarball (`libraries/bytestring`,
  `libraries/text`): bytestring, Copyright (c) Don Stewart 2005-2009, Duncan Coutts 2006-2015, David Roundy 2003-2005, Simon Meier
  2010-2011, Koz Ross 2021, BSD 3-Clause (text below, "bytestring"); text, Copyright (c) 2008-2009 Tom Harper (the cbits files'
  own notices too, Andrew Lelechenko 2021), BSD 2-Clause (text below, "text"). The rest of `go/arbace/hs/` (`posix.ae`,
  `cformat.ae`, ...) is Arbace's own.
- `arbace/repr/haskell/cmm.ae` and `test/haskell/eval/cmm/Cmm.h`, `MachDeps.h`: `cmm.ae` ports GHC 9.14.1's
  `compiler/GHC/Cmm/Lexer.x.source`, `Parser.y.source` and `MachOp.hs`'s machOpResultType; the headers copy definitions of
  `rts/include/Cmm.h`, `MachDeps.h` and `rts/storage/ClosureTypes.h`: the Glasgow Haskell Compiler License. The Cmm forms, their
  elaboration and `go/arbace/hs/cmm.ae` are Arbace's own.
- `go/arbace/hs/alloclimit.ae` (rules from GHC 9.14.1's `rts/Schedule.c` schedulePostRunThread and `rts/PrimOps.cmm`),
  `test/haskell/hsi/cmd/rtsflags.ae` (ports `rts/RtsFlags.c`'s option parsing) and `rtsusage.ae` (transcribes its `usage_text[]`):
  the Glasgow Haskell Compiler License; the rest Arbace's own.
- `test/core/kernel/haskell_sample.stg.ae`, `haskell_sample_{err,io,mvar,storable,debug}.stg.ae` (and `haskell_sample.core`,
  the first's lowering): GHC 9.14.1's STG at -O0 of `libraries/ghc-internal`'s modules GHC.Internal.Unicode.Bits, Err, IO, MVar,
  Storable and Debug, members of the pinned pack haskell-stg-libs-O0-ghc-9.14.1 (`test/haskell/records/`): the Glasgow Haskell
  Compiler License. `arbace/kernel/haskell.ae` is Arbace's own.
- The Hackage packages of Haskell's eval corpora: `test/haskell/hackage.edn` pins the source tarballs (and Hackage's revised
  `.cabal` files) of old-locale 1.0.0.7, old-time 1.1.1.0, splitmix 0.1.3.2, random 1.3.1, parallel 3.3.0.0, primitive 0.9.1.0 and
  unboxed-ref 0.4.0.0 from https://hackage.haskell.org, which `bin/hsi hackage fetch` extracts into `.tmp/`; nothing is committed.
  old-locale, old-time and random: the Glasgow Haskell Compiler License with the Haskell 98 Report's notice; parallel: the Glasgow
  Haskell Compiler License; splitmix (Copyright (c) 2017 Oleg Grenrus), primitive (Copyright (c) 2008-2009 Roman Leshchinskiy),
  unboxed-ref (Copyright (c) 2017 winter): BSD 3-Clause. Texts below, "The Hackage packages of Haskell's eval corpora".

### C++'s clang-derived parts

Origin: `llvm-project-23.1.5.src.tar.xz` (the pin of `test/cpp/corpora.edn`, SHA-256
`fb50b1eac93ddeb3aa8dab4cfe324dff74f4a9c2bdee6160c9e36188f8d06a6e`); Apache License 2.0 with the LLVM Exceptions (text below,
"LLVM (clang)"); the files carry clang's notice.

- `test/cpp/clang.ae` (`cpp.clang`, the clang half of Arbace's C++ target): `clang/lib/Frontend/InitPreprocessor.cpp`'s predefined
  macros and helpers, `clang/lib/Basic/Targets/X86.cpp`'s `getTargetDefines`, `Targets/OSTargets.h`'s
  `LinuxTargetInfo::getOSDefines`, `Targets.cpp`'s `DefineStd` and `defineCPUMacros`; `cpp/target/clang.edn`, the facts it reads,
  likewise.
- `arbace/repr/cpp/diag.ae`: its diagnostics' texts are clang's (`clang/include/clang/Basic/DiagnosticSemaKinds.td`) and its rules
  follow clang's Sema (`clang/lib/Sema/SemaExpr.cpp`, `SemaDecl.cpp`, `SemaDeclCXX.cpp`'s `CheckConstexprFunctionBody`,
  `CheckConstexprDeclStmt`, `CheckConstexprMissingReturn`, `MergeCXXFunctionDecl`); its rules for GNU attributes clang does not
  know (`gnu-attrs`, `gattr-rules`) are Arbace's own, clean-room from the GCC 15.2 manual (no GCC code read or ported);
  `arbace/cpp/sema.ae` is Arbace's own.
- `test/cpp/builtins.ae` and `cpp/target/clang-builtins.edn`: computed from `clang/include/clang/Basic/Builtins.td`,
  `BuiltinsBase.td`, `BuiltinsX86.td`, `BuiltinsX86Base.td`, `BuiltinsX86_64.td` (read as data, the names as
  `clang/utils/TableGen/ClangBuiltinsEmitter.cpp` makes them), `TokenKinds.def`, `TransformTypeTraits.def`.
- `arbace/cpp/template.ae` and the template parts of `arbace/cpp/abi.ae`'s mangling: ports of clang,
  https://github.com/llvm/llvm-project at `llvmorg-23.1.4` (commit `7a941dfb2877a0b8cf30323fefa85ad019e0b0f5`) and
  `llvmorg-23.1.5`: `clang/lib/Sema/SemaTemplateDeduction.cpp` (`DeduceTemplateArgumentsByTypeMatch`,
  `AdjustFunctionParmAndArgTypesForDeduction`, `DeduceTemplateSpecArguments`, `DeduceTemplateBases`,
  `checkDeducedTemplateArguments`, `isForwardingReference`, `hasInconsistentOrSupersetQualifiersOf`, `isAtLeastAsSpecializedAs`),
  `clang/lib/AST/ItaniumMangle.cpp`, `SemaTemplateDeductionGuide.cpp`, `SemaInit.cpp`'s
  `DeduceTemplateSpecializationFromInitializer`. `arbace/cpp/inline.ae`: LLVM's AlwaysInliner,
  `llvm/lib/Transforms/IPO/AlwaysInliner.cpp`, `Utils/InlineFunction.cpp` (`InlineFunctionImpl`, `HandleInlinedLandingPad`,
  `HandleCallsInBlockInlinedThroughInvoke`, `LandingPadInliningInfo`), `llvm/lib/Analysis/InlineCost.cpp`'s `isInlineViable`. The
  rest of `arbace/cpp/` is Arbace's own.

### lit and FileCheck (LLVM Project, Apache License 2.0 with the LLVM Exceptions)

From `llvm-project-23.1.5.src.tar.xz`; each file names its source, without its notice (xxHash's is below, "xxHash"); text below, "LLVM (llvm/test files in
test/llvm/essential/, repr/llvm's verifier and tables)" (which holds `llvm/LICENSE.TXT` of that release).

- `arbace/mlir/lit.ae` and `arbace/mlir/lit/*.ae` (lit's RUN-line subset):
  `llvm/utils/lit/lit/{TestRunner,ShUtil,ShCommands,ShellEnvironment,InprocBuiltins,BooleanExpression,Test,worker}.py`,
  `llvm/utils/lit/lit/llvm/{config,subst}.py`, `llvm/utils/lit/lit/formats/shtest.py`, `llvm/test/lit.cfg.py` and
  `llvm/test/FileCheck/lit.local.cfg` (as data in `arbace/mlir/lit/config.ae`), and, in `arbace/mlir/lit/tools.ae`,
  `llvm/utils/split-file/split-file.cpp`, `llvm/utils/not/not.cpp`, `llvm/utils/count/count.c`; `test/mlir/lit-unit.edn` ports the
  unit cases of `llvm/utils/lit/tests/unit/ShUtil.py` and `BooleanExpression.py`; `test/mlir/lit-ref/lit.cfg.py` is derived from
  `llvm/test/lit.cfg.py`. The tests of `llvm/test/FileCheck` are read in place and not stored; `test/mlir/lit-ref-filecheck.edn`
  and `lit-ref-self.edn` hold the results of lit 23.1.7 run by hand (data).
- `arbace/filecheck.ae` and `arbace/filecheck/*.ae`: `llvm/lib/FileCheck/FileCheck.cpp`, `FileCheckImpl.h`,
  `llvm/include/llvm/FileCheck/FileCheck.h` (`arbace/filecheck/core.ae`), the driver `llvm/utils/FileCheck/FileCheck.cpp`
  (`arbace/filecheck.ae`), and of `llvm/lib/Support/`: `Regex.cpp` (`arbace/filecheck/regex.ae`), `SourceMgr.cpp`,
  `raw_ostream.cpp`, `WithColor.cpp`, `Process.cpp` with `Unix/Process.inc`, `Error.cpp`, `StringRef.cpp`,
  `llvm/include/llvm/ADT/edit_distance.h` (`arbace/filecheck/sm.ae`, `core.ae`), `xxhash.cpp` and `StringMap.cpp`
  (`arbace/filecheck/xxhash.ae`), `CommandLine.cpp` (`arbace/filecheck/cl.ae`); `arbace/filecheck/help.ae` holds the texts of the
  tool's `--help`, `--help-hidden`, `--help-list`, `--help-list-hidden` and `--version` as LLVM's CommandLine prints them.
  `arbace/filecheck/regex.ae` also ports `llvm/lib/Support/regcomp.c`, `regengine.inc`, `regexec.c`, `regerror.c`, `regex2.h`,
  `regex_impl.h`, Henry Spencer's regex library as 4.4BSD and OpenBSD have it, under the BSD 3-Clause License of its notice (text
  below, "Henry Spencer's regex (LLVM's llvm/lib/Support/reg*)"). `test/mlir/filecheck_oracle.ae` and
  `test/mlir/*filecheck-oracle.edn` are Arbace's own; the MLIR tests the oracle reads (`mlir/test` of the tarball) are read in
  place and not stored.

### Apache License 2.0 with LLVM Exceptions (LLVM, lld, MLIR, WebAssembly)

Works written by hand following LLVM's sources ("rule for rule"); no code is copied. Origin: `llvm-project-23.1.5.src.tar.xz` (the
pin of `test/cpp/corpora.edn`, `test/asm/corpora.edn`, `test/mlir/corpora.edn`), extracted into `.tmp/`, never committed.
Copyright the LLVM Project contributors; text below, "LLVM (clang)". Generated tables derived from its `.td` files are works
derived from them under the same license. Test corpora read from the tarball
(`llvm/test/MC/{X86,AsmParser,AArch64,Disassembler/X86}`, `mlir/test`) are under the same license, never committed. musl 1.2.6's
`.s` files read as a corpus are under musl's MIT license (text below, "musl").

- `arbace/repr/asm.ae` and `arbace/repr/asm/` (repr/asm, the assembly crops' bridge): the lexer's token rules (`lex.ae`), the GNU
  expression precedence and statement shapes (`gnu.ae`) and the AT&T operand grammar (`amd64/att.ae`) follow
  `llvm/lib/MC/MCParser/AsmLexer.cpp`, `AsmParser.cpp` and `llvm/lib/Target/X86/AsmParser/X86AsmParser.cpp`.
- `arbace/tablegen.ae` and `arbace/asm/` (TableGen, shared by the assembly and MLIR crops; the amd64 assembler): the TableGen
  reader and evaluator follow `llvm/lib/TableGen/TGLexer.cpp`, `TGParser.cpp`, `Record.cpp`, `llvm/docs/TableGen/ProgRef.rst`; the
  table's generator `llvm/utils/TableGen/AsmMatcherEmitter.cpp`, `Common/CodeGenInstruction.cpp`, `Common/CodeGenRegisters.cpp`,
  `AsmWriterEmitter.cpp`, `Common/AsmWriterInst.cpp`; the matcher `X86AsmParser.cpp`, `X86Operand.h`, `X86AsmParserCommon.h`; the
  encoder `X86MCCodeEmitter.cpp`, `X86BaseInfo.h`, `X86MCTargetDesc.cpp`, `X86EncodingOptimization.cpp`; the printer
  `X86ATTInstPrinter.cpp`, `X86InstPrinterCommon.cpp`, `X86MCAsmInfo.cpp`, `llvm/lib/MC/MCInstPrinter.cpp`, `MCExpr.cpp`,
  `MCSymbol.cpp`, `MCAsmInfo.cpp`. `asm/amd64/table.edn` is generated from `llvm/lib/Target/X86/*.td` and
  `llvm/include/llvm/{Target,CodeGen,IR}/*.td`.
  - `arbace/asm/amd64/obj.ae` (object assembler): `llvm/lib/MC/MCObjectStreamer.cpp`, `MCELFStreamer.cpp`, `MCAssembler.cpp`,
    `MCDwarf.cpp`, `MCParser/ELFAsmParser.cpp`, `MCParser/AsmParser.cpp`, `X86AsmBackend.cpp`, `X86ELFObjectWriter.cpp`,
    `X86EncodingOptimizationForImmediate.def`; `arbace/asm/elf.ae`: `ELFObjectWriter.cpp`, `StringTableBuilder.cpp`;
    `arbace/asm/amd64/lfi.ae`: `X86MCLFIRewriter.cpp`, `llvm/lib/MC/MCLFI.cpp`, `MCLFIRewriter.cpp`; `arbace/asm/macho.ae`,
    `arbace/asm/amd64/macho.ae`: `MachObjectWriter.cpp`, `MCMachOStreamer.cpp`, `DarwinAsmParser.cpp`, `MCSectionMachO.cpp`,
    `MCObjectFileInfo.cpp`, `MCAsmInfoDarwin.cpp`, `X86MachObjectWriter.cpp`; `arbace/asm/coff.ae`, `arbace/asm/amd64/coff.ae`:
    `WinCOFFObjectWriter.cpp`, `MCWinCOFFStreamer.cpp`, `COFFAsmParser.cpp`, `MCWin64EH.cpp`, `X86WinCOFFObjectWriter.cpp`,
    `X86WinCOFFStreamer.cpp`; `arbace/asm/amd64/objview.ae`: `llvm/tools/llvm-objdump/{llvm-objdump,MachODump}.cpp`,
    `llvm-readobj/{MachODumper,COFFDumper}.cpp`,
    `llvm/lib/Object/{MachOObjectFile,COFFObjectFile,FaultMapParser,RelocationResolver}.cpp`, `llvm-nm.cpp`. The records
    `test/asm/records/obj-*.edn` hold llvm-mc 23.1.5's output for musl's files (MIT), Arbace's own tests and `llvm/test/MC/X86`'s.
  - `arbace/asm/link.ae` (static linker): `lld/ELF/` (`Driver.cpp`, `InputFiles.cpp`, `SymbolTable.cpp`, `Symbols.cpp`,
    `LinkerScript.cpp`, `Writer.cpp`, `OutputSections.cpp`, `SyntheticSections.cpp`, `InputSection.cpp`, `Relocations.cpp`,
    `Arch/X86_64.cpp`). `test/asm/run/` is Arbace's own; its `musl:` sources are read from musl 1.2.6's pinned tarball (MIT).
  - `arbace/asm/amd64/decode.ae`: `X86Disassembler.cpp`, `X86DisassemblerDecoder.h`,
    `llvm/include/llvm/Support/X86DisassemblerDecoderCommon.h`, `llvm/utils/TableGen/X86RecognizableInstr.cpp`,
    `X86DisassemblerTables.cpp`, `X86ModRMFilters.h`; `arbace/asm/amd64/decode_check.ae`: `llvm/tools/llvm-mc/Disassembler.cpp`;
    `arbace/asm/amd64/dgen.ae` writes the disassembler's decisions as `go/arbace/x86i/dectab.ae` (derived from the table);
    `go/arbace/x86i/decode.ae` and `tables.ae` follow `X86Disassembler.cpp` for 64-bit mode. The rest of `go/arbace/x86i` and
    `go/arbace/emu` are Arbace's own (EPL 1.0), written from the Intel 64 and IA-32 manual (vol. 2), the AMD64 manual (vol. 3),
    the System V AMD64 psABI and the Linux man pages (getauxval(3), ptrace(2), personality(2)), nothing copied; the signal frame's
    layout from the psABI and musl 1.2.6's `arch/x86_64/bits/signal.h` (MIT); `test/asm/x86i/gen.ae` and its programs are Arbace's
    own.
- arm64: `arbace/repr/asm/arm64/gnu.ae` and `arbace/repr/asm/lex.ae` follow `llvm/lib/Target/AArch64/AsmParser/AArch64AsmParser.cpp` and
  `MCTargetDesc/AArch64MCAsmInfo.cpp`; `plan9.ae`'s operand grammar follows Go 1.27.1's `src/cmd/asm/internal/asm/parse.go` (BSD
  3-Clause, "Go"). `arm64/table.ae` is generated data from TamaGo's go1.27.1 GOROOT (pinned by `seed/goroot.sha256`):
  `src/cmd/vendor/golang.org/x/arch/arm64/arm64asm/` (`tables.go`, `condition.go`, `inst.go`, `inst.json`; golang.org/x/arch at
  `v0.27.1-0.20260521044007-9c1a596a2c97` per `cmd/vendor/modules.txt`; its `LICENSE` is Go's text but for its first line
  `Copyright 2015 The Go Authors.`) and `src/cmd/internal/obj/arm64/sysRegEnc.go`; `arm64/bits.ae` ports arm64asm's
  `condition_util.go`; `arm64/enc.ae` inverts `decode.go`'s `decodeArg` (by hand). `asm/arm64/table.edn`, generated by
  `arbace/asm/arm64/gen.ae` from `llvm/lib/Target/AArch64/*.td` with `llvm/include/llvm/{Target,CodeGen,IR,TableGen}/*.td` and the
  literal messages of `AArch64AsmParser.cpp`'s `showMatchError` and `ExtensionDefs`; `arbace/repr/asm/arm64/lenc.ae` and
  `sve.ae` and `arbace/asm/arm64/movprfx.ae` follow `AArch64AsmParser.cpp`, `MCTargetDesc/AArch64MCCodeEmitter.cpp`, `AArch64InstPrinter.cpp`, `AsmMatcherEmitter.cpp`. Read as
  corpora, never committed: `llvm/test/MC/AArch64` (but the statements, words and messages that `test/asm/sve-rows.edn` takes from its
  SVE and SME directories), musl 1.2.6's aarch64 `.s` (MIT), Go's `cmd/asm` testdata (BSD 3-Clause), and gcc 15.2.0's `libgcc/config/aarch64/*.S` from the pinned tarball
  (GPL-3.0-or-later with the GCC Runtime Library Exception 3.1: read and printed back as test data, never ported).
  `test/asm/table_oracle_arm64.ae` reads llvm-tblgen's own output by hand (the oracle tier), never committed.
- RISC-V: `asm/riscv64/table.edn`, generated by `arbace/asm/riscv64/gen.ae` from `llvm/lib/Target/RISCV/*.td` (the generator reads
  `Inst` as `llvm/utils/TableGen/CodeEmitterGen.cpp` does; the additions to `arbace/tablegen.ae` follow `TGParser.cpp` and
  `ProgRef.rst`); `arbace/repr/asm/riscv64/enc.ae`, `matint.ae`, `relax.ae` follow
  `llvm/lib/Target/RISCV/AsmParser/RISCVAsmParser.cpp`,
  `MCTargetDesc/{RISCVMCCodeEmitter,RISCVMatInt,RISCVAsmBackend,RISCVMCTargetDesc,RISCVBaseInfo}.cpp`, `AsmMatcherEmitter.cpp`,
  `RISCVInstrInfo{,C,Zc}.td`; `arbace/asm/riscv64/link.ae`, `linkview.ae`, `lldcheck.ae` and the RISC-V additions to
  `arbace/asm/link.ae` follow `lld/ELF/Arch/RISCV.cpp`,
  `lld/ELF/{InputSection,Relocations,Writer,LinkerScript,ScriptParser,OutputSections,Driver,Target}.cpp`,
  `llvm/lib/TargetParser/RISCVISAInfo.cpp`, `llvm/lib/Support/RISCVISAUtils.cpp`, llvm-objdump, llvm-readobj's `ELFDumper.cpp`,
  llvm-nm, `llvm/lib/Object/ELFObjectFile.cpp`; `arbace/asm/riscv64/obj.ae` and `arbace/asm/riscv64/objcheck.ae` follow
  `MCTargetDesc/{RISCVELFObjectWriter,RISCVELFStreamer,RISCVTargetStreamer,RISCVMCObjectFileInfo,...}.cpp` and
  `llvm/lib/MC/{MCAssembler,MCExpr,MCObjectStreamer,MCELFStreamer,ELFObjectWriter,MCContext}.cpp`. `test/asm/lld-riscv64/p4.s` is
  Arbace's own; `test/asm/lld_objects.py` runs the host's LLVM tools by hand (the oracle tier); `test/asm/table_oracle_riscv64.ae`
  reads llvm-tblgen's output by hand.
- `arbace/repr/wasm.ae` and `arbace/repr/wasm/` (repr/wasm): `ops.ae`, the instruction table, is generated by
  `test/wasm/gen_ops.ae` from the WebAssembly specification's reference interpreter, https://github.com/WebAssembly/spec at the
  tag `wg-3.0` (`9d36019973201a19f9c9ebb0f10828b2fe2374aa`, the pin of `test/wasm/corpora.edn`): `interpreter/binary/decode.ml`
  and `interpreter/text/lexer.mll`; `binary.ae`'s decoder follows `decode.ml`'s order of reads, checks and messages, and `lex.ae`
  and `text.ae` read the text format of the specification's chapter 6 with the reference interpreter's messages: Apache License
  2.0 (text below, "The WebAssembly specification's reference interpreter and testsuite"). The testsuite's scripts
  (https://github.com/WebAssembly/testsuite, extracted into `.tmp/`, never committed) are under the same license. The rest is
  Arbace's own; `test/wasm/go/hello/` is Arbace's own; the Go-built corpus's other programs are read in place from `$GOROOT/test`
  (Go's BSD 3-Clause License).
- MLIR (hand ports, line by line, from the same pin; the MLIR messages they emit and the CHECK and `expected-error` lines of test
  cases taken from the pinned `mlir/test` are the LLVM Project's text, each case citing its file; the samples and the rest are
  Arbace's own):
  - `arbace/mlir/corpus.ae` and `arbace/mlir/corpus/`: `split.ae` after `mlir/lib/Support/ToolUtilities.cpp`'s
    `splitAndProcessBuffer`; `runs.ae` after `llvm/utils/lit/lit/TestRunner.py`; `corpus.ae` after `mlir/lib/IR/Diagnostics.cpp`
    and `mlir/lib/Tools/mlir-opt/MlirOptMain.cpp`; `test/mlir/split-cases.edn` (what the pinned
    `mlir/test/mlir-opt/split-markers.mlir` expects); `test/mlir/corpus-passes.edn` (names scanned from `mlir/include/**/*.td`,
    `mlir/lib/**`, `mlir/test/lib/**`).
  - `arbace/repr/mlir.ae` and `arbace/repr/mlir/` (reader and printer; `test/mlir/read_judge.ae`, `test/mlir/read-samples.mlir`):
    `lex.ae` after `mlir/lib/AsmParser/Lexer.cpp`, `Token.cpp`, `TokenKinds.def`, `DialectSymbolParser.cpp`; `generic.ae` and
    `names.ae` after `Parser.cpp` and `LocationParser.cpp`; `builtin.ae` after `TypeParser.cpp`, `AttributeParser.cpp`;
    `affine.ae` after `AffineParser.cpp`; `print.ae` after `mlir/lib/IR/AsmPrinter.cpp` and `AffineExpr.cpp`.
  - `arbace/repr/mlir/asm.ae`, `format.ae`, `dialects.ae` (custom syntax API and declarative op format engine),
    `test/mlir/asm_unit.ae`, `format_unit.ae`, `format-cases.edn`, `controls-format.edn`: after `mlir/lib/AsmParser/Parser.cpp`,
    `AsmParserImpl.h`, `AffineParser.cpp`, `mlir/include/mlir/IR/OpImplementation.h`, `mlir/lib/IR/AsmPrinter.cpp`,
    `mlir/include/mlir/IR/OpDefinition.h`, `mlir/lib/IR/Operation.cpp`,
    `mlir/tools/mlir-tblgen/{FormatGen,OpFormatGen,EnumsGen,OpDefinitionsGen}.cpp`, the TypesMatchWith subclasses of
    `mlir/include/mlir/Dialect/{ArmSME,ArmSVE,SPIRV,EmitC}/IR/*.td`, `mlir/lib/Dialect/PDLInterp/IR/PDLInterp.cpp`;
    `arbace/repr/mlir/ops/test_dynamic.ae`, `test_props.ae`, `test_tiling.ae` (`mlir/test/lib/Dialect/Test/TestDialect.cpp`,
    `TestFormatUtils.cpp`, `mlir/test/lib/Interfaces/TilingInterface/TestTilingInterfaceTransformOps.cpp`,
    `mlir/lib/Interfaces/TilingInterface.cpp`); `directives3.ae` (the custom directives of
    `mlir/lib/Dialect/{SPIRV,Transform,EmitC,PDL,PDLInterp}/IR/` and `Transform/TuneExtension/TuneExtensionOps.cpp`, and
    `mlir/test/lib/Dialect/Test/TestOpsSyntax.cpp`); `verify_acc.ae`, `verify_tier2.ae`, `verify_shard.ae`, `verify_gpu.ae`,
    `verify_sparse.ae`, `verify_nvgpu.ae`, `verify_dlti.ae`, `verify_ml_program.ae`, `verify_tier2b.ae` (the `verify()` of the
    OpenACC, GPU, SPIRV, SparseTensor, Shard, NVGPU, Quant, DLTI, MLProgram, Async, PDL, Shape dialects,
    `mlir/lib/Dialect/Traits.cpp`, `mlir/lib/Interfaces/{DestinationStyleOpInterface,DataLayoutInterfaces}.cpp`), the mma_matrix
    type's verifyInvariants in `arbace/repr/mlir/attrs/gpu.ae`, the sparse encoding's in `attrs/sparse_tensor.ae`,
    `builtin_checked.ae` and `builtin.ae`, the quant types' in `attrs/quant.ae`, the DLTI entries' in `attrs/dlti.ae`.
  - `arbace/repr/mlir/ops/` (`common`, `function`, `func`, `builtin`, `llvm`, `memref`, `vector`, `bufferization`, `arith`,
    `directives`, `transform`, `gpu`, `omp`, `nvvm`, `rocdl`, `test`; `test/mlir/ops_e1.ae`, `controls-ops-e1.edn`): the core and
    non-core dialects' C++ custom syntax: `mlir/lib/Interfaces/{FunctionImplementation,CallInterfaces,ViewLikeInterface}.cpp`,
    `mlir/lib/Dialect/{Func,LLVMIR,MemRef,Vector,Bufferization,Arith,ControlFlow,Transform,Linalg,GPU,OpenMP}/IR/` and
    `TransformOps/`, `mlir/lib/Dialect/Transform/{Utils,Interfaces}/`, `mlir/lib/IR/OpDefinition.cpp`,
    `mlir/test/lib/Dialect/Test/TestOpDefs.cpp`.
  - The verifiers: `arbace/repr/mlir/ops/omp_verify.ae`, `verify_util.ae`, `verify_tm.ae`, `verify_vector.ae`, `verify_aac.ae`,
    `verify_scf.ae`, `verify_llvm.ae`, `verify_linalg.ae`, `verify_test.ae`, `verify_nvvm.ae`, `verify_xevm.ae`,
    `verify_transform.ae`, `verify_dialects.ae`, `test/mlir/verifiers.ae`, `test/mlir/ops-e1e/*.edn` (incl. `e1g.edn`, `nvvm.edn`,
    `xevm.edn`, `transform.edn`, `dialect-attrs.edn`), `test/mlir/controls-verifiers.edn`, `test/mlir/verifier-census.edn`,
    `test/mlir/linalg_maps.ae` and the generated `mlir/linalg-named-maps.edn` (derived from the pinned
    `mlir/include/mlir/Dialect/Linalg/IR/LinalgNamedStructuredOps.yaml`): ports of the `verify()`, `verifyRegions()` and
    `verifySymbolUses()` of
    `mlir/lib/Dialect/{Tensor,MemRef,Vector,Affine,Arith,Complex,SCF,ControlFlow,Func,Bufferization,LLVMIR,Linalg,OpenMP}/IR/*.cpp`
    (including `NVVMDialect.cpp`, `XeVMDialect.cpp`, `ROCDLDialect.cpp`, `BufferizationDialect.cpp`) and the helpers and interface
    and trait verifiers they call (`mlir/lib/Dialect/Utils/`, `MemRef/Utils/MemRefUtils.cpp`, `Linalg/IR/LinalgInterfaces.cpp`,
    `mlir/lib/Interfaces/`, `mlir/lib/IR/` verifiers and `SymbolTable.cpp`, `Verifier.cpp`, `mlir/include/mlir/` interfaces'
    `.td`, `mlir/test/lib/Dialect/Test/`, `mlir/test/lib/Dialect/TestDyn/TestDynDialect.cpp`);
    `arbace/repr/mlir/builtin_checked.ae` (the checks of `TypeParser.cpp`, `AttributeParser.cpp`, `Parser.cpp`,
    `BuiltinTypes.cpp`, `BuiltinAttributes.cpp`, `BuiltinAttributeInterfaces.cpp`), `arbace/mlir/def_invariants.ae` (as
    `mlir/tools/mlir-tblgen/AttrOrTypeDefGen.cpp` generates the defs' `verifyInvariantsImpl`), the lines of
    `arbace/repr/mlir/attrs.ae`, `attrs/llvm.ae`, `attrs/test.ae`, `asm.ae`, `generic.ae`, `ops/function.ae`, `ops/linalg.ae`,
    `arbace/mlir/verify.ae`, `arbace/mlir/preds.ae`, `mlir/preds-hand.edn`, `arbace/mlir/verify_ods.ae` (the external models of
    `mlir/lib/Dialect/OpenMP/IR/OpenMPDialect.cpp` and others).

### MLIR, continued (Apache License 2.0 with the LLVM Exceptions)

Origin of every entry below: the LLVM Project, `llvm-project-23.1.5.src.tar.xz` (the pin of `test/mlir/corpora.edn` and
`test/cpp/corpora.edn`'s `:llvmorg-23.1.5`; some tool lines at `llvmorg-23.1.4`, commit
`7a941dfb2877a0b8cf30323fefa85ad019e0b0f5`), license Apache License 2.0 with the LLVM Exceptions (text below, "LLVM (clang)"). The
code is written by hand, rule for rule after the named sources; no code is copied. Messages, tables, quoted CHECK lines and C++
snippets in the generated data are the LLVM Project's text and carry the same license. The test texts are Arbace's own and the
pinned tests' (each case cites its file). The MLIR tests the checks read (`mlir/test` of the tarball) are read in place and not
stored. Files named "own" are Arbace's own (EPL 1.0).

- Verifier and op coverage: `arbace/mlir/spirv_types.ae` (`SPIRVDialect.cpp`'s parseType and printType),
  `arbace/repr/mlir/ops/verify_smt.ae`, `test/mlir/verify_unit.ae`, `arbace/mlir/def_invariants.ae`'s siblings
  `arbace/repr/mlir/ops/scf.ae`, `arbace/repr/mlir/affine.ae`, `test/mlir/ops_e2.ae`, `test/mlir/controls-ops-e2.edn`,
  `test/mlir/linalg_named.ae`, `mlir/linalg-named-ops.edn` (from `mlir/test/Dialect/{SCF,Affine,Linalg}`),
  `arbace/repr/mlir/ops/test_syntax.ae`, `test/mlir/ops_p.ae`, `test/mlir/controls-ops-p.edn`, `test/mlir/controls-ops-e1.edn`
  (the dialects' syntax ports pdl, smt, wasmssa, tosa, omp_cli, amdgpu, ml_program, sparse_tensor, shape, async, spirv, openacc of
  `arbace/repr/mlir/ops/`, from the dialects' `*Ops.cpp` and `mlir/lib/AsmParser/Parser.cpp`).
- Printer: `arbace/repr/mlir/asmprinter.ae` and `arbace/repr/mlir/print.ae` (own, after `mlir/lib/IR/AsmPrinter.cpp`),
  `arbace/repr/mlir/apfloat.ae` (`llvm/lib/Support/APFloat.cpp`), `arbace/repr/mlir/ops/names.ae`, `arbace/repr/mlir/rewrite.ae`,
  `arbace/repr/mlir/irdl.ae`, `test/mlir/print_check.ae`, `test/mlir/divergences-print.edn`, `test/mlir/controls-print.edn`,
  `test/mlir/print-results.edn`.
- Toy, transform and tools examples: `arbace/repr/mlir/ops/toy.ae`, `arbace/repr/mlir/ops/my_extension.ae`
  (`mlir/test/lib/Dialect/Transform/TestTransformDialectExtension.{td,cpp}`), `arbace/repr/mlir/tools.ae`,
  `arbace/mlir/ods_examples.ae`, `test/mlir/tools_unit.ae`, `test/mlir/tools-cases.edn`, `test/mlir/controls-ods-examples.edn`;
  `mlir/ods-examples/tools.edn` is own.
- Bytecode (ports of MLIR's Bytecode reader and writer and dialect bytecode files, `llvm/lib/Support/APFloat.cpp`, lit's RUN
  semantics): `arbace/repr/mlir/bytecode.ae`, `bin/lib/repr-mlir/bytecode.bash`, `test/mlir/controls-bytecode.edn`,
  `test/mlir/bytecode-samples.mlir`, `test/mlir/divergences-bytecode.edn`, `test/mlir/bytecode-results.edn`; generated data
  `mlir/bytecode-builtin.edn` and `mlir/bytecode-llvm.edn` (from `BuiltinDialectBytecode.td`, `LLVMDialectBytecode.td`),
  `mlir/bytecode-quant.edn` (`QuantDialectBytecode.td`), `mlir/bytecode-props.edn` (`AffineOps.td`, `LLVMIR/LLVMOps.td`,
  `Ptr/IR/PtrOps.td`, `mlir/test/lib/Dialect/Test/TestOps.td`, `TestOpsSyntax.td`); the oracle's bytecode level
  `arbace/mlir/oracle_bytecode.ae`, `bin/lib/repr-mlir/oracle-bytecode.bash`, `oracle-run-v2.sh`, `oracle-README-v2.txt`,
  `test/mlir/controls-oracle-bytecode.edn`, `divergences-oracle-bytecode.edn` (`MlirOptMain.cpp`, `BytecodeWriter.cpp`,
  `Parser.cpp`); the varints of the core's encoding, `emit-varint!` and `read-varint!` in `arbace/kernel/enc.ae` (CR6, after
  `bytecode_io.ae`'s port of `BytecodeReader.cpp`'s `parseVarInt` and `BytecodeWriter.cpp`'s `emitVarInt`), and its file's
  section framing, an id byte, a varint length and the bytes, without alignment (`emit-section!` and `read-file-index` there,
  after `bytecode_io.ae`'s `section!` and `emit-section!`, `BytecodeReader.cpp`'s `parseSection` and `BytecodeWriter.cpp`'s
  `emitSection`); the rest of the file, `arbace/kernel/units.ae` and `test/core/dialects.edn` are Arbace's own.
- Tablegen-driven: `arbace/mlir/linalg_yaml.ae` and `arbace/mlir/yaml.ae` (the Linalg YAML generator;
  `test/mlir/linalg-yamlgen.sha256`, `test/mlir/linalg-yamlgen-ops.txt` pin the generator's output, never committed;
  `test/mlir/linalg_yaml_oracle.py` by hand; the opdsl names rule of
  `mlir/python/mlir/dialects/linalg/opdsl/ops/core_named_ops.py` and `lang/dsl.py` is own); `arbace/mlir/ods.ae` with
  `arbace/tablegen.ae`, `mlir/ods.edn`, `test/mlir/ods_oracle.py`, `test/mlir/controls-ods.edn`,
  `test/mlir/ods-oracle-results.edn` (the oracle's results are own); `arbace/mlir/directive.ae`
  (`mlir/tools/mlir-tblgen/DirectiveCommonGen.cpp`, `llvm/include/llvm/TableGen/DirectiveEmitter.h`;
  `llvm/include/llvm/Frontend/{OpenMP/OMP.td,OpenACC/ACC.td,Directive/DirectiveBase.td}`; `test/mlir/directive-gen.sha256` records
  the generated output by digest, never committed; `test/mlir/directive_oracle.py` own).
- Predicates, affine, ODS verifier: `arbace/mlir/preds.ae`, `mlir/preds.edn`, `test/mlir/preds-cases.edn`,
  `test/mlir/preds-results.edn`, `test/mlir/controls-preds.edn` (`test/mlir/preds-values.mlir` own);
  `arbace/repr/mlir/affine_simplify.ae`, `test/mlir/affine-units.edn`, `test/mlir/controls-affine.edn`,
  `test/mlir/affine-results.edn` (`test/mlir/affine_check.ae` own); `test/mlir/verify-ods-results.edn`,
  `test/mlir/controls-verify-ods.edn` (`test/mlir/verify_ods_check.ae` own); `test/mlir/attach-parse-time.edn` (five sections of
  the pinned `mlir/test`, each citing its file).
- Translation to LLVM IR: `arbace/mlir/llvm.ae` and `arbace/mlir/llvm/{ir,writer,tool,debug,intrinsics,intrinsics_td}.ae`,
  `arbace/mlir/llvm/{vcix,nvvm,gpu,omp,ptr}.ae`, `arbace/mlir/llvm/{omp_kinds,cfg,ompb}.ae`, `arbace/mlir/llvm/acc.ae`,
  `arbace/mlir/llvm/rocdl.ae` (from `mlir/lib/Target/LLVMIR/` including `ModuleTranslation.cpp`,
  `Dialect/OpenMP/OpenMPToLLVMIRTranslation.cpp`, `Dialect/ROCDL/`, `Dialect/LLVMIR/`;
  `llvm/lib/Frontend/OpenMP/OMPIRBuilder.cpp`, `llvm/lib/Frontend/Offloading/Utility.cpp`,
  `llvm/include/llvm/Frontend/OpenMP/OMPGridValues.h`, `llvm/lib/IR/{DIBuilder,AsmWriter,IRBuilder,BasicBlock,LLVMContext}.cpp`,
  `llvm/lib/Transforms/Utils/CodeExtractor.cpp`,
  `llvm/include/llvm/IR/{Attributes.td,FixedMetadataKinds.def,IRBuilder.h,Intrinsics*.td}`,
  `llvm/include/llvm/BinaryFormat/Dwarf.def`, `llvm/utils/TableGen/Basic/CodeGenIntrinsics.cpp`, `IntrinsicEmitter.cpp`,
  `mlir/lib/IR/Diagnostics.cpp`, `mlir/lib/Support/ToolUtilities.cpp`), `mlir/llvm-intrinsics.edn` and `mlir/omp-runtime.edn`
  (generated), `test/mlir/translate-results.edn`, `test/mlir/divergences-translate.edn`, `test/mlir/controls-translate.edn`,
  `test/mlir/translate_check.ae`; `bin/lib/repr-mlir/translate.bash` and `test/mlir/translate-fold.{mlir,ll}` are own.
- Import from LLVM IR: `arbace/mlir/llvm_import.ae` and
  `arbace/mlir/llvm_import/{ir,types,build,datalayout,constants,attrs,insts,mdnode,metadata,loops}.ae`,
  `arbace/mlir/llvm_import/intrinsics.ae`, `arbace/mlir/llvm_import/intrinsics_gen.ae` with `mlir/llvm-import-intrinsics.edn`,
  `arbace/mlir/llvm_import/debug.ae`, `test/mlir/import-results.edn`, `test/mlir/divergences-import.edn`,
  `test/mlir/controls-import.edn` (from `mlir/lib/Target/LLVMIR/ModuleImport.cpp`, `DebugImporter.cpp`,
  `llvm/lib/AsmParser/LLParser.cpp`, `llvm/lib/IR/AutoUpgrade.cpp`); `test/mlir/import_check.ae` and
  `bin/lib/repr-mlir/import.bash` are own.
- Runner: `arbace/mlir/runner.ae`, `arbace/mlir/runner/utils.c.ae`, `arbace/mlir/runner/jit.c.ae` (`mlir/lib/ExecutionEngine/`
  runner utilities), `test/mlir/runner-results.edn`, `test/mlir/divergences-runner.edn`, `test/mlir/controls-runner.edn`,
  `test/mlir/runner-files.txt`, `test/mlir/runner_check.ae`, `bin/lib/repr-mlir/runner.bash`.
- Attributes: `arbace/repr/mlir/attrs.ae` and `arbace/repr/mlir/attrs/` (llvm, dwarf, gpu, x86, test; `attrs/dwarf.ae` holds the
  names and values of `llvm/include/llvm/BinaryFormat/Dwarf.def` and `llvm/lib/BinaryFormat/Dwarf.cpp`),
  `test/mlir/controls-attrs.edn`, `test/mlir/attrs-results.edn`; `bin/lib/repr-mlir/attrs.bash` is own.
- mliri, MLIR's interpreter (`go/arbace/mliri.ae`, `go/arbace/mliri/` with `go/arbace/mliri/rv.ae` (runtime verification),
  `go/arbace/mliri/apfloat.ae`, `go/arbace/mliri/runtime.ae` (`ArmRunnerUtils.cpp`'s setArmVLBits), `go/arbace/mliri/ops_x86.ae`,
  `go/arbace/mliri/ops_mem.ae`, `go/arbace/mliri/ops_complex.ae` (`ComplexToStandard.cpp`), `go/arbace/mliri/ops_sve.ae`,
  `go/arbace/mliri/ops_tosa.ae` (`TosaToLinalgNamed.cpp`), `go/arbace/mliri/ops_async.ae`, `go/arbace/mliri/sparse.ae`,
  `ops_sparse.ae`, `sparse_io.ae`, `sparse_kernel.ae`; `arbace/mlir/mliri.ae`, `bin/lib/repr-mlir/eval.bash`,
  `test/mlir/eval-results.edn`, `test/mlir/mliri-driver/`): ports of the pinned conversions and runtime utilities. Own:
  `test/mlir/mliri-own/` (with `test/mlir/mliri-own/complex.mlir`, `branches.mlir`), `bin/lib/repr-mlir/eval.bash`,
  `test/mlir/{mliri-files.txt,divergences-eval.edn,controls-eval.edn}`. `arbace/mlir/greedy.ae`, `arbace/mlir/fold.ae`,
  `arbace/mlir/math_approx.ae` and `arbace/mlir/math_expand.ae` (the shared greedy driver, folds, math approximations; the
  coefficients are the LLVM Project's, Cephes' and Eigen's as `PolynomialApproximation.cpp` credits them), with
  `test/mlir/math_passes_check.ae` (the driver built from track L's port of `7b83bcd66`); `test/mlir/math-passes.edn` and
  `test/mlir/math-passes/` are own.
- MLIR on the core: `arbace/kernel/mlirflat/rt.c.ae` (`mlir/include/mlir/ExecutionEngine/RunnerUtils.h`,
  `mlir/lib/ExecutionEngine/RunnerUtils.cpp`, `mlir/lib/Conversion/ComplexToStandard/ComplexToStandard.cpp`,
  `mlir/lib/Conversion/ComplexCommon/DivisionConverter.cpp`),
  `arbace/kernel/mlirflat/sparse.c.ae` (`mlir/include/mlir/ExecutionEngine/SparseTensor/Storage.h` and `File.h`,
  `mlir/lib/ExecutionEngine/SparseTensor/File.cpp`, `mlir/lib/ExecutionEngine/CRunnerUtils.cpp`,
  `mlir/lib/Dialect/SparseTensor/Transforms/SparseBufferRewriting.cpp` and `SparseTensorRewriting.cpp`) and the runtime verification's checks in `arbace/kernel/mlirflat.ae`
  (`mlir/lib/Transforms/GenerateRuntimeVerification.cpp` and the dialects' `RuntimeOpVerification.cpp`), whose lowering is Arbace's
  own.
- m2g, mliri's AOT level: `go/arbace/mliri/m2g.ae`, `test/mlir/mliri-driver/go/arbace/mliridriver/m2gcases.ae`,
  `bin/lib/repr-mlir/aot.bash`, `test/mlir/mliri-own/branches.mlir` and
  `test/mlir/{controls-eval-aot.edn,controls-m2g.tsv,divergences-eval-aot.edn,eval-aot-essential.txt}` are Arbace's own;
  `go/arbace/mliri/m2gcases.ae` is generated from mliri's sources (each op's case as `go/arbace/mliri/` registers it, under that
  file's terms), and `test/mlir/eval-aot-results.edn` names files of `mlir/test` (data).
- Diagnostics and verification: `arbace/mlir/diag.ae`, `arbace/mlir/verify.ae`, `arbace/mlir/diag/check.ae`,
  `test/mlir/diag_unit.ae`, `test/mlir/diag-results.edn`, `divergences-diag.edn`, `controls-diag.edn` (ports of
  `mlir/lib/IR/{Diagnostics,Verifier,Dominance,Operation,SymbolTable,BuiltinDialect,RegionKindInterface,AsmPrinter}.cpp`,
  `mlir/lib/Tools/mlir-opt/MlirOptMain.cpp`, `mlir/lib/AsmParser/Parser.cpp`, `mlir/include/mlir/IR/OpDefinition.h`; their
  messages are MLIR's).

Further files of MLIR's crop, each from the same pin and under the same license, written by hand: `arbace/repr/mlir/format.ae` and
`arbace/repr/mlir/dialects.ae` (track D's custom syntax API and declarative op format engine, with `arbace/repr/mlir/asm.ae` after
`mlir/lib/AsmParser/Parser.cpp`, `AsmParserImpl.h`, `AffineParser.cpp`), `test/mlir/format_unit.ae`, `test/mlir/format-cases.edn`,
`test/mlir/controls-format.edn`; `arbace/repr/mlir/ops/directives3.ae` (hand ports of the custom directives of
`SPIRVOpDefinition.cpp`, `SPIRVParsingUtils.h`, `Transform/IR/TransformOps.cpp`); `arbace/repr/mlir/ops/verify_acc.ae`
(`OpenACC.cpp`'s verifiers), `arbace/repr/mlir/ops/verify_tier2.ae` (GPU, SPIRV, FunctionInterfaces and SparseTensor verifiers),
`arbace/repr/mlir/ops/verify_test.ae` (`mlir/test/lib/Dialect/Test/TestOpDefs.cpp`, `TestDialect.cpp`, `LLVMDialect.cpp`'s
`verifyOperationAttribute`), `arbace/repr/mlir/ops/verify_nvvm.ae`, `arbace/repr/mlir/ops/verify_shard.ae`,
`test/mlir/ops-e1e/e1g.edn`, `test/mlir/ops-e1e/nvvm.edn`; of the translation: `arbace/mlir/llvm/ir.ae`,
`arbace/mlir/llvm/omp.ae`, `arbace/mlir/llvm/ompb.ae`, `arbace/mlir/llvm/ptr.ae`, `arbace/mlir/llvm/tool.ae`,
`arbace/mlir/llvm/writer.ae`; of the import: `arbace/mlir/llvm_import/datalayout.ae` (with `arbace/mlir/llvm_import.ae`,
`llvm/lib/IR/DataLayout.cpp`).

### JavaScript (jsi, repr/js) and TypeScript

- `go/arbace/js.ae`, `go/arbace/js/`, `go/arbace/jsi.ae`, `go/arbace/jsi/`, `arbace/repr/js.ae`, `arbace/repr/js/`,
  `bin/lib/repr-js/build.bash`, `read.bash`, `check.bash`, `test/js/features.edn`, `test/js/read-known.edn`,
  `test/js/read-results.edn`: Arbace's own (EPL 1.0), written after ECMA-262 (the 2026 edition and the 2027 draft at test262's
  pin) with acorn's design (github.com/acornjs/acorn, MIT License: a recursive descent whose cover grammars are reinterpreted, its
  scope and destructuring records) as the model; no code copied, but for the ports of typescript-go below and what the Node.js
  entry below names.
  `go/arbace/js/unicodeprops.ae` holds the General_Category and Script values and aliases of the Unicode Character Database
  17.0.0's `PropertyValueAliases.txt` as jdk26u carries it (Unicode License V3). `test/js/features.edn` names the features, titles
  and links of test262's `features.txt` at its pin (data). The tables `bin/jsi ucd gen` writes (`arbace/js/ucd.ae`:
  `go/arbace/js/rt/lib_unicode_data.ae`, its case folding, `go/arbace/js/rt/lib_unicode_props.ae`) are generated from the Unicode
  Character Database 17.0.0: the files jdk26u carries, and four it lacks (`ucd/ScriptExtensions.txt`,
  `ucd/DerivedNormalizationProps.txt`, `emoji/emoji-sequences.txt`, `emoji/emoji-zwj-sequences.txt`, from
  https://www.unicode.org/Public/17.0.0/, pinned by SHA-256 in `test/js/ucd.edn`); all Unicode License V3 (the `license.txt`
  fetched beside them, pinned in `test/js/ucd.edn`, is byte for byte the one `test/scheme/ucd.edn` pins).
- TypeScript: `go/arbace/js/ts.ae` (the grammar TypeScript adds to ECMAScript, its lookaheads and speculative parses) and the
  top-level-await reparse in `go/arbace/js/parser.ae` (`reparseTopLevelAwait`) are ports of typescript-go's
  `internal/parser/parser.go` (github.com/microsoft/typescript-go, tag `typescript/v7.0.2`, `2bd066d87f5b`, test/js/corpora.edn's
  `:typescript-go`), and `test/js/ts-parser-codes.edn` holds the codes, names and messages of the diagnostics its
  `internal/parser` and `internal/scanner` raise, from its `internal/diagnostics` table (data, printed by
  `go/arbace/jsi/tscodes.ae`; `test/js/ts-invalid-js.edn` carries some of those messages beside its pairs): Apache License 2.0
  (text below, "typescript-go"). Arbace's own: `go/arbace/js/dumpts.ae` (node names are typescript-estree's, names alone),
  `go/arbace/jsi/tscase.ae` (splits a case into its units by the rules of TypeScript's harness, microsoft/TypeScript
  `src/harness/harnessIO.ts` read for its rules), the strips `go/arbace/js/strip.ae` and `arbace/repr/js/strip.ae` (they lower to
  the JavaScript tsc and esbuild emit; they do not hold the text of tsc's helper `__decorate`); `test/js/ts-known.edn`,
  `test/js/ts-results.edn` are records.
- `go/arbace/js/rt/lib_unicode_data.ae`: generated by `arbace.js.ucd` (`arbace/js/ucd.ae`, `bin/jsi ucd gen|check`) from the
  Unicode Character Database 17.0.0 as jdk26u carries it (https://github.com/openjdk/jdk26u
  `src/java.base/share/data/unicodedata/` at `baf63fb`: `UnicodeData.txt`, `SpecialCasing.txt`, `DerivedCoreProperties.txt`;
  `NormalizationTest.txt` read by `jsi ucd-check`, not copied) and UCD 16.0.0's `DerivedNormalizationProps.txt`
  (https://www.unicode.org/Public/16.0.0/ucd/, pinned by SHA-256 in `test/scheme/ucd.edn`): Unicode License V3.
  `go/arbace/js/rt/lib_string_unicode.ae`, the generator and the file's code are Arbace's own.
- Brotli and zstd for Bun's host: `go/arbace/js/bun/brotli.ae`, `go/arbace/js/bun/brotli/` (`nodes.ae`, the node program ci
  builds, and `aot.ae`, `aot/prog.ae`, the same compiled by cf2g) are google/brotli v1.1.0
  (https://github.com/google/brotli/archive/refs/tags/v1.1.0.tar.gz, SHA-256 `e720a6ca29428b803f4ad165371771f5398faba397edf6778837a18599ea13ff`,
  pinned in `tools/pyi/clib/brotli/lib.conf`): MIT License, Copyright (c) 2009, 2010, 2013-2016 by the Brotli Authors (text
  below, "Brotli"). `go/arbace/js/bun/zstdc/` (`aot.ae`, `aot/prog.ae`) is zstd 1.5.7 compiled by cf2g from
  `go/arbace/clib/zstd`'s node program (the zstd entry above; text below, "zstd"). Arbace's own: `tools/pyi/clib/brotli/lib.conf`,
  `tools/pyi/clib/brotli/bunbrotli.c`, `bin/lib/jsi/ccomp.bash`, `ccomp-nodes.py`, `ccomp-aot.ae` (a copy of
  `tools/pyi/clib/aot_forms.ae` with another package path) and `go/arbace/js/bun/ccomp/`, but for its contexts' steps and error codes
  (Node's: the Node.js entry below).
- Node.js (https://github.com/nodejs/node; Bun carries most of these files with its edits under `src/js/`, at the pinned bun corpus's
  `a7733435cf40`, the copy compared): MIT License, Copyright Joyent, Inc. and other Node contributors, Copyright Node.js contributors
  (text below, "Node.js"); each file keeps Node's notice. What follows Node's code, function for function or closely:
  - `js/bun/node/url.ts`: the legacy URL parser (parse, format, resolve, resolveObject and their host, escape and resolve rules) from
    `lib/url.js`; fileURLToPath, pathToFileURL and urlToHttpOptions after `lib/internal/url.js`;
  - `js/bun/node/fs.ts`: ReadStream and WriteStream after `lib/internal/fs/streams.js`;
  - `js/bun/node/tty.ts`: getColorDepth and hasColors after `lib/internal/tty.js`, _refreshSize after `lib/tty.js`, the cursor
    functions after `lib/internal/readline/callbacks.js`;
  - `js/bun/internal/inspect.ts`: groupArrayElements, markCwd, markNodeModules, the colour table, the class and constructor labels,
    prop, protoEntries, hasBuiltInToString, formatInner and the character widths after `lib/internal/util/inspect.js`;
  - `js/bun/node/zlib.ts`: ZlibBase, Zlib, Brotli, Zstd, processChunk, processChunkSync, processCallback, flush, params and the
    one-shot functions, a port of `lib/zlib.js`; `go/arbace/js/bun/node_zlib.ae` and `go/arbace/js/bun/ccomp/ccomp.ae`: the contexts'
    steps and error codes, ports of `src/node_zlib.cc`;
  - `js/bun/node/stream.ts`: Stream.pipe, Readable, Writable, Duplex, Transform, from, finished and pipeline after
    `lib/internal/streams/` (`legacy.js`, `readable.js`, `writable.js`, `duplex.js`, `transform.js`, `from.js`, `end-of-stream.js`,
    `pipeline.js`, `destroy.js`), the adapters to and from WHATWG streams after `lib/internal/webstreams/adapters.js`;
  - `js/bun/internal/stream/operators.ts` after `lib/internal/streams/operators.js`; `js/bun/internal/stream/duplexify.ts`: Duplex.from
    and compose after `duplexify.js` and `compose.js` there; `js/bun/internal/stream/duplexpair.ts` after its `duplexpair.js`;
    `js/bun/node/stream/iter.ts`: the consumers' option checks and collecting after its `iter/consumers.js`;
  - `js/bun/internal/fixed_queue.ts` after `lib/internal/fixed_queue.js`; `js/bun/internal/validators.ts`: validateObject after
    `lib/internal/validators.js`;
  - `js/bun/node/events.ts`: the emitter and `on` after `lib/events.js`, addAbortListener after
    `lib/internal/events/abort_listener.js`;
  - `js/bun/node/assert.ts`: throws, rejects, ifError and match's checks after `lib/assert.js` (which began as narwhal.js's; text below,
    "narwhal.js");
  - `js/bun/node/util.ts`: promisify, callbackify, inherits, _extend, deprecate and aborted after `lib/util.js` and
    `lib/internal/util.js`, shouldColorize after `lib/internal/util/colors.js`;
  - `js/bun/node/path.ts`: posix.parse, posix.dirname, format and win32.relative from `lib/path.js`;
  - `js/bun/node/querystring.ts`: escape, unescape and the primitives' conversion after `lib/querystring.js`;
  - `js/bun/node/readline.ts`: the cursor functions after `lib/internal/readline/callbacks.js`, Readline after
    `lib/internal/readline/promises.js`, question after `lib/readline/promises.js`;
  - `js/bun/node/tls.ts`: checkServerIdentity and its check from `lib/tls.js`;
  - `js/bun/node/string_decoder.ts`: decodeData and flushData from `src/string_decoder.cc`;
  - `js/bun/node/trace_events.ts`: Tracing after `lib/trace_events.js`;
  - `js/bun/internal/mime.ts` after `lib/internal/mime.js`; `js/bun/internal/parse_args.ts`'s tokenize after
    `lib/internal/util/parse_args/parse_args.js`; `js/bun/internal/errors.ts`'s validateNumber and AbortError after
    `lib/internal/validators.js` and `lib/internal/errors.js`;
  - `go/arbace/js/whatwg/99-install.ts`: URLSearchParams' inspection from `lib/internal/url.js`; `go/arbace/js/whatwg/04-encoding.ts`:
    TextEncoderStream's and TextDecoderStream's inspection after `lib/internal/webstreams/encoding.js` and its `util.js`'s
    customInspect. Those two, `src/string_decoder.cc`, `lib/internal/mime.js`, `lib/internal/util/parse_args/parse_args.js` and
    `lib/trace_events.js` (files the pinned bun corpus lacks) were read at Node's v26.3.0 (`b7e6a5d37e7a`) through Sourcegraph's
    public view, 2026-12-17.
  The rest of `js/bun/` and `go/arbace/js/bun/` was written after Bun's and Node's documentation and their observable behaviour, and is
  Arbace's own as far as the comparison of 2026-12-14 with the pinned corpus's sources found (by a script over every file, the close
  pairs read), but for what the Bun entry below names.
- Third-party code of the Bun layer: `js/bun/node/url.ts`'s punycodeDecode after punycode.js (https://github.com/mathiasbynens/punycode.js),
  MIT License, Copyright Mathias Bynens; `js/bun/node/util.ts`'s escape sequence pattern, ansi-regex's
  (https://github.com/chalk/ansi-regex), and `js/bun/bun/ansi.ts`'s wrapLine, wrapWord and trimRight after wrap-ansi
  (https://github.com/chalk/wrap-ansi), MIT License, Copyright (c) Sindre Sorhus; `js/bun/node/fs.ts`'s Utf8Stream after SonicBoom
  (https://github.com/pinojs/sonic-boom), as Node's `lib/internal/streams/fast-utf8-stream.js` carries it, MIT License, Copyright
  (c) 2017 Matteo Collina; `go/arbace/js/bun/bunhash.ae`'s CityHash after `city.cc` of https://github.com/google/cityhash, MIT
  License, Copyright (c) 2011 Google, Inc. (the MIT License's text below, "Node.js", under each one's own copyright line). Its other
  hashes are written from their published definitions: wyhash (Wang Yi, public domain), rapidhash (Nicolas De Carli), xxHash (Yann
  Collet), MurmurHash (Austin Appleby, public domain).
- Unicode data: the width ranges of `js/bun/bun/ansi.ts` (`wideRanges`, `ambiguousRanges`), made by `tools/js/eaw-tables.py`
  (Arbace's own) from the Unicode Character Database 16.0.0's `EastAsianWidth.txt` as CPython 3.14.10's `unicodedata` holds it
  (https://www.unicode.org/Public/16.0.0/ucd/EastAsianWidth.txt), 17.0.0's `emoji-data.txt` as jdk26u at `baf63fb` holds it
  (`src/java.base/share/data/unicodedata/emoji/emoji-data.txt`, SHA-256
  `2cb2bb9455cda83e8481541ecf5b6dfda66a3bb89efa3fa7c5297eccf607b72b`) and UAX #11's Tangut ranges: Unicode License V3 (text below,
  "The Unicode Character Database 16.0.0 (repr/scheme's Unicode data)").
- libuv: the error table of `js/bun/node/util.ts` (`uvErrors`: names, Linux numbers and messages) is `UV_ERRNO_MAP` of libuv's
  `include/uv.h` (https://github.com/libuv/libuv), written from memory and compared with the copy Bun carries as
  `src/jsc/bindings/libuv/uv.h` at the pinned bun corpus's `a7733435cf40` (the same names and messages): MIT License, Copyright
  Joyent, Inc. and other Node contributors (the notice of that file is the one below, "Node.js").
- Bun: the line and character diff and `toEqual`'s failure printer in `js/bun/test.ts` are ported from Bun
  (https://github.com/oven-sh/bun at the pinned bun corpus's `a7733435cf40`: `src/text_diff/lib.rs`,
  `src/runtime/test_runner/diff/printDiff.rs`, `diff_format.rs`, and `src/runtime/test_runner/expect/toThrow.rs`'s waiting for a
  returned promise). JSS105 (a) (the user, 2026-12-14): `go/arbace/js/bun/errprint.ae` is ported from `src/jsc/VirtualMachine.rs`
  (print_errorlike_object to print_stack_trace), `go/arbace/js/bun/bun.ae`'s githubAnnotation from the same file's
  print_github_annotation; `go/arbace/js/bun/load.ae`'s resolveMsg and its helpers follow `src/jsc/ResolveMessage.rs`,
  `go/arbace/js/bun/node.ae`'s layerESM `src/jsc/bindings/ModuleLoader.cpp`, `go/arbace/js/bun/sqlite/wrapper.ae`'s class Database
  `src/js/bun/sqlite.ts`, `go/arbace/js/bun/ccomp/ccomp.ae`'s nextIsFrame `src/runtime/node/zlib/NativeZstd.rs`, and
  `js/bun/node/tls.ts`'s sniName and checkServerIdentity's host name guard `src/js/node/tls.ts`; each file's header says so. By the
  same ruling (the user, 2026-12-17): `go/arbace/js/bun/serve.ae`'s noProxyMatches and inBlock (its glue's JavaScript) are ported
  from `src/dotenv/no_proxy.rs` (matches, split_port, cidr_contains), and `go/arbace/js/whatwg/99-install.ts`'s sizeText from
  `src/bun_core/fmt.rs` (SizeFormatter's Display); the comment above each says so. MIT
  License (Bun's LICENSE.md: "Bun itself is MIT-licensed"; it names no copyright holder) (text below, "Bun"). The Database's
  transactions are, through Bun's, better-sqlite3's (https://github.com/WiseLibs/better-sqlite3, `lib/methods/transaction.js`): MIT
  License, Copyright (c) 2017 Joshua Wise (the MIT License's text below, "Node.js", under that copyright line). text_diff's cleanup passes are diff-match-patch's (Copyright 2018 The diff-match-patch Authors): Apache License 2.0
  (text below, "Murmur3 (Guava)").
- The WHATWG Encoding Standard's data: `go/arbace/js/whatwg/encoding-indexes.txt` is generated by `bin/jsi encoding gen`
  (`tools/whatwgenc`, Arbace's own) from `encodings.json` and the `index-*.txt` files of https://github.com/whatwg/encoding at
  `45c90d7e46727d282aaf7794fbae60973831749b`, pinned by SHA-256 in `tools/js/whatwg-encoding.sha256` (neither the tool nor the pin is in this
  repository; the mappings unchanged,
  rewritten into one file of tools/whatwgenc's format, as its header says): Creative Commons Attribution 4.0 International,
  Copyright © WHATWG (Apple, Google, Mozilla, Microsoft) (text below, "The WHATWG Encoding Standard"). The decoders and encoder of
  `go/arbace/js/whatwg/encoding.ae` are Arbace's own, written from the standard's algorithms; to the extent they incorporate
  portions of the standard, those portions are under the BSD 3-Clause License, as the standard's `LICENSE` states (same section).
- Math's functions as V8 computes them (queue 675): `go/arbace/js/jsmath.ae` and `go/arbace/js/jsmath/` (the package
  `arbace/js/jsmath`). Its `atan.ae` ports llvm-libc's double `atan` and `atan2` (llvm-project's `libc` at `885e2a900ba0`, the pin
  of Chromium 159.0.8154.58's DEPS: `src/__support/math/atan.h`, `atan2.h`, `atan_utils.h` with its table `ATAN_I`, and
  `src/__support/FPUtil/double_double.h`, `multiply_add.h`, `nearest_integer.h`): Apache License 2.0 with LLVM Exceptions (text
  below, "LLVM (clang)"). Its `jsmath.ae`'s `Acosh`, `Asinh` and `Atanh` port V8's `src/base/ieee754.cc` (v8 at
  `f2f87d7723b08e31fde6cca9148937ce907309cf`, 15.9.128.52, the same DEPS' pin), which adapts fdlibm (fdlibm's notice kept in the
  file's header), and its `Hypot` and `Pow` follow V8's `src/builtins/math.tq` and `src/numbers/ieee754.cc`: V8's BSD 3-Clause
  License and fdlibm's notice (text below, "V8"). Its `cr.ae` (the correctly rounded functions, in math/big) is Arbace's own.

### Unicode Character Database 16.0.0 data (Unicode License V3)

All from https://www.unicode.org/Public/16.0.0/ucd/, pinned by SHA-256 in `test/scheme/ucd.edn`; the generators and files' code
are Arbace's own (EPL 1.0).

- `arbace/repr/scheme/category.ae`, `unicode.ae`, `casefold.ae` and `go/arbace/scm/unicode.ae`: generated by
  `arbace.repr.scheme.ucd` from `UnicodeData.txt`, `extracted/DerivedGeneralCategory.txt`, `CaseFolding.txt`, `SpecialCasing.txt`,
  `DerivedCoreProperties.txt`, `PropList.txt`, `auxiliary/WordBreakProperty.txt`, `emoji/emoji-data.txt` (Extended_Pictographic);
  `auxiliary/WordBreakTest.txt` is read by si's unit test `go/arbace/scm/wordbreak_test.ae`, not copied. (General categories,
  identifier, whitespace and printer escape ranges, case foldings, si's properties and case mappings, Word_Break classes.)
- `arbace/cpp/nfcdata.ae`: generated by `test/cpp/nfcdata.ae` through `arbace.repr.scheme.ucd`'s normalization (as si's
  `go/arbace/scm/normdata.ae`) from `UnicodeData.txt` and `DerivedNormalizationProps.txt`; `arbace/cpp/nfc.ae` is Arbace's own.
- `arbace/cpp/unamedata.ae`: generated by `test/cpp/unamedata.ae` from `UnicodeData.txt` and `NameAliases.txt`;
  `arbace/cpp/uname.ae` is Arbace's own.
(Text below: "The Unicode Character Database 16.0.0 (repr/scheme's Unicode data)".)

### The seed and frozen artifacts

- `seed/arbace-seed-go.tar.xz` (a release asset per seed; `seed/arbace-seed-go.tar.xz.sha256` pins it): the seed of the bootstrap,
  Arbace's Go program as the Go-hosted fixpoint printed it, the source of the Go build's executables: the main package with its
  embedded resources (`mod/cmd/arbace/`), j2g's translation of the runtime (`mod/lang/`) and of the compiled namespaces
  (`mod/aot_*/`), jrt with the translated JDK classes (`mod/jrt/`), the x509roots bundle (`mod/x509roots/`) and Go's runtime as
  `overlay/go` patches it (`overlay/runtime/`). Each part is under the licenses of what it was translated or printed from, as
  above: `arbace/` (EPL 1.0; `Murmur3` Apache 2.0), `go/` and `overlay/jdk/` (EPL 1.0, but for their parts derived from jdk26u),
  jdk26u's classes and resource data (GPL 2 with the Classpath Exception; the Unicode License V3 for their Unicode, ICU4J and CLDR
  data), `overlay/go/` (Go's BSD 3-Clause License) and `x509roots/` (Go's BSD 3-Clause License; the certificates Mozilla Public
  License 2.0). `seed/arbace-seed-go.tar.xz.sha256` and `seed/goroot.sha256` are Arbace's own.
- `seed/arbace-seed.jar` (on the branch `arbace-for-java-26`): the binary seed of the first bootstrap, Arbace as built at the tag
  `arbace-for-java-26-v1`: the `arbace/` sources of that tag and the classes compiled from them. Each entry is under the license
  of the `arbace/` file it is or is compiled from (`arbace/asm/...` classes under ASM's BSD 3-Clause License,
  `arbace/lang/Murmur3*` under the Apache License 2.0, and so on). The frozen jar of `arbace-for-java-26-v4` (the oracle's
  reference) embeds ASM likewise; that is why ASM's license stays below.

### Third-party sources read by the Java checks

- `test/programs/junit4/patches/`: two variants of pinned third-party sources (bin/java-project's `:patches`), whose context lines
  are theirs: `hamcrest-core-1.3-javac.patch`, of hamcrest-core 1.3 (`org.hamcrest:hamcrest-core:1.3`'s sources jar,
  http://hamcrest.org), BSD License (text below, "Hamcrest"); `junit-4.13.2-jdk18.patch`, of JUnit 4.13.2 (`junit:junit:4.13.2`'s
  sources jar, https://github.com/junit-team/junit4 at `r4.13.2`), Eclipse Public License 1.0. The artifacts are fetched by pin
  (`test/java/project/maven-pins.edn`) into `.tmp/maven`, never committed.
- `test/java/frameworks/forms/` (`test/java/frameworks.bash`): Java forms read from the pinned sources jars of the test frameworks
  jtreg 8.1+1 runs (`test/java/project/maven-pins.edn`, from Maven Central into `.tmp/maven`, never committed), each file's first
  line naming its jar and path; each is a work derived from its source and under its license: `forms/testng/org/testng/` from
  TestNG 7.3.0 (`org.testng:testng:7.3.0`, https://github.com/cbeust/testng at `7.3.0`; its jars carry no license file, its POM
  and repository name the Apache License 2.0) and `forms/testng/com/beust/` from JCommander 1.82 (`com.beust:jcommander:1.82`,
  https://github.com/cbeust/jcommander; Apache License 2.0); `forms/junit5/org/opentest4j/` from opentest4j 1.3.0
  (`org.opentest4j:opentest4j:1.3.0`, https://github.com/ota4j-team/opentest4j; Apache License 2.0) and
  `forms/junit5/org/apiguardian/` from apiguardian 1.1.2 (`org.apiguardian:apiguardian-api:1.1.2`,
  https://github.com/apiguardian-team/apiguardian; the jar's `META-INF/LICENSE`: Apache License 2.0), all under the Apache License
  2.0 (text below, "Murmur3 (Guava)"); `forms/junit5/org/junit/` from JUnit Jupiter 5.13.4 (`junit-jupiter-api`, `-engine`,
  `-params`) and the JUnit Platform 1.13.4 (`junit-platform-commons`, `-engine`, `-launcher`;
  https://github.com/junit-team/junit-framework at `r5.13.4`), under the Eclipse Public License 2.0 (each jar's
  `META-INF/LICENSE.md`; text below, "JUnit 5"). `forms/testng/com/google/inject/` and `forms/testng/javax/annotation/` are read
  from `test/java/frameworks/stubs/`, Arbace's own declaration stubs of Guice's and JSR 305's API as TestNG names it, written from
  their public documentation, no code of them.
- `test/java/` (bin/java-check): its tools, data and the hand-curated programs of `test/java/jls/` are Arbace's own (EPL 1.0).
  jdk26u's jtreg tests are read in place from the jdk26u checkout, not kept here, but for `test/java/forms/`: the essential
  subset's tests (`test/java/essential.txt`) as Java forms, converted by repr/java from https://github.com/openjdk/jdk26u at
  `baf63fb` (`test/`, each file put in a package of its own, `package tNNNNN; ` before its first line;
  `test/java/forms/provenance.edn`; each form file's first line names its source), under the GNU General Public License version 2
  (text below, "OpenJDK (jdk26u)") without the Classpath Exception, which jdk26u's `test/` does not carry. They are inputs of the
  check, in no executable.

### alliin's decompiler (Apache License 2.0)

`jvm/alliin/` (the archive `alliin-decompiler-6b82f937.tar.xz`, its `.sha256` and `provenance.edn`): alliin's decompiler,
`src/alliin.decompiler` of alliin (https://github.com/arbace/alliin, private) at `6b82f937bb728f197f90b6e16c66774d126f4c80`, byte
for byte, a reduced derivative of Vineflower (https://github.com/Vineflower/vineflower; its revision inferred as 1.12.0,
`jvm/alliin/provenance.edn`), itself a descendant of Quiltflower and of JetBrains' Fernflower: Apache License 2.0 with the
JetBrains and Vineflower attribution (text below, "alliin's decompiler (Vineflower, Fernflower)"). Its Java forms,
`jvm/alliin/java/` and `jvm/alliin/module-info.ae` (repr/java's read of that archive's 281 files by `bin/javad vendor convert`;
provenance `jvm/alliin/forms.edn`), are under the same, as are Arbace's patches to those sources, `jvm/alliin/patches/` (applied
before the read); `jvm/alliin/program.edn` and `test/jvm/alliin/oracle-jv5.edn` (its outputs' digests on the JVM) are Arbace's.
`doc/jvm/alliin/`, `test/jvm/alliin/corpus/`, `repros/` and the data of `test/jvm/alliin/` derived from alliin (`ambiguity.edn`,
`corpus.edn`, `results.edn`): alliin's text, its harness (`alliin-harness-6b82f937.tar.xz`) and its records as of that commit,
alliin's own work under its licence, the Apache License 2.0 (`doc/jvm/alliin/ALLIIN-LICENSE`, its first half);
`doc/jvm/alliin/README.md` is Arbace's. That text also describes alliin's recompiler (javac, GPLv2 with the Classpath Exception)
and Cloiure (Clojure, EPL 1.0, with ASM), whose code is not vendored: `ALLIIN-LICENSE`'s claim that its Apache licence "covers the
decompiler and the recompiler" does not hold for the recompiler, which is jdk26u's javac, and is not Arbace's statement.

### Fetched by pin and read in place, not distributed

Nothing of these is in the tree; each keeps its own license and notices, as its opam file states.

- OCaml's opam sets (test/ocaml/corpora.edn): the package either 1.0.0 (Craig Ferguson; MIT; needed by containers 3.18) at the
  version opam-repository's master `5c9b817c546fcd5cb2be1cb52b08ea5c36320181` pins by checksum; sexplib0 v0.17.0 (MIT); fmt
  0.11.0, astring 0.8.5, uutf 1.0.4, cmdliner 2.1.1 and base64 3.5.2 (ISC); re 1.14.0 (LGPL-2.1-or-later with the OCaml LGPL
  linking exception); pprint 20230830 (LGPL-2.0-only with the OCaml LGPL linking exception); yojson 3.0.0 (BSD-3-Clause);
  containers 3.18 (BSD-2-Clause). `test/ocaml/opam/load.ml` is Arbace's own.
- The test libraries five of that set's tests need (sexplib0_test, re's expect, base64's test, fmt's test_fmt, cmdliner's
  test_arg), at the versions the same opam-repository commit `5c9b817c546fcd5cb2be1cb52b08ea5c36320181` pins: under the MIT
  License, Jane Street's base v0.17.3, base_quickcheck v0.17.1, bin_prot v0.17.0-1, capitalization, expect_test_helpers_core,
  fieldslib, jane-street-headers, jst-config, parsexp, sexp_pretty, sexplib, splittable_random, stdio, time_now and variantslib
  (v0.17.0), ocaml-compiler-libs v0.17.0, ocaml_intrinsics_kernel v0.17.3, typerep v0.17.1, ppxlib_jane v0.17.4 and the rewriters
  ppx_assert, ppx_base, ppx_cold, ppx_compare, ppx_custom_printf, ppx_disable_unused_warnings, ppx_enumerate, ppx_fields_conv,
  ppx_fixed_literal, ppx_hash, ppx_here, ppx_ignore_instrumentation, ppx_jane, ppx_log, ppx_module_timer, ppx_optional,
  ppx_pipebang, ppx_sexp_message, ppx_sexp_value, ppx_stable_witness, ppx_string and ppx_string_conv (v0.17.0), ppx_bench,
  ppx_bin_prot, ppx_inline_test, ppx_let, ppx_optcomp, ppx_sexp_conv, ppx_stable, ppx_tydi, ppx_typerep_conv and ppx_variants_conv
  (v0.17.1), ppx_globalize v0.17.2, ppx_expect v0.17.3, and ppxlib 0.39.0 (Jane Street Group, LLC and the ppxlib authors); under
  the ISC License, alcotest 1.10.1, bos 0.3.0, fpath 0.7.3, logs 0.10.0 and rresult 0.7.0; b0 0.0.6 under the ISC License and the
  BSD 2-Clause License (its opam file lists both); ppx_derivers 1.2.1 under the BSD 3-Clause License.

### What a distribution carries

- The Go build's executables, `target/arbace-go/<arch>/arbace` (amd64 and arm64), which `bin/arbace-go --build` makes: `bin/j2g
  --program` translates the program into Go forms and `bin/build-go` builds them with TamaGo's go1.27.1 toolchain
  (`ARBACE_GOROOT`) into static executables (`CGO_ENABLED=0`: no C code, no libc). Each combines works under several licenses,
  each covering its part:
  - Arbace: the `arbace/` namespaces the executable carries (the vendored Clojure, spec.alpha, core.specs.alpha and Arbace's own,
    embedded as sources and compiled to Go), jrt (`go/`, and `overlay/jdk/` translated with jdk26u's Java) and the main package
    (`go/arbace/cmd/arbace/` with what j2g writes): under the licenses given above for their files, the EPL 1.0 but for
    `arbace/lang/Murmur3.ae` (Apache 2.0) and the parts derived from jdk26u (GPL 2 with the Classpath Exception). ASM is not in
    them.
  - The other languages, each part as its section above says: Python's interpreter and modules (`go/arbace/py/`, `pyctypes`, `pybz2`,
    `pylzma`, `pyzstd`, `pytls`; the PSF License, "CPython's incorporated software", Go's license), OCaml's (`go/arbace/oi/`; the LGPL 2.1 with the
    linking exception), C's (`go/arbace/crt/`, `libm`; musl, MIT), Scheme's (psyntax, MIT), Go's own compiler
    (`go/arbace/repr/go/internal/`; Go's license and Inferno's) and the readers and checkers in `arbace/` that port cc, clang and LLVM.
  - jdk26u: the classes of java.base and other modules that `bin/jrt-convert` converts to Java forms from https://github.com/openjdk/jdk26u at
    `baf63fb` (committed in `jdk/forms/`; with `JRT_LOCALES`, jdk.localedata's bundles of the locales selected) and j2g translates
    into Go, with the generic signatures j2g writes from them (`arbace/classes/generics.edn`, embedded): Copyright (c) Oracle
    and/or its affiliates, GPL 2 with the Classpath Exception. With them, the third-party data and code the JDK bundles that they
    hold or embed, under their own licenses ("The JDK's resource data" above): the Unicode Character Database's (`CharacterData*`,
    `uniName.dat`, the break iterators' data), ICU4J's (the normalizer, `nfc.nrm`, `nfkc.nrm`, `ubidi.icu`) and CLDR's (the locale
    bundles) under the Unicode License V3; the IANA time zone database's (`tzdb.dat`), public domain. Of the JDK's other bundled
    third-party code (jdk26u's `src/java.base/share/legal/`), zlib's is in them as jrt's ports of its compressor and decompressor
    (`overlay/jdk/java.base/java/util/zip/Deflater.java`, `Inflater.java`), under the zlib License; none of the others is: not the
    public suffix list, SipHash, libutl, GCC's or the Thai dictionary (jdk.localedata). Of the other modules' bundled code and of the notices in
    single files, what they hold is below, "The JDK's other third-party notices (in jdk26u)", which has the W3C's DOM and CUP too
    (only in javac's tool executable). As that license asks: "This product includes software developed by IAIK of Graz
    University of Technology."
  - Go: the runtime and the packages of the standard library the program imports (among them `runtime`, `os`, `syscall`, `net`,
    `time`, `compress/zlib`, `hash/crc32`, `crypto/md5`, `crypto/sha1`, `crypto/sha256`, `crypto/sha512`, `crypto/sha3`, `math`,
    `reflect`, `embed`), statically linked from TamaGo's go1.27.1 tree with jrt's overlay of the runtime (`overlay/go/`):
    Copyright 2009 The Go Authors, Go's BSD 3-Clause License; the tree's `PATENTS` grants Google's patent license for it. A few of
    its files keep the notice of the code they derive from (as `src/math/log.go`, `exp.go` and the others from FreeBSD's msun:
    Copyright (C) 1993 by Sun Microsystems, Inc., "Permission to use, copy, modify, and distribute this software is freely
    granted, provided that this notice is preserved"); all such notices are below, "Third-party parts of Go's standard library and of
    its compiler".
  - The test build, `target/arbace-go/<arch>/arbace-tests` (`bin/arbace-go --build-tests`), adds Clojure's suite's Java fixtures
    (`test/java-fixtures/forms/`), EPL 1.0, as Clojure.
  - So a distribution of an executable carries this file (the texts of the EPL 1.0, GPL 2 with the Classpath Exception, Go's BSD
    3-Clause License, the Apache License 2.0 and the Unicode License V3, and the notices above and below), as the BSD 3-Clause License, the
    Apache License 2.0 (§4) and the Unicode License V3 require for binary copies, and makes the source available: under the GPL 2
    (§3), the complete corresponding source of jdk26u's parts, with the executable or by a written offer (jdk26u at `baf63fb` and
    this repository at the revision built, whose tools convert and translate it); under the EPL 1.0 (§3), a statement that the
    source of Arbace's parts is available and how to obtain it. The Classpath Exception lets the executable as a whole be
    distributed under terms of the distributor's choice, provided that the license of each linked independent module is also met;
    jdk26u's parts stay under GPL 2 with the Classpath Exception.

# License texts

## Arbace, Clojure, spec.alpha and core.specs.alpha: Eclipse Public License 1.0
Copyright (c) Rich Hickey. All rights reserved.

**Eclipse Public License - v 1.0**

THE ACCOMPANYING PROGRAM IS PROVIDED UNDER THE TERMS OF THIS ECLIPSE PUBLIC LICENSE ("AGREEMENT"). ANY USE, REPRODUCTION OR DISTRIBUTION OF THE PROGRAM CONSTITUTES RECIPIENT'S ACCEPTANCE OF THIS AGREEMENT.

**1. DEFINITIONS**

"Contribution" means:

a) in the case of the initial Contributor, the initial code and documentation distributed under this Agreement, and

b) in the case of each subsequent Contributor:

i) changes to the Program, and

ii) additions to the Program;

where such changes and/or additions to the Program originate from and are distributed by that particular Contributor. A Contribution 'originates' from a Contributor if it was added to the Program by such Contributor itself or anyone acting on such Contributor's behalf. Contributions do not include additions to the Program which: (i) are separate modules of software distributed in conjunction with the Program under their own license agreement, and (ii) are not derivative works of the Program.

"Contributor" means any person or entity that distributes the Program.

"Licensed Patents" mean patent claims licensable by a Contributor which are necessarily infringed by the use or sale of its Contribution alone or when combined with the Program.

"Program" means the Contributions distributed in accordance with this Agreement.

"Recipient" means anyone who receives the Program under this Agreement, including all Contributors.

**2. GRANT OF RIGHTS**

a) Subject to the terms of this Agreement, each Contributor hereby grants Recipient a non-exclusive, worldwide, royalty-free copyright license to reproduce, prepare derivative works of, publicly display, publicly perform, distribute and sublicense the Contribution of such Contributor, if any, and such derivative works, in source code and object code form.

b) Subject to the terms of this Agreement, each Contributor hereby grants Recipient a non-exclusive, worldwide, royalty-free patent license under Licensed Patents to make, use, sell, offer to sell, import and otherwise transfer the Contribution of such Contributor, if any, in source code and object code form. This patent license shall apply to the combination of the Contribution and the Program if, at the time the Contribution is added by the Contributor, such addition of the Contribution causes such combination to be covered by the Licensed Patents. The patent license shall not apply to any other combinations which include the Contribution. No hardware per se is licensed hereunder.

c) Recipient understands that although each Contributor grants the licenses to its Contributions set forth herein, no assurances are provided by any Contributor that the Program does not infringe the patent or other intellectual property rights of any other entity. Each Contributor disclaims any liability to Recipient for claims brought by any other entity based on infringement of intellectual property rights or otherwise. As a condition to exercising the rights and licenses granted hereunder, each Recipient hereby assumes sole responsibility to secure any other intellectual property rights needed, if any. For example, if a third party patent license is required to allow Recipient to distribute the Program, it is Recipient's responsibility to acquire that license before distributing the Program.

d) Each Contributor represents that to its knowledge it has sufficient copyright rights in its Contribution, if any, to grant the copyright license set forth in this Agreement.

**3. REQUIREMENTS**

A Contributor may choose to distribute the Program in object code form under its own license agreement, provided that:

a) it complies with the terms and conditions of this Agreement; and

b) its license agreement:

i) effectively disclaims on behalf of all Contributors all warranties and conditions, express and implied, including warranties or conditions of title and non-infringement, and implied warranties or conditions of merchantability and fitness for a particular purpose;

ii) effectively excludes on behalf of all Contributors all liability for damages, including direct, indirect, special, incidental and consequential damages, such as lost profits;

iii) states that any provisions which differ from this Agreement are offered by that Contributor alone and not by any other party; and

iv) states that source code for the Program is available from such Contributor, and informs licensees how to obtain it in a reasonable manner on or through a medium customarily used for software exchange.

When the Program is made available in source code form:

a) it must be made available under this Agreement; and

b) a copy of this Agreement must be included with each copy of the Program.

Contributors may not remove or alter any copyright notices contained within the Program.

Each Contributor must identify itself as the originator of its Contribution, if any, in a manner that reasonably allows subsequent Recipients to identify the originator of the Contribution.

**4. COMMERCIAL DISTRIBUTION**

Commercial distributors of software may accept certain responsibilities with respect to end users, business partners and the like. While this license is intended to facilitate the commercial use of the Program, the Contributor who includes the Program in a commercial product offering should do so in a manner which does not create potential liability for other Contributors. Therefore, if a Contributor includes the Program in a commercial product offering, such Contributor ("Commercial Contributor") hereby agrees to defend and indemnify every other Contributor ("Indemnified Contributor") against any losses, damages and costs (collectively "Losses") arising from claims, lawsuits and other legal actions brought by a third party against the Indemnified Contributor to the extent caused by the acts or omissions of such Commercial Contributor in connection with its distribution of the Program in a commercial product offering. The obligations in this section do not apply to any claims or Losses relating to any actual or alleged intellectual property infringement. In order to qualify, an Indemnified Contributor must: a) promptly notify the Commercial Contributor in writing of such claim, and b) allow the Commercial Contributor to control, and cooperate with the Commercial Contributor in, the defense and any related settlement negotiations. The Indemnified Contributor may participate in any such claim at its own expense.

For example, a Contributor might include the Program in a commercial product offering, Product X. That Contributor is then a Commercial Contributor. If that Commercial Contributor then makes performance claims, or offers warranties related to Product X, those performance claims and warranties are such Commercial Contributor's responsibility alone. Under this section, the Commercial Contributor would have to defend claims against the other Contributors related to those performance claims and warranties, and if a court requires any other Contributor to pay any damages as a result, the Commercial Contributor must pay those damages.

**5. NO WARRANTY**

EXCEPT AS EXPRESSLY SET FORTH IN THIS AGREEMENT, THE PROGRAM IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED INCLUDING, WITHOUT LIMITATION, ANY WARRANTIES OR CONDITIONS OF TITLE, NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE. Each Recipient is solely responsible for determining the appropriateness of using and distributing the Program and assumes all risks associated with its exercise of rights under this Agreement , including but not limited to the risks and costs of program errors, compliance with applicable laws, damage to or loss of data, programs or equipment, and unavailability or interruption of operations.

**6. DISCLAIMER OF LIABILITY**

EXCEPT AS EXPRESSLY SET FORTH IN THIS AGREEMENT, NEITHER RECIPIENT NOR ANY CONTRIBUTORS SHALL HAVE ANY LIABILITY FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING WITHOUT LIMITATION LOST PROFITS), HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OR DISTRIBUTION OF THE PROGRAM OR THE EXERCISE OF ANY RIGHTS GRANTED HEREUNDER, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.

**7. GENERAL**

If any provision of this Agreement is invalid or unenforceable under applicable law, it shall not affect the validity or enforceability of the remainder of the terms of this Agreement, and without further action by the parties hereto, such provision shall be reformed to the minimum extent necessary to make such provision valid and enforceable.

If Recipient institutes patent litigation against any entity (including a cross-claim or counterclaim in a lawsuit) alleging that the Program itself (excluding combinations of the Program with other software or hardware) infringes such Recipient's patent(s), then such Recipient's rights granted under Section 2(b) shall terminate as of the date such litigation is filed.

All Recipient's rights under this Agreement shall terminate if it fails to comply with any of the material terms or conditions of this Agreement and does not cure such failure in a reasonable period of time after becoming aware of such noncompliance. If all Recipient's rights under this Agreement terminate, Recipient agrees to cease use and distribution of the Program as soon as reasonably practicable. However, Recipient's obligations under this Agreement and any licenses granted by Recipient relating to the Program shall continue and survive.

Everyone is permitted to copy and distribute copies of this Agreement, but in order to avoid inconsistency the Agreement is copyrighted and may only be modified in the following manner. The Agreement Steward reserves the right to publish new versions (including revisions) of this Agreement from time to time. No one other than the Agreement Steward has the right to modify this Agreement. The Eclipse Foundation is the initial Agreement Steward. The Eclipse Foundation may assign the responsibility to serve as the Agreement Steward to a suitable separate entity. Each new version of the Agreement will be given a distinguishing version number. The Program (including Contributions) may always be distributed subject to the version of the Agreement under which it was received. In addition, after a new version of the Agreement is published, Contributor may elect to distribute the Program (including its Contributions) under the new version. Except as expressly stated in Sections 2(a) and 2(b) above, Recipient receives no rights or licenses to the intellectual property of any Contributor under this Agreement, whether expressly, by implication, estoppel or otherwise. All rights in the Program not expressly granted under this Agreement are reserved.

This Agreement is governed by the laws of the State of New York and the intellectual property laws of the United States of America. No party to this Agreement will bring a legal action under this Agreement more than one year after the cause of action arose. Each party waives its rights to a jury trial in any resulting litigation.

## ASM: BSD 3-Clause License
```
ASM: a very small and fast Java bytecode manipulation framework
Copyright (c) 2000-2011 INRIA, France Telecom
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. Neither the name of the copyright holders nor the names of its
   contributors may be used to endorse or promote products derived from
   this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
THE POSSIBILITY OF SUCH DAMAGE.
```

## Go: BSD 3-Clause License
From the Go distribution's `LICENSE` (TamaGo's go1.27.1 tree):

```
Copyright 2009 The Go Authors.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

   * Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.
   * Redistributions in binary form must reproduce the above
copyright notice, this list of conditions and the following disclaimer
in the documentation and/or other materials provided with the
distribution.
   * Neither the name of Google LLC nor the names of its
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

[Identical text kept once, under "ASM".]
```

## cc (modernc.org/cc/v4) and go-whim's C23 delta: BSD 3-Clause License
From the `LICENSE` of `crefactor/cc` in https://github.com/arbace/go-whim at
`80c49bf53cd6340487ac623f3d6d135b77ac1db6` (upstream modernc.org/cc/v4 v4.29.7's, unchanged), covering
what `arbace/repr/c/lex.ae` and `pp.ae` port from cc; go-whim's delta and Arbace's changes in them are
under the Eclipse Public License 1.0 (above):

```
Copyright (c) 2014 The CC Authors. All rights reserved.

[Identical text kept once, under "Go".]

   * Redistributions of source code must retain the above copyright
notice, this list of conditions and the following disclaimer.
   * Redistributions in binary form must reproduce the above
copyright notice, this list of conditions and the following disclaimer
in the documentation and/or other materials provided with the
distribution.
   * Neither the names of the authors nor the names of the
contributors may be used to endorse or promote products derived from
this software without specific prior written permission.

[Identical text kept once, under "ASM".]
```

## psyntax: MIT License
From the head of each file of psyntax in https://github.com/lambdaconservatory/ikarus at
`1f2b250ed9e8cb1c2466c939a9a305461db71739` (`scheme/psyntax.expander.ss`, `psyntax.library-manager.ss`,
`psyntax.builders.ss`, `psyntax.config.ss`), the same as the `README.txt` of psyntax-r6rs revision 4; it covers
`scheme/psyntax/expander.ae`, `library-manager.ae`, `builders.ae`, `config.ae`, `psyntax.pp.ae` and
`tools/psyntax/boot.ss` (above):

```
Copyright (c) 2006, 2007 Abdulaziz Ghuloum and Kent Dybvig

Permission is hereby granted, free of charge, to any person obtaining a
copy of this software and associated documentation files (the "Software"),
to deal in the Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of the Software, and to permit persons to whom the
Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
```

## Murmur3 (Guava): Apache License 2.0
Copyright (C) 2011 The Guava Authors

```
                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

   TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

   1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For the purposes of this definition,
      "control" means (i) the power, direct or indirect, to cause the
      direction or management of such entity, whether by contract or
      otherwise, or (ii) ownership of fifty percent (50%) or more of the
      outstanding shares, or (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which the
      editorial revisions, annotations, elaborations, or other modifications
      represent, as a whole, an original work of authorship. For the purposes
      of this License, Derivative Works shall not include works that remain
      separable from, or merely link (or bind by name) to the interfaces of,
      the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For the purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

   2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

   3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

   4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute must
          include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

   5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

   6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing the
      origin of the Work and reproducing the content of the NOTICE file.

   7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

   8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as a
      result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

   9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

   END OF TERMS AND CONDITIONS
```

## LLVM (clang): Apache License 2.0 with LLVM Exceptions
The LLVM Project's `LICENSE.TXT` (in `llvm-project-23.1.4.src/clang/LICENSE.TXT`, sha256
`ebcd9bbf783a73d05c53ba4d586b8d5813dcdf3bbec50265860ccc885e606f47`) states: "The LLVM Project is under the Apache
License v2.0 with LLVM Exceptions". The Apache License, Version 2.0, January 2004, is given in full in the section
"Murmur3 (Guava): Apache License 2.0" above. The exceptions, verbatim:

```
---- LLVM Exceptions to the Apache 2.0 License ----

As an exception, if, as a result of your compiling your source code, portions
of this Software are embedded into an Object form of such source code, you
may redistribute such embedded portions in such Object form without complying
with the conditions of Sections 4(a), 4(b) and 4(d) of the License.

In addition, if you combine or link compiled forms of this Software with
software that is licensed under the GPLv2 ("Combined Software") and if a
court of competent jurisdiction determines that the patent provision (Section
3), the indemnity provision (Section 9) or other Section of the License
conflicts with the conditions of the GPLv2, you may retroactively and
prospectively choose to deem waived or otherwise exclude such Section(s) of
the License, but only in their entirety and only with respect to the Combined
Software.
```

The file's further sections (software from third parties, which the ported functions are not, and the legacy
University of Illinois/NCSA license of code contributed before the relicensing) state no terms for the ported parts.

## purego: Apache License 2.0
Copyright 2022 The Ebitengine Authors (https://github.com/ebitengine/purego, v0.11.1). purego's
`LICENSE` is the Apache License, Version 2.0, January 2004, whose text is given in full in the
section "Murmur3 (Guava): Apache License 2.0" above (purego's file also carries the license's
appendix, "How to apply the Apache License to your work", which states no further terms).

## typescript-go: Apache License 2.0
typescript-go, Microsoft Corporation and its contributors (https://github.com/microsoft/typescript-go, tag
`typescript/v7.0.2`, `2bd066d87f5bafd315be9f40889d0a60b9e58e0b`; its files carry no copyright line). typescript-go's `LICENSE`
is the Apache License, Version 2.0, January 2004, whose text is given in full in the section "Murmur3 (Guava): Apache License
2.0" above. Its `NOTICE.txt` gives the notices of the third parties it incorporates (DefinitelyTyped, the Unicode data, the
Document Object Model, Web Background Synchronization and WebGL typings, xxh3, go-json-experiment and golang.org/x/sync); none
of them pertains to `internal/parser`, `internal/scanner` or `internal/diagnostics`, the parts ported or held as data here.

## Brotli: MIT License
The `LICENSE` of google/brotli v1.1.0 (the tarball above), whole:

Copyright (c) 2009, 2010, 2013-2016 by the Brotli Authors.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.

## V8: BSD 3-Clause License
Covers the parts of `go/arbace/js/jsmath/` ported from V8 (https://chromium.googlesource.com/v8/v8 at
`f2f87d7723b08e31fde6cca9148937ce907309cf`); the text of its `LICENSE`'s own terms, then its `LICENSE.fdlibm`, follow.

Copyright 2014, the V8 project authors. All rights reserved.
Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:

    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
    * Redistributions in binary form must reproduce the above
      copyright notice, this list of conditions and the following
      disclaimer in the documentation and/or other materials provided
      with the distribution.
    * Neither the name of Google Inc. nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

Copyright (C) 1993-2004 by Sun Microsystems, Inc. All rights reserved.

Developed at SunSoft, a Sun Microsystems, Inc. business.
Permission to use, copy, modify, and distribute this
software is freely granted, provided that this notice
is preserved.

## Node.js: MIT License
The notice of Node's `lib/url.js` (https://github.com/nodejs/node), as Bun's `src/js/node/url.ts` carries it at the pinned bun
corpus, byte for byte but for the comment markers; the files of Node's that carry no notice of their own are under its `LICENSE`, the
same terms, "Copyright Node.js contributors. All rights reserved.":

Copyright Joyent, Inc. and other Node contributors.

Permission is hereby granted, free of charge, to any person obtaining a
copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to permit
persons to whom the Software is furnished to do so, subject to the
following conditions:

The above copyright notice and this permission notice shall be included
in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
USE OR OTHER DEALINGS IN THE SOFTWARE.

## Bun: MIT License
The MIT License as Bun's LICENSE.md grants it (https://github.com/oven-sh/bun at the pinned bun corpus's `a7733435cf40`: "Bun itself
is MIT-licensed"), in its standard text; Bun's file names no copyright holder:

Copyright: Bun's authors (oven-sh/bun)

Permission is hereby granted, free of charge, to any person obtaining a
copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to permit
persons to whom the Software is furnished to do so, subject to the
following conditions:

The above copyright notice and this permission notice shall be included
in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
USE OR OTHER DEALINGS IN THE SOFTWARE.

## The WHATWG Encoding Standard: Creative Commons Attribution 4.0 International (BSD 3-Clause for portions in source code)
The Encoding Standard's `LICENSE` (https://github.com/whatwg/encoding at `45c90d7e46727d282aaf7794fbae60973831749b`, the
commit above), byte for byte:

Copyright © WHATWG (Apple, Google, Mozilla, Microsoft).

This work is licensed under a Creative Commons Attribution 4.0 International
License. To the extent portions of it are incorporated into source code,
such portions in the source code are licensed under the BSD 3-Clause License instead.

- - - -

Creative Commons Attribution 4.0 International Public License

By exercising the Licensed Rights (defined below), You accept and agree
to be bound by the terms and conditions of this Creative Commons
Attribution 4.0 International Public License ("Public License"). To the
extent this Public License may be interpreted as a contract, You are
granted the Licensed Rights in consideration of Your acceptance of
these terms and conditions, and the Licensor grants You such rights in
consideration of benefits the Licensor receives from making the
Licensed Material available under these terms and conditions.


Section 1 -- Definitions.

  a. Adapted Material means material subject to Copyright and Similar
     Rights that is derived from or based upon the Licensed Material
     and in which the Licensed Material is translated, altered,
     arranged, transformed, or otherwise modified in a manner requiring
     permission under the Copyright and Similar Rights held by the
     Licensor. For purposes of this Public License, where the Licensed
     Material is a musical work, performance, or sound recording,
     Adapted Material is always produced where the Licensed Material is
     synched in timed relation with a moving image.

  b. Adapter's License means the license You apply to Your Copyright
     and Similar Rights in Your contributions to Adapted Material in
     accordance with the terms and conditions of this Public License.

  c. Copyright and Similar Rights means copyright and/or similar rights
     closely related to copyright including, without limitation,
     performance, broadcast, sound recording, and Sui Generis Database
     Rights, without regard to how the rights are labeled or
     categorized. For purposes of this Public License, the rights
     specified in Section 2(b)(1)-(2) are not Copyright and Similar
     Rights.

  d. Effective Technological Measures means those measures that, in the
     absence of proper authority, may not be circumvented under laws
     fulfilling obligations under Article 11 of the WIPO Copyright
     Treaty adopted on December 20, 1996, and/or similar international
     agreements.

  e. Exceptions and Limitations means fair use, fair dealing, and/or
     any other exception or limitation to Copyright and Similar Rights
     that applies to Your use of the Licensed Material.

  f. Licensed Material means the artistic or literary work, database,
     or other material to which the Licensor applied this Public
     License.

  g. Licensed Rights means the rights granted to You subject to the
     terms and conditions of this Public License, which are limited to
     all Copyright and Similar Rights that apply to Your use of the
     Licensed Material and that the Licensor has authority to license.

  h. Licensor means the individual(s) or entity(ies) granting rights
     under this Public License.

  i. Share means to provide material to the public by any means or
     process that requires permission under the Licensed Rights, such
     as reproduction, public display, public performance, distribution,
     dissemination, communication, or importation, and to make material
     available to the public including in ways that members of the
     public may access the material from a place and at a time
     individually chosen by them.

  j. Sui Generis Database Rights means rights other than copyright
     resulting from Directive 96/9/EC of the European Parliament and of
     the Council of 11 March 1996 on the legal protection of databases,
     as amended and/or succeeded, as well as other essentially
     equivalent rights anywhere in the world.

  k. You means the individual or entity exercising the Licensed Rights
     under this Public License. Your has a corresponding meaning.


Section 2 -- Scope.

  a. License grant.

       1. Subject to the terms and conditions of this Public License,
          the Licensor hereby grants You a worldwide, royalty-free,
          non-sublicensable, non-exclusive, irrevocable license to
          exercise the Licensed Rights in the Licensed Material to:

            a. reproduce and Share the Licensed Material, in whole or
               in part; and

            b. produce, reproduce, and Share Adapted Material.

       2. Exceptions and Limitations. For the avoidance of doubt, where
          Exceptions and Limitations apply to Your use, this Public
          License does not apply, and You do not need to comply with
          its terms and conditions.

       3. Term. The term of this Public License is specified in Section
          6(a).

       4. Media and formats; technical modifications allowed. The
          Licensor authorizes You to exercise the Licensed Rights in
          all media and formats whether now known or hereafter created,
          and to make technical modifications necessary to do so. The
          Licensor waives and/or agrees not to assert any right or
          authority to forbid You from making technical modifications
          necessary to exercise the Licensed Rights, including
          technical modifications necessary to circumvent Effective
          Technological Measures. For purposes of this Public License,
          simply making modifications authorized by this Section 2(a)
          (4) never produces Adapted Material.

       5. Downstream recipients.

            a. Offer from the Licensor -- Licensed Material. Every
               recipient of the Licensed Material automatically
               receives an offer from the Licensor to exercise the
               Licensed Rights under the terms and conditions of this
               Public License.

            b. No downstream restrictions. You may not offer or impose
               any additional or different terms or conditions on, or
               apply any Effective Technological Measures to, the
               Licensed Material if doing so restricts exercise of the
               Licensed Rights by any recipient of the Licensed
               Material.

       6. No endorsement. Nothing in this Public License constitutes or
          may be construed as permission to assert or imply that You
          are, or that Your use of the Licensed Material is, connected
          with, or sponsored, endorsed, or granted official status by,
          the Licensor or others designated to receive attribution as
          provided in Section 3(a)(1)(A)(i).

  b. Other rights.

       1. Moral rights, such as the right of integrity, are not
          licensed under this Public License, nor are publicity,
          privacy, and/or other similar personality rights; however, to
          the extent possible, the Licensor waives and/or agrees not to
          assert any such rights held by the Licensor to the limited
          extent necessary to allow You to exercise the Licensed
          Rights, but not otherwise.

       2. Patent and trademark rights are not licensed under this
          Public License.

       3. To the extent possible, the Licensor waives any right to
          collect royalties from You for the exercise of the Licensed
          Rights, whether directly or through a collecting society
          under any voluntary or waivable statutory or compulsory
          licensing scheme. In all other cases the Licensor expressly
          reserves any right to collect such royalties.


Section 3 -- License Conditions.

Your exercise of the Licensed Rights is expressly made subject to the
following conditions.

  a. Attribution.

       1. If You Share the Licensed Material (including in modified
          form), You must:

            a. retain the following if it is supplied by the Licensor
               with the Licensed Material:

                 i. identification of the creator(s) of the Licensed
                    Material and any others designated to receive
                    attribution, in any reasonable manner requested by
                    the Licensor (including by pseudonym if
                    designated);

                ii. a copyright notice;

               iii. a notice that refers to this Public License;

                iv. a notice that refers to the disclaimer of
                    warranties;

                 v. a URI or hyperlink to the Licensed Material to the
                    extent reasonably practicable;

            b. indicate if You modified the Licensed Material and
               retain an indication of any previous modifications; and

            c. indicate the Licensed Material is licensed under this
               Public License, and include the text of, or the URI or
               hyperlink to, this Public License.

       2. You may satisfy the conditions in Section 3(a)(1) in any
          reasonable manner based on the medium, means, and context in
          which You Share the Licensed Material. For example, it may be
          reasonable to satisfy the conditions by providing a URI or
          hyperlink to a resource that includes the required
          information.

       3. If requested by the Licensor, You must remove any of the
          information required by Section 3(a)(1)(A) to the extent
          reasonably practicable.

       4. If You Share Adapted Material You produce, the Adapter's
          License You apply must not prevent recipients of the Adapted
          Material from complying with this Public License.


Section 4 -- Sui Generis Database Rights.

Where the Licensed Rights include Sui Generis Database Rights that
apply to Your use of the Licensed Material:

  a. for the avoidance of doubt, Section 2(a)(1) grants You the right
     to extract, reuse, reproduce, and Share all or a substantial
     portion of the contents of the database;

  b. if You include all or a substantial portion of the database
     contents in a database in which You have Sui Generis Database
     Rights, then the database in which You have Sui Generis Database
     Rights (but not its individual contents) is Adapted Material; and

  c. You must comply with the conditions in Section 3(a) if You Share
     all or a substantial portion of the contents of the database.

For the avoidance of doubt, this Section 4 supplements and does not
replace Your obligations under this Public License where the Licensed
Rights include other Copyright and Similar Rights.


Section 5 -- Disclaimer of Warranties and Limitation of Liability.

  a. UNLESS OTHERWISE SEPARATELY UNDERTAKEN BY THE LICENSOR, TO THE
     EXTENT POSSIBLE, THE LICENSOR OFFERS THE LICENSED MATERIAL AS-IS
     AND AS-AVAILABLE, AND MAKES NO REPRESENTATIONS OR WARRANTIES OF
     ANY KIND CONCERNING THE LICENSED MATERIAL, WHETHER EXPRESS,
     IMPLIED, STATUTORY, OR OTHER. THIS INCLUDES, WITHOUT LIMITATION,
     WARRANTIES OF TITLE, MERCHANTABILITY, FITNESS FOR A PARTICULAR
     PURPOSE, NON-INFRINGEMENT, ABSENCE OF LATENT OR OTHER DEFECTS,
     ACCURACY, OR THE PRESENCE OR ABSENCE OF ERRORS, WHETHER OR NOT
     KNOWN OR DISCOVERABLE. WHERE DISCLAIMERS OF WARRANTIES ARE NOT
     ALLOWED IN FULL OR IN PART, THIS DISCLAIMER MAY NOT APPLY TO YOU.

  b. TO THE EXTENT POSSIBLE, IN NO EVENT WILL THE LICENSOR BE LIABLE
     TO YOU ON ANY LEGAL THEORY (INCLUDING, WITHOUT LIMITATION,
     NEGLIGENCE) OR OTHERWISE FOR ANY DIRECT, SPECIAL, INDIRECT,
     INCIDENTAL, CONSEQUENTIAL, PUNITIVE, EXEMPLARY, OR OTHER LOSSES,
     COSTS, EXPENSES, OR DAMAGES ARISING OUT OF THIS PUBLIC LICENSE OR
     USE OF THE LICENSED MATERIAL, EVEN IF THE LICENSOR HAS BEEN
     ADVISED OF THE POSSIBILITY OF SUCH LOSSES, COSTS, EXPENSES, OR
     DAMAGES. WHERE A LIMITATION OF LIABILITY IS NOT ALLOWED IN FULL OR
     IN PART, THIS LIMITATION MAY NOT APPLY TO YOU.

  c. The disclaimer of warranties and limitation of liability provided
     above shall be interpreted in a manner that, to the extent
     possible, most closely approximates an absolute disclaimer and
     waiver of all liability.


Section 6 -- Term and Termination.

  a. This Public License applies for the term of the Copyright and
     Similar Rights licensed here. However, if You fail to comply with
     this Public License, then Your rights under this Public License
     terminate automatically.

  b. Where Your right to use the Licensed Material has terminated under
     Section 6(a), it reinstates:

       1. automatically as of the date the violation is cured, provided
          it is cured within 30 days of Your discovery of the
          violation; or

       2. upon express reinstatement by the Licensor.

     For the avoidance of doubt, this Section 6(b) does not affect any
     right the Licensor may have to seek remedies for Your violations
     of this Public License.

  c. For the avoidance of doubt, the Licensor may also offer the
     Licensed Material under separate terms or conditions or stop
     distributing the Licensed Material at any time; however, doing so
     will not terminate this Public License.

  d. Sections 1, 5, 6, 7, and 8 survive termination of this Public
     License.


Section 7 -- Other Terms and Conditions.

  a. The Licensor shall not be bound by any additional or different
     terms or conditions communicated by You unless expressly agreed.

  b. Any arrangements, understandings, or agreements regarding the
     Licensed Material not stated herein are separate from and
     independent of the terms and conditions of this Public License.


Section 8 -- Interpretation.

  a. For the avoidance of doubt, this Public License does not, and
     shall not be interpreted to, reduce, limit, restrict, or impose
     conditions on any use of the Licensed Material that could lawfully
     be made without permission under this Public License.

  b. To the extent possible, if any provision of this Public License is
     deemed unenforceable, it shall be automatically reformed to the
     minimum extent necessary to make it enforceable. If the provision
     cannot be reformed, it shall be severed from this Public License
     without affecting the enforceability of the remaining terms and
     conditions.

  c. No term or condition of this Public License will be waived and no
     failure to comply consented to unless expressly agreed to by the
     Licensor.

  d. Nothing in this Public License constitutes or may be interpreted
     as a limitation upon, or waiver of, any privileges and immunities
     that apply to the Licensor or You, including from the legal
     processes of any jurisdiction or authority.

- - - -

BSD 3-Clause License

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. Neither the name of the copyright holder nor the names of its
   contributors may be used to endorse or promote products derived from
   this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

- - - -

## The WebAssembly specification's reference interpreter and testsuite: Apache License 2.0
The WebAssembly specification, https://github.com/WebAssembly/spec (tag `wg-3.0`, commit
`9d36019973201a19f9c9ebb0f10828b2fe2374aa`): its `LICENSE` states that `interpreter/` and `test/` are under the Apache License
2.0 (`document/` under the W3C Software and Document Notice and License, read only; `papers/` under CC-BY-4.0, not used). The
WebAssembly testsuite, https://github.com/WebAssembly/testsuite (commit `92a3d806c7d70f5b63f125e6155b8d76304509f1`): its `LICENSE`
is the Apache License, Version 2.0, January 2004. Copyright the WebAssembly Community Group's contributors. The license's text
is given in full in the section "Murmur3 (Guava): Apache License 2.0" above. Covered here: `arbace/repr/wasm/ops.ae` (generated
from `interpreter/binary/decode.ml` and `interpreter/text/lexer.mll`), the decoder's and the text reader's rules and messages
after the reference interpreter (`arbace/repr/wasm/binary.ae`, `lex.ae`, `text.ae`), and the testsuite's scripts as test data
(read from `.tmp/`, not distributed; any later committed copy of an essential subset is under this license).

## alliin's decompiler (Vineflower, Fernflower): Apache License 2.0
alliin's `LICENSE` at `6b82f937` is the Apache License, Version 2.0, January 2004, whose text is given in full in the section
"Murmur3 (Guava): Apache License 2.0" above, followed by its attribution. Its lines 207-230, verbatim:

```
alliin is a reduced, restructured derivative of Vineflower, itself a
descendant of Quiltflower and of JetBrains' Fernflower. The upstream names
have been retired from the sources -- the entry point is `Alliin`, not
`Fernflower` -- but the attribution below is not, and the license requires it
to stand however the classes are spelled.

    Copyright 2000-2021 JetBrains s.r.o.
    Copyright the Vineflower contributors

Licensed under the Apache License, Version 2.0, reproduced above.

The sources under src/ carry no per-file notice, and cannot: they are this
decompiler's own output at a fixpoint, and a decompiler does not reproduce
comments. Every source file here was emitted by the program the same sources
build. Apache-2.0 section 4(c) provides for exactly that case, and this half of
this file is where the attribution the sources cannot carry is kept.

The 181 files that carried

    // Copyright 2000-2021 JetBrains s.r.o. Use of this source code is governed
    // by the Apache 2.0 license that can be found in the LICENSE file.

before the tree was replaced by converged decompiler output are in this
repository's history, at commit 8a6f8da.
```

alliin's commit `8a6f8da` is `8a6f8dad39b090226b1c4ce0b1802caec89e9b81` (2026-08-16, "Baseline: stripped-down vineflower decompiler
sources"). The file's further sections (Cloiure's Clojure, ASM and Guava parts) cover code Arbace does not vendor; the whole file is
kept as `doc/jvm/alliin/ALLIIN-LICENSE`.

## Mozilla NSS's root certificates: Mozilla Public License 2.0
The root certificates in `x509roots/go/arbace/x509roots/fallback/bundle/bundle.der` come from
Mozilla's NSS (`certdata.txt`, https://hg.mozilla.org/projects/nss, by way of
`golang.org/x/crypto/x509roots`), distributed unmodified. NSS is under the Mozilla Public License
Version 2.0:

```
Mozilla Public License Version 2.0
==================================

1. Definitions
--------------

1.1. "Contributor"
    means each individual or legal entity that creates, contributes to
    the creation of, or owns Covered Software.

1.2. "Contributor Version"
    means the combination of the Contributions of others (if any) used
    by a Contributor and that particular Contributor's Contribution.

1.3. "Contribution"
    means Covered Software of a particular Contributor.

1.4. "Covered Software"
    means Source Code Form to which the initial Contributor has attached
    the notice in Exhibit A, the Executable Form of such Source Code
    Form, and Modifications of such Source Code Form, in each case
    including portions thereof.

1.5. "Incompatible With Secondary Licenses"
    means

    (a) that the initial Contributor has attached the notice described
        in Exhibit B to the Covered Software; or

    (b) that the Covered Software was made available under the terms of
        version 1.1 or earlier of the License, but not also under the
        terms of a Secondary License.

1.6. "Executable Form"
    means any form of the work other than Source Code Form.

1.7. "Larger Work"
    means a work that combines Covered Software with other material, in
    a separate file or files, that is not Covered Software.

1.8. "License"
    means this document.

1.9. "Licensable"
    means having the right to grant, to the maximum extent possible,
    whether at the time of the initial grant or subsequently, any and
    all of the rights conveyed by this License.

1.10. "Modifications"
    means any of the following:

    (a) any file in Source Code Form that results from an addition to,
        deletion from, or modification of the contents of Covered
        Software; or

    (b) any new file in Source Code Form that contains any Covered
        Software.

1.11. "Patent Claims" of a Contributor
    means any patent claim(s), including without limitation, method,
    process, and apparatus claims, in any patent Licensable by such
    Contributor that would be infringed, but for the grant of the
    License, by the making, using, selling, offering for sale, having
    made, import, or transfer of either its Contributions or its
    Contributor Version.

1.12. "Secondary License"
    means either the GNU General Public License, Version 2.0, the GNU
    Lesser General Public License, Version 2.1, the GNU Affero General
    Public License, Version 3.0, or any later versions of those
    licenses.

1.13. "Source Code Form"
    means the form of the work preferred for making modifications.

1.14. "You" (or "Your")
    means an individual or a legal entity exercising rights under this
    License. For legal entities, "You" includes any entity that
    controls, is controlled by, or is under common control with You. For
    purposes of this definition, "control" means (a) the power, direct
    or indirect, to cause the direction or management of such entity,
    whether by contract or otherwise, or (b) ownership of more than
    fifty percent (50%) of the outstanding shares or beneficial
    ownership of such entity.

2. License Grants and Conditions
--------------------------------

2.1. Grants

Each Contributor hereby grants You a world-wide, royalty-free,
non-exclusive license:

(a) under intellectual property rights (other than patent or trademark)
    Licensable by such Contributor to use, reproduce, make available,
    modify, display, perform, distribute, and otherwise exploit its
    Contributions, either on an unmodified basis, with Modifications, or
    as part of a Larger Work; and

(b) under Patent Claims of such Contributor to make, use, sell, offer
    for sale, have made, import, and otherwise transfer either its
    Contributions or its Contributor Version.

2.2. Effective Date

The licenses granted in Section 2.1 with respect to any Contribution
become effective for each Contribution on the date the Contributor first
distributes such Contribution.

2.3. Limitations on Grant Scope

The licenses granted in this Section 2 are the only rights granted under
this License. No additional rights or licenses will be implied from the
distribution or licensing of Covered Software under this License.
Notwithstanding Section 2.1(b) above, no patent license is granted by a
Contributor:

(a) for any code that a Contributor has removed from Covered Software;
    or

(b) for infringements caused by: (i) Your and any other third party's
    modifications of Covered Software, or (ii) the combination of its
    Contributions with other software (except as part of its Contributor
    Version); or

(c) under Patent Claims infringed by Covered Software in the absence of
    its Contributions.

This License does not grant any rights in the trademarks, service marks,
or logos of any Contributor (except as may be necessary to comply with
the notice requirements in Section 3.4).

2.4. Subsequent Licenses

No Contributor makes additional grants as a result of Your choice to
distribute the Covered Software under a subsequent version of this
License (see Section 10.2) or under the terms of a Secondary License (if
permitted under the terms of Section 3.3).

2.5. Representation

Each Contributor represents that the Contributor believes its
Contributions are its original creation(s) or it has sufficient rights
to grant the rights to its Contributions conveyed by this License.

2.6. Fair Use

This License is not intended to limit any rights You have under
applicable copyright doctrines of fair use, fair dealing, or other
equivalents.

2.7. Conditions

Sections 3.1, 3.2, 3.3, and 3.4 are conditions of the licenses granted
in Section 2.1.

3. Responsibilities
-------------------

3.1. Distribution of Source Form

All distribution of Covered Software in Source Code Form, including any
Modifications that You create or to which You contribute, must be under
the terms of this License. You must inform recipients that the Source
Code Form of the Covered Software is governed by the terms of this
License, and how they can obtain a copy of this License. You may not
attempt to alter or restrict the recipients' rights in the Source Code
Form.

3.2. Distribution of Executable Form

If You distribute Covered Software in Executable Form then:

(a) such Covered Software must also be made available in Source Code
    Form, as described in Section 3.1, and You must inform recipients of
    the Executable Form how they can obtain a copy of such Source Code
    Form by reasonable means in a timely manner, at a charge no more
    than the cost of distribution to the recipient; and

(b) You may distribute such Executable Form under the terms of this
    License, or sublicense it under different terms, provided that the
    license for the Executable Form does not attempt to limit or alter
    the recipients' rights in the Source Code Form under this License.

3.3. Distribution of a Larger Work

You may create and distribute a Larger Work under terms of Your choice,
provided that You also comply with the requirements of this License for
the Covered Software. If the Larger Work is a combination of Covered
Software with a work governed by one or more Secondary Licenses, and the
Covered Software is not Incompatible With Secondary Licenses, this
License permits You to additionally distribute such Covered Software
under the terms of such Secondary License(s), so that the recipient of
the Larger Work may, at their option, further distribute the Covered
Software under the terms of either this License or such Secondary
License(s).

3.4. Notices

You may not remove or alter the substance of any license notices
(including copyright notices, patent notices, disclaimers of warranty,
or limitations of liability) contained within the Source Code Form of
the Covered Software, except that You may alter any license notices to
the extent required to remedy known factual inaccuracies.

3.5. Application of Additional Terms

You may choose to offer, and to charge a fee for, warranty, support,
indemnity or liability obligations to one or more recipients of Covered
Software. However, You may do so only on Your own behalf, and not on
behalf of any Contributor. You must make it absolutely clear that any
such warranty, support, indemnity, or liability obligation is offered by
You alone, and You hereby agree to indemnify every Contributor for any
liability incurred by such Contributor as a result of warranty, support,
indemnity or liability terms You offer. You may include additional
disclaimers of warranty and limitations of liability specific to any
jurisdiction.

4. Inability to Comply Due to Statute or Regulation
---------------------------------------------------

If it is impossible for You to comply with any of the terms of this
License with respect to some or all of the Covered Software due to
statute, judicial order, or regulation then You must: (a) comply with
the terms of this License to the maximum extent possible; and (b)
describe the limitations and the code they affect. Such description must
be placed in a text file included with all distributions of the Covered
Software under this License. Except to the extent prohibited by statute
or regulation, such description must be sufficiently detailed for a
recipient of ordinary skill to be able to understand it.

5. Termination
--------------

5.1. The rights granted under this License will terminate automatically
if You fail to comply with any of its terms. However, if You become
compliant, then the rights granted under this License from a particular
Contributor are reinstated (a) provisionally, unless and until such
Contributor explicitly and finally terminates Your grants, and (b) on an
ongoing basis, if such Contributor fails to notify You of the
non-compliance by some reasonable means prior to 60 days after You have
come back into compliance. Moreover, Your grants from a particular
Contributor are reinstated on an ongoing basis if such Contributor
notifies You of the non-compliance by some reasonable means, this is the
first time You have received notice of non-compliance with this License
from such Contributor, and You become compliant prior to 30 days after
Your receipt of the notice.

5.2. If You initiate litigation against any entity by asserting a patent
infringement claim (excluding declaratory judgment actions,
counter-claims, and cross-claims) alleging that a Contributor Version
directly or indirectly infringes any patent, then the rights granted to
You by any and all Contributors for the Covered Software under Section
2.1 of this License shall terminate.

5.3. In the event of termination under Sections 5.1 or 5.2 above, all
end user license agreements (excluding distributors and resellers) which
have been validly granted by You or Your distributors under this License
prior to termination shall survive termination.

************************************************************************
*                                                                      *
*  6. Disclaimer of Warranty                                           *
*  -------------------------                                           *
*                                                                      *
*  Covered Software is provided under this License on an "as is"       *
*  basis, without warranty of any kind, either expressed, implied, or  *
*  statutory, including, without limitation, warranties that the       *
*  Covered Software is free of defects, merchantable, fit for a        *
*  particular purpose or non-infringing. The entire risk as to the     *
*  quality and performance of the Covered Software is with You.        *
*  Should any Covered Software prove defective in any respect, You     *
*  (not any Contributor) assume the cost of any necessary servicing,   *
*  repair, or correction. This disclaimer of warranty constitutes an   *
*  essential part of this License. No use of any Covered Software is   *
*  authorized under this License except under this disclaimer.         *
*                                                                      *
************************************************************************

************************************************************************
*                                                                      *
*  7. Limitation of Liability                                          *
*  --------------------------                                          *
*                                                                      *
*  Under no circumstances and under no legal theory, whether tort      *
*  (including negligence), contract, or otherwise, shall any           *
*  Contributor, or anyone who distributes Covered Software as          *
*  permitted above, be liable to You for any direct, indirect,         *
*  special, incidental, or consequential damages of any character      *
*  including, without limitation, damages for lost profits, loss of    *
*  goodwill, work stoppage, computer failure or malfunction, or any    *
*  and all other commercial damages or losses, even if such party      *
*  shall have been informed of the possibility of such damages. This   *
*  limitation of liability shall not apply to liability for death or   *
*  personal injury resulting from such party's negligence to the       *
*  extent applicable law prohibits such limitation. Some               *
*  jurisdictions do not allow the exclusion or limitation of           *
*  incidental or consequential damages, so this exclusion and          *
*  limitation may not apply to You.                                    *
*                                                                      *
************************************************************************

8. Litigation
-------------

Any litigation relating to this License may be brought only in the
courts of a jurisdiction where the defendant maintains its principal
place of business and such litigation shall be governed by laws of that
jurisdiction, without reference to its conflict-of-law provisions.
Nothing in this Section shall prevent a party's ability to bring
cross-claims or counter-claims.

9. Miscellaneous
----------------

This License represents the complete agreement concerning the subject
matter hereof. If any provision of this License is held to be
unenforceable, such provision shall be reformed only to the extent
necessary to make it enforceable. Any law or regulation which provides
that the language of a contract shall be construed against the drafter
shall not be used to construe this License against a Contributor.

10. Versions of the License
---------------------------

10.1. New Versions

Mozilla Foundation is the license steward. Except as provided in Section
10.3, no one other than the license steward has the right to modify or
publish new versions of this License. Each version will be given a
distinguishing version number.

10.2. Effect of New Versions

You may distribute the Covered Software under the terms of the version
of the License under which You originally received the Covered Software,
or under the terms of any subsequent version published by the license
steward.

10.3. Modified Versions

If you create software not governed by this License, and you want to
create a new license for such software, you may create and use a
modified version of this License if you rename the license and remove
any references to the name of the license steward (except to note that
such modified license differs from this License).

10.4. Distributing Source Code Form that is Incompatible With Secondary
Licenses

If You choose to distribute Source Code Form that is Incompatible With
Secondary Licenses under the terms of this version of the License, the
notice described in Exhibit B of this License must be attached.

Exhibit A - Source Code Form License Notice
-------------------------------------------

  This Source Code Form is subject to the terms of the Mozilla Public
  License, v. 2.0. If a copy of the MPL was not distributed with this
  file, You can obtain one at https://mozilla.org/MPL/2.0/.

If it is not possible or desirable to put the notice in a particular
file, then You may include the notice in a location (such as a LICENSE
file in a relevant directory) where a recipient would be likely to look
for such a notice.

You may add additional accurate notices of copyright ownership.

Exhibit B - "Incompatible With Secondary Licenses" Notice
---------------------------------------------------------

  This Source Code Form is "Incompatible With Secondary Licenses", as
  defined by the Mozilla Public License, v. 2.0.
```

## OpenJDK (jdk26u): GNU General Public License version 2 with the Classpath Exception
The text of https://github.com/openjdk/jdk26u `LICENSE` at `baf63fb`:

```
The GNU General Public License (GPL)

Version 2, June 1991

Copyright (C) 1989, 1991 Free Software Foundation, Inc.
51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA

Everyone is permitted to copy and distribute verbatim copies of this license
document, but changing it is not allowed.

Preamble

The licenses for most software are designed to take away your freedom to share
and change it.  By contrast, the GNU General Public License is intended to
guarantee your freedom to share and change free software--to make sure the
software is free for all its users.  This General Public License applies to
most of the Free Software Foundation's software and to any other program whose
authors commit to using it.  (Some other Free Software Foundation software is
covered by the GNU Library General Public License instead.) You can apply it to
your programs, too.

When we speak of free software, we are referring to freedom, not price.  Our
General Public Licenses are designed to make sure that you have the freedom to
distribute copies of free software (and charge for this service if you wish),
that you receive source code or can get it if you want it, that you can change
the software or use pieces of it in new free programs; and that you know you
can do these things.

To protect your rights, we need to make restrictions that forbid anyone to deny
you these rights or to ask you to surrender the rights.  These restrictions
translate to certain responsibilities for you if you distribute copies of the
software, or if you modify it.

For example, if you distribute copies of such a program, whether gratis or for
a fee, you must give the recipients all the rights that you have.  You must
make sure that they, too, receive or can get the source code.  And you must
show them these terms so they know their rights.

We protect your rights with two steps: (1) copyright the software, and (2)
offer you this license which gives you legal permission to copy, distribute
and/or modify the software.

Also, for each author's protection and ours, we want to make certain that
everyone understands that there is no warranty for this free software.  If the
software is modified by someone else and passed on, we want its recipients to
know that what they have is not the original, so that any problems introduced
by others will not reflect on the original authors' reputations.

Finally, any free program is threatened constantly by software patents.  We
wish to avoid the danger that redistributors of a free program will
individually obtain patent licenses, in effect making the program proprietary.
To prevent this, we have made it clear that any patent must be licensed for
everyone's free use or not licensed at all.

The precise terms and conditions for copying, distribution and modification
follow.

TERMS AND CONDITIONS FOR COPYING, DISTRIBUTION AND MODIFICATION

0. This License applies to any program or other work which contains a notice
placed by the copyright holder saying it may be distributed under the terms of
this General Public License.  The "Program", below, refers to any such program
or work, and a "work based on the Program" means either the Program or any
derivative work under copyright law: that is to say, a work containing the
Program or a portion of it, either verbatim or with modifications and/or
translated into another language.  (Hereinafter, translation is included
without limitation in the term "modification".) Each licensee is addressed as
"you".

Activities other than copying, distribution and modification are not covered by
this License; they are outside its scope.  The act of running the Program is
not restricted, and the output from the Program is covered only if its contents
constitute a work based on the Program (independent of having been made by
running the Program).  Whether that is true depends on what the Program does.

1. You may copy and distribute verbatim copies of the Program's source code as
you receive it, in any medium, provided that you conspicuously and
appropriately publish on each copy an appropriate copyright notice and
disclaimer of warranty; keep intact all the notices that refer to this License
and to the absence of any warranty; and give any other recipients of the
Program a copy of this License along with the Program.

You may charge a fee for the physical act of transferring a copy, and you may
at your option offer warranty protection in exchange for a fee.

2. You may modify your copy or copies of the Program or any portion of it, thus
forming a work based on the Program, and copy and distribute such modifications
or work under the terms of Section 1 above, provided that you also meet all of
these conditions:

    a) You must cause the modified files to carry prominent notices stating
    that you changed the files and the date of any change.

    b) You must cause any work that you distribute or publish, that in whole or
    in part contains or is derived from the Program or any part thereof, to be
    licensed as a whole at no charge to all third parties under the terms of
    this License.

    c) If the modified program normally reads commands interactively when run,
    you must cause it, when started running for such interactive use in the
    most ordinary way, to print or display an announcement including an
    appropriate copyright notice and a notice that there is no warranty (or
    else, saying that you provide a warranty) and that users may redistribute
    the program under these conditions, and telling the user how to view a copy
    of this License.  (Exception: if the Program itself is interactive but does
    not normally print such an announcement, your work based on the Program is
    not required to print an announcement.)

These requirements apply to the modified work as a whole.  If identifiable
sections of that work are not derived from the Program, and can be reasonably
considered independent and separate works in themselves, then this License, and
its terms, do not apply to those sections when you distribute them as separate
works.  But when you distribute the same sections as part of a whole which is a
work based on the Program, the distribution of the whole must be on the terms
of this License, whose permissions for other licensees extend to the entire
whole, and thus to each and every part regardless of who wrote it.

Thus, it is not the intent of this section to claim rights or contest your
rights to work written entirely by you; rather, the intent is to exercise the
right to control the distribution of derivative or collective works based on
the Program.

In addition, mere aggregation of another work not based on the Program with the
Program (or with a work based on the Program) on a volume of a storage or
distribution medium does not bring the other work under the scope of this
License.

3. You may copy and distribute the Program (or a work based on it, under
Section 2) in object code or executable form under the terms of Sections 1 and
2 above provided that you also do one of the following:

    a) Accompany it with the complete corresponding machine-readable source
    code, which must be distributed under the terms of Sections 1 and 2 above
    on a medium customarily used for software interchange; or,

    b) Accompany it with a written offer, valid for at least three years, to
    give any third party, for a charge no more than your cost of physically
    performing source distribution, a complete machine-readable copy of the
    corresponding source code, to be distributed under the terms of Sections 1
    and 2 above on a medium customarily used for software interchange; or,

    c) Accompany it with the information you received as to the offer to
    distribute corresponding source code.  (This alternative is allowed only
    for noncommercial distribution and only if you received the program in
    object code or executable form with such an offer, in accord with
    Subsection b above.)

The source code for a work means the preferred form of the work for making
modifications to it.  For an executable work, complete source code means all
the source code for all modules it contains, plus any associated interface
definition files, plus the scripts used to control compilation and installation
of the executable.  However, as a special exception, the source code
distributed need not include anything that is normally distributed (in either
source or binary form) with the major components (compiler, kernel, and so on)
of the operating system on which the executable runs, unless that component
itself accompanies the executable.

If distribution of executable or object code is made by offering access to copy
from a designated place, then offering equivalent access to copy the source
code from the same place counts as distribution of the source code, even though
third parties are not compelled to copy the source along with the object code.

4. You may not copy, modify, sublicense, or distribute the Program except as
expressly provided under this License.  Any attempt otherwise to copy, modify,
sublicense or distribute the Program is void, and will automatically terminate
your rights under this License.  However, parties who have received copies, or
rights, from you under this License will not have their licenses terminated so
long as such parties remain in full compliance.

5. You are not required to accept this License, since you have not signed it.
However, nothing else grants you permission to modify or distribute the Program
or its derivative works.  These actions are prohibited by law if you do not
accept this License.  Therefore, by modifying or distributing the Program (or
any work based on the Program), you indicate your acceptance of this License to
do so, and all its terms and conditions for copying, distributing or modifying
the Program or works based on it.

6. Each time you redistribute the Program (or any work based on the Program),
the recipient automatically receives a license from the original licensor to
copy, distribute or modify the Program subject to these terms and conditions.
You may not impose any further restrictions on the recipients' exercise of the
rights granted herein.  You are not responsible for enforcing compliance by
third parties to this License.

7. If, as a consequence of a court judgment or allegation of patent
infringement or for any other reason (not limited to patent issues), conditions
are imposed on you (whether by court order, agreement or otherwise) that
contradict the conditions of this License, they do not excuse you from the
conditions of this License.  If you cannot distribute so as to satisfy
simultaneously your obligations under this License and any other pertinent
obligations, then as a consequence you may not distribute the Program at all.
For example, if a patent license would not permit royalty-free redistribution
of the Program by all those who receive copies directly or indirectly through
you, then the only way you could satisfy both it and this License would be to
refrain entirely from distribution of the Program.

If any portion of this section is held invalid or unenforceable under any
particular circumstance, the balance of the section is intended to apply and
the section as a whole is intended to apply in other circumstances.

It is not the purpose of this section to induce you to infringe any patents or
other property right claims or to contest validity of any such claims; this
section has the sole purpose of protecting the integrity of the free software
distribution system, which is implemented by public license practices.  Many
people have made generous contributions to the wide range of software
distributed through that system in reliance on consistent application of that
system; it is up to the author/donor to decide if he or she is willing to
distribute software through any other system and a licensee cannot impose that
choice.

This section is intended to make thoroughly clear what is believed to be a
consequence of the rest of this License.

8. If the distribution and/or use of the Program is restricted in certain
countries either by patents or by copyrighted interfaces, the original
copyright holder who places the Program under this License may add an explicit
geographical distribution limitation excluding those countries, so that
distribution is permitted only in or among countries not thus excluded.  In
such case, this License incorporates the limitation as if written in the body
of this License.

9. The Free Software Foundation may publish revised and/or new versions of the
General Public License from time to time.  Such new versions will be similar in
spirit to the present version, but may differ in detail to address new problems
or concerns.

Each version is given a distinguishing version number.  If the Program
specifies a version number of this License which applies to it and "any later
version", you have the option of following the terms and conditions either of
that version or of any later version published by the Free Software Foundation.
If the Program does not specify a version number of this License, you may
choose any version ever published by the Free Software Foundation.

10. If you wish to incorporate parts of the Program into other free programs
whose distribution conditions are different, write to the author to ask for
permission.  For software which is copyrighted by the Free Software Foundation,
write to the Free Software Foundation; we sometimes make exceptions for this.
Our decision will be guided by the two goals of preserving the free status of
all derivatives of our free software and of promoting the sharing and reuse of
software generally.

NO WARRANTY

11. BECAUSE THE PROGRAM IS LICENSED FREE OF CHARGE, THERE IS NO WARRANTY FOR
THE PROGRAM, TO THE EXTENT PERMITTED BY APPLICABLE LAW.  EXCEPT WHEN OTHERWISE
STATED IN WRITING THE COPYRIGHT HOLDERS AND/OR OTHER PARTIES PROVIDE THE
PROGRAM "AS IS" WITHOUT WARRANTY OF ANY KIND, EITHER EXPRESSED OR IMPLIED,
INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS FOR A PARTICULAR PURPOSE.  THE ENTIRE RISK AS TO THE QUALITY AND
PERFORMANCE OF THE PROGRAM IS WITH YOU.  SHOULD THE PROGRAM PROVE DEFECTIVE,
YOU ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR CORRECTION.

12. IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN WRITING WILL
ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MAY MODIFY AND/OR REDISTRIBUTE THE
PROGRAM AS PERMITTED ABOVE, BE LIABLE TO YOU FOR DAMAGES, INCLUDING ANY
GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES ARISING OUT OF THE USE OR
INABILITY TO USE THE PROGRAM (INCLUDING BUT NOT LIMITED TO LOSS OF DATA OR DATA
BEING RENDERED INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD PARTIES OR A
FAILURE OF THE PROGRAM TO OPERATE WITH ANY OTHER PROGRAMS), EVEN IF SUCH HOLDER
OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.

END OF TERMS AND CONDITIONS

How to Apply These Terms to Your New Programs

If you develop a new program, and you want it to be of the greatest possible
use to the public, the best way to achieve this is to make it free software
which everyone can redistribute and change under these terms.

To do so, attach the following notices to the program.  It is safest to attach
them to the start of each source file to most effectively convey the exclusion
of warranty; and each file should have at least the "copyright" line and a
pointer to where the full notice is found.

    One line to give the program's name and a brief idea of what it does.

    Copyright (C) <year> <name of author>

    This program is free software; you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by the Free
    Software Foundation; either version 2 of the License, or (at your option)
    any later version.

    This program is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
    more details.

    You should have received a copy of the GNU General Public License along
    with this program; if not, write to the Free Software Foundation, Inc.,
    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

Also add information on how to contact you by electronic and paper mail.

If the program is interactive, make it output a short notice like this when it
starts in an interactive mode:

    Gnomovision version 69, Copyright (C) year name of author Gnomovision comes
    with ABSOLUTELY NO WARRANTY; for details type 'show w'.  This is free
    software, and you are welcome to redistribute it under certain conditions;
    type 'show c' for details.

The hypothetical commands 'show w' and 'show c' should show the appropriate
parts of the General Public License.  Of course, the commands you use may be
called something other than 'show w' and 'show c'; they could even be
mouse-clicks or menu items--whatever suits your program.

You should also get your employer (if you work as a programmer) or your school,
if any, to sign a "copyright disclaimer" for the program, if necessary.  Here
is a sample; alter the names:

    Yoyodyne, Inc., hereby disclaims all copyright interest in the program
    'Gnomovision' (which makes passes at compilers) written by James Hacker.

    signature of Ty Coon, 1 April 1989

    Ty Coon, President of Vice

This General Public License does not permit incorporating your program into
proprietary programs.  If your program is a subroutine library, you may
consider it more useful to permit linking proprietary applications with the
library.  If this is what you want to do, use the GNU Library General Public
License instead of this License.

"CLASSPATH" EXCEPTION TO THE GPL

Certain source files distributed by Oracle America and/or its affiliates are
subject to the following clarification and special exception to the GPL, but
only where Oracle has expressly included in the particular source file's header
the words "Oracle designates this particular file as subject to the "Classpath"
exception as provided by Oracle in the LICENSE file that accompanied this code."

    Linking this library statically or dynamically with other modules is making
    a combined work based on this library.  Thus, the terms and conditions of
    the GNU General Public License cover the whole combination.

    As a special exception, the copyright holders of this library give you
    permission to link this library with independent modules to produce an
    executable, regardless of the license terms of these independent modules,
    and to copy and distribute the resulting executable under terms of your
    choice, provided that you also meet, for each linked independent module,
    the terms and conditions of the license of that module.  An independent
    module is a module which is not derived from or based on this library.  If
    you modify this library, you may extend this exception to your version of
    the library, but you are not obligated to do so.  If you do not wish to do
    so, delete this exception statement from your version.
```

## ICU4J, the Unicode Character Database and CLDR (in jdk26u): Unicode License V3
The ICU4J License, the text of https://github.com/openjdk/jdk26u
`src/java.base/share/legal/icu.md` at `baf63fb` (International Components for Unicode (ICU4J)
v78.1):

```
UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright © 2016-2025 Unicode, Inc.

NOTICE TO USER: Carefully read the following legal agreement. BY
DOWNLOADING, INSTALLING, COPYING OR OTHERWISE USING DATA FILES, AND/OR
SOFTWARE, YOU UNEQUIVOCALLY ACCEPT, AND AGREE TO BE BOUND BY, ALL OF THE
TERMS AND CONDITIONS OF THIS AGREEMENT. IF YOU DO NOT AGREE, DO NOT
DOWNLOAD, INSTALL, COPY, DISTRIBUTE OR USE THE DATA FILES OR SOFTWARE.

Permission is hereby granted, free of charge, to any person obtaining a
copy of data files and any associated documentation (the "Data Files") or
software and any associated documentation (the "Software") to deal in the
Data Files or Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, and/or sell
copies of the Data Files or Software, and to permit persons to whom the
Data Files or Software are furnished to do so, provided that either (a)
this copyright and permission notice appear with all copies of the Data
Files or Software, or (b) this copyright and permission notice appear in
associated Documentation.

THE DATA FILES AND SOFTWARE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF
THIRD PARTY RIGHTS.

IN NO EVENT SHALL THE COPYRIGHT HOLDER OR HOLDERS INCLUDED IN THIS NOTICE
BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES,
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THE DATA
FILES OR SOFTWARE.

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder.

SPDX-License-Identifier: Unicode-3.0

----------------------------------------------------------------------

Third-Party Software Licenses

This section contains third-party software notices and/or additional
terms for licensed third-party software components included within ICU
libraries.

----------------------------------------------------------------------

ICU License - ICU 1.8.1 to ICU 57.1

COPYRIGHT AND PERMISSION NOTICE

Copyright (c) 1995-2016 International Business Machines Corporation and others
All rights reserved.

Permission is hereby granted, free of charge, to any person obtaining
a copy of this software and associated documentation files (the
"Software"), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, and/or sell copies of the Software, and to permit persons
to whom the Software is furnished to do so, provided that the above
copyright notice(s) and this permission notice appear in all copies of
the Software and that both the above copyright notice(s) and this
permission notice appear in supporting documentation.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF THIRD PARTY RIGHTS. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
HOLDERS INCLUDED IN THIS NOTICE BE LIABLE FOR ANY CLAIM, OR ANY
SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES, OR ANY DAMAGES WHATSOEVER
RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF
CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

Except as contained in this notice, the name of a copyright holder
shall not be used in advertising or otherwise to promote the sale, use
or other dealings in this Software without prior written authorization
of the copyright holder.

All trademarks and registered trademarks mentioned herein are the
property of their respective owners.

```

The Unicode Character Database's license, the text of https://github.com/openjdk/jdk26u
`src/java.base/share/legal/unicode.md` at `baf63fb` (The Unicode Standard, Unicode Character
Database, Version 17.0.0), up to its Terms of Use, which are Unicode's website's:

```

UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright © 1991-2025 Unicode, Inc.

NOTICE TO USER: Carefully read the following legal agreement. BY
DOWNLOADING, INSTALLING, COPYING OR OTHERWISE USING DATA FILES, AND/OR
SOFTWARE, YOU UNEQUIVOCALLY ACCEPT, AND AGREE TO BE BOUND BY, ALL OF THE
TERMS AND CONDITIONS OF THIS AGREEMENT. IF YOU DO NOT AGREE, DO NOT
DOWNLOAD, INSTALL, COPY, DISTRIBUTE OR USE THE DATA FILES OR SOFTWARE.

Permission is hereby granted, free of charge, to any person obtaining a
copy of data files and any associated documentation (the "Data Files") or
software and any associated documentation (the "Software") to deal in the
Data Files or Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, and/or sell
copies of the Data Files or Software, and to permit persons to whom the
Data Files or Software are furnished to do so, provided that either (a)
this copyright and permission notice appear with all copies of the Data
Files or Software, or (b) this copyright and permission notice appear in
associated Documentation.

THE DATA FILES AND SOFTWARE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF
THIRD PARTY RIGHTS.

IN NO EVENT SHALL THE COPYRIGHT HOLDER OR HOLDERS INCLUDED IN THIS NOTICE
BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES,
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THE DATA
FILES OR SOFTWARE.

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder.

```

CLDR's license, the text of https://github.com/openjdk/jdk26u `src/java.base/share/legal/cldr.md`
at `baf63fb` (Unicode Common Local Data Repository (CLDR) v48), its license block:

```
UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright © 1991-2025 Unicode, Inc.

NOTICE TO USER: Carefully read the following legal agreement. BY
DOWNLOADING, INSTALLING, COPYING OR OTHERWISE USING DATA FILES, AND/OR
SOFTWARE, YOU UNEQUIVOCALLY ACCEPT, AND AGREE TO BE BOUND BY, ALL OF THE
TERMS AND CONDITIONS OF THIS AGREEMENT. IF YOU DO NOT AGREE, DO NOT
DOWNLOAD, INSTALL, COPY, DISTRIBUTE OR USE THE DATA FILES OR SOFTWARE.

Permission is hereby granted, free of charge, to any person obtaining a
copy of data files and any associated documentation (the "Data Files") or
software and any associated documentation (the "Software") to deal in the
Data Files or Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, and/or sell
copies of the Data Files or Software, and to permit persons to whom the
Data Files or Software are furnished to do so, provided that either (a)
this copyright and permission notice appear with all copies of the Data
Files or Software, or (b) this copyright and permission notice appear in
associated Documentation.

THE DATA FILES AND SOFTWARE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF
THIRD PARTY RIGHTS.

IN NO EVENT SHALL THE COPYRIGHT HOLDER OR HOLDERS INCLUDED IN THIS NOTICE
BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES,
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THE DATA
FILES OR SOFTWARE.

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder.

SPDX-License-Identifier: Unicode-3.0

————————————

Unicode® Copyright and Terms of Use
For the general privacy policy governing access to this site, see the  Unicode Privacy Policy.

Unicode Copyright
Copyright © 1991-2025 Unicode, Inc. All rights reserved.
Definitions
Unicode Data Files ("DATA FILES") include all data files under the directories:
https://www.unicode.org/Public/
https://www.unicode.org/reports/
https://www.unicode.org/ivd/data/

Unicode Data Files do not include PDF online code charts under the directory:
https://www.unicode.org/Public/

Unicode Software ("SOFTWARE") includes any source code published in the Unicode Standard
or any source code or compiled code under the directories:
https://www.unicode.org/Public/PROGRAMS/
https://www.unicode.org/Public/cldr/
http://site.icu-project.org/download/
Terms of Use
Certain documents and files on this website contain a legend indicating that "Modification is permitted." Any person is hereby authorized, without fee, to modify such documents and files to create derivative works conforming to the Unicode® Standard, subject to Terms and Conditions herein.
Any person is hereby authorized, without fee, to view, use, reproduce, and distribute all documents and files, subject to the Terms and Conditions herein.
Further specifications of rights and restrictions pertaining to the use of the Unicode DATA FILES and SOFTWARE can be found in the Unicode Data Files and Software License.
Each version of the Unicode Standard has further specifications of rights and restrictions of use. For the book editions (Unicode 5.0 and earlier), these are found on the back of the title page.
The Unicode PDF online code charts carry specific restrictions. Those restrictions are incorporated as the first page of each PDF code chart.
All other files, including online documentation of the core specification for Unicode 6.0 and later, are covered under these general Terms of Use.
No license is granted to "mirror" the Unicode website where a fee is charged for access to the "mirror" site.
Modification is not permitted with respect to this document. All copies of this document must be verbatim.
Restricted Rights Legend
Any technical data or software which is licensed to the United States of America, its agencies and/or instrumentalities under this Agreement is commercial technical data or commercial computer software developed exclusively at private expense as defined in FAR 2.101, or DFARS 252.227-7014 (June 1995), as applicable. For technical data, use, duplication, or disclosure by the Government is subject to restrictions as set forth in DFARS 202.227-7015 Technical Data, Commercial and Items (Nov 1995) and this Agreement. For Software, in accordance with FAR 12-212 or DFARS 227-7202, as applicable, use, duplication or disclosure by the Government is subject to the restrictions set forth in this Agreement.
Warranties and Disclaimers
This publication and/or website may include technical or typographical errors or other inaccuracies. Changes are periodically added to the information herein; these changes will be incorporated in new editions of the publication and/or website. Unicode, Inc. may make improvements and/or changes in the product(s) and/or program(s) described in this publication and/or website at any time.
If this file has been purchased on magnetic or optical media from Unicode, Inc. the sole and exclusive remedy for any claim will be exchange of the defective media within ninety (90) days of original purchase.
EXCEPT AS PROVIDED IN SECTION E.2, THIS PUBLICATION AND/OR SOFTWARE IS PROVIDED "AS IS" WITHOUT WARRANTY OF ANY KIND EITHER EXPRESS, IMPLIED, OR STATUTORY, INCLUDING, BUT NOT LIMITED TO, ANY WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, OR NON-INFRINGEMENT. UNICODE, INC. AND ITS LICENSORS ASSUME NO RESPONSIBILITY FOR ERRORS OR OMISSIONS IN THIS PUBLICATION AND/OR SOFTWARE OR OTHER DOCUMENTS WHICH ARE REFERENCED BY OR LINKED TO THIS PUBLICATION OR THE UNICODE WEBSITE.
Waiver of Damages
In no event shall Unicode, Inc. or its licensors be liable for any special, incidental, indirect or consequential damages of any kind, or any damages whatsoever, whether or not Unicode, Inc. was advised of the possibility of the damage, including, without limitation, those resulting from the following: loss of use, data or profits, in connection with the use, modification or distribution of this information or its derivatives.
Trademarks & Logos
The Unicode Word Mark and the Unicode Logo are trademarks of Unicode, Inc. “The Unicode Consortium” and “Unicode, Inc.” are trade names of Unicode, Inc. Use of the information and materials found on this website indicates your acknowledgement of Unicode, Inc.’s exclusive worldwide rights in the Unicode Word Mark, the Unicode Logo, and the Unicode trade names.
The Unicode Consortium Name and Trademark Usage Policy (“Trademark Policy”) are incorporated herein by reference and you agree to abide by the provisions of the Trademark Policy, which may be changed from time to time in the sole discretion of Unicode, Inc.
All third party trademarks referenced herein are the property of their respective owners.
Miscellaneous
Jurisdiction and Venue. This website is operated from a location in the State of California, United States of America. Unicode, Inc. makes no representation that the materials are appropriate for use in other locations. If you access this website from other locations, you are responsible for compliance with local laws. This Agreement, all use of this website and any claims and damages resulting from use of this website are governed solely by the laws of the State of California without regard to any principles which would apply the laws of a different jurisdiction. The user agrees that any disputes regarding this website shall be resolved solely in the courts located in Santa Clara County, California. The user agrees said courts have personal jurisdiction and agree to waive any right to transfer the dispute to any other forum.
Modification by Unicode, Inc. Unicode, Inc. shall have the right to modify this Agreement at any time by posting it to this website. The user may not assign any part of this Agreement without Unicode, Inc.’s prior written consent.
Taxes. The user agrees to pay any taxes arising from access to this website or use of the information herein, except for those based on Unicode’s net income.
Severability.  If any provision of this Agreement is declared invalid or unenforceable, the remaining provisions of this Agreement shall remain in effect.
Entire Agreement. This Agreement constitutes the entire agreement between the parties.
```

## The Unicode Character Database 16.0.0 (repr/scheme's Unicode data): Unicode License V3
Covers the data of `arbace/repr/scheme/category.ae`, `arbace/repr/scheme/unicode.ae`, `arbace/repr/scheme/casefold.ae`,
`go/arbace/scm/unicode.ae` and (queue 601, from `UnicodeData.txt` and `DerivedNormalizationProps.txt`) `arbace/cpp/nfcdata.ae` and (cpp-read-tail5, from `UnicodeData.txt` and `NameAliases.txt`) `arbace/cpp/unamedata.ae`, generated from the Unicode Character Database 16.0.0 (`UnicodeData.txt`,
`extracted/DerivedGeneralCategory.txt`, `CaseFolding.txt`, and since SCS16 (b) `SpecialCasing.txt`, `DerivedCoreProperties.txt`,
`PropList.txt`, since SCS21 (b) `auxiliary/WordBreakProperty.txt`, and since SCS23 (b) and SCS24 (b) `emoji/emoji-data.txt` and
`auxiliary/WordBreakTest.txt` (the latter read by si's unit test, not copied), and since cpp-read-tail5 `NameAliases.txt` (fetched 2026-11-29); https://www.unicode.org/Public/16.0.0/ucd/, pinned by `test/scheme/ucd.edn`). The license, the text of
https://www.unicode.org/license.txt as fetched on 2026-11-08 (SHA-256
`e7a93b009565cfce55919a381437ac4db883e9da2126fa28b91d12732bc53d96`, pinned in `test/scheme/ucd.edn`):

```
UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright © 1991-2026 Unicode, Inc.

[Identical text kept once, under "ICU4J, the Unicode Character Database and CLDR (in jdk26u)".]

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder.
```

## zlib: zlib License
Covers `overlay/jdk/java.base/java/util/zip/Deflater.java` and `Inflater.java` (ports of zlib's
compressor and decompressor; the compressor in `overlay/jdk/javac/java.base/` until JC6b) and the
form files converted from them (`jdk/forms/java/util/zip/Deflater.ae`, `Inflater.ae`; until JC6b
`jdk/javac/forms/java/util/zip/Deflater.ae`). The license, as
zlib 1.3.2's `zlib.h` states it (jdk26u's `src/java.base/share/native/libzip/zlib/zlib.h`):

```
  Copyright (C) 1995-2026 Jean-loup Gailly and Mark Adler

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.

  Jean-loup Gailly        Mark Adler
  jloup@gzip.org          madler@alumni.caltech.edu
```

## The OCaml Core System: GNU Lesser General Public License 2.1 with the OCaml LGPL linking exception
The text of OCaml 5.5.0's `LICENSE`, as distributed in its release tarball:

```
In the following, "the OCaml Core System" refers to all files marked
"Copyright INRIA" in this distribution.

The OCaml Core System is distributed under the terms of the
GNU Lesser General Public License (LGPL) version 2.1 (included below).

As a special exception to the GNU Lesser General Public License, you
may link, statically or dynamically, a "work that uses the OCaml Core
System" with a publicly distributed version of the OCaml Core System
to produce an executable file containing portions of the OCaml Core
System, and distribute that executable file under terms of your
choice, without any of the additional requirements listed in clause 6
of the GNU Lesser General Public License.  By "a publicly distributed
version of the OCaml Core System", we mean either the unmodified OCaml
Core System as distributed by INRIA, or a modified version of the
OCaml Core System that is distributed under the conditions defined in
clause 2 of the GNU Lesser General Public License.  This exception
does not however invalidate any other reasons why the executable file
might be covered by the GNU Lesser General Public License.

----------------------------------------------------------------------

GNU LESSER GENERAL PUBLIC LICENSE

Version 2.1, February 1999

Copyright (C) 1991, 1999 Free Software Foundation, Inc.
51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
Everyone is permitted to copy and distribute verbatim copies
of this license document, but changing it is not allowed.

[This is the first released version of the Lesser GPL.  It also counts
 as the successor of the GNU Library Public License, version 2, hence
 the version number 2.1.]

Preamble

The licenses for most software are designed to take away your freedom to share and change it. By contrast, the GNU General Public Licenses are intended to guarantee your freedom to share and change free software--to make sure the software is free for all its users.

This license, the Lesser General Public License, applies to some specially designated software packages--typically libraries--of the Free Software Foundation and other authors who decide to use it. You can use it too, but we suggest you first think carefully about whether this license or the ordinary General Public License is the better strategy to use in any particular case, based on the explanations below.

When we speak of free software, we are referring to freedom of use, not price. Our General Public Licenses are designed to make sure that you have the freedom to distribute copies of free software (and charge for this service if you wish); that you receive source code or can get it if you want it; that you can change the software and use pieces of it in new free programs; and that you are informed that you can do these things.

To protect your rights, we need to make restrictions that forbid distributors to deny you these rights or to ask you to surrender these rights. These restrictions translate to certain responsibilities for you if you distribute copies of the library or if you modify it.

For example, if you distribute copies of the library, whether gratis or for a fee, you must give the recipients all the rights that we gave you. You must make sure that they, too, receive or can get the source code. If you link other code with the library, you must provide complete object files to the recipients, so that they can relink them with the library after making changes to the library and recompiling it. And you must show them these terms so they know their rights.

We protect your rights with a two-step method: (1) we copyright the library, and (2) we offer you this license, which gives you legal permission to copy, distribute and/or modify the library.

To protect each distributor, we want to make it very clear that there is no warranty for the free library. Also, if the library is modified by someone else and passed on, the recipients should know that what they have is not the original version, so that the original author's reputation will not be affected by problems that might be introduced by others.

Finally, software patents pose a constant threat to the existence of any free program. We wish to make sure that a company cannot effectively restrict the users of a free program by obtaining a restrictive license from a patent holder. Therefore, we insist that any patent license obtained for a version of the library must be consistent with the full freedom of use specified in this license.

Most GNU software, including some libraries, is covered by the ordinary GNU General Public License. This license, the GNU Lesser General Public License, applies to certain designated libraries, and is quite different from the ordinary General Public License. We use this license for certain libraries in order to permit linking those libraries into non-free programs.

When a program is linked with a library, whether statically or using a shared library, the combination of the two is legally speaking a combined work, a derivative of the original library. The ordinary General Public License therefore permits such linking only if the entire combination fits its criteria of freedom. The Lesser General Public License permits more lax criteria for linking other code with the library.

We call this license the "Lesser" General Public License because it does Less to protect the user's freedom than the ordinary General Public License. It also provides other free software developers Less of an advantage over competing non-free programs. These disadvantages are the reason we use the ordinary General Public License for many libraries. However, the Lesser license provides advantages in certain special circumstances.

For example, on rare occasions, there may be a special need to encourage the widest possible use of a certain library, so that it becomes a de-facto standard. To achieve this, non-free programs must be allowed to use the library. A more frequent case is that a free library does the same job as widely used non-free libraries. In this case, there is little to gain by limiting the free library to free software only, so we use the Lesser General Public License.

In other cases, permission to use a particular library in non-free programs enables a greater number of people to use a large body of free software. For example, permission to use the GNU C Library in non-free programs enables many more people to use the whole GNU operating system, as well as its variant, the GNU/Linux operating system.

Although the Lesser General Public License is Less protective of the users' freedom, it does ensure that the user of a program that is linked with the Library has the freedom and the wherewithal to run that program using a modified version of the Library.

The precise terms and conditions for copying, distribution and modification follow. Pay close attention to the difference between a "work based on the library" and a "work that uses the library". The former contains code derived from the library, whereas the latter must be combined with the library in order to run.

TERMS AND CONDITIONS FOR COPYING, DISTRIBUTION AND MODIFICATION

0. This License Agreement applies to any software library or other program which contains a notice placed by the copyright holder or other authorized party saying it may be distributed under the terms of this Lesser General Public License (also called "this License"). Each licensee is addressed as "you".

A "library" means a collection of software functions and/or data prepared so as to be conveniently linked with application programs (which use some of those functions and data) to form executables.

The "Library", below, refers to any such software library or work which has been distributed under these terms. A "work based on the Library" means either the Library or any derivative work under copyright law: that is to say, a work containing the Library or a portion of it, either verbatim or with modifications and/or translated straightforwardly into another language. (Hereinafter, translation is included without limitation in the term "modification".)

"Source code" for a work means the preferred form of the work for making modifications to it. For a library, complete source code means all the source code for all modules it contains, plus any associated interface definition files, plus the scripts used to control compilation and installation of the library.

Activities other than copying, distribution and modification are not covered by this License; they are outside its scope. The act of running a program using the Library is not restricted, and output from such a program is covered only if its contents constitute a work based on the Library (independent of the use of the Library in a tool for writing it). Whether that is true depends on what the Library does and what the program that uses the Library does.

1. You may copy and distribute verbatim copies of the Library's complete source code as you receive it, in any medium, provided that you conspicuously and appropriately publish on each copy an appropriate copyright notice and disclaimer of warranty; keep intact all the notices that refer to this License and to the absence of any warranty; and distribute a copy of this License along with the Library.

[Identical text kept once, under "OpenJDK (jdk26u)".]

2. You may modify your copy or copies of the Library or any portion of it, thus forming a work based on the Library, and copy and distribute such modifications or work under the terms of Section 1 above, provided that you also meet all of these conditions:

    a) The modified work must itself be a software library.
    b) You must cause the files modified to carry prominent notices stating that you changed the files and the date of any change.
    c) You must cause the whole of the work to be licensed at no charge to all third parties under the terms of this License.
    d) If a facility in the modified Library refers to a function or a table of data to be supplied by an application program that uses the facility, other than as an argument passed when the facility is invoked, then you must make a good faith effort to ensure that, in the event an application does not supply such function or table, the facility still operates, and performs whatever part of its purpose remains meaningful.

    (For example, a function in a library to compute square roots has a purpose that is entirely well-defined independent of the application. Therefore, Subsection 2d requires that any application-supplied function or table used by this function must be optional: if the application does not supply it, the square root function must still compute square roots.)

These requirements apply to the modified work as a whole. If identifiable sections of that work are not derived from the Library, and can be reasonably considered independent and separate works in themselves, then this License, and its terms, do not apply to those sections when you distribute them as separate works. But when you distribute the same sections as part of a whole which is a work based on the Library, the distribution of the whole must be on the terms of this License, whose permissions for other licensees extend to the entire whole, and thus to each and every part regardless of who wrote it.

Thus, it is not the intent of this section to claim rights or contest your rights to work written entirely by you; rather, the intent is to exercise the right to control the distribution of derivative or collective works based on the Library.

In addition, mere aggregation of another work not based on the Library with the Library (or with a work based on the Library) on a volume of a storage or distribution medium does not bring the other work under the scope of this License.

3. You may opt to apply the terms of the ordinary GNU General Public License instead of this License to a given copy of the Library. To do this, you must alter all the notices that refer to this License, so that they refer to the ordinary GNU General Public License, version 2, instead of to this License. (If a newer version than version 2 of the ordinary GNU General Public License has appeared, then you can specify that version instead if you wish.) Do not make any other change in these notices.

Once this change is made in a given copy, it is irreversible for that copy, so the ordinary GNU General Public License applies to all subsequent copies and derivative works made from that copy.

This option is useful when you wish to copy part of the code of the Library into a program that is not a library.

4. You may copy and distribute the Library (or a portion or derivative of it, under Section 2) in object code or executable form under the terms of Sections 1 and 2 above provided that you accompany it with the complete corresponding machine-readable source code, which must be distributed under the terms of Sections 1 and 2 above on a medium customarily used for software interchange.

If distribution of object code is made by offering access to copy from a designated place, then offering equivalent access to copy the source code from the same place satisfies the requirement to distribute the source code, even though third parties are not compelled to copy the source along with the object code.

5. A program that contains no derivative of any portion of the Library, but is designed to work with the Library by being compiled or linked with it, is called a "work that uses the Library". Such a work, in isolation, is not a derivative work of the Library, and therefore falls outside the scope of this License.

However, linking a "work that uses the Library" with the Library creates an executable that is a derivative of the Library (because it contains portions of the Library), rather than a "work that uses the library". The executable is therefore covered by this License. Section 6 states terms for distribution of such executables.

When a "work that uses the Library" uses material from a header file that is part of the Library, the object code for the work may be a derivative work of the Library even though the source code is not. Whether this is true is especially significant if the work can be linked without the Library, or if the work is itself a library. The threshold for this to be true is not precisely defined by law.

If such an object file uses only numerical parameters, data structure layouts and accessors, and small macros and small inline functions (ten lines or less in length), then the use of the object file is unrestricted, regardless of whether it is legally a derivative work. (Executables containing this object code plus portions of the Library will still fall under Section 6.)

Otherwise, if the work is a derivative of the Library, you may distribute the object code for the work under the terms of Section 6. Any executables containing that work also fall under Section 6, whether or not they are linked directly with the Library itself.

6. As an exception to the Sections above, you may also combine or link a "work that uses the Library" with the Library to produce a work containing portions of the Library, and distribute that work under terms of your choice, provided that the terms permit modification of the work for the customer's own use and reverse engineering for debugging such modifications.

You must give prominent notice with each copy of the work that the Library is used in it and that the Library and its use are covered by this License. You must supply a copy of this License. If the work during execution displays copyright notices, you must include the copyright notice for the Library among them, as well as a reference directing the user to the copy of this License. Also, you must do one of these things:

    a) Accompany the work with the complete corresponding machine-readable source code for the Library including whatever changes were used in the work (which must be distributed under Sections 1 and 2 above); and, if the work is an executable linked with the Library, with the complete machine-readable "work that uses the Library", as object code and/or source code, so that the user can modify the Library and then relink to produce a modified executable containing the modified Library. (It is understood that the user who changes the contents of definitions files in the Library will not necessarily be able to recompile the application to use the modified definitions.)
    b) Use a suitable shared library mechanism for linking with the Library. A suitable mechanism is one that (1) uses at run time a copy of the library already present on the user's computer system, rather than copying library functions into the executable, and (2) will operate properly with a modified version of the library, if the user installs one, as long as the modified version is interface-compatible with the version that the work was made with.
    c) Accompany the work with a written offer, valid for at least three years, to give the same user the materials specified in Subsection 6a, above, for a charge no more than the cost of performing this distribution.
    d) If distribution of the work is made by offering access to copy from a designated place, offer equivalent access to copy the above specified materials from the same place.
    e) Verify that the user has already received a copy of these materials or that you have already sent this user a copy.

For an executable, the required form of the "work that uses the Library" must include any data and utility programs needed for reproducing the executable from it. However, as a special exception, the materials to be distributed need not include anything that is normally distributed (in either source or binary form) with the major components (compiler, kernel, and so on) of the operating system on which the executable runs, unless that component itself accompanies the executable.

It may happen that this requirement contradicts the license restrictions of other proprietary libraries that do not normally accompany the operating system. Such a contradiction means you cannot use both them and the Library together in an executable that you distribute.

7. You may place library facilities that are a work based on the Library side-by-side in a single library together with other library facilities not covered by this License, and distribute such a combined library, provided that the separate distribution of the work based on the Library and of the other library facilities is otherwise permitted, and provided that you do these two things:

    a) Accompany the combined library with a copy of the same work based on the Library, uncombined with any other library facilities. This must be distributed under the terms of the Sections above.
    b) Give prominent notice with the combined library of the fact that part of it is a work based on the Library, and explaining where to find the accompanying uncombined form of the same work.

8. You may not copy, modify, sublicense, link with, or distribute the Library except as expressly provided under this License. Any attempt otherwise to copy, modify, sublicense, link with, or distribute the Library is void, and will automatically terminate your rights under this License. However, parties who have received copies, or rights, from you under this License will not have their licenses terminated so long as such parties remain in full compliance.

9. You are not required to accept this License, since you have not signed it. However, nothing else grants you permission to modify or distribute the Library or its derivative works. These actions are prohibited by law if you do not accept this License. Therefore, by modifying or distributing the Library (or any work based on the Library), you indicate your acceptance of this License to do so, and all its terms and conditions for copying, distributing or modifying the Library or works based on it.

10. Each time you redistribute the Library (or any work based on the Library), the recipient automatically receives a license from the original licensor to copy, distribute, link with or modify the Library subject to these terms and conditions. You may not impose any further restrictions on the recipients' exercise of the rights granted herein. You are not responsible for enforcing compliance by third parties with this License.

11. If, as a consequence of a court judgment or allegation of patent infringement or for any other reason (not limited to patent issues), conditions are imposed on you (whether by court order, agreement or otherwise) that contradict the conditions of this License, they do not excuse you from the conditions of this License. If you cannot distribute so as to satisfy simultaneously your obligations under this License and any other pertinent obligations, then as a consequence you may not distribute the Library at all. For example, if a patent license would not permit royalty-free redistribution of the Library by all those who receive copies directly or indirectly through you, then the only way you could satisfy both it and this License would be to refrain entirely from distribution of the Library.

If any portion of this section is held invalid or unenforceable under any particular circumstance, the balance of the section is intended to apply, and the section as a whole is intended to apply in other circumstances.

It is not the purpose of this section to induce you to infringe any patents or other property right claims or to contest validity of any such claims; this section has the sole purpose of protecting the integrity of the free software distribution system which is implemented by public license practices. Many people have made generous contributions to the wide range of software distributed through that system in reliance on consistent application of that system; it is up to the author/donor to decide if he or she is willing to distribute software through any other system and a licensee cannot impose that choice.

This section is intended to make thoroughly clear what is believed to be a consequence of the rest of this License.

12. If the distribution and/or use of the Library is restricted in certain countries either by patents or by copyrighted interfaces, the original copyright holder who places the Library under this License may add an explicit geographical distribution limitation excluding those countries, so that distribution is permitted only in or among countries not thus excluded. In such case, this License incorporates the limitation as if written in the body of this License.

13. The Free Software Foundation may publish revised and/or new versions of the Lesser General Public License from time to time. Such new versions will be similar in spirit to the present version, but may differ in detail to address new problems or concerns.

Each version is given a distinguishing version number. If the Library specifies a version number of this License which applies to it and "any later version", you have the option of following the terms and conditions either of that version or of any later version published by the Free Software Foundation. If the Library does not specify a license version number, you may choose any version ever published by the Free Software Foundation.

14. If you wish to incorporate parts of the Library into other free programs whose distribution conditions are incompatible with these, write to the author to ask for permission. For software which is copyrighted by the Free Software Foundation, write to the Free Software Foundation; we sometimes make exceptions for this. Our decision will be guided by the two goals of preserving the free status of all derivatives of our free software and of promoting the sharing and reuse of software generally.

NO WARRANTY

15. BECAUSE THE LIBRARY IS LICENSED FREE OF CHARGE, THERE IS NO WARRANTY FOR THE LIBRARY, TO THE EXTENT PERMITTED BY APPLICABLE LAW. EXCEPT WHEN OTHERWISE STATED IN WRITING THE COPYRIGHT HOLDERS AND/OR OTHER PARTIES PROVIDE THE LIBRARY "AS IS" WITHOUT WARRANTY OF ANY KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE. THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE LIBRARY IS WITH YOU. SHOULD THE LIBRARY PROVE DEFECTIVE, YOU ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR CORRECTION.

16. IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN WRITING WILL ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MAY MODIFY AND/OR REDISTRIBUTE THE LIBRARY AS PERMITTED ABOVE, BE LIABLE TO YOU FOR DAMAGES, INCLUDING ANY GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES ARISING OUT OF THE USE OR INABILITY TO USE THE LIBRARY (INCLUDING BUT NOT LIMITED TO LOSS OF DATA OR DATA BEING RENDERED INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD PARTIES OR A FAILURE OF THE LIBRARY TO OPERATE WITH ANY OTHER SOFTWARE), EVEN IF SUCH HOLDER OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
END OF TERMS AND CONDITIONS

How to Apply These Terms to Your New Libraries

If you develop a new library, and you want it to be of the greatest possible use to the public, we recommend making it free software that everyone can redistribute and change. You can do so by permitting redistribution under these terms (or, alternatively, under the terms of the ordinary General Public License).

To apply these terms, attach the following notices to the library. It is safest to attach them to the start of each source file to most effectively convey the exclusion of warranty; and each file should have at least the "copyright" line and a pointer to where the full notice is found.

one line to give the library's name and an idea of what it does.
Copyright (C) year  name of author

This library is free software; you can redistribute it and/or
modify it under the terms of the GNU Lesser General Public
License as published by the Free Software Foundation; either
version 2.1 of the License, or (at your option) any later version.

This library is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public
License along with this library; if not, write to the Free Software
Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA

Also add information on how to contact you by electronic and paper mail.

You should also get your employer (if you work as a programmer) or your school, if any, to sign a "copyright disclaimer" for the library, if necessary. Here is a sample; alter the names:

Yoyodyne, Inc., hereby disclaims all copyright interest in
the library `Frob' (a library for tweaking knobs) written
by James Random Hacker.

signature of Ty Coon, 1 April 1990
Ty Coon, President of Vice

That's all there is to it!

--------------------------------------------------

## Menhir and MenhirLib: GNU Library General Public License version 2 with a special exception on linking
MenhirLib, Menhir's runtime library, as OCaml 5.5.0's release tarball carries it (`boot/menhir/menhirLib.ml`), states:

```
Menhir

Copyright Inria. All rights reserved. This file is distributed under
the terms of the GNU Library General Public License version 2, with a
special exception on linking, as described in the file LICENSE.
```

Menhir's standard library (`standard.mly`) is distributed under the same terms. In the tarball that carries
MenhirLib, the file LICENSE is OCaml's: the GNU Lesser General Public License text and the linking exception of
the section "The OCaml Core System" above (the Lesser GPL 2.1 is the Library GPL 2's successor). Arbace's files
that follow them are named in the list at the top (repr/ocaml's native reader).

## SRFI 14 (char-sets): MIT Scheme license
Covers `scheme/lib/srfi/%3a14/char-sets.sls` (the port of Olin Shivers' reference implementation `srfi-14.scm`, himself derived from
MIT Scheme's runtime; srfi-14 repository at d6e98129d1e075c03bfe4dcb30e1b5847727e26e, `scheme/lib/srfi/provenance-14.edn`) and
the tests `test/scheme/srfi/srfi-14.sps` derived from `srfi-14-tests.scm`. The license, as `srfi-14.scm` states it at its end:

```
Copyright (c) 1988-1995 Massachusetts Institute of Technology

This material was developed by the Scheme project at the Massachusetts
Institute of Technology, Department of Electrical Engineering and
Computer Science.  Permission to copy and modify this software, to
redistribute either the original software or a modified version, and
to use this software for any purpose is granted, subject to the
following restrictions and understandings.

1. Any copy made of this software must include this copyright notice
in full.

2. Users of this software agree to make their best efforts (a) to
return to the MIT Scheme project any improvements or extensions that
they make, so that these may be included in future releases; and (b)
to inform MIT of noteworthy uses of this software.

3. All materials developed as a consequence of the use of this
software shall duly acknowledge such use, in accordance with the usual
standards of acknowledging credit in academic research.

4. MIT has made no warrantee or representation that the operation of
this software will be error-free, and MIT is under no obligation to
provide any services, by way of maintenance, update, or otherwise.

5. In conjunction with products arising from the use of this material,
there shall be no use of the name of the Massachusetts Institute of
Technology nor of any adaptation thereof in any advertising,
promotional, or sales literature without prior written consent from
MIT in each case.
```

## SRFI 128 (comparators): MIT license
Covers `scheme/lib/srfi/%3a128/comparators.sls` and `scheme/lib/srfi/%3a128.sls` and `test/scheme/srfi/srfi-128.sps` (John Cowan's
reference implementation and tests, github.com/scheme-requests-for-implementation/srfi-128).

```
Copyright (C) John Cowan (2015). All Rights Reserved.

[Identical text kept once, under "psyntax".]
```

## SRFI 125 (intermediate hash tables): William D Clinger's notice
Covers `scheme/lib/srfi/%3a125/hash-tables.sls`, `scheme/lib/srfi/%3a125.sls` and `test/scheme/srfi/srfi-125.sps` (William D
Clinger's reference implementation and tests, github.com/scheme-requests-for-implementation/srfi-125).

```
Copyright 2015 William D Clinger.

Permission to copy this software, in whole or in part, to use this
software for any lawful purpose, and to redistribute this software
is granted subject to the restriction that all copies made of this
software must include this copyright and permission notice in full.

I also request that you send me a copy of any improvements that you
make to this software so that they may be incorporated within it to
the benefit of the Scheme community.
```

## SRFI 158 (generators and accumulators): MIT license
Covers `scheme/lib/srfi/%3a158/generators-and-accumulators.sls`, `scheme/lib/srfi/%3a158.sls` and `test/scheme/srfi/srfi-158.sps`
(Shiro Kawai, John Cowan and Thomas Gilray's reference implementation and tests,
github.com/scheme-requests-for-implementation/srfi-158; the notice is the SRFI document's).

```
Copyright (C) Shiro Kawai, John Cowan, Thomas Gilray (2015). All Rights Reserved.

[Identical text kept once, under "psyntax".]
```

## SRFI 1 (lists): Olin Shivers' notice and the MIT license
Covers `scheme/lib/srfi/%3a1/lists.sls` (the port of Olin Shivers' reference implementation `srfi-1-reference.scm`; srfi-1 repository at 72442d67896181afccd4519c36140ba65ccfd0ca, `scheme/lib/srfi/provenance-1.edn`), which keeps the notice below at its top, and the tests `test/scheme/srfi/srfi-1.sps`. The notice of the reference file, then the MIT license text of the repository's `LICENSES/MIT.txt`:

```
Copyright (c) 1998, 1999 by Olin Shivers. You may do as you please with
this code as long as you do not remove this copyright notice or
hold me liable for its use. Please send bug reports to shivers@ai.mit.edu.
    -Olin

MIT License

Copyright (c) <year> <copyright holders>

[Identical text kept once, under "psyntax".]
```

## SRFI 26 (cut): public domain and the MIT license
Covers `scheme/lib/srfi/%3a26/cut.sls` (the port of `cut.scm`, which its authors Sebastian Egner and Al Petrofsky place in the public domain: "placed in the public domain"; srfi-26 repository at 2102d4d0db3ab74744a2765d9237027a55c5f58b, `scheme/lib/srfi/provenance-26.edn`) and the tests `test/scheme/srfi/srfi-26.sps` derived from `check.scm`. The SRFI document is under the MIT license, as its Copyright section states:

```
Copyright (C) Sebastian Egner (2002). All Rights Reserved.

[Identical text kept once, under "psyntax".]
```

## SRFI 39 (parameters): MIT license
Covers `scheme/lib/srfi/%3a39/parameters.sls`, `scheme/lib/si/chez-parameters.sls` made from it (the reference implementation printed in the SRFI document; srfi-39 repository at 840e8d7e8b3bc4fbbc0cf8c78ce52dde42211702, `scheme/lib/srfi/provenance-39.edn`) and the tests `test/scheme/srfi/srfi-39.sps`. The license, as the SRFI document states it:

```
Copyright (C) Marc Feeley 2002. All Rights Reserved.

[Identical text kept once, under "psyntax".]
```

## SRFI 69 (basic hash tables): MIT license
Covers `scheme/lib/srfi/%3a69/basic-hash-tables.sls` (the reference implementation printed in the SRFI document; srfi-69 repository at c9c3604c1818f3f27cf54b43e77c327a02a6c53f, `scheme/lib/srfi/provenance-69.edn`) and the tests `test/scheme/srfi/srfi-69.sps`. The license, as the SRFI document states it:

```
Copyright (C) Panu Kalliokoski (2005). All Rights Reserved.

[Identical text kept once, under "psyntax".]
```

## SRFI 98 (OS environment variables): MIT license
Covers `scheme/lib/srfi/%3a98/os-environment-variables.sls` (written for the SRFI's specification; srfi-98 repository at 8f28224c77be945bf5fd4d5e750831979f23adc4, `scheme/lib/srfi/provenance-98.edn`) and the tests `test/scheme/srfi/srfi-98.sps`. The specification's license, as the SRFI document states it:

```
Copyright (C) Taro Minowa (Higepon) (2008). All Rights Reserved.

[Identical text kept once, under "psyntax".]
```

## SRFI 13 (strings): MIT Scheme and Scsh licenses
Covers `scheme/lib/srfi/%3a13/strings.sls` (the port of Olin Shivers' reference implementation `srfi-13.scm`, srfi-13 repository at
e608d1280b73944cfc96a05d8da6003cf296f09f, `scheme/lib/srfi/provenance-13.edn`) and `test/scheme/srfi/srfi-13.sps`. The prefix, suffix and
comparison routines are under the MIT Scheme license (the text is in the section "SRFI 14 (char-sets): MIT Scheme license"
above), the remainder under the Scsh license. `srfi-13.scm` states them at its end:

```
Copyright details

The prefix/suffix and comparison routines in this code had (extremely
distant) origins in MIT Scheme's string lib, and was substantially
reworked by Olin Shivers (shivers@ai.mit.edu) 9/98. As such, it is
covered by MIT Scheme's open source copyright. See below for details.

The KMP string-search code was influenced by implementations written
by Stephen Bevan, Brian Dehneyer and Will Fitzgerald. However, this
version was written from scratch by myself.

The remainder of this code was written from scratch by myself for scsh.
The scsh copyright is a BSD-style open source copyright. See below for
details.
    -Olin Shivers

MIT Scheme copyright terms

[Identical text kept once, under "SRFI 14 (char-sets)".]

1. Any copy made of this software must include this copyright notice
in full.

[Identical text kept once, under "SRFI 14 (char-sets)".]

5. In conjunction with products arising from the use of this material,
there shall be no use of the name of the Massachusetts Institute of
Technology nor of any adaptation thereof in any advertising,
promotional, or sales literature without prior written consent from
MIT in each case.

Scsh copyright terms

All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. The name of the authors may not be used to endorse or promote products
   derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE AUTHORS ``AS IS'' AND ANY EXPRESS OR
IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY DIRECT, INDIRECT,
INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

## SRFI 133 (vectors): MIT License
Covers `scheme/lib/srfi/%3a133/vectors.sls` (the port of John Cowan's `vectors/vectors-impl.scm`, srfi-133 repository at
12923135eeebedcff84972a4b5140b0f97306160, `scheme/lib/srfi/provenance-133.edn`; the code is Taylor Campbell's SRFI 43 code, placed in the
public domain, with corrections by Will Clinger and changes by John Cowan, public domain or under this license) and
`test/scheme/srfi/srfi-133.sps` (derived from `vectors/vectors-test.scm`). The license, as the repository's `LICENSE` states it:

```
Copyright (C) John Cowan (2016). All Rights Reserved.

[Identical text kept once, under "psyntax".]
```

## Chibi Scheme: BSD 3-Clause License
Covers `scheme/vendor/chibi/` (Chibi-Scheme 0.12's `(chibi test)`, `(chibi diff)`, `(chibi optional)` and `(chibi term ansi)`, their `.sld` files and the
`.scm` files they include, and the three libraries' own tests `diff-test.sld`, `optional-test.sld` and `term/ansi-test.sld` (SC142), unchanged:
byte for byte the files of `lib/chibi/` in https://github.com/ashinn/chibi-scheme at the tag `0.12`, commit
`08e23be118e7de8cf29d606bc4793371c0ace680`, as the host's chibi-scheme package installs them; `scheme/vendor/chibi/provenance.edn`). The license is
the repository's `COPYING` at that tag, quoted below verbatim (SHA-256 `86805fe7af1bd20d5f5050d86c61d6fe038452cb08c6106a08761e010d37da43`, the same
file test/scheme/corpora.edn pins for the chibi-r7rs corpus; the package does not install it). The files keep their own notices: `test.scm`'s
"Copyright (c) 2010-2025 Alex Shinn. All rights reserved. BSD-style license: http://synthcode.com/license.txt" (that page gives the same text with
2000-2015), `ansi.scm`'s 2010-2014. `scheme/lib/chibi/optional.sls` (SC150) is `optional.scm`'s definitions (Alex Shinn, the same license) with
`let-optionals*` written afresh for si. `scheme/lib/chibi/test.sls` is Arbace's own, written from the description in `r7rs-tests.scm`'s header (SM8),
under the Eclipse Public License 1.0.

```
Copyright (c) 2009-2021 Alex Shinn
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. The name of the author may not be used to endorse or promote products
   derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

## Expat: MIT License
The `COPYING` of Expat 2.9.0 as CPython 3.14.10 vendors it (`Modules/expat/COPYING`); it covers `go/arbace/expat.ae`
and `go/arbace/expat/`, and Expat's C as `go/arbace/clib/ctypestest/` holds it built (above):

```
Copyright (c) 1998-2000 Thai Open Source Software Center Ltd and Clark Cooper
Copyright (c) 2001-2025 Expat maintainers

[Identical text kept once, under "psyntax".]
```

## bzip2: its license
The `LICENSE` of bzip2 1.0.8 (the tarball above); it covers bzip2's part of `go/arbace/clib/bzip2.ae` and
`go/arbace/clib/bzip2/` (above):

```
--------------------------------------------------------------------------

This program, "bzip2", the associated library "libbzip2", and all
documentation, are copyright (C) 1996-2019 Julian R Seward.  All
rights reserved.

[Identical text kept once, under "Go".]

1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.

2. The origin of this software must not be misrepresented; you must 
   not claim that you wrote the original software.  If you use this 
   software in a product, an acknowledgment in the product 
   documentation would be appreciated but is not required.

3. Altered source versions must be plainly marked as such, and must
   not be misrepresented as being the original software.

4. The name of the author may not be used to endorse or promote 
   products derived from this software without specific prior written 
   permission.

THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS
OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

Julian Seward, jseward@acm.org
bzip2/libbzip2 version 1.0.8 of 13 July 2019

--------------------------------------------------------------------------
```

## XZ Utils: its licensing
The `COPYING` of XZ Utils 5.2.5 (the tarball above), whole; liblzma, the part `go/arbace/clib/xz.ae` and
`go/arbace/clib/xz/` hold, is in the public domain:

```
XZ Utils Licensing
==================

    Different licenses apply to different files in this package. Here
    is a rough summary of which licenses apply to which parts of this
    package (but check the individual files to be sure!):

      - liblzma is in the public domain.

      - xz, xzdec, and lzmadec command line tools are in the public
        domain unless GNU getopt_long had to be compiled and linked
        in from the lib directory. The getopt_long code is under
        GNU LGPLv2.1+.

      - The scripts to grep, diff, and view compressed files have been
        adapted from gzip. These scripts and their documentation are
        under GNU GPLv2+.

      - All the documentation in the doc directory and most of the
        XZ Utils specific documentation files in other directories
        are in the public domain.

      - Translated messages are in the public domain.

      - The build system contains public domain files, and files that
        are under GNU GPLv2+ or GNU GPLv3+. None of these files end up
        in the binaries being built.

      - Test files and test code in the tests directory, and debugging
        utilities in the debug directory are in the public domain.

      - The extra directory may contain public domain files, and files
        that are under various free software licenses.

    You can do whatever you want with the files that have been put into
    the public domain. If you find public domain legally problematic,
    take the previous sentence as a license grant. If you still find
    the lack of copyright legally problematic, you have too many
    lawyers.

    As usual, this software is provided "as is", without any warranty.

    If you copy significant amounts of public domain code from XZ Utils
    into your project, acknowledging this somewhere in your software is
    polite (especially if it is proprietary, non-free software), but
    naturally it is not legally required. Here is an example of a good
    notice to put into "about box" or into documentation:

        This software includes code from XZ Utils <https://tukaani.org/xz/>.

    The following license texts are included in the following files:
      - COPYING.LGPLv2.1: GNU Lesser General Public License version 2.1
      - COPYING.GPLv2: GNU General Public License version 2
      - COPYING.GPLv3: GNU General Public License version 3

    Note that the toolchain (compiler, linker etc.) may add some code
    pieces that are copyrighted. Thus, it is possible that e.g. liblzma
    binary wouldn't actually be in the public domain in its entirety
    even though it contains no copyrighted code from the XZ Utils source
    package.

    If you have questions, don't hesitate to ask the author(s) for more
    information.
```

## SQLite: public domain
The notice every file of SQLite 3.50.4's amalgamation (the tarball above) carries, as `sqlite3.c` opens `sqliteInt.h`:

```
** The author disclaims copyright to this source code.  In place of
** a legal notice, here is a blessing:
**
**    May you do good and not evil.
**    May you find forgiveness for yourself and forgive others.
**    May you share freely, never taking more than you give.
```

## zstd: BSD License
The `LICENSE` of zstd 1.5.7 (the tarball above), whole; it covers zstd's part of `go/arbace/clib/zstd.ae`,
`go/arbace/clib/zstd/` and `go/arbace/js/bun/zstdc/`:

```
BSD License

For Zstandard software

Copyright (c) Meta Platforms, Inc. and affiliates. All rights reserved.

[Identical text kept once, under "Go".]

 * Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

 * Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

 * Neither the name Facebook, nor Meta, nor the names of its contributors may
   be used to endorse or promote products derived from this software without
   specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
(INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

## libmpdec: BSD 2-Clause License
The notice of libmpdec as CPython 3.14.10 vendors it (`Modules/_decimal/libmpdec/`, each file's header); it covers that
library as `go/arbace/clib/ctypestest/` holds it built (above):

```
Copyright (c) 2008-2020 Stefan Krah. All rights reserved.

[Identical text kept once, under "Go" and "bzip2".]

2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS "AS IS" AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.
```

## musl: MIT License
The `COPYRIGHT` of musl 1.2.6 (https://musl.libc.org/releases/musl-1.2.6.tar.gz, test/c/corpora.edn's pin), whole; it
covers musl's part of the node programs in `go/arbace/clib/` and hsi's libm, `go/arbace/libm` (above; merged at batch 2 with
haskell-90's section of musl's `COPYRIGHT`, its part for the whole and for `src/math`, the same text). It covers too
musl's part of every other C program that ci has linked with musl and lowered, which holds the functions and tables of musl 1.2.6 that the program
reaches: the `.nodes` and `.core` files under `test/` that define them (today in `test/c/cinterp/`, `test/core/exe/` and `test/core/kernel/`), and the node
programs of Brotli and zstd for Bun's host and what cf2g makes of them (`go/arbace/js/bun/{brotli,zstdc}/`, above). It covers too
`test/core/kernel/mach-amd64-musl.s` (CRS23 A7): the compiled bytes of musl 1.2.6's `strlen`, `memcpy` (as compiled there from C), `memset`, `atoi`,
`qsort` and `qsort_r` with its own functions (Copyright (C) 2011 by Lynn Ochs, MIT, below), from the `libc.a` of Alpine's package musl-dev 1.2.6-r7;
and `test/core/kernel/mach-arm64-musl.s` (CRS23 A8): the words of the same functions and of `qsort_nr`'s `wrapper_cmp` from the aarch64 `libc.a` of that
package, `memcpy` and `memset` there musl's own assembly (`src/string/aarch64`, Arm Limited, MIT, below). It covers too
`test/core/kernel/mach-longjmp.c`, whose setjmp, longjmp and sigsetjmp are musl 1.2.6's by their instructions (`src/setjmp/ISA/`, `src/signal/ISA/sigsetjmp.s`,
`src/signal/sigsetjmp_tail.c`), and the 39 files `test/core/kernel/mach-{amd64,arm64,riscv64}-longjmp*.s` that `bin/lib/core/mach-longjmp-rows` makes from it; and
`test/core/kernel/rungs/c/r7_string.c` with its Go and Rust, `rungs/go/r7_string/main.go` and `rungs/rust/r7_string.rs`, whose function that reads a number is
written after `src/stdlib/atoi.c`; and `test/core/native-obj/hosted-again.main.c` and `hosted-leaves.main.c`, whose setjmp and longjmp are musl's by their instructions (`src/setjmp/ISA/`):

```
musl as a whole is licensed under the following standard MIT license:

----------------------------------------------------------------------
Copyright © 2005-2020 Rich Felker, et al.

[Identical text kept once, under "psyntax".]

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
----------------------------------------------------------------------

Authors/contributors include:

A. Wilcox
Ada Worcester
Alex Dowad
Alex Suykov
Alexander Monakov
Andre McCurdy
Andrew Kelley
Anthony G. Basile
Aric Belsito
Arvid Picciani
Bartosz Brachaczek
Benjamin Peterson
Bobby Bingham
Boris Brezillon
Brent Cook
Chris Spiegel
Clément Vasseur
Daniel Micay
Daniel Sabogal
Daurnimator
David Carlier
David Edelsohn
Denys Vlasenko
Dmitry Ivanov
Dmitry V. Levin
Drew DeVault
Emil Renner Berthing
Fangrui Song
Felix Fietkau
Felix Janda
Gianluca Anzolin
Hauke Mehrtens
He X
Hiltjo Posthuma
Isaac Dunham
Jaydeep Patil
Jens Gustedt
Jeremy Huntwork
Jo-Philipp Wich
Joakim Sindholt
John Spencer
Julien Ramseier
Justin Cormack
Kaarle Ritvanen
Khem Raj
Kylie McClain
Leah Neukirchen
Luca Barbato
Luka Perkov
Lynn Ochs
M Farkas-Dyck (Strake)
Mahesh Bodapati
Markus Wichmann
Masanori Ogino
Michael Clark
Michael Forney
Mikhail Kremnyov
Natanael Copa
Nicholas J. Kain
orc
Pascal Cuoq
Patrick Oppenlander
Petr Hosek
Petr Skocik
Pierre Carrier
Reini Urban
Rich Felker
Richard Pennington
Ryan Fairfax
Samuel Holland
Segev Finer
Shiz
sin
Solar Designer
Stefan Kristiansson
Stefan O'Rear
Szabolcs Nagy
Timo Teräs
Trutz Behn
Will Dietz
William Haddon
William Pitcock

Portions of this software are derived from third-party works licensed
under terms compatible with the above MIT license:

The TRE regular expression implementation (src/regex/reg* and
src/regex/tre*) is Copyright © 2001-2008 Ville Laurikari and licensed
under a 2-clause BSD license (license text in the source files). The
included version has been heavily modified by Rich Felker in 2012, in
the interests of size, simplicity, and namespace cleanliness.

Much of the math library code (src/math/* and src/complex/*) is
Copyright © 1993,2004 Sun Microsystems or
Copyright © 2003-2011 David Schultz or
Copyright © 2003-2009 Steven G. Kargl or
Copyright © 2003-2009 Bruce D. Evans or
Copyright © 2008 Stephen L. Moshier or
Copyright © 2017-2018 Arm Limited
and labelled as such in comments in the individual source files. All
have been licensed under extremely permissive terms.

The ARM memcpy code (src/string/arm/memcpy.S) is Copyright © 2008
The Android Open Source Project and is licensed under a two-clause BSD
license. It was taken from Bionic libc, used on Android.

The AArch64 memcpy and memset code (src/string/aarch64/*) are
Copyright © 1999-2019, Arm Limited.

The implementation of DES for crypt (src/crypt/crypt_des.c) is
Copyright © 1994 David Burren. It is licensed under a BSD license.

The implementation of blowfish crypt (src/crypt/crypt_blowfish.c) was
originally written by Solar Designer and placed into the public
domain. The code also comes with a fallback permissive license for use
in jurisdictions that may not recognize the public domain.

The smoothsort implementation (src/stdlib/qsort.c) is Copyright © 2011
Lynn Ochs and is licensed under an MIT-style license.

The x86_64 port was written by Nicholas J. Kain and is licensed under
the standard MIT terms.

The mips and microblaze ports were originally written by Richard
Pennington for use in the ellcc project. The original code was adapted
by Rich Felker for build system and code conventions during upstream
integration. It is licensed under the standard MIT terms.

The mips64 port was contributed by Imagination Technologies and is
licensed under the standard MIT terms.

The powerpc port was also originally written by Richard Pennington,
and later supplemented and integrated by John Spencer. It is licensed
under the standard MIT terms.

All other files which have no copyright comments are original works
produced specifically for use as part of this library, written either
by Rich Felker, the main author of the library, or by one or more
contibutors listed above. Details on authorship of individual files
can be found in the git version control history of the project. The
omission of copyright and license comments in each file is in the
interest of source tree size.

In addition, permission is hereby granted for all public header files
(include/* and arch/*/bits/*) and crt files intended to be linked into
applications (crt/*, ldso/dlstart.c, and arch/*/crt_arch.h) to omit
the copyright notice and permission notice otherwise required by the
license, and to use these files without any requirement of
attribution. These files include substantial contributions from:

Bobby Bingham
John Spencer
Nicholas J. Kain
Rich Felker
Richard Pennington
Stefan Kristiansson
Szabolcs Nagy

all of whom have explicitly granted such permission.

This file previously contained text expressing a belief that most of
the files covered by the above exception were sufficiently trivial not
to be subject to copyright, resulting in confusion over whether it
negated the permissions granted in the license. In the spirit of
permissive licensing, and of not having licensing issues being an
obstacle to adoption, that text has been removed.

## libffi: MIT License
The `LICENSE` of libffi 3.8.0 (https://github.com/libffi/libffi/releases/download/v3.8.0/libffi-3.8.0.tar.gz,
`test/haskell/target/libffi.edn`'s pin), whole; it covers what `arbace/repr/haskell/target.ae` ports of its configure and the
two headers it makes from the tarball (above):

```
libffi - Copyright (c) 1996-2026  Anthony Green, Red Hat, Inc and others.
See source files for details.

Permission is hereby granted, free of charge, to any person obtaining
a copy of this software and associated documentation files (the
``Software''), to deal in the Software without restriction, including
without limitation the rights to use, copy, modify, merge, publish,
distribute, sublicense, and/or sell copies of the Software, and to
permit persons to whom the Software is furnished to do so, subject to
the following conditions:

[Identical text kept once, under "psyntax".]

THE SOFTWARE IS PROVIDED ``AS IS'', WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```

## GHC: the Glasgow Haskell Compiler License
The `LICENSE` of GHC 9.14.1's source tarball (above), covering what repr/haskell's native reader
ports from GHC:

```
The Glasgow Haskell Compiler License

Copyright 2002, The University Court of the University of Glasgow.
All rights reserved.

[Identical text kept once, under "Go".]

- Redistributions of source code must retain the above copyright notice,
this list of conditions and the following disclaimer.

- Redistributions in binary form must reproduce the above copyright notice,
this list of conditions and the following disclaimer in the documentation
and/or other materials provided with the distribution.

- Neither name of the University nor the names of its contributors may be
used to endorse or promote products derived from this software without
specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE UNIVERSITY COURT OF THE UNIVERSITY OF
GLASGOW AND THE CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
UNIVERSITY COURT OF THE UNIVERSITY OF GLASGOW OR THE CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.
```

## Cabal: BSD 3-Clause License
The license of Cabal-syntax 3.16.0.0 (GHC 9.14.1's tarball, `libraries/Cabal/Cabal-syntax/LICENSE`), covering
`arbace/repr/haskell/cabal.ae`:

```
Copyright (c) 2003-2025, Cabal Development Team.
See the AUTHORS file for the full list of copyright holders.

See */LICENSE for the copyright holders of the subcomponents.

All rights reserved.

[Identical text kept once, under "Go" and "zstd".]

    * Neither the name of Isaac Jones nor the names of other
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

[Identical text kept once, under "ASM".]
```

## CPython: the PSF License Agreement for Python 3.14
The `LICENSE` of the CPython 3.14.10 release tarball, whole (its history and the licenses it carries):

```
A. HISTORY OF THE SOFTWARE
==========================

Python was created in the early 1990s by Guido van Rossum at Stichting
Mathematisch Centrum (CWI, see https://www.cwi.nl) in the Netherlands
as a successor of a language called ABC.  Guido remains Python's
principal author, although it includes many contributions from others.

In 1995, Guido continued his work on Python at the Corporation for
National Research Initiatives (CNRI, see https://www.cnri.reston.va.us)
in Reston, Virginia where he released several versions of the
software.

In May 2000, Guido and the Python core development team moved to
BeOpen.com to form the BeOpen PythonLabs team.  In October of the same
year, the PythonLabs team moved to Digital Creations, which became
Zope Corporation.  In 2001, the Python Software Foundation (PSF, see
https://www.python.org/psf/) was formed, a non-profit organization
created specifically to own Python-related Intellectual Property.
Zope Corporation was a sponsoring member of the PSF.

All Python releases are Open Source (see https://opensource.org for
the Open Source Definition).  Historically, most, but not all, Python
releases have also been GPL-compatible; the table below summarizes
the various releases.

    Release         Derived     Year        Owner       GPL-
                    from                                compatible? (1)

    0.9.0 thru 1.2              1991-1995   CWI         yes
    1.3 thru 1.5.2  1.2         1995-1999   CNRI        yes
    1.6             1.5.2       2000        CNRI        no
    2.0             1.6         2000        BeOpen.com  no
    1.6.1           1.6         2001        CNRI        yes (2)
    2.1             2.0+1.6.1   2001        PSF         no
    2.0.1           2.0+1.6.1   2001        PSF         yes
    2.1.1           2.1+2.0.1   2001        PSF         yes
    2.1.2           2.1.1       2002        PSF         yes
    2.1.3           2.1.2       2002        PSF         yes
    2.2 and above   2.1.1       2001-now    PSF         yes

Footnotes:

(1) GPL-compatible doesn't mean that we're distributing Python under
    the GPL.  All Python licenses, unlike the GPL, let you distribute
    a modified version without making your changes open source.  The
    GPL-compatible licenses make it possible to combine Python with
    other software that is released under the GPL; the others don't.

(2) According to Richard Stallman, 1.6.1 is not GPL-compatible,
    because its license has a choice of law clause.  According to
    CNRI, however, Stallman's lawyer has told CNRI's lawyer that 1.6.1
    is "not incompatible" with the GPL.

Thanks to the many outside volunteers who have worked under Guido's
direction to make these releases possible.

B. TERMS AND CONDITIONS FOR ACCESSING OR OTHERWISE USING PYTHON
===============================================================

Python software and documentation are licensed under the
Python Software Foundation License Version 2.

Starting with Python 3.8.6, examples, recipes, and other code in
the documentation are dual licensed under the PSF License Version 2
and the Zero-Clause BSD license.

Some software incorporated into Python is under different licenses.
The licenses are listed with code falling under that license.

PYTHON SOFTWARE FOUNDATION LICENSE VERSION 2
--------------------------------------------

1. This LICENSE AGREEMENT is between the Python Software Foundation
("PSF"), and the Individual or Organization ("Licensee") accessing and
otherwise using this software ("Python") in source or binary form and
its associated documentation.

2. Subject to the terms and conditions of this License Agreement, PSF hereby
grants Licensee a nonexclusive, royalty-free, world-wide license to reproduce,
analyze, test, perform and/or display publicly, prepare derivative works,
distribute, and otherwise use Python alone or in any derivative version,
provided, however, that PSF's License Agreement and PSF's notice of copyright,
i.e., "Copyright (c) 2001 Python Software Foundation; All Rights Reserved"
are retained in Python alone or in any derivative version prepared by Licensee.

3. In the event Licensee prepares a derivative work that is based on
or incorporates Python or any part thereof, and wants to make
the derivative work available to others as provided herein, then
Licensee hereby agrees to include in any such work a brief summary of
the changes made to Python.

4. PSF is making Python available to Licensee on an "AS IS"
basis.  PSF MAKES NO REPRESENTATIONS OR WARRANTIES, EXPRESS OR
IMPLIED.  BY WAY OF EXAMPLE, BUT NOT LIMITATION, PSF MAKES NO AND
DISCLAIMS ANY REPRESENTATION OR WARRANTY OF MERCHANTABILITY OR FITNESS
FOR ANY PARTICULAR PURPOSE OR THAT THE USE OF PYTHON WILL NOT
INFRINGE ANY THIRD PARTY RIGHTS.

5. PSF SHALL NOT BE LIABLE TO LICENSEE OR ANY OTHER USERS OF PYTHON
FOR ANY INCIDENTAL, SPECIAL, OR CONSEQUENTIAL DAMAGES OR LOSS AS
A RESULT OF MODIFYING, DISTRIBUTING, OR OTHERWISE USING PYTHON,
OR ANY DERIVATIVE THEREOF, EVEN IF ADVISED OF THE POSSIBILITY THEREOF.

6. This License Agreement will automatically terminate upon a material
breach of its terms and conditions.

7. Nothing in this License Agreement shall be deemed to create any
relationship of agency, partnership, or joint venture between PSF and
Licensee.  This License Agreement does not grant permission to use PSF
trademarks or trade name in a trademark sense to endorse or promote
products or services of Licensee, or any third party.

8. By copying, installing or otherwise using Python, Licensee
agrees to be bound by the terms and conditions of this License
Agreement.

BEOPEN.COM LICENSE AGREEMENT FOR PYTHON 2.0
-------------------------------------------

BEOPEN PYTHON OPEN SOURCE LICENSE AGREEMENT VERSION 1

1. This LICENSE AGREEMENT is between BeOpen.com ("BeOpen"), having an
office at 160 Saratoga Avenue, Santa Clara, CA 95051, and the
Individual or Organization ("Licensee") accessing and otherwise using
this software in source or binary form and its associated
documentation ("the Software").

2. Subject to the terms and conditions of this BeOpen Python License
Agreement, BeOpen hereby grants Licensee a non-exclusive,
royalty-free, world-wide license to reproduce, analyze, test, perform
and/or display publicly, prepare derivative works, distribute, and
otherwise use the Software alone or in any derivative version,
provided, however, that the BeOpen Python License is retained in the
Software, alone or in any derivative version prepared by Licensee.

3. BeOpen is making the Software available to Licensee on an "AS IS"
basis.  BEOPEN MAKES NO REPRESENTATIONS OR WARRANTIES, EXPRESS OR
IMPLIED.  BY WAY OF EXAMPLE, BUT NOT LIMITATION, BEOPEN MAKES NO AND
DISCLAIMS ANY REPRESENTATION OR WARRANTY OF MERCHANTABILITY OR FITNESS
FOR ANY PARTICULAR PURPOSE OR THAT THE USE OF THE SOFTWARE WILL NOT
INFRINGE ANY THIRD PARTY RIGHTS.

4. BEOPEN SHALL NOT BE LIABLE TO LICENSEE OR ANY OTHER USERS OF THE
SOFTWARE FOR ANY INCIDENTAL, SPECIAL, OR CONSEQUENTIAL DAMAGES OR LOSS
AS A RESULT OF USING, MODIFYING OR DISTRIBUTING THE SOFTWARE, OR ANY
DERIVATIVE THEREOF, EVEN IF ADVISED OF THE POSSIBILITY THEREOF.

5. This License Agreement will automatically terminate upon a material
breach of its terms and conditions.

6. This License Agreement shall be governed by and interpreted in all
respects by the law of the State of California, excluding conflict of
law provisions.  Nothing in this License Agreement shall be deemed to
create any relationship of agency, partnership, or joint venture
between BeOpen and Licensee.  This License Agreement does not grant
permission to use BeOpen trademarks or trade names in a trademark
sense to endorse or promote products or services of Licensee, or any
third party.  As an exception, the "BeOpen Python" logos available at
http://www.pythonlabs.com/logos.html may be used according to the
permissions granted on that web page.

7. By copying, installing or otherwise using the software, Licensee
agrees to be bound by the terms and conditions of this License
Agreement.

CNRI LICENSE AGREEMENT FOR PYTHON 1.6.1
---------------------------------------

1. This LICENSE AGREEMENT is between the Corporation for National
Research Initiatives, having an office at 1895 Preston White Drive,
Reston, VA 20191 ("CNRI"), and the Individual or Organization
("Licensee") accessing and otherwise using Python 1.6.1 software in
source or binary form and its associated documentation.

2. Subject to the terms and conditions of this License Agreement, CNRI
hereby grants Licensee a nonexclusive, royalty-free, world-wide
license to reproduce, analyze, test, perform and/or display publicly,
prepare derivative works, distribute, and otherwise use Python 1.6.1
alone or in any derivative version, provided, however, that CNRI's
License Agreement and CNRI's notice of copyright, i.e., "Copyright (c)
1995-2001 Corporation for National Research Initiatives; All Rights
Reserved" are retained in Python 1.6.1 alone or in any derivative
version prepared by Licensee.  Alternately, in lieu of CNRI's License
Agreement, Licensee may substitute the following text (omitting the
quotes): "Python 1.6.1 is made available subject to the terms and
conditions in CNRI's License Agreement.  This Agreement together with
Python 1.6.1 may be located on the internet using the following
unique, persistent identifier (known as a handle): 1895.22/1013.  This
Agreement may also be obtained from a proxy server on the internet
using the following URL: http://hdl.handle.net/1895.22/1013".

3. In the event Licensee prepares a derivative work that is based on
or incorporates Python 1.6.1 or any part thereof, and wants to make
the derivative work available to others as provided herein, then
Licensee hereby agrees to include in any such work a brief summary of
the changes made to Python 1.6.1.

4. CNRI is making Python 1.6.1 available to Licensee on an "AS IS"
basis.  CNRI MAKES NO REPRESENTATIONS OR WARRANTIES, EXPRESS OR
IMPLIED.  BY WAY OF EXAMPLE, BUT NOT LIMITATION, CNRI MAKES NO AND
DISCLAIMS ANY REPRESENTATION OR WARRANTY OF MERCHANTABILITY OR FITNESS
FOR ANY PARTICULAR PURPOSE OR THAT THE USE OF PYTHON 1.6.1 WILL NOT
INFRINGE ANY THIRD PARTY RIGHTS.

5. CNRI SHALL NOT BE LIABLE TO LICENSEE OR ANY OTHER USERS OF PYTHON
1.6.1 FOR ANY INCIDENTAL, SPECIAL, OR CONSEQUENTIAL DAMAGES OR LOSS AS
A RESULT OF MODIFYING, DISTRIBUTING, OR OTHERWISE USING PYTHON 1.6.1,
OR ANY DERIVATIVE THEREOF, EVEN IF ADVISED OF THE POSSIBILITY THEREOF.

6. This License Agreement will automatically terminate upon a material
breach of its terms and conditions.

7. This License Agreement shall be governed by the federal
intellectual property law of the United States, including without
limitation the federal copyright law, and, to the extent such
U.S. federal law does not apply, by the law of the Commonwealth of
Virginia, excluding Virginia's conflict of law provisions.
Notwithstanding the foregoing, with regard to derivative works based
on Python 1.6.1 that incorporate non-separable material that was
previously distributed under the GNU General Public License (GPL), the
law of the Commonwealth of Virginia shall govern this License
Agreement only as to issues arising under or with respect to
Paragraphs 4, 5, and 7 of this License Agreement.  Nothing in this
License Agreement shall be deemed to create any relationship of
agency, partnership, or joint venture between CNRI and Licensee.  This
License Agreement does not grant permission to use CNRI trademarks or
trade name in a trademark sense to endorse or promote products or
services of Licensee, or any third party.

8. By clicking on the "ACCEPT" button where indicated, or by copying,
installing or otherwise using Python 1.6.1, Licensee agrees to be
bound by the terms and conditions of this License Agreement.

        ACCEPT

CWI LICENSE AGREEMENT FOR PYTHON 0.9.0 THROUGH 1.2
--------------------------------------------------

Copyright (c) 1991 - 1995, Stichting Mathematisch Centrum Amsterdam,
The Netherlands.  All rights reserved.

Permission to use, copy, modify, and distribute this software and its
documentation for any purpose and without fee is hereby granted,
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in
supporting documentation, and that the name of Stichting Mathematisch
Centrum or CWI not be used in advertising or publicity pertaining to
distribution of the software without specific, written prior
permission.

STICHTING MATHEMATISCH CENTRUM DISCLAIMS ALL WARRANTIES WITH REGARD TO
THIS SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS, IN NO EVENT SHALL STICHTING MATHEMATISCH CENTRUM BE LIABLE
FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT
OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

ZERO-CLAUSE BSD LICENSE FOR CODE IN THE PYTHON DOCUMENTATION
----------------------------------------------------------------------

Permission to use, copy, modify, and/or distribute this software for any
purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH
REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT,
INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR
OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
PERFORMANCE OF THIS SOFTWARE.
```

## Henry Spencer's regex (LLVM's llvm/lib/Support/reg*): BSD 3-Clause License
Covers the port of `llvm/lib/Support/regcomp.c`, `regengine.inc`, `regexec.c`, `regerror.c`, `regex2.h` and `regex_impl.h` of
llvm-project 23.1.5 in `arbace/filecheck/regex.ae` (LLVM's notice: "This code is derived from OpenBSD's libc/regex, original license
follows:").

```
Copyright (c) 1992, 1993, 1994 Henry Spencer.
Copyright (c) 1992, 1993, 1994
	The Regents of the University of California.  All rights reserved.

This code is derived from software contributed to Berkeley by
Henry Spencer.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. Neither the name of the University nor the names of its contributors
   may be used to endorse or promote products derived from this software
   without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.
```

## LLVM (llvm/test files in test/llvm/essential/, repr/llvm's verifier and tables): Apache License 2.0 with LLVM Exceptions
The modules of `test/llvm/essential/` are files of `llvm/test` of llvm-project at `llvmorg-23.1.4` (commit 7a941dfb2877a0b8cf30323fefa85ad019e0b0f5, `llvm-project-23.1.4.src.tar.xz`, pinned in `test/cpp/corpora.edn`), copied unchanged as test data; the rest of `llvm/test`, read in place from the pinned tarball, is not stored. The same release's `llvm/lib/IR/Verifier.cpp`, `Intrinsics.cpp`, `AutoUpgrade.cpp`, `Type.cpp`, `Attributes.cpp`, `AsmWriter.cpp`, `DebugInfoMetadata.cpp` and `llvm/lib/AsmParser/LLParser.cpp`, `LLLexer.cpp` are reimplemented in part by `arbace/repr/llvm/verify.ae`, `read.ae`, `intr.ae` and `diag.ae` (doc/ARBACE.md), and those of release 23.1.5 (`llvm-project-23.1.5.src.tar.xz`, the same `llvm/LICENSE.TXT`) with `Attributes.td`, `CallingConv.h`, `DiagnosticInfo.cpp` and (LLS36 (a)) `Intrinsics.cpp` and `DebugInfo.cpp` and (LLS38) `Module.cpp` by `arbace/repr/llvm/expect.ae` (LLS33 (b)), and `arbace/repr/llvm/intr_table.ae` and `di_table.ae` are generated from its `llvm/include/llvm/IR/Intrinsics*.td`, `DebugInfoFlags.def`, `llvm/include/llvm/BinaryFormat/Dwarf.def`, `Dwarf.h`, `LLParser.cpp` and `AsmWriter.cpp` (`bin/llvm-corpus intrinsics`, `di-table`). The text of `llvm/LICENSE.TXT` of that release follows.

The LLVM Project is under the Apache License v2.0 with LLVM Exceptions:
==============================================================================

                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

    TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

    1. Definitions.

[Identical text kept once, under "Murmur3 (Guava)".]

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

[Identical text kept once, under "Murmur3 (Guava)".]

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

[Identical text kept once, under "Murmur3 (Guava)".]

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

[Identical text kept once, under "Murmur3 (Guava)".]

    END OF TERMS AND CONDITIONS

    APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include
      the brackets!)  The text should be enclosed in the appropriate
      comment syntax for the file format. We also recommend that a
      file or class name and description of purpose be included on the
      same "printed page" as the copyright notice for easier
      identification within third-party archives.

    Copyright [yyyy] [name of copyright owner]

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.

---- LLVM Exceptions to the Apache 2.0 License ----

[Identical text kept once, under "LLVM (clang)".]

In addition, if you combine or link compiled forms of this Software with
software that is licensed under the GPLv2 ("Combined Software") and if a
court of competent jurisdiction determines that the patent provision (Section
3), the indemnity provision (Section 9) or other Section of the License
conflicts with the conditions of the GPLv2, you may retroactively and
prospectively choose to deem waived or otherwise exclude such Section(s) of
the License, but only in their entirety and only with respect to the Combined
Software.

==============================================================================
Software from third parties included in the LLVM Project:
==============================================================================
The LLVM Project contains third party software which is under different license
terms. All such code will be identified clearly using at least one of two
mechanisms:
1) It will be in a separate directory tree with its own `LICENSE.txt` or
   `LICENSE` file at the top containing the specific license and restrictions
   which apply to that software, or
2) It will contain specific license and restriction terms at the top of every
   file.

==============================================================================
Legacy LLVM License (https://llvm.org/docs/DeveloperPolicy.html#legacy):
==============================================================================
University of Illinois/NCSA
Open Source License

Copyright (c) 2003-2019 University of Illinois at Urbana-Champaign.
All rights reserved.

Developed by:

    LLVM Team

    University of Illinois at Urbana-Champaign

    http://llvm.org

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal with
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so, subject to the following conditions:

    * Redistributions of source code must retain the above copyright notice,
      this list of conditions and the following disclaimers.

    * Redistributions in binary form must reproduce the above copyright notice,
      this list of conditions and the following disclaimers in the
      documentation and/or other materials provided with the distribution.

    * Neither the names of the LLVM Team, University of Illinois at
      Urbana-Champaign, nor the names of its contributors may be used to
      endorse or promote products derived from this Software without specific
      prior written permission.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
CONTRIBUTORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS WITH THE
SOFTWARE.

## gcc's testsuite (the IR of gcc.c-torture/execute in test/llvm/ir/tx.tar.xz): GNU General Public License version 3 or later
`test/llvm/ir/tx.tar.xz` holds clang 23's IR of the files of gcc 9.1.0's `gcc/testsuite/gcc.c-torture/execute/` and its `ieee/`
(as packaged by modernc.org/ccorpus2 v1.6.0, `test/c/corpora.edn`'s `:torture-execute`), compiled as test data by `bin/llvmi ir-make`
(doc/llvm/LLVM-CROP-SURVEY.md, "Decided (2026-11-06, the user: the torture corpora's IR pinned)"); gcc's testsuite is distributed with
gcc under the GNU General Public License version 3 or later (gcc's `COPYING3`). Its text follows, gcc 15.2.0's `COPYING3`, out of the
tarball pinned in `test/c/corpora.edn` (`:gcc-15.2.0`; the same version 3 text gcc 9.1.0 ships; doc/llvm/LLVM-CROP-SURVEY.md's LLS26).
The IR of `test/llvm/ir/c.tar.xz` is made from
Arbace's own test programs (`test/c/synth`, `test/c/run`, `test/cpp/samples`, `test/cpp/runtime/samples`), under Arbace's license.

```
                    GNU GENERAL PUBLIC LICENSE
                       Version 3, 29 June 2007

 Copyright (C) 2007 Free Software Foundation, Inc. <http://fsf.org/>
 Everyone is permitted to copy and distribute verbatim copies
 of this license document, but changing it is not allowed.

                            Preamble

  The GNU General Public License is a free, copyleft license for
software and other kinds of works.

  The licenses for most software and other practical works are designed
to take away your freedom to share and change the works.  By contrast,
the GNU General Public License is intended to guarantee your freedom to
share and change all versions of a program--to make sure it remains free
software for all its users.  We, the Free Software Foundation, use the
GNU General Public License for most of our software; it applies also to
any other work released this way by its authors.  You can apply it to
your programs, too.

  When we speak of free software, we are referring to freedom, not
price.  Our General Public Licenses are designed to make sure that you
have the freedom to distribute copies of free software (and charge for
them if you wish), that you receive source code or can get it if you
want it, that you can change the software or use pieces of it in new
free programs, and that you know you can do these things.

  To protect your rights, we need to prevent others from denying you
these rights or asking you to surrender the rights.  Therefore, you have
certain responsibilities if you distribute copies of the software, or if
you modify it: responsibilities to respect the freedom of others.

  For example, if you distribute copies of such a program, whether
gratis or for a fee, you must pass on to the recipients the same
freedoms that you received.  You must make sure that they, too, receive
or can get the source code.  And you must show them these terms so they
know their rights.

  Developers that use the GNU GPL protect your rights with two steps:
(1) assert copyright on the software, and (2) offer you this License
giving you legal permission to copy, distribute and/or modify it.

  For the developers' and authors' protection, the GPL clearly explains
that there is no warranty for this free software.  For both users' and
authors' sake, the GPL requires that modified versions be marked as
changed, so that their problems will not be attributed erroneously to
authors of previous versions.

  Some devices are designed to deny users access to install or run
modified versions of the software inside them, although the manufacturer
can do so.  This is fundamentally incompatible with the aim of
protecting users' freedom to change the software.  The systematic
pattern of such abuse occurs in the area of products for individuals to
use, which is precisely where it is most unacceptable.  Therefore, we
have designed this version of the GPL to prohibit the practice for those
products.  If such problems arise substantially in other domains, we
stand ready to extend this provision to those domains in future versions
of the GPL, as needed to protect the freedom of users.

  Finally, every program is threatened constantly by software patents.
States should not allow patents to restrict development and use of
software on general-purpose computers, but in those that do, we wish to
avoid the special danger that patents applied to a free program could
make it effectively proprietary.  To prevent this, the GPL assures that
patents cannot be used to render the program non-free.

  The precise terms and conditions for copying, distribution and
modification follow.

                       TERMS AND CONDITIONS

  0. Definitions.

  "This License" refers to version 3 of the GNU General Public License.

  "Copyright" also means copyright-like laws that apply to other kinds of
works, such as semiconductor masks.

  "The Program" refers to any copyrightable work licensed under this
License.  Each licensee is addressed as "you".  "Licensees" and
"recipients" may be individuals or organizations.

  To "modify" a work means to copy from or adapt all or part of the work
in a fashion requiring copyright permission, other than the making of an
exact copy.  The resulting work is called a "modified version" of the
earlier work or a work "based on" the earlier work.

  A "covered work" means either the unmodified Program or a work based
on the Program.

  To "propagate" a work means to do anything with it that, without
permission, would make you directly or secondarily liable for
infringement under applicable copyright law, except executing it on a
computer or modifying a private copy.  Propagation includes copying,
distribution (with or without modification), making available to the
public, and in some countries other activities as well.

  To "convey" a work means any kind of propagation that enables other
parties to make or receive copies.  Mere interaction with a user through
a computer network, with no transfer of a copy, is not conveying.

  An interactive user interface displays "Appropriate Legal Notices"
to the extent that it includes a convenient and prominently visible
feature that (1) displays an appropriate copyright notice, and (2)
tells the user that there is no warranty for the work (except to the
extent that warranties are provided), that licensees may convey the
work under this License, and how to view a copy of this License.  If
the interface presents a list of user commands or options, such as a
menu, a prominent item in the list meets this criterion.

  1. Source Code.

  The "source code" for a work means the preferred form of the work
for making modifications to it.  "Object code" means any non-source
form of a work.

  A "Standard Interface" means an interface that either is an official
standard defined by a recognized standards body, or, in the case of
interfaces specified for a particular programming language, one that
is widely used among developers working in that language.

  The "System Libraries" of an executable work include anything, other
than the work as a whole, that (a) is included in the normal form of
packaging a Major Component, but which is not part of that Major
Component, and (b) serves only to enable use of the work with that
Major Component, or to implement a Standard Interface for which an
implementation is available to the public in source code form.  A
"Major Component", in this context, means a major essential component
(kernel, window system, and so on) of the specific operating system
(if any) on which the executable work runs, or a compiler used to
produce the work, or an object code interpreter used to run it.

  The "Corresponding Source" for a work in object code form means all
the source code needed to generate, install, and (for an executable
work) run the object code and to modify the work, including scripts to
control those activities.  However, it does not include the work's
System Libraries, or general-purpose tools or generally available free
programs which are used unmodified in performing those activities but
which are not part of the work.  For example, Corresponding Source
includes interface definition files associated with source files for
the work, and the source code for shared libraries and dynamically
linked subprograms that the work is specifically designed to require,
such as by intimate data communication or control flow between those
subprograms and other parts of the work.

  The Corresponding Source need not include anything that users
can regenerate automatically from other parts of the Corresponding
Source.

  The Corresponding Source for a work in source code form is that
same work.

  2. Basic Permissions.

  All rights granted under this License are granted for the term of
copyright on the Program, and are irrevocable provided the stated
conditions are met.  This License explicitly affirms your unlimited
permission to run the unmodified Program.  The output from running a
covered work is covered by this License only if the output, given its
content, constitutes a covered work.  This License acknowledges your
rights of fair use or other equivalent, as provided by copyright law.

  You may make, run and propagate covered works that you do not
convey, without conditions so long as your license otherwise remains
in force.  You may convey covered works to others for the sole purpose
of having them make modifications exclusively for you, or provide you
with facilities for running those works, provided that you comply with
the terms of this License in conveying all material for which you do
not control copyright.  Those thus making or running the covered works
for you must do so exclusively on your behalf, under your direction
and control, on terms that prohibit them from making any copies of
your copyrighted material outside their relationship with you.

  Conveying under any other circumstances is permitted solely under
the conditions stated below.  Sublicensing is not allowed; section 10
makes it unnecessary.

  3. Protecting Users' Legal Rights From Anti-Circumvention Law.

  No covered work shall be deemed part of an effective technological
measure under any applicable law fulfilling obligations under article
11 of the WIPO copyright treaty adopted on 20 December 1996, or
similar laws prohibiting or restricting circumvention of such
measures.

  When you convey a covered work, you waive any legal power to forbid
circumvention of technological measures to the extent such circumvention
is effected by exercising rights under this License with respect to
the covered work, and you disclaim any intention to limit operation or
modification of the work as a means of enforcing, against the work's
users, your or third parties' legal rights to forbid circumvention of
technological measures.

  4. Conveying Verbatim Copies.

  You may convey verbatim copies of the Program's source code as you
receive it, in any medium, provided that you conspicuously and
appropriately publish on each copy an appropriate copyright notice;
keep intact all notices stating that this License and any
non-permissive terms added in accord with section 7 apply to the code;
keep intact all notices of the absence of any warranty; and give all
recipients a copy of this License along with the Program.

  You may charge any price or no price for each copy that you convey,
and you may offer support or warranty protection for a fee.

  5. Conveying Modified Source Versions.

  You may convey a work based on the Program, or the modifications to
produce it from the Program, in the form of source code under the
terms of section 4, provided that you also meet all of these conditions:

    a) The work must carry prominent notices stating that you modified
    it, and giving a relevant date.

    b) The work must carry prominent notices stating that it is
    released under this License and any conditions added under section
    7.  This requirement modifies the requirement in section 4 to
    "keep intact all notices".

    c) You must license the entire work, as a whole, under this
    License to anyone who comes into possession of a copy.  This
    License will therefore apply, along with any applicable section 7
    additional terms, to the whole of the work, and all its parts,
    regardless of how they are packaged.  This License gives no
    permission to license the work in any other way, but it does not
    invalidate such permission if you have separately received it.

    d) If the work has interactive user interfaces, each must display
    Appropriate Legal Notices; however, if the Program has interactive
    interfaces that do not display Appropriate Legal Notices, your
    work need not make them do so.

  A compilation of a covered work with other separate and independent
works, which are not by their nature extensions of the covered work,
and which are not combined with it such as to form a larger program,
in or on a volume of a storage or distribution medium, is called an
"aggregate" if the compilation and its resulting copyright are not
used to limit the access or legal rights of the compilation's users
beyond what the individual works permit.  Inclusion of a covered work
in an aggregate does not cause this License to apply to the other
parts of the aggregate.

  6. Conveying Non-Source Forms.

  You may convey a covered work in object code form under the terms
of sections 4 and 5, provided that you also convey the
machine-readable Corresponding Source under the terms of this License,
in one of these ways:

    a) Convey the object code in, or embodied in, a physical product
    (including a physical distribution medium), accompanied by the
    Corresponding Source fixed on a durable physical medium
    customarily used for software interchange.

    b) Convey the object code in, or embodied in, a physical product
    (including a physical distribution medium), accompanied by a
    written offer, valid for at least three years and valid for as
    long as you offer spare parts or customer support for that product
    model, to give anyone who possesses the object code either (1) a
    copy of the Corresponding Source for all the software in the
    product that is covered by this License, on a durable physical
    medium customarily used for software interchange, for a price no
    more than your reasonable cost of physically performing this
    conveying of source, or (2) access to copy the
    Corresponding Source from a network server at no charge.

    c) Convey individual copies of the object code with a copy of the
    written offer to provide the Corresponding Source.  This
    alternative is allowed only occasionally and noncommercially, and
    only if you received the object code with such an offer, in accord
    with subsection 6b.

    d) Convey the object code by offering access from a designated
    place (gratis or for a charge), and offer equivalent access to the
    Corresponding Source in the same way through the same place at no
    further charge.  You need not require recipients to copy the
    Corresponding Source along with the object code.  If the place to
    copy the object code is a network server, the Corresponding Source
    may be on a different server (operated by you or a third party)
    that supports equivalent copying facilities, provided you maintain
    clear directions next to the object code saying where to find the
    Corresponding Source.  Regardless of what server hosts the
    Corresponding Source, you remain obligated to ensure that it is
    available for as long as needed to satisfy these requirements.

    e) Convey the object code using peer-to-peer transmission, provided
    you inform other peers where the object code and Corresponding
    Source of the work are being offered to the general public at no
    charge under subsection 6d.

  A separable portion of the object code, whose source code is excluded
from the Corresponding Source as a System Library, need not be
included in conveying the object code work.

  A "User Product" is either (1) a "consumer product", which means any
tangible personal property which is normally used for personal, family,
or household purposes, or (2) anything designed or sold for incorporation
into a dwelling.  In determining whether a product is a consumer product,
doubtful cases shall be resolved in favor of coverage.  For a particular
product received by a particular user, "normally used" refers to a
typical or common use of that class of product, regardless of the status
of the particular user or of the way in which the particular user
actually uses, or expects or is expected to use, the product.  A product
is a consumer product regardless of whether the product has substantial
commercial, industrial or non-consumer uses, unless such uses represent
the only significant mode of use of the product.

  "Installation Information" for a User Product means any methods,
procedures, authorization keys, or other information required to install
and execute modified versions of a covered work in that User Product from
a modified version of its Corresponding Source.  The information must
suffice to ensure that the continued functioning of the modified object
code is in no case prevented or interfered with solely because
modification has been made.

  If you convey an object code work under this section in, or with, or
specifically for use in, a User Product, and the conveying occurs as
part of a transaction in which the right of possession and use of the
User Product is transferred to the recipient in perpetuity or for a
fixed term (regardless of how the transaction is characterized), the
Corresponding Source conveyed under this section must be accompanied
by the Installation Information.  But this requirement does not apply
if neither you nor any third party retains the ability to install
modified object code on the User Product (for example, the work has
been installed in ROM).

  The requirement to provide Installation Information does not include a
requirement to continue to provide support service, warranty, or updates
for a work that has been modified or installed by the recipient, or for
the User Product in which it has been modified or installed.  Access to a
network may be denied when the modification itself materially and
adversely affects the operation of the network or violates the rules and
protocols for communication across the network.

  Corresponding Source conveyed, and Installation Information provided,
in accord with this section must be in a format that is publicly
documented (and with an implementation available to the public in
source code form), and must require no special password or key for
unpacking, reading or copying.

  7. Additional Terms.

  "Additional permissions" are terms that supplement the terms of this
License by making exceptions from one or more of its conditions.
Additional permissions that are applicable to the entire Program shall
be treated as though they were included in this License, to the extent
that they are valid under applicable law.  If additional permissions
apply only to part of the Program, that part may be used separately
under those permissions, but the entire Program remains governed by
this License without regard to the additional permissions.

  When you convey a copy of a covered work, you may at your option
remove any additional permissions from that copy, or from any part of
it.  (Additional permissions may be written to require their own
removal in certain cases when you modify the work.)  You may place
additional permissions on material, added by you to a covered work,
for which you have or can give appropriate copyright permission.

  Notwithstanding any other provision of this License, for material you
add to a covered work, you may (if authorized by the copyright holders of
that material) supplement the terms of this License with terms:

    a) Disclaiming warranty or limiting liability differently from the
    terms of sections 15 and 16 of this License; or

    b) Requiring preservation of specified reasonable legal notices or
    author attributions in that material or in the Appropriate Legal
    Notices displayed by works containing it; or

    c) Prohibiting misrepresentation of the origin of that material, or
    requiring that modified versions of such material be marked in
    reasonable ways as different from the original version; or

    d) Limiting the use for publicity purposes of names of licensors or
    authors of the material; or

    e) Declining to grant rights under trademark law for use of some
    trade names, trademarks, or service marks; or

    f) Requiring indemnification of licensors and authors of that
    material by anyone who conveys the material (or modified versions of
    it) with contractual assumptions of liability to the recipient, for
    any liability that these contractual assumptions directly impose on
    those licensors and authors.

  All other non-permissive additional terms are considered "further
restrictions" within the meaning of section 10.  If the Program as you
received it, or any part of it, contains a notice stating that it is
governed by this License along with a term that is a further
restriction, you may remove that term.  If a license document contains
a further restriction but permits relicensing or conveying under this
License, you may add to a covered work material governed by the terms
of that license document, provided that the further restriction does
not survive such relicensing or conveying.

  If you add terms to a covered work in accord with this section, you
must place, in the relevant source files, a statement of the
additional terms that apply to those files, or a notice indicating
where to find the applicable terms.

  Additional terms, permissive or non-permissive, may be stated in the
form of a separately written license, or stated as exceptions;
the above requirements apply either way.

  8. Termination.

  You may not propagate or modify a covered work except as expressly
provided under this License.  Any attempt otherwise to propagate or
modify it is void, and will automatically terminate your rights under
this License (including any patent licenses granted under the third
paragraph of section 11).

  However, if you cease all violation of this License, then your
license from a particular copyright holder is reinstated (a)
provisionally, unless and until the copyright holder explicitly and
finally terminates your license, and (b) permanently, if the copyright
holder fails to notify you of the violation by some reasonable means
prior to 60 days after the cessation.

  Moreover, your license from a particular copyright holder is
reinstated permanently if the copyright holder notifies you of the
violation by some reasonable means, this is the first time you have
received notice of violation of this License (for any work) from that
copyright holder, and you cure the violation prior to 30 days after
your receipt of the notice.

  Termination of your rights under this section does not terminate the
licenses of parties who have received copies or rights from you under
this License.  If your rights have been terminated and not permanently
reinstated, you do not qualify to receive new licenses for the same
material under section 10.

  9. Acceptance Not Required for Having Copies.

  You are not required to accept this License in order to receive or
run a copy of the Program.  Ancillary propagation of a covered work
occurring solely as a consequence of using peer-to-peer transmission
to receive a copy likewise does not require acceptance.  However,
nothing other than this License grants you permission to propagate or
modify any covered work.  These actions infringe copyright if you do
not accept this License.  Therefore, by modifying or propagating a
covered work, you indicate your acceptance of this License to do so.

  10. Automatic Licensing of Downstream Recipients.

  Each time you convey a covered work, the recipient automatically
receives a license from the original licensors, to run, modify and
propagate that work, subject to this License.  You are not responsible
for enforcing compliance by third parties with this License.

  An "entity transaction" is a transaction transferring control of an
organization, or substantially all assets of one, or subdividing an
organization, or merging organizations.  If propagation of a covered
work results from an entity transaction, each party to that
transaction who receives a copy of the work also receives whatever
licenses to the work the party's predecessor in interest had or could
give under the previous paragraph, plus a right to possession of the
Corresponding Source of the work from the predecessor in interest, if
the predecessor has it or can get it with reasonable efforts.

  You may not impose any further restrictions on the exercise of the
rights granted or affirmed under this License.  For example, you may
not impose a license fee, royalty, or other charge for exercise of
rights granted under this License, and you may not initiate litigation
(including a cross-claim or counterclaim in a lawsuit) alleging that
any patent claim is infringed by making, using, selling, offering for
sale, or importing the Program or any portion of it.

  11. Patents.

  A "contributor" is a copyright holder who authorizes use under this
License of the Program or a work on which the Program is based.  The
work thus licensed is called the contributor's "contributor version".

  A contributor's "essential patent claims" are all patent claims
owned or controlled by the contributor, whether already acquired or
hereafter acquired, that would be infringed by some manner, permitted
by this License, of making, using, or selling its contributor version,
but do not include claims that would be infringed only as a
consequence of further modification of the contributor version.  For
purposes of this definition, "control" includes the right to grant
patent sublicenses in a manner consistent with the requirements of
this License.

  Each contributor grants you a non-exclusive, worldwide, royalty-free
patent license under the contributor's essential patent claims, to
make, use, sell, offer for sale, import and otherwise run, modify and
propagate the contents of its contributor version.

  In the following three paragraphs, a "patent license" is any express
agreement or commitment, however denominated, not to enforce a patent
(such as an express permission to practice a patent or covenant not to
sue for patent infringement).  To "grant" such a patent license to a
party means to make such an agreement or commitment not to enforce a
patent against the party.

  If you convey a covered work, knowingly relying on a patent license,
and the Corresponding Source of the work is not available for anyone
to copy, free of charge and under the terms of this License, through a
publicly available network server or other readily accessible means,
then you must either (1) cause the Corresponding Source to be so
available, or (2) arrange to deprive yourself of the benefit of the
patent license for this particular work, or (3) arrange, in a manner
consistent with the requirements of this License, to extend the patent
license to downstream recipients.  "Knowingly relying" means you have
actual knowledge that, but for the patent license, your conveying the
covered work in a country, or your recipient's use of the covered work
in a country, would infringe one or more identifiable patents in that
country that you have reason to believe are valid.

  If, pursuant to or in connection with a single transaction or
arrangement, you convey, or propagate by procuring conveyance of, a
covered work, and grant a patent license to some of the parties
receiving the covered work authorizing them to use, propagate, modify
or convey a specific copy of the covered work, then the patent license
you grant is automatically extended to all recipients of the covered
work and works based on it.

  A patent license is "discriminatory" if it does not include within
the scope of its coverage, prohibits the exercise of, or is
conditioned on the non-exercise of one or more of the rights that are
specifically granted under this License.  You may not convey a covered
work if you are a party to an arrangement with a third party that is
in the business of distributing software, under which you make payment
to the third party based on the extent of your activity of conveying
the work, and under which the third party grants, to any of the
parties who would receive the covered work from you, a discriminatory
patent license (a) in connection with copies of the covered work
conveyed by you (or copies made from those copies), or (b) primarily
for and in connection with specific products or compilations that
contain the covered work, unless you entered into that arrangement,
or that patent license was granted, prior to 28 March 2007.

  Nothing in this License shall be construed as excluding or limiting
any implied license or other defenses to infringement that may
otherwise be available to you under applicable patent law.

  12. No Surrender of Others' Freedom.

  If conditions are imposed on you (whether by court order, agreement or
otherwise) that contradict the conditions of this License, they do not
excuse you from the conditions of this License.  If you cannot convey a
covered work so as to satisfy simultaneously your obligations under this
License and any other pertinent obligations, then as a consequence you may
not convey it at all.  For example, if you agree to terms that obligate you
to collect a royalty for further conveying from those to whom you convey
the Program, the only way you could satisfy both those terms and this
License would be to refrain entirely from conveying the Program.

  13. Use with the GNU Affero General Public License.

  Notwithstanding any other provision of this License, you have
permission to link or combine any covered work with a work licensed
under version 3 of the GNU Affero General Public License into a single
combined work, and to convey the resulting work.  The terms of this
License will continue to apply to the part which is the covered work,
but the special requirements of the GNU Affero General Public License,
section 13, concerning interaction through a network will apply to the
combination as such.

  14. Revised Versions of this License.

  The Free Software Foundation may publish revised and/or new versions of
the GNU General Public License from time to time.  Such new versions will
be similar in spirit to the present version, but may differ in detail to
address new problems or concerns.

  Each version is given a distinguishing version number.  If the
Program specifies that a certain numbered version of the GNU General
Public License "or any later version" applies to it, you have the
option of following the terms and conditions either of that numbered
version or of any later version published by the Free Software
Foundation.  If the Program does not specify a version number of the
GNU General Public License, you may choose any version ever published
by the Free Software Foundation.

  If the Program specifies that a proxy can decide which future
versions of the GNU General Public License can be used, that proxy's
public statement of acceptance of a version permanently authorizes you
to choose that version for the Program.

  Later license versions may give you additional or different
permissions.  However, no additional obligations are imposed on any
author or copyright holder as a result of your choosing to follow a
later version.

  15. Disclaimer of Warranty.

  THERE IS NO WARRANTY FOR THE PROGRAM, TO THE EXTENT PERMITTED BY
APPLICABLE LAW.  EXCEPT WHEN OTHERWISE STATED IN WRITING THE COPYRIGHT
HOLDERS AND/OR OTHER PARTIES PROVIDE THE PROGRAM "AS IS" WITHOUT WARRANTY
OF ANY KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING, BUT NOT LIMITED TO,
THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
PURPOSE.  THE ENTIRE RISK AS TO THE QUALITY AND PERFORMANCE OF THE PROGRAM
IS WITH YOU.  SHOULD THE PROGRAM PROVE DEFECTIVE, YOU ASSUME THE COST OF
ALL NECESSARY SERVICING, REPAIR OR CORRECTION.

  16. Limitation of Liability.

  IN NO EVENT UNLESS REQUIRED BY APPLICABLE LAW OR AGREED TO IN WRITING
WILL ANY COPYRIGHT HOLDER, OR ANY OTHER PARTY WHO MODIFIES AND/OR CONVEYS
THE PROGRAM AS PERMITTED ABOVE, BE LIABLE TO YOU FOR DAMAGES, INCLUDING ANY
GENERAL, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES ARISING OUT OF THE
USE OR INABILITY TO USE THE PROGRAM (INCLUDING BUT NOT LIMITED TO LOSS OF
DATA OR DATA BEING RENDERED INACCURATE OR LOSSES SUSTAINED BY YOU OR THIRD
PARTIES OR A FAILURE OF THE PROGRAM TO OPERATE WITH ANY OTHER PROGRAMS),
EVEN IF SUCH HOLDER OR OTHER PARTY HAS BEEN ADVISED OF THE POSSIBILITY OF
SUCH DAMAGES.

  17. Interpretation of Sections 15 and 16.

  If the disclaimer of warranty and limitation of liability provided
above cannot be given local legal effect according to their terms,
reviewing courts shall apply local law that most closely approximates
an absolute waiver of all civil liability in connection with the
Program, unless a warranty or assumption of liability accompanies a
copy of the Program in return for a fee.

                     END OF TERMS AND CONDITIONS

            How to Apply These Terms to Your New Programs

[Identical text kept once, under "OpenJDK (jdk26u)".]

  To do so, attach the following notices to the program.  It is safest
to attach them to the start of each source file to most effectively
state the exclusion of warranty; and each file should have at least
the "copyright" line and a pointer to where the full notice is found.

    <one line to give the program's name and a brief idea of what it does.>
    Copyright (C) <year>  <name of author>

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

[Identical text kept once, under "OpenJDK (jdk26u)".]

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.

Also add information on how to contact you by electronic and paper mail.

  If the program does terminal interaction, make it output a short
notice like this when it starts in an interactive mode:

    <program>  Copyright (C) <year>  <name of author>
    This program comes with ABSOLUTELY NO WARRANTY; for details type `show w'.
    This is free software, and you are welcome to redistribute it
    under certain conditions; type `show c' for details.

The hypothetical commands `show w' and `show c' should show the appropriate
parts of the General Public License.  Of course, your program's commands
might be different; for a GUI interface, you would use an "about box".

  You should also get your employer (if you work as a programmer) or school,
if any, to sign a "copyright disclaimer" for the program, if necessary.
For more information on this, and how to apply and follow the GNU GPL, see
<http://www.gnu.org/licenses/>.

  The GNU General Public License does not permit incorporating your program
into proprietary programs.  If your program is a subroutine library, you
may consider it more useful to permit linking proprietary applications with
the library.  If this is what you want to do, use the GNU Lesser General
Public License instead of this License.  But first, please read
<http://www.gnu.org/philosophy/why-not-lgpl.html>.
```

## Rust (rustc 1.99.1): MIT License or Apache License 2.0
The Rust project's sources are dual-licensed under the MIT License or the Apache License 2.0, at
the licensee's option. The MIT License's text, as the Rust project's crates carry it (the
`LICENSE-MIT` of rustc-literal-escaper 0.0.8, the `.crate` above, whole):

```
Permission is hereby granted, free of charge, to any
person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the
Software without restriction, including without
limitation the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software
is furnished to do so, subject to the following
conditions:

[Identical text kept once, under "psyntax".]
```

The Apache License 2.0's text (the escaper's `LICENSE-APACHE`, the same terms) is given in full in
the section "Murmur3 (Guava): Apache License 2.0" above.

## bytestring: BSD 3-Clause License
The license of the Haskell package bytestring (libraries/bytestring/LICENSE of GHC 9.14.1's source tarball), which covers hsi's ports of its cbits:

```
Copyright (c) Don Stewart 2005-2009
          (c) Duncan Coutts 2006-2015
          (c) David Roundy 2003-2005
          (c) Simon Meier 2010-2011
          (c) Koz Ross 2021

All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. Neither the name of the author nor the names of his contributors
   may be used to endorse or promote products derived from this software
   without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHORS OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.
```

## text: BSD 2-Clause License
The license of the Haskell package text (libraries/text/LICENSE of GHC 9.14.1's source tarball), which covers hsi's ports of its cbits:

```
Copyright (c) 2008-2009, Tom Harper
All rights reserved.

[Identical text kept once, under "ASM" and "Go" and "zstd".]
```

## The Hackage packages of Haskell's eval corpora: the Glasgow Haskell Compiler License and BSD 3-Clause Licenses
Each package's `LICENSE`, from its pinned tarball (`test/haskell/hackage.edn`).

old-locale 1.0.0.7, old-time 1.1.1.0 and random 1.3.1 (the same text in each):

```
This library (libraries/base) is derived from code from two
sources: 

  * Code from the GHC project which is largely (c) The University of
    Glasgow, and distributable under a BSD-style license (see below),

  * Code from the Haskell 98 Report which is (c) Simon Peyton Jones
    and freely redistributable (but see the full license for
    restrictions).

The full text of these licenses is reproduced below.  Both of the
licenses are BSD-style or compatible.

-----------------------------------------------------------------------------

The Glasgow Haskell Compiler License

Copyright 2004, The University Court of the University of Glasgow. 
All rights reserved.

[Identical text kept once, under "GHC" and "Go".]

THIS SOFTWARE IS PROVIDED BY THE UNIVERSITY COURT OF THE UNIVERSITY OF
GLASGOW AND THE CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
UNIVERSITY COURT OF THE UNIVERSITY OF GLASGOW OR THE CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

-----------------------------------------------------------------------------

Code derived from the document "Report on the Programming Language
Haskell 98", is distributed under the following license:

  Copyright (c) 2002 Simon Peyton Jones

  The authors intend this Report to belong to the entire Haskell
  community, and so we grant permission to copy and distribute it for
  any purpose, provided that it is reproduced in its entirety,
  including this Notice.  Modified versions of this Report may also be
  copied and distributed for any purpose, provided that the modified
  version is clearly presented as such, and that it does not claim to
  be a definition of the Haskell 98 Language.

-----------------------------------------------------------------------------
```

parallel 3.3.0.0:

```
This library (libraries/parallel) is derived from code from
the GHC project which is largely (c) The University of
Glasgow, and distributable under a BSD-style license (see below).

-----------------------------------------------------------------------------

The Glasgow Haskell Compiler License

Copyright 2004, The University Court of the University of Glasgow. 
All rights reserved.

[Identical text kept once, under "GHC" and "Go".]

THIS SOFTWARE IS PROVIDED BY THE UNIVERSITY COURT OF THE UNIVERSITY OF
GLASGOW AND THE CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
UNIVERSITY COURT OF THE UNIVERSITY OF GLASGOW OR THE CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

-----------------------------------------------------------------------------
```

splitmix 0.1.3.2:

```
Copyright (c) 2017, Oleg Grenrus

All rights reserved.

[Identical text kept once, under "Go" and "zstd".]

    * Neither the name of Oleg Grenrus nor the names of other
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

[Identical text kept once, under "ASM".]
```

primitive 0.9.1.0:

```
Copyright (c) 2008-2009, Roman Leshchinskiy
All rights reserved.

[Identical text kept once, under "GHC" and "Go".]
```

unboxed-ref 0.4.0.0:

```
Copyright (c) 2017, winter

All rights reserved.

[Identical text kept once, under "Go" and "zstd".]

    * Neither the name of winter nor the names of other
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

[Identical text kept once, under "ASM".]
```

## JUnit 5 (Jupiter and the Platform): Eclipse Public License 2.0
JUnit Jupiter 5.13.4 and the JUnit Platform 1.13.4 (https://github.com/junit-team/junit-framework), copyright the JUnit
team's contributors; the text of each jar's `META-INF/LICENSE.md` (the six jars' are identical), with its notice
`META-INF/LICENSE-notice.md` (subcomponents under licenses of their own: none of their files is in this repository).

```
Eclipse Public License - v 2.0
==============================

THE ACCOMPANYING PROGRAM IS PROVIDED UNDER THE TERMS OF THIS ECLIPSE PUBLIC LICENSE (“AGREEMENT”). ANY USE, REPRODUCTION OR DISTRIBUTION OF THE PROGRAM CONSTITUTES RECIPIENT'S ACCEPTANCE OF THIS AGREEMENT.

### 1. Definitions

“Contribution” means:
* **a)** in the case of the initial Contributor, the initial content Distributed under this Agreement, and
* **b)** in the case of each subsequent Contributor:
	* **i)** changes to the Program, and
	* **ii)** additions to the Program;
where such changes and/or additions to the Program originate from and are Distributed by that particular Contributor. A Contribution “originates” from a Contributor if it was added to the Program by such Contributor itself or anyone acting on such Contributor's behalf. Contributions do not include changes or additions to the Program that are not Modified Works.

“Contributor” means any person or entity that Distributes the Program.

“Licensed Patents” mean patent claims licensable by a Contributor which are necessarily infringed by the use or sale of its Contribution alone or when combined with the Program.

“Program” means the Contributions Distributed in accordance with this Agreement.

“Recipient” means anyone who receives the Program under this Agreement or any Secondary License (as applicable), including Contributors.

“Derivative Works” shall mean any work, whether in Source Code or other form, that is based on (or derived from) the Program and for which the editorial revisions, annotations, elaborations, or other modifications represent, as a whole, an original work of authorship.

“Modified Works” shall mean any work in Source Code or other form that results from an addition to, deletion from, or modification of the contents of the Program, including, for purposes of clarity any new file in Source Code form that contains any contents of the Program. Modified Works shall not include works that contain only declarations, interfaces, types, classes, structures, or files of the Program solely in each case in order to link to, bind by name, or subclass the Program or Modified Works thereof.

“Distribute” means the acts of **a)** distributing or **b)** making available in any manner that enables the transfer of a copy.

“Source Code” means the form of a Program preferred for making modifications, including but not limited to software source code, documentation source, and configuration files.

“Secondary License” means either the GNU General Public License, Version 2.0, or any later versions of that license, including any exceptions or additional permissions as identified by the initial Contributor.

### 2. Grant of Rights

**a)** Subject to the terms of this Agreement, each Contributor hereby grants Recipient a non-exclusive, worldwide, royalty-free copyright license to reproduce, prepare Derivative Works of, publicly display, publicly perform, Distribute and sublicense the Contribution of such Contributor, if any, and such Derivative Works.

**b)** Subject to the terms of this Agreement, each Contributor hereby grants Recipient a non-exclusive, worldwide, royalty-free patent license under Licensed Patents to make, use, sell, offer to sell, import and otherwise transfer the Contribution of such Contributor, if any, in Source Code or other form. This patent license shall apply to the combination of the Contribution and the Program if, at the time the Contribution is added by the Contributor, such addition of the Contribution causes such combination to be covered by the Licensed Patents. The patent license shall not apply to any other combinations which include the Contribution. No hardware per se is licensed hereunder.

**c)** Recipient understands that although each Contributor grants the licenses to its Contributions set forth herein, no assurances are provided by any Contributor that the Program does not infringe the patent or other intellectual property rights of any other entity. Each Contributor disclaims any liability to Recipient for claims brought by any other entity based on infringement of intellectual property rights or otherwise. As a condition to exercising the rights and licenses granted hereunder, each Recipient hereby assumes sole responsibility to secure any other intellectual property rights needed, if any. For example, if a third party patent license is required to allow Recipient to Distribute the Program, it is Recipient's responsibility to acquire that license before distributing the Program.

**d)** Each Contributor represents that to its knowledge it has sufficient copyright rights in its Contribution, if any, to grant the copyright license set forth in this Agreement.

**e)** Notwithstanding the terms of any Secondary License, no Contributor makes additional grants to any Recipient (other than those set forth in this Agreement) as a result of such Recipient's receipt of the Program under the terms of a Secondary License (if permitted under the terms of Section 3).

### 3. Requirements

**3.1** If a Contributor Distributes the Program in any form, then:

* **a)** the Program must also be made available as Source Code, in accordance with section 3.2, and the Contributor must accompany the Program with a statement that the Source Code for the Program is available under this Agreement, and informs Recipients how to obtain it in a reasonable manner on or through a medium customarily used for software exchange; and

* **b)** the Contributor may Distribute the Program under a license different than this Agreement, provided that such license:
	* **i)** effectively disclaims on behalf of all other Contributors all warranties and conditions, express and implied, including warranties or conditions of title and non-infringement, and implied warranties or conditions of merchantability and fitness for a particular purpose;
	* **ii)** effectively excludes on behalf of all other Contributors all liability for damages, including direct, indirect, special, incidental and consequential damages, such as lost profits;
	* **iii)** does not attempt to limit or alter the recipients' rights in the Source Code under section 3.2; and
	* **iv)** requires any subsequent distribution of the Program by any party to be under a license that satisfies the requirements of this section 3.

**3.2** When the Program is Distributed as Source Code:

* **a)** it must be made available under this Agreement, or if the Program **(i)** is combined with other material in a separate file or files made available under a Secondary License, and **(ii)** the initial Contributor attached to the Source Code the notice described in Exhibit A of this Agreement, then the Program may be made available under the terms of such Secondary Licenses, and
* **b)** a copy of this Agreement must be included with each copy of the Program.

**3.3** Contributors may not remove or alter any copyright, patent, trademark, attribution notices, disclaimers of warranty, or limitations of liability (“notices”) contained within the Program from any copy of the Program which they Distribute, provided that Contributors may add their own appropriate notices.

### 4. Commercial Distribution

Commercial distributors of software may accept certain responsibilities with respect to end users, business partners and the like. While this license is intended to facilitate the commercial use of the Program, the Contributor who includes the Program in a commercial product offering should do so in a manner which does not create potential liability for other Contributors. Therefore, if a Contributor includes the Program in a commercial product offering, such Contributor (“Commercial Contributor”) hereby agrees to defend and indemnify every other Contributor (“Indemnified Contributor”) against any losses, damages and costs (collectively “Losses”) arising from claims, lawsuits and other legal actions brought by a third party against the Indemnified Contributor to the extent caused by the acts or omissions of such Commercial Contributor in connection with its distribution of the Program in a commercial product offering. The obligations in this section do not apply to any claims or Losses relating to any actual or alleged intellectual property infringement. In order to qualify, an Indemnified Contributor must: **a)** promptly notify the Commercial Contributor in writing of such claim, and **b)** allow the Commercial Contributor to control, and cooperate with the Commercial Contributor in, the defense and any related settlement negotiations. The Indemnified Contributor may participate in any such claim at its own expense.

[Identical text kept once, under "Arbace, Clojure, spec.alpha and core.specs.alpha".]

### 5. No Warranty

EXCEPT AS EXPRESSLY SET FORTH IN THIS AGREEMENT, AND TO THE EXTENT PERMITTED BY APPLICABLE LAW, THE PROGRAM IS PROVIDED ON AN “AS IS” BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED INCLUDING, WITHOUT LIMITATION, ANY WARRANTIES OR CONDITIONS OF TITLE, NON-INFRINGEMENT, MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE. Each Recipient is solely responsible for determining the appropriateness of using and distributing the Program and assumes all risks associated with its exercise of rights under this Agreement, including but not limited to the risks and costs of program errors, compliance with applicable laws, damage to or loss of data, programs or equipment, and unavailability or interruption of operations.

### 6. Disclaimer of Liability

EXCEPT AS EXPRESSLY SET FORTH IN THIS AGREEMENT, AND TO THE EXTENT PERMITTED BY APPLICABLE LAW, NEITHER RECIPIENT NOR ANY CONTRIBUTORS SHALL HAVE ANY LIABILITY FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING WITHOUT LIMITATION LOST PROFITS), HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OR DISTRIBUTION OF THE PROGRAM OR THE EXERCISE OF ANY RIGHTS GRANTED HEREUNDER, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.

### 7. General

[Identical text kept once, under "Arbace, Clojure, spec.alpha and core.specs.alpha".]

Everyone is permitted to copy and distribute copies of this Agreement, but in order to avoid inconsistency the Agreement is copyrighted and may only be modified in the following manner. The Agreement Steward reserves the right to publish new versions (including revisions) of this Agreement from time to time. No one other than the Agreement Steward has the right to modify this Agreement. The Eclipse Foundation is the initial Agreement Steward. The Eclipse Foundation may assign the responsibility to serve as the Agreement Steward to a suitable separate entity. Each new version of the Agreement will be given a distinguishing version number. The Program (including Contributions) may always be Distributed subject to the version of the Agreement under which it was received. In addition, after a new version of the Agreement is published, Contributor may elect to Distribute the Program (including its Contributions) under the new version.

Except as expressly stated in Sections 2(a) and 2(b) above, Recipient receives no rights or licenses to the intellectual property of any Contributor under this Agreement, whether expressly, by implication, estoppel or otherwise. All rights in the Program not expressly granted under this Agreement are reserved. Nothing in this Agreement is intended to be enforceable by any entity that is not a Contributor or Recipient. No third-party beneficiary rights are created under this Agreement.

#### Exhibit A - Form of Secondary Licenses Notice

> “This Source Code may also be made available under the following Secondary Licenses when the conditions for such availability set forth in the Eclipse Public License, v. 2.0 are satisfied: {name license(s), version(s), and exceptions or additional permissions here}.”

Simply including a copy of this Agreement, including this Exhibit A is not sufficient to license the Source Code under Secondary Licenses.

[Identical text kept once, under "Mozilla NSS's root certificates".]

You may add additional accurate notices of copyright ownership.

```

## Hamcrest: BSD License
```
BSD License

Copyright (c) 2000-2006, www.hamcrest.org
All rights reserved.

[Identical text kept once, under "Go".]

Redistributions of source code must retain the above copyright notice, this list of
conditions and the following disclaimer. Redistributions in binary form must reproduce
the above copyright notice, this list of conditions and the following disclaimer in
the documentation and/or other materials provided with the distribution.

Neither the name of Hamcrest nor the names of its contributors may be used to endorse
or promote products derived from this software without specific prior written
permission.

[Identical text kept once, under "ASM".]
```

## The JDK catalog's W3C files: the W3C notices
The W3C files of java.xml's built-in catalog in `jdk/data/jdk/xml/internal/jdkcatalog/w3c/` (java-ffm-1127; the resource
data's item above), copied from https://github.com/openjdk/jdk26u at `baf63fb` (`src/java.xml/share/classes/jdk/xml/internal/
jdkcatalog/w3c/`), unchanged. Their notices, as jdk26u's `src/java.xml/share/legal/` gives them, follow file by file.

### `schema10part1.md`

```

## XML Schema Part 1: Structures Second Edition
### W3C Software and Document license
<pre>
Software and Document license - 2023 version

Copied from:  https://www.w3.org/copyright/software-license-2023

License

By obtaining and/or copying this work, you (the licensee) agree that you have
read, understood, and will comply with the following terms and conditions.

Permission to copy, modify, and distribute this work, with or without modification,
for any purpose and without fee or royalty is hereby granted, provided that you
include the following on ALL copies of the work or portions thereof, including
modifications:

    The full text of this NOTICE in a location viewable to users of the
    redistributed or derivative work.
    Any pre-existing intellectual property disclaimers, notices, or terms and
    conditions. If none exist, the W3C software and document short notice should
    be included.
    Notice of any changes or modifications, through a copyright statement on the
    new code or document such as "This software or document includes material
    copied from or derived from [title and URI of the W3C document]. Copyright ©
    [$year-of-document] World Wide Web Consortium.
    https://www.w3.org/copyright/software-license-2023/"

Disclaimers

THIS WORK IS PROVIDED "AS IS," AND COPYRIGHT HOLDERS MAKE NO REPRESENTATIONS OR
WARRANTIES, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO, WARRANTIES OF
MERCHANTABILITY OR FITNESS FOR ANY PARTICULAR PURPOSE OR THAT THE USE OF THE
SOFTWARE OR DOCUMENT WILL NOT INFRINGE ANY THIRD PARTY PATENTS, COPYRIGHTS,
TRADEMARKS OR OTHER RIGHTS.

COPYRIGHT HOLDERS WILL NOT BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL OR
CONSEQUENTIAL DAMAGES ARISING OUT OF ANY USE OF THE SOFTWARE OR DOCUMENT.

The name and trademarks of copyright holders may NOT be used in advertising or
publicity pertaining to the work without specific, written prior permission.
Title to copyright in this work will at all times remain with copyright holders.

------

Copyright © 2004 W3C® (MIT, ERCIM, Keio), All Rights Reserved. W3C liability,
trademark and document use rules apply.

</pre>
```

### `schema10part2.md`

```

## XML Schema Part 2: Datatypes Second Edition
### W3C Software and Document license
<pre>
Software and Document license - 2023 version

Copied from:  https://www.w3.org/copyright/software-license-2023

License

[Identical text kept once, under "XML Schema Part 1".]

Disclaimers

[Identical text kept once, under "XML Schema Part 1".]

------

Copyright © 2004 W3C® (MIT, ERCIM, Keio), All Rights Reserved. W3C liability,
trademark and document use rules apply.

</pre>
```

### `xhtml10.md`

```

## XHTML™ 1.0 The Extensible HyperText Markup Language
### W3C Software Notice and License
<pre>
W3C(R) SOFTWARE NOTICE AND LICENSE

Copyright (c) 1994-2002 World Wide Web Consortium, (Massachusetts
Institute of Technology, Institut National de Recherche en
Informatique et en Automatique, Keio University). All Rights
Reserved. http://www.w3.org/Consortium/Legal/

This W3C work (including software, documents, or other related items)
is being provided by the copyright holders under the following
license. By obtaining, using and/or copying this work, you (the
licensee) agree that you have read, understood, and will comply with
the following terms and conditions:

Permission to use, copy, modify, and distribute this software and its
documentation, with or without modification, for any purpose and
without fee or royalty is hereby granted, provided that you include
the following on ALL copies of the software and documentation or
portions thereof, including modifications, that you make:

    The full text of this NOTICE in a location viewable to users of
    the redistributed or derivative work.

    Any pre-existing intellectual property disclaimers, notices, or
    terms and conditions. If none exist, a short notice of the following
    form (hypertext is preferred, text is permitted) should be used within
    the body of any redistributed or derivative code: "Copyright (C)
    [$date-of-software] World Wide Web Consortium, (Massachusetts
    Institute of Technology, Institut National de Recherche en
    Informatique et en Automatique, Keio University). All Rights
    Reserved. http://www.w3.org/Consortium/Legal/"

    Notice of any changes or modifications to the W3C files, including
    the date changes were made. (We recommend you provide URIs to the
    location from which the code is derived.)

THIS SOFTWARE AND DOCUMENTATION IS PROVIDED "AS IS," AND COPYRIGHT
HOLDERS MAKE NO REPRESENTATIONS OR WARRANTIES, EXPRESS OR IMPLIED,
INCLUDING BUT NOT LIMITED TO, WARRANTIES OF MERCHANTABILITY OR FITNESS
FOR ANY PARTICULAR PURPOSE OR THAT THE USE OF THE SOFTWARE OR
DOCUMENTATION WILL NOT INFRINGE ANY THIRD PARTY PATENTS, COPYRIGHTS,
TRADEMARKS OR OTHER RIGHTS.

COPYRIGHT HOLDERS WILL NOT BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL
OR CONSEQUENTIAL DAMAGES ARISING OUT OF ANY USE OF THE SOFTWARE OR
DOCUMENTATION.

The name and trademarks of copyright holders may NOT be used in
advertising or publicity pertaining to the software without specific,
written prior permission. Title to copyright in this software and any
associated documentation will at all times remain with copyright
holders.

</pre>
```

### `xhtml10schema.md`

```

## XHTML™ 1.0 in XML Schema
### W3C® Intellectual Rights Notice and Legal Disclaimers
<pre>
Copyright © 1994-2002 W3C ® (Massachusetts Institute of Technology,
Institut National de Recherche en Informatique et en Automatique, Keio University),
All Rights Reserved.

World Wide Web Consortium (W3C®) web site pages may contain other proprietary
notices and copyright information, the terms of which must be observed and
followed. Specific notices do exist for W3C documents and software. Also, there
are specific usage policies associated with some of the W3C Icons. Please see
our Intellectual Rights FAQ for common questions about using materials from our site.

Notice and Disclaimers

1. Unless otherwise noted, all materials contained in this Site are copyrighted
and may not be used except as provided in these terms and conditions or in the
copyright notice (documents and software) or other proprietary notice provided
with the relevant materials.

2. The materials contained in the Site may be downloaded or copied provided that
ALL copies retain the copyright and any other proprietary notices contained on
the materials. No material may be modified, edited or taken out of context such
that its use creates a false or misleading statement or impression as to the
positions, statements or actions of W3C.

3. The name and trademarks of copyright holders may NOT be used in advertising
or publicity pertaining to the Web site, its content, specifications, or
software without specific, written prior permission. Title to copyright in
Web site documents will at all times remain with copyright holders. Use of W3C
trademarks and service marks is covered by the W3C Trademark and Servicemark
License.

4. Caches of W3C materials should comply with the "maximum time to live"
information provided with the materials. After such materials have expired
they should not be served from caches without first validating the contents
of the W3C Site. Organizations that want to mirror W3C content must abide by
the W3C Mirroring Policy.

W3C®Trademarks and Generic Terms
Trademarks owned by W3C host institutions on behalf of W3C and generic terms
used by the W3C

5. The trademarks, logos, and service marks (collectively the "Trademarks")
displayed on the Site are registered and unregistered Trademarks of the
Massachusetts Institute of Technology (MIT), Institut National de Recherche
en Informatique et en Automatique (INRIA), or Keio University (Keio). All use
of the W3C Trademarks is governed by the W3C Trademark and Servicemark License.
No additional rights are granted by implication, estoppel, or otherwise. Terms
which claimed as generic are not governed by any W3C license and are used as
common descriptors by the W3C.

The following is a list of W3C terms claimed as a trademark or generic term
by MIT, INRIA, and/or Keio on behalf of the W3C:

    W3C®, World Wide Web Consortium  (registered in numerous countries)
    Amaya™, a Web Browser
    CSS™, Cascading Style Sheets Specification
    DOM™, Document Object Model
    HTML (generic), HyperText Markup Language
    HTTP (generic), Hypertext Transfer Protocol
    MathML™, Mathematical Markup Language
    Metadata (generic)
    P3P™, Platform for Privacy Preferences Project
    PICS™, Platform for Internet Content Selection
    RDF (generic), Resource Description Framework
    SMIL™, Synchronized Multimedia Integration Language
    SVG™, Scalable Vector Graphics
    WAI™, Web Accessibility Initiative
    XENC (generic), XML Encryption
    XHTML™, The Extensible HyperText Markup Language
    XML (generic), Extensible Markup Language
    XSL™,  Extensible Stylesheet Language

    ACSS™, Aural Cascading Style Sheets
    DSig™, Digital Signature Initiative
    JEPI™, Joint Electronic Payment Initiative
    Jigsaw™
    PICSRules™
    WebFonts™

The absence of a product or service name or logo from this list does not
constitute a waiver of MIT's, INRIA's, or Keio's trademark or other intellectual
rights concerning that name or logo.

Any questions concerning the use, status, or standing of W3C trademarks should
be directed to: site-policy@w3.org or to W3C (c/o Joseph Reagle), Laboratory
for Computer Science NE43-358, Massachusetts Institute of Technology, 200
Technology Square, Cambridge, MA 02139.

Non-W3C Trademarks; Member Trademarks

The trademarks, logos, and service marks not owned on behalf of the W3C and
that are displayed on the Site are the registered and unregistered marks of
their respective owners. No rights are granted by the W3C to use such marks,
whether by implication, estoppel, or otherwise.

"METADATA" is a trademark of the Metadata Company. W3C uses the term "metadata"
in a descriptive sense, meaning "data about data". W3C is not in any way
affiliated with the Metadata Company.
Legal Disclaimers

6. W3C has not reviewed any or all of the web sites linked to this Site and is
not responsible for the content of any off-site pages or any other web sites
linked to this Site. Please understand that any non-W3C web site is independent
from W3C, and W3C has no control over the content on that web site.
In addition, a link to a non-W3C web site does not mean that W3C endorses or
accepts any responsibility for the content, or the use, of such site. It is
the user's responsibility to take precautions to ensure that whatever is
selected is free of such items as viruses, worms, Trojan horses and other
items of a destructive nature.

7. Information W3C publishes on its Site may contain references or cross
references to W3C specifications, projects, programs and services that are
not announced or available in your country. Such references do not imply that
W3C intends to announce such specifications, projects, programs or services
in your country.

8. Information on this Site may contain technical inaccuracies or typographical
errors. Information may be changed or updated without notice. W3C may make
improvements and/or changes in the materials contained in or described on this
site at any time without notice. W3C may also make changes in these Terms and
Conditions without notice. User is bound by such revisions and should therefore
periodically visit this page to review the then current Terms and Conditions.

9. Limitation on Warranties.

ALL MATERIALS ON THE W3C SITE ARE PROVIDED "AS IS." W3C, MIT, INRIA, AND KEIO
MAKE NO REPRESENTATIONS OR WARRANTIES, EXPRESS OR IMPLIED, INCLUDING, BUT NOT
LIMITED TO, WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE,
TITLE OR NON-INFRINGEMENT. AS TO DOCUMENTS AND GRAPHICS PUBLISHED ON THIS SITE,
W3C, MIT, INRIA, AND KEIO MAKE NO REPRESENTATION OR WARRANTY THAT THE CONTENTS
OF SUCH DOCUMENT OR GRAPHICS ARE FREE FROM ERROR OR SUITABLE FOR ANY PURPOSE;
NOR THAT IMPLEMENTATION OF SUCH CONTENTS WILL NOT INFRINGE ANY THIRD PARTY
PATENTS, COPYRIGHTS, TRADEMARKS OR OTHER RIGHTS.

Please note that some jurisdictions may not allow the exclusion of implied
 warranties, so some of the above exclusions may not apply to you.

10. Limitation on Liability.

IN NO EVENT WILL W3C, MIT, INRIA, AND KEIO BE LIABLE TO ANY PARTY FOR ANY
DIRECT, INDIRECT, SPECIAL OR CONSEQUENTIAL DAMAGES FOR ANY USE OF THIS SITE,
OR ON ANY OTHER HYPERLINKED WEB SITE, INCLUDING, WITHOUT LIMITATION, ANY LOST
PROFITS, BUSINESS INTERRUPTION, LOSS OF PROGRAMS OR OTHER DATA ON YOUR
INFORMATION HANDLING SYSTEM OR OTHERWISE, EVEN IF W3C, MIT, INRIA, OR KEIO
IS EXPRESSLY ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.

</pre>
```

### `xhtml11.md`

```

## XHTML™ 1.1 - Module-based XHTML - Second Edition
### W3C Document license
<pre>
From: https://www.w3.org/copyright/document-license-2023

Copied 10/15/2024

License

By using and/or copying this document, or the W3C document from which this
statement is linked, you (the licensee) agree that you have read, understood,
and will comply with the following terms and conditions:

Permission to copy, and distribute the contents of this document, or the W3C
document from which this statement is linked, in any medium for any purpose
and without fee or royalty is hereby granted, provided that you include the
following on ALL copies of the document, or portions thereof, that you use:

    A link or URL to the original W3C document.
    The pre-existing copyright notice of the original author, or if it doesn't
    exist, a notice (hypertext is preferred, but a textual representation is
    permitted) of the form: "Copyright © [$date-of-document] World Wide Web
    Consortium. https://www.w3.org/copyright/document-license-2023/"
    If it exists, the STATUS of the W3C document.

When space permits, inclusion of the full text of this NOTICE should be provided.
We request that authorship attribution be provided in any software, documents,
or other items or products that you create pursuant to the implementation of the
contents of this document, or any portion thereof.

No right to create modifications or derivatives of W3C documents is granted
pursuant to this license, except as follows: To facilitate implementation of
the technical specifications set forth in this document, anyone may prepare
and distribute derivative works and portions of this document in software,
in supporting materials accompanying software, and in documentation of software,
PROVIDED that all such works include the notice below. HOWEVER, the publication
of derivative works of this document for use as a technical specification is
expressly prohibited.

In addition, "Code Components" —Web IDL in sections clearly marked as Web IDL;
and W3C-defined markup (HTML, CSS, etc.) and computer programming language code
clearly marked as code examples— are licensed under the W3C Software License.

The notice is:

"Copyright © 2023 W3C®. This software or document includes material copied from
or derived from [title and URI of the W3C document]."

Disclaimers

THIS DOCUMENT IS PROVIDED "AS IS," AND COPYRIGHT HOLDERS MAKE NO REPRESENTATIONS
OR WARRANTIES, EXPRESS OR IMPLIED, INCLUDING, BUT NOT LIMITED TO, WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, NON-INFRINGEMENT, OR TITLE;
THAT THE CONTENTS OF THE DOCUMENT ARE SUITABLE FOR ANY PURPOSE; NOR THAT THE
IMPLEMENTATION OF SUCH CONTENTS WILL NOT INFRINGE ANY THIRD PARTY PATENTS,
COPYRIGHTS, TRADEMARKS OR OTHER RIGHTS.

COPYRIGHT HOLDERS WILL NOT BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL OR
CONSEQUENTIAL DAMAGES ARISING OUT OF ANY USE OF THE DOCUMENT OR THE PERFORMANCE
OR IMPLEMENTATION OF THE CONTENTS THEREOF.

The name and trademarks of copyright holders may NOT be used in advertising or
publicity pertaining to this document or its contents without specific, written
prior permission. Title to copyright in this document will at all times remain
with copyright holders.

</pre>
```

### `xhtml11schema.md`

```

## XHTML 1.1 XML Schema Definition
### W3C® SOFTWARE NOTICE AND LICENSE
<pre>
http://www.w3.org/Consortium/Legal/copyright-software-19980720

W3C® SOFTWARE NOTICE AND LICENSE

Copyright © 1994-2002 World Wide Web Consortium, (Massachusetts Institute of
Technology, Institut National de Recherche en Informatique et en Automatique,
Keio University). All Rights Reserved. http://www.w3.org/Consortium/Legal/

This W3C work (including software, documents, or other related items) is
being provided by the copyright holders under the following license. By
obtaining, using and/or copying this work, you (the licensee) agree that you
have read, understood, and will comply with the following terms and conditions:
Permission to use, copy, modify, and distribute this software and its
documentation, with or without modification,  for any purpose and without fee
or royalty is hereby granted, provided that you include the following on ALL
copies of the software and documentation or portions thereof, including
modifications, that you make:

1.      The full text of this NOTICE in a location viewable to users of the
redistributed or derivative work.

2.      Any pre-existing intellectual property disclaimers, notices, or terms
and conditions. If none exist, a short notice of the following form (hypertext
is preferred, text is permitted) should be used within the body of any
redistributed or derivative code: "Copyright © [$date-of-software] World Wide
Web Consortium, (Massachusetts Institute of Technology, Institut National de
Recherche en Informatique et en Automatique, Keio University). All Rights
Reserved. http://www.w3.org/Consortium/Legal/"

3.      Notice of any changes or modifications to the W3C files, including the
date changes were made. (We recommend you provide URIs to the location from
which the code is derived.)

THIS SOFTWARE AND DOCUMENTATION IS PROVIDED "AS IS," AND COPYRIGHT HOLDERS MAKE
NO REPRESENTATIONS OR WARRANTIES, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED
TO, WARRANTIES OF MERCHANTABILITY OR FITNESS FOR ANY PARTICULAR PURPOSE OR THAT
THE USE OF THE SOFTWARE OR DOCUMENTATION WILL NOT INFRINGE ANY THIRD PARTY
PATENTS, COPYRIGHTS, TRADEMARKS OR OTHER RIGHTS.
COPYRIGHT HOLDERS WILL NOT BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL OR
CONSEQUENTIAL DAMAGES ARISING OUT OF ANY USE OF THE SOFTWARE OR DOCUMENTATION.

[Identical text kept once, under "XHTML™ 1.0 The Extensible HyperText Markup Language".]

The formulation of W3C's notice and license became active on August 14 1998 so
as to improve compatibility with GPL. This version ensures that W3C software
licensing terms are no more restrictive than GPL and consequently W3C software
may be distributed in GPL packages. See the older formulation for the policy
prior to this date. Please see our Copyright FAQ for common questions about
using materials from our site, including specific terms and conditions for
packages like libwww, Amaya, and Jigsaw. Other questions about this notice can
be directed to site-policy@w3.org.

</pre>
```

### `xmlspec.md`

```

## XML DTD for W3C specifications
### W3C Software Notice and License
<pre>
W3C(R) SOFTWARE NOTICE AND LICENSE

[Identical text kept once, under "XHTML™ 1.0 The Extensible HyperText Markup Language".]

    The full text of this NOTICE in a location viewable to users of
    the redistributed or derivative work.

[Identical text kept once, under "XHTML™ 1.0 The Extensible HyperText Markup Language".]

----------

COPYRIGHT:

  Copyright (C) 2000, 2001, 2002, 2003 Sun Microsystems, Inc. All Rights Reserved.

</pre>
```

### `xmlxsd.md`

```

## The "xml:" Namespace
### W3C Software and Document license
<pre>
From: https://www.w3.org/copyright/software-license-2023/
Copied on 2024/10/15

License

[Identical text kept once, under "XML Schema Part 1".]

Disclaimers

[Identical text kept once, under "XML Schema Part 1".]

The name and trademarks of copyright holders may NOT be used in advertising or
publicity pertaining to the work without specific, written prior permission.
Title to copyright in this work will at all times remain with copyright holders.
</pre>
```

## RV7's torture packs (test/asm/rv64i/packs/): riscv64 assembly of gcc's torture programs, musl and compiler-rt's builtins
`test/asm/rv64i/packs/PRODUCER-torture-O0.tar.xz` and `-O2.tar.xz` hold riscv64 assembly that clang 23 and riscv-none-elf-gcc 16.2.0
made (`bin/rv64i-torture make`, by hand; doc/asm/RISCV64-SURVEY.md, "As built: RV7, the torture packs") from the programs of gcc 9.1.0's
`gcc/testsuite/gcc.c-torture/execute/`, its `ieee/` and `builtins/` (as packaged by modernc.org/ccorpus2 v1.6.0, `test/c/corpora.edn`'s
`:torture-execute`), distributed under the GNU General Public License version 3 or later: its text is in the section "gcc's testsuite
(the IR of gcc.c-torture/execute ...)" above, and these packs are under it as that IR is. `PRODUCER-musl.tar.xz` holds the assembly of musl
1.2.6's C files (and its riscv64 `.s` files and the preprocessed `.S` ones), under the MIT license (the section "musl: MIT License" above),
and `PRODUCER-rtlib.tar.xz` that of llvm-project 23.1.5's `compiler-rt/lib/builtins` for riscv64, under the Apache License 2.0 with LLVM
Exceptions (the section "LLVM (clang)" above; each builtin's source names it in its header). Each pack's manifest names its source pins.

## WebGPU's IDL and WGSL's word lists: the W3C Software and Document License (2023)
The WebGPU specification's source, https://github.com/gpuweb/gpuweb, path `spec/index.bs` (its `<script type=idl>` blocks, with
the file it includes, `spec/sections/copies.bs`, read in its place), at commit `e868a14cc11c83fed872cbae9fefbe1b0a13560a`, tree
`8758266bebd49f9da111cf7c6d5321ea389ce24e` (2026-12-08). The repository's `LICENSE.md` puts its documents under the W3C Software
and Document License (https://www.w3.org/copyright/software-license-2023/) and its software under the GPU for the Web 3-Clause
BSD License; the IDL is part of the specification, a document. Covered here: `go/arbace/js/page/idl/webgpu.ae`, the IDL's text
unchanged as a Go constant, generated by `bin/jsi idl gen` (`bin/lib/jsi/idl.bash`), from which the page world makes its
fakes' table at its start; and `test/js/page-idl-census.edn`, which names the IDL's members the pages reach. The specification
states no year of its own (an Editor's Draft, `Status: w3c/ED`); the year is its commit's.

Notice of derivation: This software or document includes material copied from or derived from WebGPU
(https://www.w3.org/TR/webgpu/), gpuweb/gpuweb spec/index.bs at e868a14cc11c83fed872cbae9fefbe1b0a13560a. Copyright © 2026
World Wide Web Consortium.

The reader of the IDL (`go/arbace/js/page/idl/`'s other files), the conversions (`go/arbace/js/page/conv.ae`) and the world's
own IDL (`go/arbace/js/page/table.ae`, written from the DOM and HTML standards) are Arbace's own.

WGSL's keyword and reserved-word lists: the WebGPU Shading Language specification's source, the same repository at the same
commit and tree, path `wgsl/index.bs` (its keyword summary and its reserved words), taken as data into
`go/arbace/js/wgsl/lex.ae` (the lexer's `keywords` and `reserved`; its header names their origin). The specification states
no year of its own either (an Editor's Draft, `Status: w3c/ED`); by the same rule as the IDL's, the year is its commit's.

Notice of derivation: This software or document includes material copied from or derived from WebGPU Shading Language,
https://www.w3.org/TR/WGSL/. Copyright © 2026 World Wide Web Consortium.

The rest of WGSL's front end (`go/arbace/js/wgsl/`, written from the specification) and its forms and printer
(`arbace/repr/js/wgsl.ae`) are Arbace's own.

The license, as the repository's `LICENSE.md` gives it:

```
W3C Software and Document License

[Identical text kept once, under "XML Schema Part 1".]

The name and trademarks of copyright holders may NOT be used in advertising or publicity pertaining to the work without specific, written prior permission. Title to copyright in this work will at all times remain with copyright holders.
```

## The JDK's other third-party notices (in jdk26u)
Notices and licenses of third parties in https://github.com/openjdk/jdk26u at `baf63fb`, of the files `jdk/` holds as forms or data and
`overlay/jdk/` as jrt's own, that no section above holds. First the files of `src/MODULE/share/legal/`, as they stand; then the notices that
stand only in the heads of source files, each with its files.

### `unicode.md`
Covers `jdk/data/java/lang/uniName.dat`, the `CharacterData*` forms and the break iterators' data.

```
## The Unicode Standard, Unicode Character Database, Version 17.0.0

### Unicode Character Database


UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright © 1991-2025 Unicode, Inc.

NOTICE TO USER: Carefully read the following legal agreement. BY
DOWNLOADING, INSTALLING, COPYING OR OTHERWISE USING DATA FILES, AND/OR
SOFTWARE, YOU UNEQUIVOCALLY ACCEPT, AND AGREE TO BE BOUND BY, ALL OF THE
TERMS AND CONDITIONS OF THIS AGREEMENT. IF YOU DO NOT AGREE, DO NOT
DOWNLOAD, INSTALL, COPY, DISTRIBUTE OR USE THE DATA FILES OR SOFTWARE.

Permission is hereby granted, free of charge, to any person obtaining a
copy of data files and any associated documentation (the "Data Files") or
software and any associated documentation (the "Software") to deal in the
Data Files or Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, and/or sell
copies of the Data Files or Software, and to permit persons to whom the
Data Files or Software are furnished to do so, provided that either (a)
this copyright and permission notice appear with all copies of the Data
Files or Software, or (b) this copyright and permission notice appear in
associated Documentation.

THE DATA FILES AND SOFTWARE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF
THIRD PARTY RIGHTS.

IN NO EVENT SHALL THE COPYRIGHT HOLDER OR HOLDERS INCLUDED IN THIS NOTICE
BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES,
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THE DATA
FILES OR SOFTWARE.

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder.


------------------

Unicode® Consortium Copyright, Terms of Use, and Licenses

Welcome to the website of Unicode, Inc. (dba The Unicode Consortium)
(“Unicode”). Except as otherwise noted herein, these terms and conditions
(“Terms of Use”) govern your use of the Unicode website and Unicode Products.
Your use of this website and/or Unicode Products constitutes your agreement
to follow and be bound by these Terms of Use. Unicode provides you with
access to and use of this website and Unicode Products subject to your
compliance with these Terms of Use. If you do not agree to these Terms
of Use, you should not access or use this website or Unicode Products.
Unicode reserves the right to make changes to the website, to Unicode
Products, and to these Terms of Use at any time in its sole d iscretion.

    1. Unicode Copyright: Copyright © 1991-Present Unicode, Inc.

    2. Definitions

        a. “Unicode Products” includes the Unicode website and its content,
           Data Files, Software, the Unicode Standard, all other Unicode
           standards, specifications, technical reports, technical notes,
           annexes, code charts, data files, software, publications,
           webinars, videos, course materials, online and in-person events,
           and all other Unicode products and services made available via
           this website or any other channel of distribution, including but
           not limited to Github, Maven, YouTube, and other third-party
           sites where Unicode maintains and provides products, materials,
           and services.

        b. “Unicode Data Files” or "Data Files" include all computer data
           files under the following directories:

            i. https://www.unicode.org/Public/
           ii. https://www.unicode.org/reports/
          iii. https://www.unicode.org/ivd/data/
           iv. https://github.com/unicode-org/

           but exclude any materials present in the above directories that
           are not computer data files, such as PDF code charts and
           Technical Reports.

        c. “Unicode Software” or "Software" includes any source code or
           compiled code in any Unicode Product including but not limited to
           the code included in the following directories:

            i. https://www.unicode.org/Public/PROGRAMS/
           ii. https://www.unicode.org/Public/cldr/
          iii. https://github.com/unicode-org/

    3. Permissions, Licenses, and Restrictions on Use

        a. You are authorized to freely access and use this website and its
           content and all Unicode Products subject to these Terms of Use and
           subject to any restriction, permission, or license specifically
           associated with any specific material or content. No license is
           granted to copy or "mirror" this website. Linking to this website
           is permitted.

        b. Except where otherwise more broadly permitted or licensed:

            1. you may not make copies of or modifications to Unicode
               Products for public distribution, or incorporate Unicode
               Products in whole or in part into any product or publication,
               or otherwise publicly distribute them, without the express
               written permission of Unicode, and

            2. you may not copy or extract fonts or font data from any
               Unicode Products, including but not limited to Unicode Code
               Charts.

        c. All Unicode Data Files and Unicode Software are subject to the
           terms and conditions of the free and open-source Unicode License
           v3, unless otherwise indicated by specific restriction,
           permission, or license identified at the point of release or in
           such software, data file, or other documentation.

        d. You may freely download and make copies of the Unicode® Standard
           Core Specification, Unicode Technical Reports, Unicode Technical
           Notes, Unicode Code Charts, and other portions of this website
           and may annotate and translate such permitted downloads and
           copies, provided that such downloads, copies, annotations, and
           translations are solely for personal or internal business
           purposes and not for public distribution, and further provided
           that any permitted copies and modifications fully reproduce all
           copyright and other legal notices contained in the original.
           Notwithstanding the foregoing, specific versions of the Unicode®
           Standard Core Specification, Unicode Technical Reports, Unicode
           Technical Notes, and Unicode Code Charts, as well as other Unicode
           publications, materials, and portions of this website may be
           subject to broader permissions and/or further reservations of
           rights and restrictions on use found in the title pages, cover
           sheets, front matter, and/or footnotes for each such version,
           report, chart, or other publication or material. Consult each
           version, report, chart, or other publication or material for any
           such permissions and further reservations of rights and
           restrictions on use.

    4. Restricted Rights Legend. Any Unicode Data Files or Software that are
       licensed to the United States of America, its agencies and/or
       instrumentalities under these Terms of Use is commercial technical
       data or commercial computer software developed exclusively at private
       expense as defined in FAR 2.101, or DFARS 252.227-7014, as applicable.
       For Unicode Data Files, use, duplication, or disclosure by the
       Government is subject to restrictions as set forth in DFARS
       202.227-7015 Technical Data, Commercial and Items and these Terms of
       Use. For Unicode Software, in accordance with FAR 12-212 or DFARS
       227-7202, as applicable, use, duplication or disclosure by the
       Government is subject to the restrictions set forth in these Terms
       of Use.

    5. Disclaimer of Warranties & Limitation of Liability

        a. This website and the Unicode Products are provided “AS-IS” without
           charge as a convenience to visitors and users. While Unicode
           attempts to provide accurate, error-free, and timely information,
           there may be technical or factual inaccuracies and typographical
           or other errors in this website and in the Unicode Products.
           Unicode reserves the right to make corrections and changes to the
           website and the Unicode Products at any time without notice.

        b. YOU ASSUME ALL RESPONSIBILITY AND RISK WITH RESPECT TO YOUR USE
           OF THIS WEBSITE AND THE UNICODE PRODUCTS, WHICH ARE PROVIDED "AS
           IS" WITHOUT WARRANTY OF ANY KIND EITHER EXPRESS, IMPLIED, OR
           STATUTORY, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
           ACCURACY, COMPLETENESS, TITLE, MERCHANTABILITY, FITNESS FOR A
           PARTICULAR PURPOSE, OR NON-INFRINGEMENT OF THIRD PARTY RIGHTS.
           UNICODE AND ITS LICENSORS AND CONTRIBUTORS ASSUME NO
           RESPONSIBILITY FOR ERRORS OR OMISSIONS IN THIS WEBSITE AND/OR THE
           UNICODE PRODUCTS. IF YOU ARE DISSATISFIED WITH THIS WEBSITE OR THE
           UNICODE PRODUCTS, YOUR SOLE REMEDY IS TO DISCONTINUE USE OF THE
           WEBSITE AND THE UNICODE PRODUCTS.

        c. IN NO EVENT SHALL UNICODE, ITS MEMBERS, OR ITS LICENSORS OR
           CONTRIBUTORS BE LIABLE FOR ANY CLAIM OR DAMAGES WHATSOEVER OF ANY
           KIND, WHETHER DIRECT, INDIRECT, SPECIAL, INCIDENTAL,
           CONSEQUENTIAL, EXEMPLARY, OR PUNITIVE DAMAGES, WHETHER OR NOT
           UNICODE WAS ADVISED OF THE POSSIBILITY OF SUCH DAMAGE, INCLUDING
           BUT NOT LIMITED TO DAMAGE RESULTING FROM LOSS OF USE, DATA, OR
           PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE, OR OTHER
           TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE,
           INABILITY TO USE, PERFORMANCE, FUNCTIONALITY, MODIFICATION, OR
           DISTRIBUTION OF THIS WEBSITE, THE UNICODE PRODUCTS, OR ANY
           DERIVATIVES THEREOF.

        d. Unicode makes no warranties or representations of any kind
           regarding any non-Unicode sites to which you may be directed or
           hyperlinked from this website. Hyperlinks are included solely for
           your convenience and Unicode makes no warranties or
           representations with regard to the accuracy, availability,
           suitability, or safety of information, products, or services
           provided on such non-Unicode sites.

    6. Intellectual Property Contributions to Unicode. All contributions or
       submissions to Unicode are governed by The Unicode Consortium
       Intellectual Property, Licensing & Technical Contribution Policies.
       If you wish to make any contribution or submission to Unicode, refer
       to the foregoing Policies for further information on how to do so.
       In the absence of a signed contributor license or other agreement with
       Unicode that expressly governs a particular contribution or
       submission, the act of making a contribution or submission of any kind
       to Unicode by any communication channel constitutes a binding legal
       agreement by the contributor or submitter that they:

            a. represent and agree that the contributed matter is not
               proprietary or confidential to the contributor or any third
               party, and

            b. grant to Unicode and to recipients of products distributed by
               Unicode a perpetual, irrevocable, unrestricted, worldwide,
               nonexclusive, no-charge, royalty-free license, without
               obligation for accounting, to reproduce, prepare derivative
               works of, publicly display, publicly perform, distribute,
               make, use, sell, offer to sell, or import that matter for any
               purpose, with the unrestricted right to sublicense those
               rights.

    7. Compliance with Unicode Policies. These Terms of Use hereby
       incorporate by reference the following Unicode Policies. Your use of
       this website and/or Unicode Products and/or your participation in
       Unicode activities constitutes your agreement to these Policies
       which may be modified at any time in Unicode’s sole discretion:

        a. The Unicode Consortium Code of Conduct
        b. The Unicode Consortium Antitrust Policy & Guidelines
        c. The Unicode Consortium Intellectual Property, Licensing &
           Technical Contribution Policies
        d. The Unicode Consortium Name and Trademark Usage Policy
        e. The Unicode Consortium Policy on Handling of Confidential
           Business Data
        f. The Unicode Consortium General Privacy Policy
        g. The Unicode Technical Group Procedures

    8. Trademarks & Logos. The Unicode Word Mark and the Unicode Logo are
       trademarks of Unicode, Inc. “The Unicode Consortium'' and “Unicode,
       Inc.” are trade names of Unicode, Inc. You hereby acknowledge and
       agree to respect Unicode’s exclusive worldwide rights in the Unicode
       Word Mark, the Unicode Logo, and the Unicode trade names. The Unicode
       Consortium Name and Trademark Usage Policy is incorporated herein by
       reference and you agree to abide by its provisions, which may be
       changed from time to time in Unicode’s sole discretion.

    9. Jurisdiction and Venue. This website is operated from, and the
       Unicode Products are made available from, locations in the United
       States of America. Unicode makes no representation that this website
       or Unicode Products are appropriate for use in other locations. If
       you access this website or the Unicode Products from other locations,
       you are responsible for compliance with local laws. These Terms of
       Use, all use of this website and Unicode Products, and any claims and
       damages resulting from use of this website or Unicode Products, are
       governed by the applicable laws of the United States of America and
       the State of California without regard to any principles which would
       apply the laws of different jurisdictions. You agree that any disputes
       regarding this website and the Unicode Products shall be resolved
       solely in the appropriate state and federal courts located in the
       counties of San Francisco, San Mateo, or Santa Clara, California.
       You agree that these courts have personal jurisdiction over you and
       agree to waive any right to transfer the dispute to any other forum.

    10. Severability. If any provision of these Terms of Use is declared
        invalid or unenforceable, the remaining provisions of these Terms of
        Use shall remain in effect.
```
### `dom.md`
Covers the forms of `org.w3c.dom` in `jdk/javac/forms/`.

```
## DOM Level 3 Core Specification v1.0

### W3C Software Notice
Copyright © 2004 World Wide Web Consortium, (Massachusetts Institute of Technology,
European Research Consortium for Informatics and Mathematics, Keio University).
All Rights Reserved.

The DOM bindings are published under the W3C Software Copyright Notice and License.
The software license requires "Notice of any changes or modifications to the W3C
files, including the date changes were made." Consequently, modified versions of
the DOM bindings must document that they do not conform to the W3C standard; in the
case of the IDL definitions, the pragma prefix can no longer be 'w3c.org'; in the
case of the Java language binding, the package names can no longer be in the
'org.w3c' package.

### W3C License

W3C SOFTWARE NOTICE AND LICENSE

http://www.w3.org/Consortium/Legal/2002/copyright-software-20021231

This work (and included software, documentation such as READMEs, or other
related items) is being provided by the copyright holders under the following
license. By obtaining, using and/or copying this work, you (the licensee)
agree that you have read, understood, and will comply with the following terms
and conditions.

Permission to copy, modify, and distribute this software and its
documentation, with or without modification, for any purpose and without fee
or royalty is hereby granted, provided that you include the following on ALL
copies of the software and documentation or portions thereof, including
modifications:

   1.The full text of this NOTICE in a location viewable to users of the
   redistributed or derivative work.

   2.Any pre-existing intellectual property disclaimers, notices, or terms and
   conditions. If none exist, the W3C Software Short Notice should be included
   (hypertext is preferred, text is permitted) within the body of any
   redistributed or derivative code.

   3.Notice of any changes or modifications to the files, including the date
   changes were made. (We recommend you provide URIs to the location from
   which the code is derived.)

THIS SOFTWARE AND DOCUMENTATION IS PROVIDED "AS IS," AND COPYRIGHT HOLDERS
MAKE NO REPRESENTATIONS OR WARRANTIES, EXPRESS OR IMPLIED, INCLUDING BUT NOT
LIMITED TO, WARRANTIES OF MERCHANTABILITY OR FITNESS FOR ANY PARTICULAR
PURPOSE OR THAT THE USE OF THE SOFTWARE OR DOCUMENTATION WILL NOT INFRINGE ANY
THIRD PARTY PATENTS,COPYRIGHTS, TRADEMARKS OR OTHER RIGHTS.

COPYRIGHT HOLDERS WILL NOT BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL
OR CONSEQUENTIAL DAMAGES ARISING OUT OF ANY USE OF THE SOFTWARE OR
DOCUMENTATION.  The name and trademarks of copyright holders may NOT be used
in advertising or publicity pertaining to the software without specific,
written prior permission. Title to copyright in this software and any
associated documentation will at all times remain with copyright holders.

____________________________________

This formulation of W3C's notice and license became active on December 31
2002. This version removes the copyright ownership notice such that this
license can be used with materials other than those owned by the W3C, reflects
that ERCIM is now a host of the W3C, includes references to this specific
dated version of the license, and removes the ambiguous grant of "use".
Otherwise, this version is the same as the previous version and is written so
as to preserve the Free Software Foundation's assessment of GPL compatibility
and OSI's certification under the Open Source Definition. Please see our
Copyright FAQ for common questions about using materials from our site,
including specific terms and conditions for packages like libwww, Amaya, and
Jigsaw. Other questions about this notice can be directed to
site-policy@w3.org.
```
### `jcup.md`
Covers the forms of `java_cup.runtime` in `jdk/javac/forms/`.

```
## CUP Parser Generator for Java v 0.11b

### CUP Parser Generator License


Copyright 1996-2015 by Scott Hudson, Frank Flannery, C. Scott Ananian, Michael Petter

Permission to use, copy, modify, and distribute this software and its
documentation for any purpose and without fee is hereby granted, provided
that the above copyright notice appear in all copies and that both
the copyright notice and this permission notice and warranty disclaimer
appear in supporting documentation, and that the names of the authors or
their employers not be used in advertising or publicity pertaining to
distribution of the software without specific, written prior permission.

The authors and their employers disclaim all warranties with regard to
this software, including all implied warranties of merchantability and
fitness. In no event shall the authors or their employers be liable for
any special, indirect or consequential damages or any damages whatsoever
resulting from loss of use, data or profits, whether in an action of
contract, negligence or other tortious action, arising out of or in
connection with the use or performance of this software.

---

This is an open source license. It is also GPL-Compatible (see entry for
"Standard ML of New Jersey"). The portions of CUP output which are hard-coded
into the CUP source code are (naturally) covered by this same license, as is
the CUP runtime code linked with the generated parser.
```
### `pkcs11wrapper.md`
Covers the forms of `sun.security.pkcs11.wrapper` in `jdk/forms/` and `overlay/jdk/java.base/sun/security/pkcs11/wrapper/`.

```
## IAIK (Institute for Applied Information Processing and Communication) PKCS#11 wrapper files v1

### IAIK License

Copyright (c) 2002 Graz University of Technology. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

1. Redistributions of source code must retain the above copyright notice, this
   list of conditions and the following disclaimer.

2. Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

3. The end-user documentation included with the redistribution, if any, must
   include the following acknowledgment:

   "This product includes software developed by IAIK of Graz University of
    Technology."

   Alternately, this acknowledgment may appear in the software itself, if and
   wherever such third-party acknowledgments normally appear.

4. The names "Graz University of Technology" and "IAIK of Graz University of
   Technology" must not be used to endorse or promote products derived from this
   software without prior written permission.

5. Products derived from this software may not be called "IAIK PKCS Wrapper",
   nor may "IAIK" appear in their name, without prior written permission of
   Graz University of Technology.

THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESSED OR IMPLIED WARRANTIES,
INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
LICENSOR BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY,
OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
POSSIBILITY OF SUCH DAMAGE.
```
### `pkcs11cryptotoken.md`
Covers the constants and structures of the same package.

```
## OASIS PKCS #11 Cryptographic Token Interface v3.1

### OASIS PKCS #11 Cryptographic Token Interface License

Copyright © OASIS Open 2023. All Rights Reserved.

All capitalized terms in the following text have the meanings
assigned to them in the OASIS Intellectual Property Rights Policy (the
"OASIS IPR Policy"). The full Policy may be found at the OASIS website:
[https://www.oasis-open.org/policies-guidelines/ipr/].

This document and translations of it may be copied and furnished to
others, and derivative works that comment on or otherwise explain it or
assist in its implementation may be prepared, copied, published, and
distributed, in whole or in part, without restriction of any kind,
provided that the above copyright notice and this section are included
on all such copies and derivative works. However, this document itself
may not be modified in any way, including by removing the copyright
notice or references to OASIS, except as needed for the purpose of
developing any document or deliverable produced by an OASIS Technical
Committee (in which case the rules applicable to copyrights, as set
forth in the OASIS IPR Policy, must be followed) or as required to
translate it into languages other than English.

The limited permissions granted above are perpetual and will not be
revoked by OASIS or its successors or assigns.

This document and the information contained herein is provided on an
"AS IS" basis and OASIS DISCLAIMS ALL WARRANTIES, EXPRESS OR IMPLIED,
INCLUDING BUT NOT LIMITED TO ANY WARRANTY THAT THE USE OF THE
INFORMATION HEREIN WILL NOT INFRINGE ANY OWNERSHIP RIGHTS OR ANY IMPLIED
WARRANTIES OF MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE. OASIS
AND ITS MEMBERS WILL NOT BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL OR
CONSEQUENTIAL DAMAGES ARISING OUT OF ANY USE OF THIS DOCUMENT OR ANY
PART THEREOF.

As stated in the OASIS IPR Policy, the following three paragraphs in
brackets apply to OASIS Standards Final Deliverable documents (Committee
Specifications, OASIS Standards, or Approved Errata).

[OASIS requests that any OASIS Party or any other party that
believes it has patent claims that would necessarily be infringed by
implementations of this OASIS Standards Final Deliverable, to notify
OASIS TC Administrator and provide an indication of its willingness to
grant patent licenses to such patent claims in a manner consistent with
the IPR Mode of the OASIS Technical Committee that produced this
deliverable.]

[OASIS invites any party to contact the OASIS TC Administrator if it
is aware of a claim of ownership of any patent claims that would
necessarily be infringed by implementations of this OASIS Standards
Final Deliverable by a patent holder that is not willing to provide a
license to such patent claims in a manner consistent with the IPR Mode
of the OASIS Technical Committee that produced this OASIS Standards
Final Deliverable. OASIS may include such claims on its website, but
disclaims any obligation to do so.]

[OASIS takes no position regarding the validity or scope of any
intellectual property or other rights that might be claimed to pertain
to the implementation or use of the technology described in this OASIS
Standards Final Deliverable or the extent to which any license under
such rights might or might not be available; neither does it represent
that it has made any effort to identify any such rights. Information on
OASIS' procedures with respect to rights in any document or deliverable
produced by an OASIS Technical Committee can be found on the OASIS
website. Copies of claims of rights made available for publication and
any assurances of licenses to be made available, or the result of an
attempt made to obtain a general license or permission for the use of
such proprietary rights by implementers or users of this OASIS Standards
Final Deliverable, can be obtained from the OASIS TC Administrator.
OASIS makes no representation that any information or list of
intellectual property rights will at any time be complete, or that any
claims in such list are, in fact, Essential Claims.]
```

### The notices of Apache Xalan, Xerces and BCEL (`xalan.md`, `xerces.md`, `bcel.md`)
Covers the forms of `com.sun.org.apache` in `jdk/forms/` and `jdk/javac/forms/` and its data in `jdk/data/`. Their license is the Apache License 2.0
(text above, "Murmur3 (Guava)"); so is Apache Santuario's (`santuario.md`, which has no notice of its own).

```
Apache Xalan v2.7.3


    ======================================================================================
    ==  NOTICE file corresponding to the section 4d of the Apache License, Version 2.0, ==
    ==  in this case for the Apache Xalan distribution.                                 ==
    ======================================================================================

   This product includes software developed by
   The Apache Software Foundation (http://www.apache.org/).

   Specifically, we only include the XSLTC portion of the source from the Xalan distribution.
   The Xalan project has two processors: an interpretive one (Xalan Interpretive) and a
   compiled one (The XSLT Compiler (XSLTC)). We *only* use the XSLTC part of Xalan; We use
   the source from the packages that are part of the XSLTC sources.

   Portions of this software was originally based on the following:

     - software copyright (c) 1999-2002, Lotus Development Corporation., http://www.lotus.com.
     - software copyright (c) 2001-2002, Sun Microsystems., http://www.sun.com.
     - software copyright (c) 2003, IBM Corporation., http://www.ibm.com.
     - voluntary contributions made by Ovidiu Predescu (ovidiu@cup.hp.com) on behalf of the
       Apache Software Foundation and was originally developed at Hewlett Packard Company.
```
```
Apache Xerces v2.12.2

    =========================================================================
    == NOTICE file corresponding to section 4(d) of the Apache License,    ==
    == Version 2.0, in this case for the Apache Xerces Java distribution.  ==
    =========================================================================

    Apache Xerces Java
    Copyright 1999-2022 The Apache Software Foundation

    This product includes software developed at
    The Apache Software Foundation (http://www.apache.org/).

    Portions of this software were originally based on the following:
    - software copyright (c) 1999, IBM Corporation., http://www.ibm.com.
    - software copyright (c) 1999, Sun Microsystems., http://www.sun.com.
    - voluntary contributions made by Paul Eng on behalf of the
    Apache Software Foundation that were originally developed at iClick, Inc.,
    software copyright (c) 1999.
```
```
Apache Commons Byte Code Engineering Library (BCEL) Version 6.10.0


    Apache Commons BCEL
    Copyright 2004-2022 The Apache Software Foundation

    This product includes software developed at
    The Apache Software Foundation (https://www.apache.org/).
```

### JSR-310 (`java.time`): BSD 3-Clause License
Covers (the years differ by file):

- `make/jdk/src/classes/build/tools/tzdb/`: TzdbZoneRulesCompiler, TzdbZoneRulesProvider
- `src/java.base/share/classes/java/time/`: Clock, DateTimeException, DayOfWeek, Duration, Instant, LocalDate, LocalDateTime, LocalTime, Month, MonthDay, OffsetDateTime, OffsetTime, Period, Ser, Year, YearMonth, ZoneId, ZoneOffset, ZoneRegion, ZonedDateTime
- `src/java.base/share/classes/java/time/chrono/`: AbstractChronology, ChronoLocalDate, ChronoLocalDateImpl, ChronoLocalDateTime, ChronoLocalDateTimeImpl, ChronoPeriod, ChronoPeriodImpl, ChronoZonedDateTime, ChronoZonedDateTimeImpl, Chronology, Era, HijrahChronology, HijrahDate, HijrahEra, IsoChronology, IsoEra, JapaneseChronology, JapaneseDate, JapaneseEra, MinguoChronology, MinguoDate, MinguoEra, Ser, ThaiBuddhistChronology, ThaiBuddhistDate, ThaiBuddhistEra
- `src/java.base/share/classes/java/time/format/`: DateTimeFormatter, DateTimeFormatterBuilder, DateTimeParseContext, DateTimeParseException, DateTimePrintContext, DateTimeTextProvider, DecimalStyle, FormatStyle, Parsed, ResolverStyle, SignStyle, TextStyle
- `src/java.base/share/classes/java/time/temporal/`: ChronoField, ChronoUnit, IsoFields, JulianFields, Temporal, TemporalAccessor, TemporalAdjuster, TemporalAdjusters, TemporalAmount, TemporalField, TemporalQueries, TemporalQuery, TemporalUnit, UnsupportedTemporalTypeException, ValueRange, WeekFields
- `src/java.base/share/classes/java/time/zone/`: Ser, TzdbZoneRulesProvider, ZoneOffsetTransition, ZoneOffsetTransitionRule, ZoneRules, ZoneRulesException, ZoneRulesProvider

```
Copyright (c) 2007-2012, Stephen Colebourne & Michael Nascimento Santos

All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

 * Redistributions of source code must retain the above copyright notice,
   this list of conditions and the following disclaimer.

 * Redistributions in binary form must reproduce the above copyright notice,
   this list of conditions and the following disclaimer in the documentation
   and/or other materials provided with the distribution.

 * Neither the name of JSR-310 nor the names of its contributors
   may be used to endorse or promote products derived from this software
   without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### FundsXpress
Covers:

- `src/java.security.jgss/share/classes/sun/security/krb5/internal/crypto/dk/`: DkCrypto

```
Copyright (C) 1998 by the FundsXpress, INC.

All rights reserved.

Export of this software from the United States of America may require
a specific license from the United States Government.  It is the
responsibility of any person or organization contemplating export to
obtain such a license before exporting.

WITHIN THAT CONSTRAINT, permission to use, copy, modify, and
distribute this software and its documentation for any purpose and
without fee is hereby granted, provided that the above copyright
notice appear in all copies and that both that copyright notice and
this permission notice appear in supporting documentation, and that
the name of FundsXpress. not be used in advertising or publicity pertaining
to distribution of the software without specific, written prior
permission.  FundsXpress makes no representations about the suitability of
this software for any purpose.  It is provided "as is" without express
or implied warranty.

THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
WARRANTIES OF MERCHANTIBILITY AND FITNESS FOR A PARTICULAR PURPOSE.
```

### Taligent and IBM
Covers (the years differ by file; some name only IBM, some have the two copyright lines alone):

- `make/jdk/src/classes/build/tools/generatebreakiteratordata/`: CharSet
- `src/java.base/share/classes/java/text/`: Bidi, BreakIterator, CharacterIterator, ChoiceFormat, CollationElementIterator, CollationKey, Collator, DateFormat, DateFormatSymbols, DecimalFormat, DecimalFormatSymbols, DigitList, EntryPair, FieldPosition, Format, MergeCollation, MessageFormat, Normalizer, NumberFormat, ParseException, ParsePosition, PatternEntry, RBCollationTables, RBTableBuilder, RuleBasedCollationKey, RuleBasedCollator, SimpleDateFormat, StringCharacterIterator
- `src/java.base/share/classes/java/util/`: ListResourceBundle, Locale, MissingResourceException, PropertyResourceBundle, SimpleTimeZone, TimeZone
- `src/java.base/share/classes/jdk/internal/icu/impl/`: CharacterIteratorWrapper, ReplaceableUCharacterIterator
- `src/java.base/share/classes/jdk/internal/icu/text/`: BidiRun, Replaceable
- `src/java.base/share/classes/jdk/internal/icu/util/`: VersionInfo
- `src/java.base/share/classes/sun/text/`: CompactByteArray, IntHashtable, RuleBasedBreakIterator
- `src/java.base/share/classes/sun/text/resources/`: CollationData
- `src/java.base/share/classes/sun/util/locale/provider/`: CollationRules, CollatorProviderImpl, NumberFormatProviderImpl
- `src/java.base/share/classes/sun/util/resources/`: OpenListResourceBundle, TimeZoneNamesBundle
- `src/jdk.localedata/share/classes/sun/text/resources/ext/`: CollationData_ar, CollationData_es, CollationData_fr, CollationData_ja, CollationData_ko, CollationData_pl, CollationData_ru, CollationData_sv, CollationData_th, CollationData_tr, CollationData_uk, CollationData_zh, CollationData_zh_TW

```
(C) Copyright Taligent, Inc. 1996, 1997 - All Rights Reserved
(C) Copyright IBM Corp. 1996 - 1998 - All Rights Reserved

  The original version of this source code and documentation is copyrighted
and owned by Taligent, Inc., a wholly-owned subsidiary of IBM. These
materials are provided under terms of a License Agreement between Taligent
and Sun. This technology is protected by multiple US and International
patents. This notice and attribution to Taligent may not be removed.
  Taligent is a registered trademark of Taligent, Inc.
```
```
(C) Copyright IBM Corp. and others, 1996-2009 - All Rights Reserved

The original version of this source code and documentation is copyrighted
and owned by IBM, These materials are provided under terms of a License
Agreement between IBM and Sun. This technology is protected by multiple
US and International patents. This notice and attribution to IBM may not
to removed.
```

### IBM
Covers:

- `src/java.base/share/classes/sun/text/resources/`: BreakIteratorInfo, BreakIteratorRules

```
Licensed Materials - Property of IBM

(C) Copyright IBM Corp. 1999 All Rights Reserved.
(C) IBM Corp. 1997-1998.  All Rights Reserved.

The program is provided "as is" without any warranty express or
implied, including the warranty of non-infringement and the implied
warranties of merchantibility and fitness for a particular purpose.
IBM will not be liable for any damages suffered by you as a result
of using the Program. In no event will IBM be liable for any
special, indirect or consequential damages or lost profits even if
IBM has been advised of the possibility of their occurrence. IBM
will not be liable for any third party claims against you.
```

### SAX: public domain
Covers:

- `src/java.base/share/classes/jdk/internal/org/xml/sax/`: Attributes, ContentHandler, DTDHandler, EntityResolver, ErrorHandler, InputSource, Locator, SAXException, SAXNotRecognizedException, SAXNotSupportedException, SAXParseException, XMLReader
- `src/java.base/share/classes/jdk/internal/org/xml/sax/helpers/`: DefaultHandler

```
NO WARRANTY! This class is in the public domain.
This module, both source code and documentation, is in the Public Domain, and comes with NO WARRANTY.
No warranty; no copyright -- use this as you will.
```

### W3C (DOM), the notices in the files
Covers the files of `org.w3c.dom`; the license is `dom.md`'s, above.

```
Copyright (c) 2004 World Wide Web Consortium,

(Massachusetts Institute of Technology, European Research Consortium for
Informatics and Mathematics, Keio University). All Rights Reserved. This
work is distributed under the W3C(r) Software License [1] in the hope that
it will be useful, but WITHOUT ANY WARRANTY; without even the implied
warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

[1] http://www.w3.org/Consortium/Legal/2002/copyright-software-20021231
```
```
Copyright (c) 2000 World Wide Web Consortium,
(Massachusetts Institute of Technology, Institut National de
Recherche en Informatique et en Automatique, Keio University). All
Rights Reserved. This program is distributed under the W3C's Software
Intellectual Property License. This program is distributed in the
hope that it will be useful, but WITHOUT ANY WARRANTY; without even
the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.
See W3C License http://www.w3.org/Consortium/Legal/ for more details.
```
```
Copyright (c) 2015 World Wide Web Consortium,

(Massachusetts Institute of Technology, European Research Consortium for
Informatics and Mathematics, Keio University, Beihang). All Rights Reserved.
This work is distributed under the W3C(r) Software License [1] in the hope that
it will be useful, but WITHOUT ANY WARRANTY; without even the implied
warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

[1] http://www.w3.org/Consortium/Legal/copyright-software
```

### Other holders of copyright
Files that carry these lines beside the notice of the GNU General Public License version 2 (most with the Classpath Exception), under that license.

- Copyright (c) 2023, Alibaba Group Holding Limited. All Rights Reserved.
- Copyright (c) 2024, Alibaba Group Holding Limited. All Rights Reserved.
- Copyright (c) 2024, Alibaba Group Holding Limited. All rights reserved.
- Copyright (c) 2025, Alibaba Group Holding Limited. All Rights Reserved.
- Copyright (c) 2020, Azul Systems, Inc. All rights reserved.
- Copyright (c) 2022, Azul Systems, Inc. All rights reserved.
- Portions Copyright (c) 1995 Colin Plumb. All rights reserved.
- Copyright (c) 2018, Google LLC. All rights reserved.
- Copyright 2009 Google Inc. All Rights Reserved.
- (C) Copyright IBM Corp. 1996 - 1998 - All Rights Reserved
- (C) Copyright IBM Corp. 1996 - 1999 - All Rights Reserved
- (C) Copyright IBM Corp. 1996 - 2002 - All Rights Reserved
- (C) Copyright IBM Corp. 1996 - All Rights Reserved
- (C) Copyright IBM Corp. 1996, 1997 - All Rights Reserved
- (C) Copyright IBM Corp. 1996-1998 - All Rights Reserved
- (C) Copyright IBM Corp. 1996-2005 - All Rights Reserved
- (C) Copyright IBM Corp. 1999 All Rights Reserved.
- (C) Copyright IBM Corp. 1999-2003 - All Rights Reserved
- (C) Copyright IBM Corp. 2003 All Rights Reserved.
- (C) Copyright IBM Corp. 2013
- (C) Copyright IBM Corp. and others, 1996-2009 - All Rights Reserved
- (C) IBM Corp. 1997-1998. All Rights Reserved.
- Copyright IBM Corp. 1999-2000. All rights reserved.
- Copyright IBM Corporation 1999. All rights reserved.
- Portions Copyright IBM Corporation, 1997, 2001. All Rights Reserved.
- Portions Copyright IBM Corporation, 2001. All Rights Reserved.
- Copyright (C) 1996-2004, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 1996-2009, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 1996-2014, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 1996-2015, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2000-2014, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2001-2014, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2003, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2003-2004, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2004, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2004-2014, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2009, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2009-2010, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2009-2014, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2009-2015, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2010, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (C) 2014, International Business Machines Corporation and others. All Rights Reserved.
- Copyright (c) 1998 International Business Machines.
- Copyright 1997 The Open Group Research Institute. All rights reserved.
- Copyright (c) 2015 Red Hat, Inc.
- Copyright (c) 2017, Red Hat, Inc. and/or its affiliates.
- Copyright (c) 2018, Red Hat, Inc.
- Copyright (c) 2019, 2021, Red Hat, Inc.
- Copyright (c) 2019, Red Hat, Inc.
- Copyright (c) 2023, 2025, Red Hat, Inc.
- Copyright (c) 2023, Red Hat Inc. All rights reserved.
- Copyright (c) 2023, Red Hat, Inc.
- Copyright (c) 2025, Red Hat, Inc.
- Copyright (c) 2018 SAP SE. All rights reserved.
- Copyright 1997 by Sun Microsystems, Inc.,

Public domain: `java.util.concurrent` and the collections by Doug Lea and members of the JCP JSR-166 Expert Group, `java.util.ArrayDeque` by Josh Bloch
(as explained at http://creativecommons.org/publicdomain/zero/1.0/), the wildcard matching of `javax.management.MatchQueryExp` by Karl Heuer, and
the algorithms of `jdk.internal.random.Xoroshiro128PlusPlus` and `Xoshiro256PlusPlus`, whose authors dedicated them.

## Third-party parts of Go's standard library and of its compiler
Go's own license is above ("Go: BSD 3-Clause License"). These parts of TamaGo's go1.27.1 carry notices of their own. They are in the executables (compiled from Go's tree),
in `go/arbace/gomath/`, `go/arbace/repr/go/internal/gc/`, and as forms in `tamago/`.

### FreeBSD's msun (Sun Microsystems)
Covers `math`'s acosh, asinh, atanh, cbrt, erf, expm1, j0, j1, jn, lgamma, log, log1p, remainder and sqrt; the second notice, exp.

```
Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.

Developed at SunPro, a Sun Microsystems, Inc. business.
Permission to use, copy, modify, and distribute this
software is freely granted, provided that this notice
is preserved.

Copyright (C) 2004 by Sun Microsystems, Inc. All rights reserved.

Permission to use, copy, modify, and distribute this
software is freely granted, provided that this notice
is preserved.
```

### Cephes (Stephen L. Moshier)
Covers `math`'s atan, gamma, sin, tan and tanh, and `math/cmplx`.

```
Cephes Math Library Release 2.8:  June, 2000
Copyright 1984, 1987, 1989, 1992, 2000 by Stephen L. Moshier

The readme file at http://netlib.sandia.gov/cephes/ says:
   Some software in this archive may be from the book _Methods and
Programs for Mathematical Functions_ (Prentice-Hall or Simon & Schuster
International, 1989) or from the Cephes Mathematical Library, a
commercial product. In either event, it is copyrighted by the author.
What you see here may be used freely but it comes with no support or
guarantee.

  The two known misprints in the book are repaired here in the
source listings for the gamma function and the incomplete beta
integral.

  Stephen L. Moshier
  moshier@na-net.ornl.gov
```

### Inferno: MIT License
Covers `runtime`'s `memmove` for amd64.

```
        Copyright © 1994-1999 Lucent Technologies Inc. All rights reserved.
        Revisions Copyright © 2000-2007 Vita Nuova Holdings Limited (www.vitanuova.com).  All rights reserved.
        Portions Copyright 2009 The Go Authors. All rights reserved.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```

### Inferno's assemblers, compilers and linkers: MIT License
Covers `cmd/internal/obj` and its machines, and parts of `cmd/compile` and `cmd/link`; the lists of holders differ a little by file, this is the longest.

```
Copyright © 1994-1999 Lucent Technologies Inc.  All rights reserved.
Portions Copyright © 1995-1997 C H Forsyth (forsyth@terzarima.net)
Portions Copyright © 1997-1999 Vita Nuova Limited
Portions Copyright © 2000-2007 Vita Nuova Holdings Limited (www.vitanuova.com)
Portions Copyright © 2004,2006 Bruce Ellis
Portions Copyright © 2005-2007 C H Forsyth (forsyth@terzarima.net)
Revisions Copyright © 2000-2007 Lucent Technologies Inc. and others
Portions Copyright © 2009 The Go Authors. All rights reserved.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```

### Russ Cox and Google: MIT License
Covers `cmd/link/internal/loadelf` and its like (`tamago/cmd/` only).

```
Copyright © 2004 Russ Cox.
Portions Copyright © 2008-2010 Google Inc.
Portions Copyright © 2010 The Go Authors.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```

### fiat-crypto: BSD 1-Clause License
Covers `crypto/internal/fips140/edwards25519` and `crypto/internal/fips140/nistec`.

```
    Copyright (c) 2015-2020 The fiat-crypto Authors. All rights reserved.

    Redistribution and use in source and binary forms, with or without
    modification, are permitted provided that the following conditions are
    met:

        1. Redistributions of source code must retain the above copyright
        notice, this list of conditions and the following disclaimer.

    THIS SOFTWARE IS PROVIDED BY the fiat-crypto authors "AS IS"
    AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
    THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
    PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL Berkeley Software Design,
    Inc. BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
    EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
    PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
    PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
    LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
    NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
    SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

The other form, in `nistec/p256_ordinv.go`:

```
	 Copyright (c) 2015-2020 the fiat-crypto authors (see the AUTHORS file)
	 All rights reserved.

	 Redistribution and use in source and binary forms, with or without
	 modification, are permitted provided that the following conditions are
	 met:

	 	1. Redistributions of source code must retain the above copyright
	 	notice, this list of conditions and the following disclaimer.

	 THIS SOFTWARE IS PROVIDED BY the fiat-crypto authors "AS IS"
	 AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
	 THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
	 PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL Berkeley Software Design,
	 Inc. BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
	 EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
	 PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
	 PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
	 LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
	 NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
	 SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### pprof's graph (Google): Apache License 2.0
Covers `internal/profile`, as `go/arbace/repr/go/internal/gc/std/profile/` holds it: Copyright 2014 Google Inc. All Rights Reserved. The license's text is
above, "Murmur3 (Guava)".

### FreeBSD's ELF headers: BSD 2-Clause License
Covers `debug/elf` and `cmd/link/internal/ld`.

```
Copyright (c) 1996-1998 John D. Polstra.  All rights reserved.
Copyright (c) 2001 David E. O'Brien
Portions Copyright 2009 The Go Authors. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND
ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
SUCH DAMAGE.
```

### Rijndael: public domain
Covers `crypto/internal/fips140/aes`'s generic code.

```
rijndael-alg-fst.c

@version 3.0 (December 2000)

Optimised ANSI C code for the Rijndael cipher (now AES)

@author Vincent Rijmen <vincent.rijmen@esat.kuleuven.ac.be>
@author Antoon Bosselaers <antoon.bosselaers@esat.kuleuven.ac.be>
@author Paulo Barreto <paulo.barreto@terra.com.br>

This code is hereby placed in the public domain.

THIS SOFTWARE IS PROVIDED BY THE AUTHORS ''AS IS'' AND ANY EXPRESS
OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHORS OR CONTRIBUTORS BE
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### SLEEF: public domain
Covers `math`'s `exp` for amd64, and `go/arbace/gomath/gcamd64/`.

```
The original code and the constants below are from the author's
implementation available at http://freshmeat.net/projects/sleef.
The README file says, "The software is in public domain.
You can use the software without any obligation."
```

## CPython's incorporated software
CPython 3.14.10's own list (`Doc/license.rst`, "Licenses and Acknowledgements for Incorporated Software"), as it stands but for the sections of OpenSSL, of which nothing is here,
and of Expat, libffi, zlib, libmpdec and the Unicode data, whose texts are above; then notices of single files. It covers pyi's modules in `go/arbace/py/` and the C
compiled in `go/arbace/clib/`: `builtins_random.ae` (Mersenne Twister), `hash.ae` (SipHash24), `builtins_binascii.ae` (UUencode) and the others where they port that code.

### Mersenne Twister

```
The :mod:`!_random` C extension underlying the :mod:`random` module
includes code based on a download from
http://www.math.sci.hiroshima-u.ac.jp/~m-mat/MT/MT2002/emt19937ar.html. The following are
the verbatim comments from the original code::

   A C-program for MT19937, with initialization improved 2002/1/26.
   Coded by Takuji Nishimura and Makoto Matsumoto.

   Before using, initialize the state by using init_genrand(seed)
   or init_by_array(init_key, key_length).

   Copyright (C) 1997 - 2002, Makoto Matsumoto and Takuji Nishimura,
   All rights reserved.

   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions
   are met:

    1. Redistributions of source code must retain the above copyright
       notice, this list of conditions and the following disclaimer.

    2. Redistributions in binary form must reproduce the above copyright
       notice, this list of conditions and the following disclaimer in the
       documentation and/or other materials provided with the distribution.

    3. The names of its contributors may not be used to endorse or promote
       products derived from this software without specific prior written
       permission.

   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
   A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR
   CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
   EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
   PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
   PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
   LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
   NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
   SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.


   Any feedback is very welcome.
   http://www.math.sci.hiroshima-u.ac.jp/~m-mat/MT/emt.html
   email: m-mat @ math.sci.hiroshima-u.ac.jp (remove space)
```

### Sockets

```
The :mod:`socket` module uses the functions, :c:func:`!getaddrinfo`, and
:c:func:`!getnameinfo`, which are coded in separate source files from the WIDE
Project, https://www.wide.ad.jp/. ::

   Copyright (C) 1995, 1996, 1997, and 1998 WIDE Project.
   All rights reserved.

   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions
   are met:
   1. Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
   2. Redistributions in binary form must reproduce the above copyright
      notice, this list of conditions and the following disclaimer in the
      documentation and/or other materials provided with the distribution.
   3. Neither the name of the project nor the names of its contributors
      may be used to endorse or promote products derived from this software
      without specific prior written permission.

   THIS SOFTWARE IS PROVIDED BY THE PROJECT AND CONTRIBUTORS "AS IS" AND
   ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
   IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
   ARE DISCLAIMED.  IN NO EVENT SHALL THE PROJECT OR CONTRIBUTORS BE LIABLE
   FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
   DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
   OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
   HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
   LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
   OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
   SUCH DAMAGE.
```

### Asynchronous socket services

```
The :mod:`!test.support.asynchat` and :mod:`!test.support.asyncore`
modules contain the following notice::

   Copyright 1996 by Sam Rushing

                           All Rights Reserved

   Permission to use, copy, modify, and distribute this software and
   its documentation for any purpose and without fee is hereby
   granted, provided that the above copyright notice appear in all
   copies and that both that copyright notice and this permission
   notice appear in supporting documentation, and that the name of Sam
   Rushing not be used in advertising or publicity pertaining to
   distribution of the software without specific, written prior
   permission.

   SAM RUSHING DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE,
   INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN
   NO EVENT SHALL SAM RUSHING BE LIABLE FOR ANY SPECIAL, INDIRECT OR
   CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS
   OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
   NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
   CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
```

### Cookie management

```
The :mod:`http.cookies` module contains the following notice::

   Copyright 2000 by Timothy O'Malley <timo@alum.mit.edu>

                  All Rights Reserved

   Permission to use, copy, modify, and distribute this software
   and its documentation for any purpose and without fee is hereby
   granted, provided that the above copyright notice appear in all
   copies and that both that copyright notice and this permission
   notice appear in supporting documentation, and that the name of
   Timothy O'Malley  not be used in advertising or publicity
   pertaining to distribution of the software without specific, written
   prior permission.

   Timothy O'Malley DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS
   SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
   AND FITNESS, IN NO EVENT SHALL Timothy O'Malley BE LIABLE FOR
   ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
   WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
   WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS
   ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
   PERFORMANCE OF THIS SOFTWARE.
```

### Execution tracing

```
The :mod:`trace` module contains the following notice::

   portions copyright 2001, Autonomous Zones Industries, Inc., all rights...
   err...  reserved and offered to the public under the terms of the
   Python 2.2 license.
   Author: Zooko O'Whielacronx
   http://zooko.com/
   mailto:zooko@zooko.com

   Copyright 2000, Mojam Media, Inc., all rights reserved.
   Author: Skip Montanaro

   Copyright 1999, Bioreason, Inc., all rights reserved.
   Author: Andrew Dalke

   Copyright 1995-1997, Automatrix, Inc., all rights reserved.
   Author: Skip Montanaro

   Copyright 1991-1995, Stichting Mathematisch Centrum, all rights reserved.


   Permission to use, copy, modify, and distribute this Python software and
   its associated documentation for any purpose without fee is hereby
   granted, provided that the above copyright notice appears in all copies,
   and that both that copyright notice and this permission notice appear in
   supporting documentation, and that the name of neither Automatrix,
   Bioreason or Mojam Media be used in advertising or publicity pertaining to
   distribution of the software without specific, written prior permission.
```

### UUencode and UUdecode functions

```
The ``uu`` codec contains the following notice::

   Copyright 1994 by Lance Ellinghouse
   Cathedral City, California Republic, United States of America.
                          All Rights Reserved
   Permission to use, copy, modify, and distribute this software and its
   documentation for any purpose and without fee is hereby granted,
   provided that the above copyright notice appear in all copies and that
   both that copyright notice and this permission notice appear in
   supporting documentation, and that the name of Lance Ellinghouse
   not be used in advertising or publicity pertaining to distribution
   of the software without specific, written prior permission.
   LANCE ELLINGHOUSE DISCLAIMS ALL WARRANTIES WITH REGARD TO
   THIS SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND
   FITNESS, IN NO EVENT SHALL LANCE ELLINGHOUSE CENTRUM BE LIABLE
   FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
   WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
   ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT
   OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.

   Modified by Jack Jansen, CWI, July 1995:
   - Use binascii module to do the actual line-by-line conversion
     between ascii and binary. This results in a 1000-fold speedup. The C
     version is still 5 times faster, though.
   - Arguments more compliant with Python standard
```

### XML Remote Procedure Calls

```
The :mod:`xmlrpc.client` module contains the following notice::

       The XML-RPC client interface is

   Copyright (c) 1999-2002 by Secret Labs AB
   Copyright (c) 1999-2002 by Fredrik Lundh

   By obtaining, using, and/or copying this software and/or its
   associated documentation, you agree that you have read, understood,
   and will comply with the following terms and conditions:

   Permission to use, copy, modify, and distribute this software and
   its associated documentation for any purpose and without fee is
   hereby granted, provided that the above copyright notice appears in
   all copies, and that both that copyright notice and this permission
   notice appear in supporting documentation, and that the name of
   Secret Labs AB or the author not be used in advertising or publicity
   pertaining to distribution of the software without specific, written
   prior permission.

   SECRET LABS AB AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD
   TO THIS SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANT-
   ABILITY AND FITNESS.  IN NO EVENT SHALL SECRET LABS AB OR THE AUTHOR
   BE LIABLE FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR ANY
   DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
   WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS
   ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE
   OF THIS SOFTWARE.
```

### test_epoll

```
The :mod:`!test.test_epoll` module contains the following notice::

  Copyright (c) 2001-2006 Twisted Matrix Laboratories.

  Permission is hereby granted, free of charge, to any person obtaining
  a copy of this software and associated documentation files (the
  "Software"), to deal in the Software without restriction, including
  without limitation the rights to use, copy, modify, merge, publish,
  distribute, sublicense, and/or sell copies of the Software, and to
  permit persons to whom the Software is furnished to do so, subject to
  the following conditions:

  The above copyright notice and this permission notice shall be
  included in all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
  EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
  NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
  LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
  OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
  WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```

### Select kqueue

```
The :mod:`select` module contains the following notice for the kqueue
interface::

  Copyright (c) 2000 Doug White, 2006 James Knight, 2007 Christian Heimes
  All rights reserved.

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions
  are met:
  1. Redistributions of source code must retain the above copyright
     notice, this list of conditions and the following disclaimer.
  2. Redistributions in binary form must reproduce the above copyright
     notice, this list of conditions and the following disclaimer in the
     documentation and/or other materials provided with the distribution.

  THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS "AS IS" AND
  ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
  ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
  FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
  OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
  HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
  LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
  OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
  SUCH DAMAGE.
```

### SipHash24

```
The file :file:`Python/pyhash.c` contains Marek Majkowski' implementation of
Dan Bernstein's SipHash24 algorithm. It contains the following note::

  <MIT License>
  Copyright (c) 2013  Marek Majkowski <marek@popcount.org>

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in
  all copies or substantial portions of the Software.
  </MIT License>

  Original location:
     https://github.com/majek/csiphash/

  Solution inspired by code from:
     Samuel Neves (supercop/crypto_auth/siphash24/little)
     djb (supercop/crypto_auth/siphash24/little2)
     Jean-Philippe Aumasson (https://131002.net/siphash/siphash24.c)
```

### strtod and dtoa

```
The file :file:`Python/dtoa.c`, which supplies C functions dtoa and
strtod for conversion of C doubles to and from strings, is derived
from the file of the same name by David M. Gay, currently available
from https://web.archive.org/web/20220517033456/http://www.netlib.org/fp/dtoa.c.
The original file, as retrieved on March 16, 2009, contains the following
copyright and licensing notice::

   /****************************************************************
    *
    * The author of this software is David M. Gay.
    *
    * Copyright (c) 1991, 2000, 2001 by Lucent Technologies.
    *
    * Permission to use, copy, modify, and distribute this software for any
    * purpose without fee is hereby granted, provided that this entire notice
    * is included in all copies of any software which is or includes a copy
    * or modification of this software and in all copies of the supporting
    * documentation for such software.
    *
    * THIS SOFTWARE IS BEING PROVIDED "AS IS", WITHOUT ANY EXPRESS OR IMPLIED
    * WARRANTY.  IN PARTICULAR, NEITHER THE AUTHOR NOR LUCENT MAKES ANY
    * REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
    * OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
    *
    ***************************************************************/
```

### cfuhash

```
The implementation of the hash table used by the :mod:`tracemalloc` is based
on the cfuhash project::

   Copyright (c) 2005 Don Owens
   All rights reserved.

   This code is released under the BSD license:

   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions
   are met:

     * Redistributions of source code must retain the above copyright
       notice, this list of conditions and the following disclaimer.

     * Redistributions in binary form must reproduce the above
       copyright notice, this list of conditions and the following
       disclaimer in the documentation and/or other materials provided
       with the distribution.

     * Neither the name of the author nor the names of its
       contributors may be used to endorse or promote products derived
       from this software without specific prior written permission.

   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
   FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
   COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
   INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
   (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
   SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
   HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
   STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
   ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
   OF THE POSSIBILITY OF SUCH DAMAGE.
```

### W3C C14N test suite

```
The C14N 2.0 test suite in the :mod:`test` package
(``Lib/test/xmltestdata/c14n-20/``) was retrieved from the W3C website at
https://www.w3.org/TR/xml-c14n2-testcases/ and is distributed under the
3-clause BSD license::

   Copyright (c) 2013 W3C(R) (MIT, ERCIM, Keio, Beihang),
   All Rights Reserved.

   Redistribution and use in source and binary forms, with or without
   modification, are permitted provided that the following conditions
   are met:

   * Redistributions of works must retain the original copyright notice,
     this list of conditions and the following disclaimer.
   * Redistributions in binary form must reproduce the original copyright
     notice, this list of conditions and the following disclaimer in the
     documentation and/or other materials provided with the distribution.
   * Neither the name of the W3C nor the names of its contributors may be
     used to endorse or promote products derived from this work without
     specific prior written permission.

   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
   A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
   OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
   SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
   LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
   DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
   THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
   (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
   OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.


.. _mimalloc-license:
```

### mimalloc

```
MIT License::

   Copyright (c) 2018-2025 Microsoft Corporation, Daan Leijen

   Permission is hereby granted, free of charge, to any person obtaining a copy
   of this software and associated documentation files (the "Software"), to deal
   in the Software without restriction, including without limitation the rights
   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
   copies of the Software, and to permit persons to whom the Software is
   furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in all
   copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
   SOFTWARE.
```

### asyncio

```
Parts of the :mod:`asyncio` module are incorporated from
`uvloop 0.16 <https://github.com/MagicStack/uvloop/tree/v0.16.0>`_,
which is distributed under the MIT license::

  Copyright (c) 2015-2021 MagicStack Inc.  http://magic.io

  Permission is hereby granted, free of charge, to any person obtaining
  a copy of this software and associated documentation files (the
  "Software"), to deal in the Software without restriction, including
  without limitation the rights to use, copy, modify, merge, publish,
  distribute, sublicense, and/or sell copies of the Software, and to
  permit persons to whom the Software is furnished to do so, subject to
  the following conditions:

  The above copyright notice and this permission notice shall be
  included in all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
  EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
  NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
  LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
  OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
  WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```

### Global Unbounded Sequences (GUS)

```
The file :file:`Python/qsbr.c` is adapted from FreeBSD's "Global Unbounded
Sequences" safe memory reclamation scheme in
`subr_smr.c <https://github.com/freebsd/freebsd-src/blob/main/sys/kern/subr_smr.c>`_.
The file is distributed under the 2-Clause BSD License::

  Copyright (c) 2019,2020 Jeffrey Roberson <jeff@FreeBSD.org>

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions
  are met:
  1. Redistributions of source code must retain the above copyright
     notice unmodified, this list of conditions, and the following
     disclaimer.
  2. Redistributions in binary form must reproduce the above copyright
     notice, this list of conditions and the following disclaimer in the
     documentation and/or other materials provided with the distribution.

  THIS SOFTWARE IS PROVIDED BY THE AUTHOR "AS IS" AND ANY EXPRESS OR
  IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
  OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
  IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
  INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
  NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
  THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### Zstandard bindings

```
Zstandard bindings in :file:`Modules/_zstd` and :file:`Lib/compression/zstd`
are based on code from the
`pyzstd library <https://github.com/Rogdham/pyzstd/>`_, copyright Ma Lin and
contributors. The pyzstd code is distributed under the 3-Clause BSD License::

  Copyright (c) 2020-present, Ma Lin and contributors.
  All rights reserved.

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions are met:

  1. Redistributions of source code must retain the above copyright notice, this
     list of conditions and the following disclaimer.

  2. Redistributions in binary form must reproduce the above copyright notice,
     this list of conditions and the following disclaimer in the documentation
     and/or other materials provided with the distribution.

  3. Neither the name of the copyright holder nor the names of its
     contributors may be used to endorse or promote products derived from
     this software without specific prior written permission.

  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### Notices of single files

`Modules/_sre/sre.c`:

```
Copyright (c) 1997-2001 by Secret Labs AB.  All rights reserved.

This version of the SRE library can be redistributed under CNRI's
Python 1.6 license.  For any other use, please contact Secret Labs
AB (info@pythonware.com).

Portions of this engine have been developed in cooperation with
CNRI.  Hewlett-Packard provided funding for 1.6 integration and
other compatibility work.
```

`Objects/unicodeobject.c`:

```
Copyright (c) 1999 by Secret Labs AB
Copyright (c) 1999 by Fredrik Lundh

By obtaining, using, and/or copying this software and/or its
associated documentation, you agree that you have read, understood,
and will comply with the following terms and conditions:

Permission to use, copy, modify, and distribute this software and its
associated documentation for any purpose and without fee is hereby
granted, provided that the above copyright notice appears in all
copies, and that both that copyright notice and this permission notice
appear in supporting documentation, and that the name of Secret Labs
AB or the author not be used in advertising or publicity pertaining to
distribution of the software without specific, written prior
permission.

SECRET LABS AB AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH REGARD TO
THIS SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS.  IN NO EVENT SHALL SECRET LABS AB OR THE AUTHOR BE LIABLE FOR
ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT
OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
```

`Modules/_elementtree.c`:

```
Copyright (c) 1999-2009 by Secret Labs AB.  All rights reserved.
Copyright (c) 1999-2009 by Fredrik Lundh.
```

`Modules/_localemodule.c`:

```
Copyright (C) 1997, 2002, 2003, 2007, 2008 Martin von Loewis

Permission to use, copy, modify, and distribute this software and its
documentation for any purpose and without fee is hereby granted,
provided that the above copyright notice appear in all copies.

This software comes with no warranty. Use at your own risk.
```

`Modules/syslogmodule.c`:

```
Copyright 1994 by Lance Ellinghouse,
Cathedral City, California Republic, United States of America.

All Rights Reserved

Permission to use, copy, modify, and distribute this software and its
documentation for any purpose and without fee is hereby granted,
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in
supporting documentation, and that the name of Lance Ellinghouse
not be used in advertising or publicity pertaining to distribution
of the software without specific, written prior permission.

LANCE ELLINGHOUSE DISCLAIMS ALL WARRANTIES WITH REGARD TO
THIS SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS, IN NO EVENT SHALL LANCE ELLINGHOUSE BE LIABLE FOR ANY SPECIAL,
INDIRECT OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING
FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION
WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
```

`Modules/_sqlite/connection.c`:

```
Copyright (C) 2004-2010 Gerhard Häring <gh@ghaering.de>

This file is part of pysqlite.

This software is provided 'as-is', without any express or implied
warranty.  In no event will the authors be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
```

`Modules/_sqlite/microprotocols.c`:

```
Copyright (C) 2003-2004 Federico Di Gregorio <fog@debian.org>

This file is part of psycopg and was adapted for pysqlite. Federico Di
Gregorio gave the permission to use it within pysqlite under the following
license:

This software is provided 'as-is', without any express or implied
warranty.  In no event will the authors be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.
```

`Modules/binascii.c`:

```
Copyright (C) 1986 Gary S. Brown.  You may use this program, or
code or tables extracted from it, as desired without restriction.
```

Expat's holders, from the heads of `Modules/expat/`'s files (the license is the MIT License, "Expat" above):

- Copyright (c) 2026 Nick Begg &lt;nick@stunttruck.net&gt;
- Copyright (c) 2016-2025, 2016-2026, 2017, 2017-2019, 2017-2023, 2017-2026, 2022-2026, 2026 Sebastian Pipping &lt;sebastian@pipping.org&gt;
- Copyright (c) 1997-2000, 1999-2000 Thai Open Source Software Center Ltd
- Copyright (c) 2000 Clark Cooper &lt;coopercc@users.sourceforge.net&gt;
- Copyright (c) 2000-2004, 2000-2005, 2000-2006, 2001-2003, 2002, 2002-2003 Fred L. Drake, Jr. &lt;fdrake@users.sourceforge.net&gt;
- Copyright (c) 2001-2002, 2002, 2003 Greg Stein &lt;gstein@users.sourceforge.net&gt;
- Copyright (c) 2002, 2002-2005, 2002-2006, 2002-2016, 2005, 2007 Karl Waclawek &lt;karl@waclawek.net&gt;
- Copyright (c) 2016 Cristian Rodríguez &lt;crrodriguez@opensuse.org&gt;
- Copyright (c) 2017, 2017-2022 Rhodri James &lt;rhodri@wildebeest.org.uk&gt;
- Copyright (c) 2018 Yury Gribov &lt;tetra2005@gmail.com&gt;
- Copyright (c) 2025, 2025-2026, 2026 Matthew Fernandez &lt;matthew.fernandez@gmail.com&gt;
- Copyright (c) 2026 Braian Plaku &lt;braianplaku@gmail.com&gt;
- Copyright (c) 2005-2009 Steven Solie &lt;steven@solie.ca&gt;
- Copyright (c) 2016 Eric Rahm &lt;erahm@mozilla.com&gt;
- Copyright (c) 2016 Gaurav &lt;g.gupta@samsung.com&gt;
- Copyright (c) 2016 Thomas Beutlich &lt;tc@tbeu.de&gt;
- Copyright (c) 2016 Gustavo Grieco &lt;gustavo.grieco@imag.fr&gt;
- Copyright (c) 2016 Pascal Cuoq &lt;cuoq@trust-in-soft.com&gt;
- Copyright (c) 2016 Ed Schouten &lt;ed@nuxi.nl&gt;
- Copyright (c) 2017 Václav Slavík &lt;vaclav@slavik.io&gt;
- Copyright (c) 2017 Viktor Szakats &lt;commit@vsz.me&gt;
- Copyright (c) 2017 Chanho Park &lt;chanho61.park@samsung.com&gt;
- Copyright (c) 2017 Rolf Eike Beer &lt;eike@sf-mail.de&gt;
- Copyright (c) 2017 Hans Wennborg &lt;hans@chromium.org&gt;
- Copyright (c) 2018 Anton Maklakov &lt;antmak.pub@gmail.com&gt;
- Copyright (c) 2018 Benjamin Peterson &lt;benjamin@python.org&gt;
- Copyright (c) 2018 Marco Maggi &lt;marco.maggi-ipsu@poste.it&gt;
- Copyright (c) 2018 Mariusz Zaborski &lt;oshogbo@vexillium.org&gt;
- Copyright (c) 2019 David Loffredo &lt;loffredo@steptools.com&gt;
- Copyright (c) 2019-2020 Ben Wagner &lt;bungeman@chromium.org&gt;
- Copyright (c) 2019 Vadim Zeitlin &lt;vadim@zeitlins.org&gt;
- Copyright (c) 2021 Donghee Na &lt;donghee.na@python.org&gt;
- Copyright (c) 2022 Samanta Navarro &lt;ferivoz@riseup.net&gt;
- Copyright (c) 2022 Jeffrey Walton &lt;noloader@gmail.com&gt;
- Copyright (c) 2022 Jann Horn &lt;jannh@google.com&gt;
- Copyright (c) 2022 Sean McBride &lt;sean@rogue-research.com&gt;
- Copyright (c) 2023 Owain Davies &lt;owaind@bath.edu&gt;
- Copyright (c) 2023, 2023-2024 Sony Corporation / Snild Dolkow &lt;snild@sony.com&gt;
- Copyright (c) 2024-2025 Berkay Eren Ürün &lt;berkay.ueruen@siemens.com&gt;
- Copyright (c) 2023, 2024 Hanno Böck &lt;hanno@gentoo.org&gt;
- Copyright (c) 2025 Atrem Borovik &lt;polzovatellllk@gmail.com&gt;
- Copyright (c) 2025 Alfonso Gregory &lt;gfunni234@gmail.com&gt;
- Copyright (c) 2026 Rosen Penev &lt;rosenp@gmail.com&gt;
- Copyright (c) 2026 Christian Ng &lt;christianrng@berkeley.edu&gt;
- Copyright (c) 2026 Kartik Kenchi &lt;netliomax25@gmail.com&gt;
- Copyright (c) 2026 Haris Hussain &lt;hextheshadow0x@gmail.com&gt;
- Copyright (c) 2026 Evgeny Kotkov &lt;kotkov@apache.org&gt;
- Copyright (c) 2026 Darren Carreras &lt;carrerasdarren@gmail.com&gt;
- Copyright (c) 2026 Alberto Maschietto &lt;albertomaschietto9@gmail.com&gt;
- Copyright (c) 2026 Zeyou Liu &lt;zeyouliu@tencent.com&gt;
- Copyright (c) 2026 Stan Ulbrych &lt;stan@python.org&gt;
- Copyright (c) 2026 Filippo Tedeschi &lt;filippotedeschi98@gmail.com&gt;
- Copyright (c) 2026 Junki Lee &lt;junkilee80@gmail.com&gt;
- Copyright (c) 2023 Orgad Shaneh &lt;orgad.shaneh@audiocodes.com&gt;
- Copyright (c) 2024 Taichi Haradaguchi &lt;20001722@ymail.ne.jp&gt;
- Copyright (c) 2026 Matthew Wozniczka &lt;mattheww@simba.com&gt;
- Copyright (c) 2026 Florian Schmaus &lt;florian.schmaus@codasip.com&gt;
- Copyright (c) 2022 Thijs Schreijer &lt;thijs@thijsschreijer.nl&gt;
- Copyright (c) 2020 Boris Kolpackov &lt;boris@codesynthesis.com&gt;
- Copyright (c) 2022 Martin Ettl &lt;ettl.martin78@googlemail.com&gt;
- Copyright (c) 2016 Don Lewis &lt;truckman@apache.org&gt;
- Copyright (c) 2017 Alexander Bluhm &lt;alexander.bluhm@gmx.net&gt;
- Copyright (c) 2017 Benbuck Nason &lt;bnason@netflix.com&gt;
- Copyright (c) 2017 José Gutiérrez de la Concha &lt;jose@zeroc.com&gt;
- Copyright (c) 2026 Afonso Januário &lt;afonso-januario@hotmail.com&gt;
- Copyright (c) 1998-2000 Thai Open Source Software Center Ltd and Clark Cooper

## OCaml's holders of copyright
The files of OCaml 5.5.0 that `go/arbace/oi/`, `jdk/ocaml/` and `arbace/repr/ocaml/` port or name carry these lines beside the license ("The OCaml Core System",
above). `runtime/md5.c`'s algorithm is in the public domain (Colin Plumb, 1993).

- Copyright 1995 Institut National de Recherche en Informatique et en Automatique.
- Copyright 1996 Institut National de Recherche en Informatique et en Automatique.
- Copyright 1997 Institut National de Recherche en Informatique et en Automatique.
- Copyright 1998 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2000 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2001 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2002 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2004 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2006 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2007 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2010 Mehdi Dogguy
- Copyright 2012 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2014 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2015 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2016 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2017 Jeremy Yallop
- Copyright 2017--2018 Jane Street Group LLC
- Copyright 2018 Alban Reynaud
- Copyright 2018 INRIA
- Copyright 2018 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2019 Indian Institute of Technology, Madras
- Copyright 2019 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2019 University of Cambridge
- Copyright 2020 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2021 Indian Institute of Technology, Madras
- Copyright 2021 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2021 OCaml Labs Consultancy
- Copyright 2021 OCaml Labs Consultancy Ltd
- Copyright 2021 Opsian Ltd
- Copyright 2022 Institut National de Recherche en Informatique et en Automatique.
- Copyright 2022 Opsian Ltd
- Copyright 2023 OCamlPro SAS
- Copyright 2024 Institut National de Recherche en Informatique et en Automatique.

## xxHash: BSD 2-Clause License
Covers `arbace/filecheck/xxhash.ae`, a port of llvm-project 23.1.5's `llvm/lib/Support/xxhash.cpp`.

```
 Copyright (C) 2012-2023, Yann Collet

 BSD 2-Clause License (http://www.opensource.org/licenses/bsd-license.php)

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions are
 met:

 * Redistributions of source code must retain the above copyright
 notice, this list of conditions and the following disclaimer.
 * Redistributions in binary form must reproduce the above
 copyright notice, this list of conditions and the following disclaimer
 in the documentation and/or other materials provided with the
 distribution.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

## narwhal.js (Node.js's assert): MIT License
Covers `js/bun/node/assert.ts`, after Node's `lib/assert.js`.

```
Originally from narwhal.js (http://narwhaljs.org)
Copyright (c) 2009 Thomas Robinson <280north.com>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the 'Software'), to
deal in the Software without restriction, including without limitation the
rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
sell copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED 'AS IS', WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```
